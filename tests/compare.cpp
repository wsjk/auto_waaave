// compare OLD NEW: per-pixel difference between two raw RGB frame dumps.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
int main(int argc, char** argv) {
    if (argc < 3) return 2;
    FILE *a = fopen(argv[1], "rb"), *b = fopen(argv[2], "rb");
    if (!a || !b) return 2;
    const size_t N = 720 * 480 * 3;
    std::vector<unsigned char> x(N), y(N);
    double worstMean = 0, worstBad = 0, total = 0;
    int frames = 0, worstFrame = 0, black = 0;
    for (;; frames++) {
        const size_t r = fread(x.data(), 1, N, a), q = fread(y.data(), 1, N, b);
        if (r != q) { puts("FAIL frame counts differ"); return 1; }
        if (r != N) break;
        double sum = 0, light = 0;
        long bad = 0;
        for (size_t i = 0; i < N; i++) {
            const int d = abs(int(x[i]) - int(y[i]));
            sum += d; light += x[i];
            bad += d > 4;
        }
        if (light == 0) black++;
        total += sum / N;
        worstMean = std::max(worstMean, sum / N);
        if (100. * bad / N > worstBad) { worstBad = 100. * bad / N; worstFrame = frames; }
    }
    // Feedback re-samples its own output, so a one-step rounding difference at a
    // key or wrap edge can spread a little. Real behaviour changes are far larger.
    const double maxMean = argc > 3 ? atof(argv[3]) : .5, maxBad = argc > 4 ? atof(argv[4]) : 1;
    const bool ok = frames > 0 && black < frames && worstMean <= maxMean && worstBad <= maxBad;
    printf("%s mean %.3f  worst-frame mean %.3f  worst pixels>4 %.3f%% (frame %d of %d)\n", ok ? "ok  " : "FAIL",
           total / std::max(frames, 1), worstMean, worstBad, worstFrame, frames);
    return ok ? 0 : 1;
}
