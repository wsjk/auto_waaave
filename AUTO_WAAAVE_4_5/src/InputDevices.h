#pragma once

// Picks the video and audio inputs. Which device comes first in the lists of openFrameworks
// depends on the USB ports, so the choice goes by name.

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <string>
#include <thread>
#include <vector>
#include "ofMain.h"

#ifdef TARGET_LINUX
#include <fcntl.h>
#include <linux/videodev2.h>
#include <sys/ioctl.h>
#include <unistd.h>
#endif

// A USB camera has a second /dev/video node that only carries metadata. openFrameworks lists it too,
// and crashes when it is opened.
inline bool deliversPictures(const std::string& path) {
#ifdef TARGET_LINUX
    const int fd = open(path.c_str(), O_RDONLY | O_NONBLOCK);
    if (fd < 0) return false;
    v4l2_capability cap = {};
    const bool ok = ioctl(fd, VIDIOC_QUERYCAP, &cap) == 0;
    close(fd);
    const auto caps = cap.capabilities & V4L2_CAP_DEVICE_CAPS ? cap.device_caps : cap.capabilities;
    return ok && (caps & V4L2_CAP_VIDEO_CAPTURE);
#else
    return true;
#endif
}

// "HDA Webcam USB", "USB Camera", but not "USB Video", which is what HDMI capture sticks are called.
inline bool isWebcam(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });
    return name.find("cam") != std::string::npos;
}

// Capture devices first, then webcams.
inline std::vector<ofVideoDevice> videoSources(std::vector<ofVideoDevice> found) {
    found.erase(std::remove_if(found.begin(), found.end(),
                               [](const ofVideoDevice& d) { return !deliversPictures(d.hardwareName); }), found.end());
    std::stable_partition(found.begin(), found.end(), [](const ofVideoDevice& d) { return !isWebcam(d.deviceName); });
    return found;
}

// Microphones and sound cards first, then webcams, then the sound of capture devices, which is often
// silent. This does not depend on which video source is open, so switching video keeps the microphone.
// "default" is an alias for one of the others, so it comes last.
inline std::vector<ofSoundDevice> audioSources(std::vector<ofSoundDevice> found, const std::vector<ofVideoDevice>& videos) {
    auto rank = [&](const ofSoundDevice& d) {
        if (d.name == "default") return 3;
        if (isWebcam(d.name)) return 1;
        for (const ofVideoDevice& v : videos) {
            const std::string card = v.deviceName.substr(0, v.deviceName.find(':'));   // "USB Video: USB Video"
            if (!card.empty() && d.name.find(card) != std::string::npos) return 2;
        }
        return 0;
    };
    found.erase(std::remove_if(found.begin(), found.end(), [](const ofSoundDevice& d) { return d.inputChannels == 0; }),
                found.end());
    std::stable_sort(found.begin(), found.end(),
                     [&](const ofSoundDevice& a, const ofSoundDevice& b) { return rank(a) < rank(b); });
    return found;
}

// Passes the sound on, and notices when its device was unplugged. RtAudio does not stop then: it calls audioIn()
// without a pause, on a thread with realtime priority. That takes a whole processor, and the kernel can wait for
// that processor forever while it holds up the main thread. So this makes the thread sleep until it is closed.
class AudioInput {
public:
    std::atomic<bool> lost{false};

    // Only while the stream is closed.
    void start(ofBaseSoundInput& listener_) { listener = &listener_; early = 0; lost = false; }

    void audioIn(ofSoundBuffer& buffer) {
        if (lost) { std::this_thread::sleep_for(std::chrono::milliseconds(10)); return; }
        // 128 samples take 2.9 ms, or 1.3 ms at the 96 kHz of the capture stick. Two buffers can be waiting after a
        // delay, but never 50. Without a device a call takes about 0.05 ms.
        const auto now = std::chrono::steady_clock::now();
        early = now - last < std::chrono::microseconds(500) ? early + 1 : 0;
        last = now;
        if (early >= 50) lost = true;
        else listener->audioIn(buffer);
    }

private:
    ofBaseSoundInput* listener = nullptr;
    int early = 0;
    std::chrono::steady_clock::time_point last;
};
