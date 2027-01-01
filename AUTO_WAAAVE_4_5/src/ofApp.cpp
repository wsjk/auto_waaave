/*
 * Copyright (c) 2013 Dan Wilcox <danomatika@gmail.com>
 *
 * BSD Simplified License.
 * For information on usage and redistribution, and for a DISCLAIMER OF ALL
 * WARRANTIES, see the file, "LICENSE.txt," in this distribution.
 *
 * See https://github.com/danomatika/ofxMidi for documentation
 *
 */
#include "ofApp.h"

#include "iostream"
#include "Randomizer.h"

#define MIDI_MAGIC 63.50f

#define CONTROL_THRESHOLD .035f

//flip this switch to try different scalings
//0 is 320 1 is 640
//if you reduce scale to 320 you can up the total delay time to
//about 4 seconds/ 120 frames
//so try that out sometime and see how that feels!
bool scaleswitch=1;
const int framebufferLength=60;
//const int framebufferLength=120;

//0 is picaputre, 1 is usbinput
bool inputswitch=1;

//0 is wet (framebuffer fed from final output, internal
//feedback mode
//1 is dry (framebuffer fed direct from camera input,
//traditional video delay mode
bool wet_dry_switch=1;

//0 is sd aspect ratio
//use definitely with all of the VSERPI devices 
//and anything else doing like 480i/p over hdmi
//1 is corner cropping to fill the screen
int hdmi_aspect_ratio_switch=0;

float az = 1.0;
float sx = 0;
float dc = 0;
float fv = 1;
float gb = 1;
float hn = 1;
float jm = 0.0;
float kk = 0.0;
float ll = 0.0;
float qw = 0.0;
float er = 1.0;
float ty = 0.0;
float ui = 0.0;
float op = 0.0;

float fb1_brightx=0.0;
bool toroidSwitch=0;
bool y_skew_switch=FALSE;
bool x_skew_switch=FALSE;
bool lumakeyInvertSwitch=FALSE;
bool x_mirrorSwitch=FALSE;
bool y_mirrorSwitch=FALSE;
float y_skew=0;
float x_skew=0;
bool mirrorSwitch=FALSE;

int fb0_delayamount=0;

//dummy variables for midi control

int width=640;
int height=480;


//dummy variables for midi to audio attenuatiors
//0 is direct midi, 1 is low_x, 2 is mid_x, 3 is high_x
//4 is how random each parameter is, 5 is the randomizer settings
int audioReactiveControlSwitch=0;

//which of the low, mid and high buttons are lit (1, 2, 4) and the last one pressed
int bandButtons=0;
int lastBand=0;

Randomizer randomizer;
bool randomActiveFloat[17];
bool randomSettingActive[17];
//what the picture uses: p_lock_smoothed plus the randomizer
float knobOutput[17];

float lowC1=0.0;
float lowC2=0.0;
float lowC3=0.0;
float lowC4=0.0;
float lowC5=0.0;
float lowC6=0.0;
float lowC7=0.0;
float lowC8=0.0;
float lowC9=0.0;
float lowC10=0.0;
float lowC11=0.0;
float lowC12=0.0;
float lowC13=0.0;
float lowC14=0.0;
float lowC15=0.0;
float lowC16=0.0;

float midC1=0.0;
float midC2=0.0;
float midC3=0.0;
float midC4=0.0;
float midC5=0.0;
float midC6=0.0;
float midC7=0.0;
float midC8=0.0;
float midC9=0.0;
float midC10=0.0;
float midC11=0.0;
float midC12=0.0;
float midC13=0.0;
float midC14=0.0;
float midC15=0.0;
float midC16=0.0;

float highC1=0.0;
float highC2=0.0;
float highC3=0.0;
float highC4=0.0;
float highC5=0.0;
float highC6=0.0;
float highC7=0.0;
float highC8=0.0;
float highC9=0.0;
float highC10=0.0;
float highC11=0.0;
float highC12=0.0;
float highC13=0.0;
float highC14=0.0;
float highC15=0.0;
float highC16=0.0;


bool clear_switch=0;
//toggle switch variables
bool hueInvert=FALSE;
bool saturationInvert=FALSE;
bool brightInvert=FALSE;

bool cam1_h_invert=FALSE;
bool cam1_s_invert=FALSE;
bool cam1_b_invert=FALSE;

bool horizontalMirror=FALSE;
bool verticalMirror=FALSE;

bool clear_flip=FALSE;

bool x_2=FALSE;
bool x_5=FALSE;
bool x_10=FALSE;

bool y_2=FALSE;
bool y_5=FALSE;
bool y_10=FALSE;

bool z_2=FALSE;
bool z_5=FALSE;
bool z_10=FALSE;

bool r_2=FALSE;
bool r_5=FALSE;
bool r_10=FALSE;

bool huexx_0=FALSE;
bool huexx_1=FALSE;
bool huexx_2=FALSE;

bool huexy_0=FALSE;
bool huexy_1=FALSE;
bool huexy_2=FALSE;

bool huexz_0=FALSE;
bool huexz_1=FALSE;
bool huexz_2=FALSE;

//framebuffer management biziness

//framebufferLength is the total number of frames that will be stored.  setting framebufferLength to
//30 while fps is set to 30 means 1 second of video will be stored in memory  
//75 seems to work ok with usb cams but the capture device might need a little more memory

int framedelayoffset=0;  // this is used as an index to the circular framebuffers eeettt
unsigned int framecount=0; // framecounter used to calc offset eeettt

//the delay line. it points into framePool, so that storing a frame is a pointer
//swap and not a copy. mixFrame is the canvas for the next frame and dryFrame is
//the last output when the delay line stores the input (wet_dry_switch 0)
ofFbo framePool[framebufferLength+2];
ofFbo* pastFrames[framebufferLength];
ofFbo* mixFrame;
ofFbo* dryFrame;


void incIndex()  // call this every frame to calc the offset eeettt
{
    framecount++;
    framedelayoffset=framecount % framebufferLength;
}

//p_lock biz
//maximum total size of the plock array
//the longest recording, in frames. 900 is 30 seconds
const int p_lock_size=900;

bool p_lock_switch=0;

bool p_lock_erase=0;

//maximum number of p_locks available...maybe there can be one for every knob
//for whatever wacky reason the last member of this array of arrays has a glitch
//so i guess just make an extra array and forget about it for now
const int p_lock_number=17;

//so how we will organize the p_locks is in multidimensional arrays
//to access the data at timestep x for p_lock 2 (remember counting from 0) we use p_lock[2][x]
float p_lock[p_lock_number][p_lock_size];

//smoothing parameters(i think for all of these we can array both the arrays and the floats
//for now let us just try 1 smoothing parameter for everything.
//the part of the old value that stays each frame. higher is smoother but slower
float p_lock_smooth=.25;

//and then lets try an array of floats for storing the smoothed values
float p_lock_smoothed[p_lock_number];

//turn on and off writing to the array
bool p_lock_0_switch=1;

//global counter for all the locks
int p_lock_increment=0;

//how many frames play before the loop starts over
int p_lock_length=p_lock_size;

float low_value_smoothed=0.0;
float mid_value_smoothed=0.0;
float high_value_smoothed=0.0;
float smoothing_rate=.8;

ofFbo aspect_fix_fbo;

bool videoReactiveSwitch=FALSE;

float vLumakeyValue=0.0;
float vMix=0.0;
float vHue=0.0;
float vSaturation=0.0;
float vBright=0.0;
float vTemporalFilterMix=0.0;
float vTemporalFilterResonance=0.0;
float vSharpenAmount=0.0;
float vX=0.0;
float vY=0.0;
float vZ=0.0;
float vRotate=0.0;
float vHuexMod=0.0;
float vHuexOff=0.0;
float vHuexLfo=0.0;

//latching
bool midiActiveFloat[17];
bool vmidiActiveFloat[17];
bool midiLowActiveFloat[17];
bool midiMidActiveFloat[17];
bool midiHighActiveFloat[17];

float range=200;
float fftLow;
float fftMid;
float fftHigh;

float c_lumakey_value=1.01;
float c_mix=2;
float c_hue=.25;
float c_sat=.2;
float c_bright=.2;
float c_temporalFilterMix=1.1;
float c_sharpenAmount=.5;
float c_x=.01;
float c_y=.01;
float c_z=.05;
float c_rotate=.314159265;
float c_huex_off=.25;
float c_huex_lfo=.25;

int d_delay;
float d_lumakey_value;
float d_mix;
float d_hue;
float d_sat;
float d_bright;
float d_temporalFilterMix;
float d_temporalFilterResonance;
float d_sharpenAmount;
float d_x;
float d_y;
float d_z;
float d_rotate;
float d_huex_mod;
float d_huex_off;
float d_huex_lfo;
//--------------------------------------------------------------
void ofApp::setup() {
    //ofSetVerticalSync(true);
    ofSetFrameRate(30);
    ofBackground(0);
    //ofToggleFullscreen();
    ofHideCursor();
    //omx_settings();
    inputSetup();
    midiSetup();
    fbDeclareAndAllocate();
    shader_mixer.load("shadersES2/shader_mixer");
    shaderSharpen.load("shadersES2/shaderSharpen");
    //fft biz
    audioAnalyzer.setup();
    openAudioSource();
    
    p_lockClear();
    midiLatchClear();
}
//-------------------------------------------------------------
void ofApp::midiLatchClear(){
    for(int i=0;i<17;i++){
        vmidiActiveFloat[i]=0;
        midiActiveFloat[i]=0;
        midiLowActiveFloat[i]=0;
        midiMidActiveFloat[i]=0;
        midiHighActiveFloat[i]=0;
    }
}
//--------------------------------------------------------------
void ofApp::update() {
    
    profiler.mark("swap+idle");
    closeLostAudio();
    retryBusyAudio();
    audioAnalyzer.update();
    profiler.mark("fft");
    inputUpdate();
    profiler.mark("camera");
    midibiz();
    p_lockUpdate();
}

//--------------------------------------------------------------
void ofApp::drawInput() {
    if(scaleswitch==0){
        if(inputswitch==1){
            cam1.draw(0,0,320,240);
        }
    }
    if(scaleswitch==1){
        if(inputswitch==1){
            if(hdmi_aspect_ratio_switch==0){
                cam1.draw(0,0,640,480);
            }
            if(hdmi_aspect_ratio_switch==1){
                aspect_fix_fbo.draw(0,0,640,480);
            }
        }
    }
}

//--------------------------------------------------------------
MixerParams ofApp::mixerParams() const {
    MixerParams p;
    p.lumakey=d_lumakey_value;
    p.mix=d_mix;
    p.hue=d_hue;
    p.sat=d_sat;
    p.bright=d_bright;
    p.temporalMix=d_temporalFilterMix;
    p.temporalResonance=d_temporalFilterResonance;
    p.x=d_x;
    p.y=d_y;
    p.z=d_z;
    p.rotate=d_rotate;
    p.huexMod=d_huex_mod;
    p.huexOff=d_huex_off;
    p.huexLfo=d_huex_lfo;
    
    //the videoreactive controls
    p.vLumakey=vLumakeyValue*c_lumakey_value;
    p.vMix=vMix*c_mix;
    p.vHue=2.0f*vHue*c_hue;
    p.vSat=2.0f*vSaturation*c_sat;
    p.vBright=2.0f*vBright*c_bright;
    p.vTemporalMix=vTemporalFilterMix*c_temporalFilterMix;
    p.vTemporalResonance=vTemporalFilterResonance;
    p.vX=.01*vX;
    p.vY=.01*vY;
    p.vZ=vZ*c_z;
    p.vRotate=vRotate*c_rotate;
    p.vHuexMod=1.0f-vHuexMod;
    p.vHuexOff=vHuexOff*c_huex_off;
    p.vHuexLfo=vHuexLfo*c_huex_lfo;
    
    //the switches
    p.toroid=toroidSwitch;
    p.mirrorWrap=mirrorSwitch;
    p.horizontalMirror=horizontalMirror;
    p.verticalMirror=verticalMirror;
    p.brightInvert=brightInvert;
    p.saturationInvert=saturationInvert;
    p.hueInvert=hueInvert;
    p.lumakeyInvert=lumakeyInvertSwitch;
    return p;
}

//--------------------------------------------------------------
void ofApp::draw() {
    //every pass is a full screen of pixels, and memory bandwidth is what the pi
    //runs out of first. so: draw each frame straight into the place it will be
    //stored instead of copying it there, and skip passes that change nothing.
    
    fftAssignValues();
    
    parametersAssign();
    
    //frames are written at falling indexes, so the frame before this one is at +1.
    //d_delay counts from writeSlot, and 0 means the previous frame
    const int writeSlot=abs(framebufferLength-framedelayoffset)-1;
    ofFbo* feedback=pastFrames[(d_delay+1)%framebufferLength];
    ofFbo* previous=wet_dry_switch==1 ? pastFrames[(writeSlot+1)%framebufferLength] : dryFrame;
    
    //everything here is opaque and covers its whole target. no blending, and
    //clearing first tells the gpu not to load the old contents back in
    ofDisableAlphaBlending();
    
    mixFrame->begin();
    ofClear(0,0,0,255);
    const ofShader& mixer=shader_mixer.begin(mixerParams(),feedback->getTexture(),previous->getTexture());
    drawInput();
    mixer.end();
    mixFrame->end();
    profiler.mark("mix");
    
    //feedback mode stores the output in the delay line, feedforward mode
    //stores the input there and only keeps the last output
    ofFbo*& output=wet_dry_switch==1 ? pastFrames[writeSlot] : dryFrame;
    
    /**sharpening mode**/
    const float vSharpen=vSharpenAmount*c_sharpenAmount;
    if(SharpenShader::isNeeded(d_sharpenAmount,vSharpen)){
        output->begin();
        ofClear(0,0,0,255);
        const ofShader& sharpen=shaderSharpen.begin(d_sharpenAmount,vSharpen);
        mixFrame->draw(0,0);
        sharpen.end();
        output->end();
    }
    else{
        //the replaced frame becomes the next one's canvas. the mixer may have
        //just read it (longest delay), so it can not be drawn into directly
        std::swap(mixFrame,output);
    }
    profiler.mark("sharpen");
    
    output->draw(0,0,ofGetWidth(),ofGetHeight());
    profiler.mark("output");
    
    if(wet_dry_switch==0){
        pastFrames[writeSlot]->begin();
        ofClear(0,0,0,255);
        drawInput();
        pastFrames[writeSlot]->end();
        profiler.mark("store input");
    }
    ofEnableAlphaBlending();
    
    incIndex();
    
    //p_lock biz
    //the loop always plays. p_lock_switch only decides if knobs are recorded into it
    p_lock_increment++;
    if(p_lock_increment>=p_lock_length){
        //a recording that fills all the space starts looping by itself
        p_lock_switch=0;
        p_lock_increment=0;
    }
    
    //ofDrawBitmapString("fps =" + ofToString(ofGetFrameRate())+"fft low =" + ofToString(fftLow)+"fft low_smoothed =" + ofToString(low_value_smoothed)+"fft mid =" + ofToString(fftLow)+"fft mid_smoothed =" + ofToString(mid_value_smoothed), 10, ofGetHeight() - 5 );
    /*ofDrawBitmapString("fft high =" + ofToString(fftHigh,2)+
     "fft high_smoothed =" + ofToString(high_value_smoothed,2)+
     "fft mid =" + ofToString(fftMid,2)+
     "fft mid_smoothed =" + ofToString(mid_value_smoothed,2)+
     "fft low =" + ofToString(fftLow,2)+
     "fft low_smoothed =" + ofToString(low_value_smoothed,2)
     , 10, ofGetHeight() - 5 );
     */
    
    /*
     ofDrawBitmapString(
     "fft high =" + ofToString(high_value_smoothed,2)+
     "fft mid =" + ofToString(mid_value_smoothed,2)+
     "fft low =" + ofToString(low_value_smoothed,2)
     , 10, ofGetHeight() - 5 );
     */
    
    
    //i use this block of code to print out like useful information for debugging various things and/or just to keep the
    //framerate displayed to make sure i'm not losing any frames while testing out new features.  uncomment the ofDrawBitmap etc etc
    //to print the stuff out on screen
    //string msg="fps="+ofToString(ofGetFrameRate(),2)+" clear switch"+ofToString(clear_switch,5);//+" z="+ofToString(az,5);
    //ofDrawBitmapString(msg,10,10);
    profiler.endFrame();
}

//--------------------------------------------------------------
void ofApp::exit() {
    
    // clean up
    midiIn.closePort();
    midiIn.removeListener(this);
}
//--------------------------------------------------------------
/*
 
 void ofApp::omx_settings(){
 
 settings.sensorWidth = 640;
 settings.sensorHeight = 480;
 settings.framerate = 30;
 settings.enableTexture = true;
 settings.sensorMode=7;
 
 settings.whiteBalance ="Off";
 settings.exposurePreset ="Off";
 settings.whiteBalanceGainR = 1.0;
 settings.whiteBalanceGainB = 1.0;
 
 }
 //------------------------------------------------------------
 
 void ofApp::omx_updates(){
 
 videoGrabber.setSharpness(50);
 videoGrabber.setBrightness(40);
 videoGrabber.setContrast(100);
 videoGrabber.setSaturation(0);
 
 }
 */
//--------------------------------------------------------------
void ofApp::fftAssignValues(){
    fftLow=audioAnalyzer.low;
    fftLow=ofClamp(fftLow,1.0f,range);
    fftLow=fftLow/range;
    low_value_smoothed=fftLow*smoothing_rate+(1.0f-smoothing_rate)*low_value_smoothed;
    
    fftMid=audioAnalyzer.mid;
    fftMid=ofClamp(fftMid,1.0f,range);
    fftMid=fftMid/range;
    mid_value_smoothed=fftMid*smoothing_rate+(1.0f-smoothing_rate)*mid_value_smoothed;
    
    fftHigh=audioAnalyzer.high;
    fftHigh=ofClamp(fftHigh,1.0f,range);
    fftHigh=fftHigh/range;
    high_value_smoothed=fftHigh*smoothing_rate+(1.0f-smoothing_rate)*high_value_smoothed;
}
//-------------------------------------------------------------
void ofApp::parametersAssign(){
    if(wet_dry_switch==0){
        c_hue=1.0;
        c_sat=1.0;
        c_bright=1.0;
        c_x=.1;
        c_y=.1;
        c_z=.5;
    }
    
    d_delay=(abs(framedelayoffset-framebufferLength-fb0_delayamount-
                 int((knobOutput[15]+lowC16*low_value_smoothed+midC16*mid_value_smoothed+highC16*high_value_smoothed)*(framebufferLength-1.0))
                 )-1)%framebufferLength;
    d_lumakey_value=kk+c_lumakey_value*knobOutput[0]+4.0f*(
                                                                lowC1*low_value_smoothed+
                                                                midC1*mid_value_smoothed+
                                                                highC1*high_value_smoothed);
    d_mix=jm+c_mix*knobOutput[1]+4.0f*(
                                            lowC2*low_value_smoothed+
                                            midC2*mid_value_smoothed+
                                            highC2*high_value_smoothed);
    d_hue=fv*(1.0f+c_hue*knobOutput[2])+4.0f*(
                                                   lowC3*low_value_smoothed+
                                                   midC3*mid_value_smoothed+
                                                   highC3*high_value_smoothed);
    d_sat=gb*(1.0f+c_sat*knobOutput[3])+4.0f*(
                                                   lowC4*low_value_smoothed+
                                                   midC4*mid_value_smoothed+
                                                   highC4*high_value_smoothed);
    d_bright=hn*(1.0f+c_bright*knobOutput[4])+4.0f*(
                                                         lowC5*low_value_smoothed+
                                                         midC5*mid_value_smoothed+
                                                         highC5*high_value_smoothed);
    d_temporalFilterMix=op+c_temporalFilterMix*knobOutput[5]+4.0f*(
                                                                        lowC6*low_value_smoothed+
                                                                        midC6*mid_value_smoothed+
                                                                        highC6*high_value_smoothed);
    d_temporalFilterResonance=fb1_brightx+knobOutput[6]+4.0*(
                                                                  lowC7*low_value_smoothed+
                                                                  midC7*mid_value_smoothed+
                                                                  highC7*high_value_smoothed);
    d_sharpenAmount=ll+c_sharpenAmount*knobOutput[7]+8.0f*(
                                                                lowC8*low_value_smoothed+
                                                                midC8*mid_value_smoothed+
                                                                highC8*high_value_smoothed);
    d_x=sx+c_x*knobOutput[8]+4.0f*(
                                        c_x*(lowC9*low_value_smoothed+
                                             midC9*mid_value_smoothed+
                                             highC9*high_value_smoothed));
    d_y=dc+c_y*knobOutput[9]+4.0f*(
                                        c_y*(lowC10*low_value_smoothed+
                                             midC10*mid_value_smoothed+
                                             highC10*high_value_smoothed));
    d_z=az*(1.0f+c_z*knobOutput[10])+4.0f*(
                                                c_z*(lowC11*low_value_smoothed+
                                                     midC11*mid_value_smoothed+
                                                     highC11*high_value_smoothed));
    d_rotate=qw+c_rotate*knobOutput[11]+4.0*(
                                                  c_rotate*(lowC12*low_value_smoothed+
                                                            midC12*mid_value_smoothed+
                                                            highC12*high_value_smoothed));
    d_huex_mod=er*(1.0f-knobOutput[12])+4.0f*(
                                                   lowC13*low_value_smoothed+
                                                   midC13*mid_value_smoothed+
                                                   highC13*high_value_smoothed);
    d_huex_off=ty+c_huex_off*knobOutput[13]+4.0f*(
                                                       c_huex_off*(lowC14*low_value_smoothed+
                                                                   midC14*mid_value_smoothed+
                                                                   highC14*high_value_smoothed));
    d_huex_lfo=ui+c_huex_lfo*knobOutput[14]+4.0f*(
                                                       c_huex_lfo*(lowC15*low_value_smoothed+
                                                                   midC15*mid_value_smoothed+
                                                                   highC15*high_value_smoothed));
}	
//--------------------------------------------------------------
void ofApp::newMidiMessage(ofxMidiMessage& msg) {
    // this runs on the midi thread. midibiz takes the messages out once per frame
    std::lock_guard<std::mutex> lock(midiMutex);
    midiMessages.push_back(msg);
}
//------------------------------------------------------------
//MIDIMAPZONE for the knobs. i is the p_lock number.
//unipolar knobs go from 0 to 1 and bipolar ones from -1 to 1, times the range.
//the three switches are the range buttons, and a later one wins over an earlier one
struct Knob{
    int control;
    bool bipolar;
    float* video;           //videoreactive amount. the delay time has none
    float* audio[3];        //low, mid and high amounts
    float range;
    const bool* rangeSwitch[3];
    float switchedRange[3];
};
const int knobCount=16;
const Knob knobs[knobCount]={
    {16, false,&vLumakeyValue,           {&lowC1, &midC1, &highC1}, 1},
    {17, true, &vMix,                    {&lowC2, &midC2, &highC2}, 1},
    {18, true, &vHue,                    {&lowC3, &midC3, &highC3}, 1},
    {19, true, &vSaturation,             {&lowC4, &midC4, &highC4}, 1},
    {20, true, &vBright,                 {&lowC5, &midC5, &highC5}, 1},
    {21, true, &vTemporalFilterMix,      {&lowC6, &midC6, &highC6}, 1},
    {22, false,&vTemporalFilterResonance,{&lowC7, &midC7, &highC7}, 1},
    {23, false,&vSharpenAmount,          {&lowC8, &midC8, &highC8}, 1},
    {120,true, &vX,                      {&lowC9, &midC9, &highC9}, 1,{&x_2,&x_5,&x_10},{2,5,10}},
    {121,true, &vY,                      {&lowC10,&midC10,&highC10},1,{&y_2,&y_5,&y_10},{2,5,10}},
    {122,true, &vZ,                      {&lowC11,&midC11,&highC11},1,{&z_2,&z_5,&z_10},{2,5,10}},
    {123,true, &vRotate,                 {&lowC12,&midC12,&highC12},1,{&r_2,&r_5,&r_10},{2,5,10}},
    {124,false,&vHuexMod,                {&lowC13,&midC13,&highC13},127.0f/32,{&huexx_0,&huexx_1,&huexx_2},{127.0f/64,127.0f/96,1}},
    {125,true, &vHuexOff,                {&lowC14,&midC14,&highC14},1,{&huexy_0,&huexy_1,&huexy_2},{2,4,8}},
    {126,true, &vHuexLfo,                {&lowC15,&midC15,&highC15},1,{&huexz_0,&huexz_1,&huexz_2},{2,4,8}},
    {127,false,nullptr,                  {&lowC16,&midC16,&highC16},1},
};
//where each knob was at its last message. -1 is not known yet
int knobPosition[knobCount]={-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};

//------------------------------------------------------------
float knobRange(const Knob& knob){
    float range=knob.range;
    for(int i=0;i<3;i++){
        if(knob.rangeSwitch[i] && *knob.rangeSwitch[i]){range=knob.switchedRange[i];}
    }
    return range;
}
//------------------------------------------------------------
//midi has no exact center, so both middle positions count as 0
float knobValue(const Knob& knob,int position){
    if(!knob.bipolar){return knobRange(knob)*position/127.0f;}
    if(position==63 || position==64){return 0;}
    return knobRange(knob)*(position-MIDI_MAGIC)/MIDI_MAGIC;
}
//------------------------------------------------------------
//latching: a knob takes over a stored value once it gets close to it or moves
//past it, so nothing jumps and fast turns still catch
bool knobReaches(const Knob& knob,int from,int to,float stored){
    //a value from a larger range can be out of reach. the end of the knob catches it
    const float target=ofClamp(stored,knobValue(knob,0),knobValue(knob,127));
    const float value=knobValue(knob,to);
    if(abs(value-target)<CONTROL_THRESHOLD*knobRange(knob)){return true;}
    if(from<0){return false;}
    const float before=knobValue(knob,from);
    return (before<target)!=(value<target);
}
//------------------------------------------------------------
//one lit button maps that band. low+mid sets how random each parameter is, and
//mid+high changes the randomizer settings
void ofApp::bandButton(int band,int value){
    const int bit=1<<(band-1);
    if(value==127){bandButtons|=bit; lastBand=band;}
    if(value==0){bandButtons&=~bit;}
    
    const int low=1,mid=2,high=4;
    switch(bandButtons){
        case 0: audioReactiveControlSwitch=0; break;
        case low: audioReactiveControlSwitch=1; break;
        case mid: audioReactiveControlSwitch=2; break;
        case high: audioReactiveControlSwitch=3; break;
        case low|mid: audioReactiveControlSwitch=4; break;
        case mid|high: audioReactiveControlSwitch=5; break;
        //no meaning yet, so the last button wins
        default: audioReactiveControlSwitch=lastBand;
    }
}
//------------------------------------------------------------
void ofApp::knobMoved(int i,int position){
    const Knob& knob=knobs[i];
    const float value=knobValue(knob,position);
    const int from=knobPosition[i];
    knobPosition[i]=position;
    
    auto follow=[&](bool& active,float& stored){
        if(!active){active=knobReaches(knob,from,position,stored);}
        if(active){stored=value;}
    };
    
    bool* bandActive[3]={midiLowActiveFloat,midiMidActiveFloat,midiHighActiveFloat};
    for(int band=0;band<3;band++){
        //0 is direct midi, 1 is low, 2 is mid, 3 is high
        if(audioReactiveControlSwitch==band+1){follow(bandActive[band][i],*knob.audio[band]);}
        else{bandActive[band][i]=0;}
    }
    if(audioReactiveControlSwitch==4){follow(randomActiveFloat[i],randomizer.amount[i]);}
    else{randomActiveFloat[i]=0;}
    
    //the luma key, mix and sharpen knobs are the settings
    float* setting=i==0 ? &randomizer.steps : i==1 ? &randomizer.glide : i==7 ? &randomizer.pattern : nullptr;
    if(setting){
        const Knob plain={knob.control,false,nullptr,{},1};
        bool& active=randomSettingActive[i];
        active=audioReactiveControlSwitch==5 && (active || knobReaches(plain,from,position,*setting));
        if(active){*setting=knobValue(plain,position);}
    }
    
    if(audioReactiveControlSwitch!=0){
        midiActiveFloat[i]=0;
        vmidiActiveFloat[i]=0;
        return;
    }
    if(p_lock_0_switch==1){
        vmidiActiveFloat[i]=0;
        follow(midiActiveFloat[i],p_lock[i][p_lock_increment]);
        if(midiActiveFloat[i]){
            //a knob only sends midi while it moves, so a recording keeps each value
            //until the next one. when not recording, the knob replaces its motion
            const int start=p_lock_switch==1 ? p_lock_increment : 0;
            for(int j=start;j<p_lock_size;j++){p_lock[i][j]=value;}
        }
    }
    if(videoReactiveSwitch==1 && knob.video){
        midiActiveFloat[i]=0;
        follow(vmidiActiveFloat[i],*knob.video);
    }
}
//------------------------------------------------------------
void ofApp::p_lockUpdate(){
    for(int i=0;i<p_lock_number;i++){
        const float target=p_lock[i][p_lock_increment];
        p_lock_smoothed[i]=target*(1.0f-p_lock_smooth)+p_lock_smoothed[i]*p_lock_smooth;
        //land exactly, so that a control at 0 is really off
        if(abs(p_lock_smoothed[i]-target)<.001){p_lock_smoothed[i]=target;}
    }
    randomizer.advance();
    for(int i=0;i<knobCount;i++){
        knobOutput[i]=randomizer.apply(i,p_lock_smoothed[i],knobValue(knobs[i],0),knobValue(knobs[i],127));
    }
}
//-------------------------------------------------------------
void ofApp::inputUpdate(){
    if(inputswitch==1){
        cam1.update();
        //corner crop and stretch to preserve hd aspect ratio
        if(hdmi_aspect_ratio_switch==1){
            aspect_fix_fbo.begin();
            cam1.draw(0,0,853,480);
            aspect_fix_fbo.end();
        }
    }
    if(inputswitch==0){
        //omx_updates();
    }
}
//------------------------------------------------------------
void ofApp::p_lockClear(){
    for(int i=0;i<p_lock_number;i++){
        for(int j=0;j<p_lock_size;j++){
            p_lock[i][j]=0;
        }
    }
}
//------------------------------------------------------------
void ofApp::midiSetup(){
    // print input ports to console
    midiIn.listInPorts();
    
    // open port by number (you may need to change this)
    midiIn.openPort(1);
    //midiIn.openPort("IAC Pure Data In");	// by name
    //midiIn.openVirtualPort("ofxMidiIn Input"); // open a virtual port
    
    // don't ignore sysex, timing, & active sense messages,
    // these are ignored by default
    midiIn.ignoreTypes(false, false, false);
    
    // add ofApp as a listener
    midiIn.addListener(this);
    
    // print received messages to the console
    midiIn.setVerbose(true);
}
//-------------------------------------------------------------
void ofApp::fbDeclareAndAllocate(){
    aspect_fix_fbo.allocate(width,height);
    aspect_fix_fbo.begin();
    ofClear(0,0,0,255);
    aspect_fix_fbo.end();
    
    for(auto& frame : framePool){
        frame.allocate(width,height);
        frame.begin();
        ofClear(0,0,0,255);
        frame.end();
    }
    for(int i=0;i<framebufferLength;i++){
        pastFrames[i]=&framePool[i];
    }
    mixFrame=&framePool[framebufferLength];
    dryFrame=&framePool[framebufferLength+1];
}
//-------------------------------------------------------------
void ofApp::clearFrames(){
    for(ofFbo* frame : pastFrames){
        frame->begin();
        ofClear(0,0,0,255);
        frame->end();
    }
}
//-------------------------------------------------------------
void ofApp::inputSetup(){
    //pass in the settings and it will start the camera
    if(inputswitch==0){
        //videoGrabber.setup(settings);
    }
    if(inputswitch==1){
        openVideoSource(false);
    }
}
//-------------------------------------------------------------
//openFrameworks throws if any usb device, also a microphone, is unplugged while it goes through them
bool ofApp::findVideoDevices(ofVideoGrabber& grabber){
    for(int i=0;i<3;i++){
        try{
            videoDevices=videoSources(grabber.listDevices());
            return true;
        }
        catch(const std::exception& e){
            cout<<"devices changed during the search: "<<e.what()<<endl;
            grabber=ofVideoGrabber();
        }
    }
    return false;
}
//-------------------------------------------------------------
//opens the best video source, or the one after the current one. skips what does not open
void ofApp::openVideoSource(bool next){
    //a new grabber, because the old one never looks for devices again
    ofVideoGrabber fresh;
    if(!findVideoDevices(fresh)){return;}
    cam1=fresh;
    const vector<ofVideoDevice>& sources=videoDevices;
    const int count=sources.size();
    int first=0;
    for(int i=0;i<count;i++){
        if(next && sources[i].hardwareName==videoSource){first=i+1;}
    }
    videoSource="";
    for(int i=0;i<count && videoSource.empty();i++){
        const ofVideoDevice& source=sources[(first+i)%count];
        cam1.setDesiredFrameRate(30);
        cam1.setDeviceID(source.id);
        if(cam1.initGrabber(width,height)){
            videoSource=source.hardwareName;
            cout<<"video source: "<<source.deviceName<<" "<<videoSource<<endl;
        }
        else{cam1=ofVideoGrabber();}
    }
    if(videoSource.empty()){cout<<"video source: none found"<<endl;}
}
//-------------------------------------------------------------
//opens the best audio input that works
void ofApp::openAudioSource(){
    audioStream.close();
    audioAnalyzer.clear();
    audioInput.start(audioAnalyzer);
    audioSource="";
    const vector<ofSoundDevice> found=audioStream.getDeviceList();
    //a device that is in use has no name. PulseAudio takes each new microphone for 5 seconds
    const bool busy=std::any_of(found.begin(),found.end(),[](const ofSoundDevice& d){return d.name.empty();});
    audioRetryFrames=busy && audioRetries>0 ? 60 : 0;
    for(const ofSoundDevice& source:audioSources(found,videoDevices)){
        ofSoundStreamSettings settings;
        settings.setInDevice(source);
        settings.setInListener(&audioInput);
        settings.numInputChannels=std::min(source.inputChannels,2u);
        //the capture stick only has 96000. asked for 44100 it runs at 96000 anyway, and nothing says so
        const vector<unsigned int>& rates=source.sampleRates;
        const bool usual=rates.empty() || std::find(rates.begin(),rates.end(),44100u)!=rates.end();
        settings.sampleRate=usual ? 44100 : rates[0];
        settings.bufferSize=128;
        settings.numBuffers=2;
        if(audioStream.setup(settings)){
            audioSource=source.name;
            cout<<"audio source: "<<audioSource<<endl;
            return;
        }
        audioStream.close();
    }
    cout<<"audio source: none found"<<endl;
}
//--------------------------------------------------------------
//the next one is opened by switchSource, because the search stops the picture for a moment
void ofApp::closeLostAudio(){
    if(!audioInput.lost){return;}
    audioRetryFrames=0;
    audioStream.close();
    audioAnalyzer.clear();
    audioInput.lost=false;
    cout<<"audio source: "<<audioSource<<" was unplugged"<<endl;
    audioSource="";
}
//--------------------------------------------------------------
void ofApp::retryBusyAudio(){
    if(audioRetryFrames==0 || --audioRetryFrames>0){return;}
    audioRetries--;
    openAudioSource();
}
//--------------------------------------------------------------
//next video source, and the best audio source of what is plugged in now
void ofApp::switchSource(){
    openVideoSource(true);
    audioRetries=4;
    openAudioSource();
}
//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
    //error-if i decrement fb0_delayamount it always crashes...
    if (key == '[') {fb0_delayamount += 1;}
    if (key == ']') {
        fb0_delayamount = fb0_delayamount-1;
        if(fb0_delayamount<0){
            fb0_delayamount=framebufferLength-fb0_delayamount;
        }//endiffb0
    }//endifkey
    
    //fb1 mix
    if (key == 'o') {op += .01;}
    if (key == 'p') {op -= .01;}
    
    //fb0 z displace
    if (key == 'a') {az += .0001;}
    if (key == 'z') {az -= .0001;}
    
    //fb0 x displace
    if (key == 's') {sx += .0001;}
    if (key == 'x') {sx -= .0001;}
    
    //fb0 y displace
    if (key == 'd') {dc += .0001;}
    if (key == 'c') {dc -= .0001;}
    
    //fb0 hue attenuate
    if (key == 'f') {fv += .001;}
    if (key == 'v') {fv -= .001;}
    
    //fb0 saturation attenuate
    if (key == 'g') {gb += .001;}
    if (key == 'b') {gb -= .001;}
    
    //fb0 brightness attenuate
    if (key == 'h') {hn += .001;}
    if (key == 'n') {hn -= .001;}
    
    //fb0 mix
    if (key == 'j') {jm += .01;}
    if (key == 'm') {jm -= .01;}
    
    //fb0 lumakey value
    if (key == 'k') {kk = ofClamp(kk+.01,0.0,1.0);}
    if (key == ',') {kk = ofClamp(kk-.01,0.0,1.0);}
    
    
    if (key == 'l') {ll += .01;}
    if (key == '.') {ll -= .01;}
    
    if (key == ';') {fb1_brightx += .01;}
    if (key == '\'') {fb1_brightx -= .01;}
    
    //fb0 rotation
    if (key == 'q') {qw += .0001;}
    if (key == 'w') {qw -= .0001;}
    
    
    //hue chaos1
    if (key == 'e') {er += .001;}
    if (key == 'r') {er -= .001;}
    
    //hue chaos2
    if (key == 't') {ty += .01;}
    if (key == 'y') {ty -= .01;}
    
    //hue chaos3
    if (key == 'u') {ui += .01;}
    if (key == 'i') {ui -= .01;}
    
    if (key == '1') {
        //clear the framebuffer if thats whats up
        clearFrames();
    }
    
    if(key=='2'){brightInvert=!brightInvert;}
    if(key=='3'){hueInvert=!hueInvert;}
    if(key=='4'){saturationInvert=!saturationInvert;}
    
    if(key=='5'){verticalMirror=!verticalMirror;}
    if(key=='6'){horizontalMirror=!horizontalMirror;}
    
    if(key=='7'){toroidSwitch=!toroidSwitch;}
    if(key=='8'){switchSource();}
    
    if (key == '-') {y_skew += .01;}
    if (key == '=') {y_skew -= .01;}
    if (key == '9') {x_skew += .01;}
    if (key == '0') {x_skew -= .01;}
    
    //reset button
    if (key == '!') {
        az = 1.0;
        sx = 0;
        dc = 0;
        fv = 1;
        gb = 1;
        hn = 1;
        jm = 0.0;
        kk = 0.0;
        ll = 0.0;
        qw = 0.0;
        
        er = 1.0;
        ty = 0.0;
        ui = 0.0;
        
        op = 0.0;
        fb0_delayamount=0;
        
        brightInvert=0;
        hueInvert=0;
        saturationInvert=0;
        
        verticalMirror=0;
        horizontalMirror=0;
        
        x_skew=0;
        y_skew=0;
        
        clearFrames();
    }
}
//------------------------------------------------------------------
void ofApp::midibiz(){
    
    //lets figure out the hd switch thing here
    //bool cc_aspect_switch=0;
    //int cc_aspect_int=0;
    
    //take all new messages, so each one is applied once and none are lost
    std::vector<ofxMidiMessage> newMessages;
    {
        std::lock_guard<std::mutex> lock(midiMutex);
        newMessages.swap(midiMessages);
    }
    
    for(unsigned int i = 0; i < newMessages.size(); ++i) {
        
        ofxMidiMessage &message = newMessages[i];
        
        if(message.status < MIDI_SYSEX) {
            //text << "chan: " << message.channel;
            if(message.status == MIDI_CONTROL_CHANGE) {
                
                //How to Midi Map
                //uncomment the line that says cout<<message control etc
                //run the code and look down in the console
                //when u move a knob on yr controller keep track of the number that shows up
                //that is the cc value of the knob
                //then change the number in the knobs table (look for MIDIMAPZONE), or in
                //the message.control== lines below for the buttons.
                //the table also sets which knobs are bipolar (-1.0 to 1.0) and which
                //are unipolar (0.0 to 1.0)
                
                // cout << "message.control"<< message.control<< endl;
                // cout << "message.value"<< message.value<< endl;
                
                //videoreactive
                if(message.control==39){
                    if(message.value==127){
                        videoReactiveSwitch=1;
                        p_lock_0_switch=0;
                    }
                    if(message.value==0){
                        videoReactiveSwitch=0;
                        p_lock_0_switch=1;
                    }
                }
                //audioreactive
                if(message.control==43){bandButton(1,message.value);}
                if(message.control==44){bandButton(2,message.value);}
                if(message.control==42){bandButton(3,message.value);}
                if(message.control==55){
                    if(message.value==127){
                        p_lock_switch=1;
                        for(int i=0;i<p_lock_number;i++){
                            const float now=p_lock[i][p_lock_increment];
                            for(int j=0;j<p_lock_size;j++){
                                p_lock[i][j]=now;
                            }
                        }
                        p_lock_increment=0;
                        p_lock_length=p_lock_size;
                    }
                    if(message.value==0 && p_lock_switch==1){
                        //what was recorded so far is the loop, and it starts right away
                        p_lock_switch=0;
                        p_lock_length=max(1,p_lock_increment);
                        p_lock_increment=0;
                    }
                }
                if(message.control==32){
                    if(message.value==127){
                        x_2=TRUE;
                    }
                    if(message.value==0){
                        x_2=FALSE;
                    }
                }
                if(message.control==48){
                    if(message.value==127){
                        x_5=TRUE;
                    }
                    if(message.value==0){
                        x_5=FALSE;
                    }
                }
                if(message.control==64){
                    if(message.value==127){
                        x_10=TRUE;
                    }
                    if(message.value==0){
                        x_10=FALSE;
                    }
                }
                if(message.control==33){
                    if(message.value==127){
                        y_2=TRUE;
                    }
                    if(message.value==0){
                        y_2=FALSE;
                    }
                }
                if(message.control==49){
                    if(message.value==127){
                        y_5=TRUE;
                    }
                    if(message.value==0){
                        y_5=FALSE;
                    }
                }
                if(message.control==65){
                    if(message.value==127){
                        y_10=TRUE;
                    }
                    if(message.value==0){
                        y_10=FALSE;
                    }
                }
                if(message.control==34){
                    if(message.value==127){
                        z_2=TRUE;
                    }
                    if(message.value==0){
                        z_2=FALSE;
                    }
                }
                if(message.control==50){
                    if(message.value==127){
                        z_5=TRUE;
                    }
                    if(message.value==0){
                        z_5=FALSE;
                    }
                }
                if(message.control==66){
                    if(message.value==127){
                        z_10=TRUE;
                    }
                    if(message.value==0){
                        z_10=FALSE;
                    }
                }
                if(message.control==35){
                    if(message.value==127){
                        r_2=TRUE;
                    }
                    if(message.value==0){
                        r_2=FALSE;
                    }
                }
                if(message.control==51){
                    if(message.value==127){
                        r_5=TRUE;
                    }
                    if(message.value==0){
                        r_5=FALSE;
                    }
                }
                if(message.control==67){
                    if(message.value==127){
                        r_10=TRUE;
                    }
                    if(message.value==0){
                        r_10=FALSE;
                    }
                }
                if(message.control==36){
                    if(message.value==127){
                        huexx_0=TRUE;
                    }
                    if(message.value==0){
                        huexx_0=FALSE;
                    }
                }
                if(message.control==52){
                    if(message.value==127){
                        huexx_1=TRUE;
                    }
                    if(message.value==0){
                        huexx_1=FALSE;
                    }
                }
                if(message.control==68){
                    if(message.value==127){
                        huexx_2=TRUE;
                    }
                    if(message.value==0){
                        huexx_2=FALSE;
                    }
                }
                if(message.control==46){
                    if(message.value==127){
                        toroidSwitch=TRUE;
                    }
                    if(message.value==0){
                        toroidSwitch=FALSE;
                    }
                }
                if(message.control==61){
                    if(message.value==127){
                        mirrorSwitch=TRUE;
                    }
                    if(message.value==0){
                        mirrorSwitch=FALSE;
                    }
                }
                if(y_skew_switch==TRUE){
                    y_skew+=.00001;
                }
                if(x_skew_switch==TRUE){
                    x_skew+=.00001;
                }
                if(message.control==71){
                    if(message.value==127){
                        wet_dry_switch=FALSE;
                    }
                    if(message.value==0){
                        wet_dry_switch=TRUE;
                    }
                }
                if(message.control==37){
                    if(message.value==127){
                        huexy_0=TRUE;
                    }
                    if(message.value==0){
                        huexy_0=FALSE;
                    }
                }
                if(message.control==53){
                    if(message.value==127){
                        huexy_1=TRUE;
                    }
                    if(message.value==0){
                        huexy_1=FALSE;
                    }
                }
                if(message.control==69){
                    if(message.value==127){
                        huexy_2=TRUE;
                    }
                    if(message.value==0){
                        huexy_2=FALSE;
                    }
                }
                if(message.control==38){
                    if(message.value==127){
                        huexz_0=TRUE;
                    }
                    if(message.value==0){
                        huexz_0=FALSE;
                    }
                }
                if(message.control==54){
                    if(message.value==127){
                        huexz_1=TRUE;
                    }
                    if(message.value==0){
                        huexz_1=FALSE;
                    }
                }
                if(message.control==70){
                    if(message.value==127){
                        huexz_2=TRUE;
                    }
                    if(message.value==0){
                        huexz_2=FALSE;
                    }
                }
                if(message.control==60){
                    if(message.value==127){
                        lumakeyInvertSwitch=TRUE;
                    }
                    if(message.value==0){
                        lumakeyInvertSwitch=FALSE;
                    }
                }
                //CONTINUOUS CONTROLS
                //the cc numbers and ranges are in the knobs table
                for(int k=0;k<knobCount;k++){
                    if(message.control==knobs[k].control){knobMoved(k,message.value);}
                }
                if(message.control==60){
                    if(message.value==127){
                        brightInvert=TRUE;
                    }
                    if(message.value==0){
                        brightInvert=FALSE;
                    }
                }
                if(message.control==61){
                    if(message.value==127){
                        saturationInvert=TRUE;
                    }
                    if(message.value==0){
                        saturationInvert=FALSE;
                    }
                }
                if(message.control==62){
                    if(message.value==127){
                        hueInvert=TRUE;
                    }
                    if(message.value==0){
                        hueInvert=FALSE;
                    }
                }
                if(message.control==62){
                    if(message.value==127){
                        hdmi_aspect_ratio_switch=TRUE;
                    }
                    if(message.value==0){
                        hdmi_aspect_ratio_switch=FALSE;
                    }
                }
                if(message.control==41){
                    if(message.value==127){
                        horizontalMirror=TRUE;
                    }
                    if(message.value==0){
                        horizontalMirror=FALSE;
                    }
                }
                if(message.control==45){
                    if(message.value==127){
                        verticalMirror=TRUE;
                    }
                    if(message.value==0){
                        verticalMirror=FALSE;
                    }
                }
                if(message.control==59){
                    if(message.value==127){
                        randomizer.reset();
                        for(bool& active:randomSettingActive){active=0;}
                        vLumakeyValue=0.0;
                        vMix=0.0;
                        vHue=0.0;
                        vSaturation=0.0;
                        vBright=0.0;
                        vTemporalFilterMix=0.0;
                        vTemporalFilterResonance=0.0;
                        vSharpenAmount=0.0;
                        vX=0.0;
                        vY=0.0;
                        vZ=0.0;
                        vRotate=0.0;
                        vHuexMod=0.0;
                        vHuexOff=0.0;
                        vHuexLfo=0.0;
                        lowC1=lowC2=lowC3=lowC4=lowC5=lowC6=lowC7=lowC8=lowC9=lowC10=lowC11=lowC12=lowC13=lowC14=lowC15=lowC16=0.0f;
                        midC1=midC2=midC3=midC4=midC5=midC6=midC7=midC8=midC9=midC10=midC11=midC12=midC13=midC14=midC15=midC16=0.0f;
                        highC1=highC2=highC3=highC4=highC5=highC6=highC7=highC8=highC9=highC10=highC11=highC12=highC13=highC14=highC15=highC16=0.0f;
                        for(int i=0;i<p_lock_number;i++){
                            randomActiveFloat[i]=0;
                            midiActiveFloat[i]=0;
                            vmidiActiveFloat[i]=0;
                            midiLowActiveFloat[i]=0;
                            midiMidActiveFloat[i]=0;
                            midiHighActiveFloat[i]=0;
                            for(int j=0;j<p_lock_size;j++){
                                p_lock[i][j]=0;
                            }
                        }
                    }
                }
                if(message.control==58){
                    if(message.value==127){
                        //low and high together have no other meaning
                        if(bandButtons==5){switchSource();}
                        if(clear_switch==0){
                            clear_switch=1;
                            //clear the framebuffer if thats whats up
                            clearFrames();
                        }
                    }
                }
                if(message.control!=58){
                    clear_switch=0;
                }
            }
        }
    }
}

//-----------------------------------------------------------
void ofApp::midibizOld(){
    for(unsigned int i = 0; i < midiMessages.size(); ++i) {
        
        ofxMidiMessage &message = midiMessages[i];
        
        if(message.status < MIDI_SYSEX) {
            //text << "chan: " << message.channel;
            if(message.status == MIDI_CONTROL_CHANGE) {
                
                //How to Midi Map
                //uncomment the line that says cout<<message control etc
                //run the code and look down in the console
                //when u move a knob on yr controller keep track of the number that shows up
                //that is the cc value of the knob
                //then go down to the part labled 'MIDIMAPZONE'
                //and change the numbers for each if message.control== statement to the values
                //on yr controller
                
                // cout << "message.control"<< message.control<< endl;
                // cout << "message.value"<< message.value<< endl;
                
                
                
                //MIDIMAPZONE
                //these are mostly all set to output bipolor controls at this moment (ranging from -1.0 to 1.0)
                //if u uncomment the second line on each of these if statements that will switch thems to unipolor
                //controls (ranging from 0.0to 1.0) if  you prefer
                
                if(message.control==39){
                    if(message.value==127){
                        p_lock_0_switch=0;
                    }
                    if(message.value==0){
                        p_lock_0_switch=1;
                    }
                }
                if(message.control==55){
                    if(message.value==127){
                        p_lock_switch=1;
                    }
                    if(message.value==0){
                        p_lock_switch=0;
                    }
                }
                if(message.control==58){
                    if(message.value==127){
                        for(int i=0;i<p_lock_number;i++){
                            for(int j=0;j<p_lock_size;j++){
                                p_lock[i][j]=0;
                            }
                        }
                    }
                }
                if(message.control==32){
                    if(message.value==127){
                        x_2=TRUE;
                    }
                    if(message.value==0){
                        x_2=FALSE;
                    }
                }
                if(message.control==48){
                    if(message.value==127){
                        x_5=TRUE;
                    }
                    if(message.value==0){
                        x_5=FALSE;
                    }
                }
                if(message.control==64){
                    if(message.value==127){
                        x_10=TRUE;
                    }
                    
                    if(message.value==0){
                        x_10=FALSE;
                    }
                }
                
                
                
                if(message.control==33){
                    if(message.value==127){
                        y_2=TRUE;
                    }
                    
                    if(message.value==0){
                        y_2=FALSE;
                    }
                }
                
                if(message.control==49){
                    if(message.value==127){
                        y_5=TRUE;
                    }
                    
                    if(message.value==0){
                        y_5=FALSE;
                    }
                }
                
                if(message.control==65){
                    if(message.value==127){
                        y_10=TRUE;
                    }
                    
                    if(message.value==0){
                        y_10=FALSE;
                    }
                }
                
                
                
                if(message.control==34){
                    if(message.value==127){
                        z_2=TRUE;
                    }
                    
                    if(message.value==0){
                        z_2=FALSE;
                    }
                }
                
                if(message.control==50){
                    if(message.value==127){
                        z_5=TRUE;
                    }
                    
                    if(message.value==0){
                        z_5=FALSE;
                    }
                }
                
                if(message.control==66){
                    if(message.value==127){
                        z_10=TRUE;
                    }
                    
                    if(message.value==0){
                        z_10=FALSE;
                    }
                }
                
                
                
                
                if(message.control==35){
                    if(message.value==127){
                        r_2=TRUE;
                    }
                    
                    if(message.value==0){
                        r_2=FALSE;
                    }
                }
                
                if(message.control==51){
                    if(message.value==127){
                        r_5=TRUE;
                    }
                    
                    if(message.value==0){
                        r_5=FALSE;
                    }
                }
                
                if(message.control==67){
                    if(message.value==127){
                        r_10=TRUE;
                    }
                    
                    if(message.value==0){
                        r_10=FALSE;
                    }
                }
                
                
                
                
                if(message.control==36){
                    if(message.value==127){
                        huexx_0=TRUE;
                    }
                    
                    if(message.value==0){
                        huexx_0=FALSE;
                    }
                }
                
                if(message.control==52){
                    if(message.value==127){
                        huexx_1=TRUE;
                    }
                    
                    if(message.value==0){
                        huexx_1=FALSE;
                    }
                }
                
                if(message.control==68){
                    if(message.value==127){
                        huexx_2=TRUE;
                    }
                    
                    if(message.value==0){
                        huexx_2=FALSE;
                    }
                }
                
                if(message.control==46){
                    if(message.value==127){
                        toroidSwitch=TRUE;
                    }
                    
                    if(message.value==0){
                        toroidSwitch=FALSE;
                    }
                }
                
                
                
                
                if(y_skew_switch==TRUE){
                    y_skew+=.00001;
                }
                
                if(x_skew_switch==TRUE){
                    x_skew+=.00001;
                }
                
                
                if(message.control==71){
                    if(message.value==127){
                        wet_dry_switch=FALSE;
                    }
                    
                    if(message.value==0){
                        wet_dry_switch=TRUE;
                    }
                    
                }
                
                //---------------------
                
                
                
                if(message.control==37){
                    if(message.value==127){
                        huexy_0=TRUE;
                    }
                    
                    if(message.value==0){
                        huexy_0=FALSE;
                    }
                }
                
                if(message.control==53){
                    if(message.value==127){
                        huexy_1=TRUE;
                    }
                    
                    if(message.value==0){
                        huexy_1=FALSE;
                    }
                }
                
                if(message.control==69){
                    if(message.value==127){
                        huexy_2=TRUE;
                    }
                    
                    if(message.value==0){
                        huexy_2=FALSE;
                    }
                }
                
                
                //---------------------
                
                
                
                if(message.control==38){
                    if(message.value==127){
                        huexz_0=TRUE;
                    }
                    
                    if(message.value==0){
                        huexz_0=FALSE;
                    }
                }
                
                if(message.control==54){
                    if(message.value==127){
                        huexz_1=TRUE;
                    }
                    
                    if(message.value==0){
                        huexz_1=FALSE;
                    }
                }
                
                if(message.control==70){
                    if(message.value==127){
                        huexz_2=TRUE;
                    }
                    
                    if(message.value==0){
                        huexz_2=FALSE;
                    }
                }
                if(message.control==43){
                    if(message.value==127){
                        audioReactiveControlSwitch=1;
                    }
                    
                    if(message.value==0){
                        audioReactiveControlSwitch=0;
                    }
                    
                }
                
                if(message.control==44){
                    if(message.value==127){
                        audioReactiveControlSwitch=2;
                    }
                    
                    if(message.value==0){
                        audioReactiveControlSwitch=0;
                    }
                    
                }
                
                if(message.control==42){
                    if(message.value==127){
                        audioReactiveControlSwitch=3;
                    }
                    
                    if(message.value==0){
                        audioReactiveControlSwitch=0;
                    }
                    
                }
                //nanokontrol2 controls
                //c1 maps to fb0 lumakey
                if(message.control==16){
                    
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[0][p_lock_increment]=message.value/127.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC1=message.value/127.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC1=message.value/127.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC1=message.value/127.0f;
                    }
                }
                
                if(message.control==17){
                    
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[1][p_lock_increment]=(message.value-63)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC2=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC2=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC2=(message.value-63.0f)/63.0f;
                    }
                }
                
                //c3 maps to fb0 huex
                if(message.control==18){
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[2][p_lock_increment]=(message.value-63)/63.0f;
                        }
                    }
                    if(audioReactiveControlSwitch==1){
                        lowC3=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC3=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC3=(message.value-63.0f)/63.0f;
                    }
                    
                }
                
                //c4 maps to fb0 satx
                if(message.control==19){
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[3][p_lock_increment]=(message.value-63)/63.0f;
                        }
                    }
                    if(audioReactiveControlSwitch==1){
                        lowC4=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC4=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC4=(message.value-63.0f)/63.0f;
                    }
                }
                
                //c5 maps to fb0 brightx
                if(message.control==20){
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[4][p_lock_increment]=(message.value-63)/63.0f;
                        }
                    }
                    if(audioReactiveControlSwitch==1){
                        lowC5=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC5=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC5=(message.value-63.0f)/63.0f;
                    }
                    
                }
                
                //c6 maps to temporal filter
                if(message.control==21){
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[5][p_lock_increment]=(message.value-63)/63.0f;
                        }
                    }
                    if(audioReactiveControlSwitch==1){
                        lowC6=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC6=(message.value-63.0f)/63.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC6=(message.value-63.0f)/63.0f;
                    }
                }
                
                //c7 maps to temporal filter resonance
                if(message.control==22){
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[6][p_lock_increment]=(message.value)/127.0f;
                        }
                    }
                    if(audioReactiveControlSwitch==1){
                        lowC7=(message.value)/127.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC7=(message.value)/127.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC7=(message.value)/127.0f;
                    }
                }
                
                //c8 maps to brightx
                if(message.control==23){
                    if(audioReactiveControlSwitch==0){
                        if(p_lock_0_switch==1){
                            p_lock[7][p_lock_increment]=(message.value)/127.0f;
                        }
                    }
                    if(audioReactiveControlSwitch==1){
                        lowC8=(message.value)/127.0f;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC8=(message.value)/127.0f;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC8=(message.value)/127.0f;
                    }
                    
                }
                
                //c9 maps to fb0 x displace
                if(message.control==120){
                    if(audioReactiveControlSwitch==0){
                        p_lock[8][p_lock_increment]=(message.value-63)/63.0f;
                        
                        if(x_2==TRUE){
                            p_lock[8][p_lock_increment]=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(x_5==TRUE){
                            p_lock[8][p_lock_increment]=5.0*(message.value-63.0)/63.0f;
                        }
                        if(x_10==TRUE){
                            p_lock[8][p_lock_increment]=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC9=(message.value-63)/63.0f;
                        
                        if(x_2==TRUE){
                            lowC9=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(x_5==TRUE){
                            lowC9=5.0*(message.value-63.0)/63.0f;
                        }
                        if(x_10==TRUE){
                            lowC9=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC9=(message.value-63)/63.0f;
                        
                        if(x_2==TRUE){
                            midC9=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(x_5==TRUE){
                            midC9=5.0*(message.value-63.0)/63.0f;
                        }
                        if(x_10==TRUE){
                            midC9=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC9=(message.value-63)/63.0f;
                        
                        if(x_2==TRUE){
                            highC9=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(x_5==TRUE){
                            highC9=5.0*(message.value-63.0)/63.0f;
                        }
                        if(x_10==TRUE){
                            highC9=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                }
                
                //c10 maps to fb0 y displace
                if(message.control==121){
                    if(audioReactiveControlSwitch==0){
                        p_lock[9][p_lock_increment]=(message.value-63)/63.0f;
                        
                        if(y_2==TRUE){
                            p_lock[9][p_lock_increment]=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(y_5==TRUE){
                            p_lock[9][p_lock_increment]=5.0*(message.value-63.0)/63.0f;
                        }
                        if(y_10==TRUE){
                            p_lock[9][p_lock_increment]=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC10=(message.value-63)/63.0f;
                        
                        if(y_2==TRUE){
                            lowC10=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(y_5==TRUE){
                            lowC10=5.0*(message.value-63.0)/63.0f;
                        }
                        if(y_10==TRUE){
                            lowC10=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC10=(message.value-63)/63.0f;
                        
                        if(y_2==TRUE){
                            midC10=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(y_5==TRUE){
                            midC10=5.0*(message.value-63.0)/63.0f;
                        }
                        if(y_10==TRUE){
                            midC10=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC10=(message.value-63)/63.0f;
                        
                        if(y_2==TRUE){
                            highC10=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(y_5==TRUE){
                            highC10=5.0*(message.value-63.0)/63.0f;
                        }
                        if(y_10==TRUE){
                            highC10=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    
                    
                }
                
                
                if(message.control==122){
                    if(audioReactiveControlSwitch==0){
                        p_lock[10][p_lock_increment]=(message.value-63.0)/63.0f;
                        
                        if(z_2==TRUE){
                            p_lock[10][p_lock_increment]=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(z_5==TRUE){
                            p_lock[10][p_lock_increment]=5.0*(message.value-63.0)/63.0f;
                        }
                        if(z_10==TRUE){
                            p_lock[10][p_lock_increment]=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC11=(message.value-63.0)/63.0f;
                        
                        if(z_2==TRUE){
                            lowC11=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(z_5==TRUE){
                            lowC11=5.0*(message.value-63.0)/63.0f;
                        }
                        if(z_10==TRUE){
                            lowC11=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC11=(message.value-63.0)/63.0f;
                        
                        if(z_2==TRUE){
                            midC11=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(z_5==TRUE){
                            midC11=5.0*(message.value-63.0)/63.0f;
                        }
                        if(z_10==TRUE){
                            midC11=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC11=(message.value-63.0)/63.0f;
                        
                        if(z_2==TRUE){
                            highC11=2.0*(message.value-63.0)/63.0f;
                        }
                        
                        if(z_5==TRUE){
                            highC11=5.0*(message.value-63.0)/63.0f;
                        }
                        if(z_10==TRUE){
                            highC11=10.0*(message.value-63.0)/63.0f;
                        }
                    }
                    
                }
                
                if(message.control==123){
                    if(audioReactiveControlSwitch==0){
                        p_lock[11][p_lock_increment]=(message.value-63)/63.0f;
                        
                        if(r_2==TRUE){
                            p_lock[11][p_lock_increment]=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(r_5==TRUE){
                            p_lock[11][p_lock_increment]=4*(message.value-63.0)/63.0f;
                        }
                        if(r_10==TRUE){
                            p_lock[11][p_lock_increment]=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC12=(message.value-63)/63.0f;
                        
                        if(r_2==TRUE){
                            lowC12=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(r_5==TRUE){
                            lowC12=4*(message.value-63.0)/63.0f;
                        }
                        if(r_10==TRUE){
                            lowC12=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC12=(message.value-63)/63.0f;
                        
                        if(r_2==TRUE){
                            midC12=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(r_5==TRUE){
                            midC12=4*(message.value-63.0)/63.0f;
                        }
                        if(r_10==TRUE){
                            midC12=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC12=(message.value-63)/63.0f;
                        
                        if(r_2==TRUE){
                            highC12=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(r_5==TRUE){
                            highC12=4*(message.value-63.0)/63.0f;
                        }
                        if(r_10==TRUE){
                            highC12=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    
                }
                
                
                if(message.control==124){
                    if(audioReactiveControlSwitch==0){
                        p_lock[12][p_lock_increment]=(message.value)/32.0f;
                        
                        if(huexx_0==TRUE){
                            p_lock[12][p_lock_increment]=message.value/64.0f;
                        }
                        
                        if(huexx_1==TRUE){
                            p_lock[12][p_lock_increment]=message.value/96.0f;
                        }
                        if(huexx_2==TRUE){
                            p_lock[12][p_lock_increment]=message.value/127.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC13=(message.value)/32.0f;
                        
                        if(huexx_0==TRUE){
                            lowC13=message.value/64.0f;
                        }
                        
                        if(huexx_1==TRUE){
                            lowC13=message.value/96.0f;
                        }
                        if(huexx_2==TRUE){
                            lowC13=message.value/127.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC13=(message.value)/32.0f;
                        
                        if(huexx_0==TRUE){
                            midC13=message.value/64.0f;
                        }
                        
                        if(huexx_1==TRUE){
                            midC13=message.value/96.0f;
                        }
                        if(huexx_2==TRUE){
                            midC13=message.value/127.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC13=(message.value)/32.0f;
                        
                        if(huexx_0==TRUE){
                            highC13=message.value/64.0f;
                        }
                        
                        if(huexx_1==TRUE){
                            highC13=message.value/96.0f;
                        }
                        if(huexx_2==TRUE){
                            highC13=message.value/127.0f;
                        }
                    }
                }
                
                
                if(message.control==125){
                    if(audioReactiveControlSwitch==0){
                        p_lock[13][p_lock_increment]=(message.value-63.0)/63.0f;
                        
                        if(huexy_0==TRUE){
                            p_lock[13][p_lock_increment]=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexy_1==TRUE){
                            p_lock[13][p_lock_increment]=4*(message.value-63.0)/63.0f;
                        }
                        if(huexy_2==TRUE){
                            p_lock[13][p_lock_increment]=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC14=(message.value-63.0)/63.0f;
                        
                        if(huexy_0==TRUE){
                            lowC14=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexy_1==TRUE){
                            lowC14=4*(message.value-63.0)/63.0f;
                        }
                        if(huexy_2==TRUE){
                            lowC14=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC14=(message.value-63.0)/63.0f;
                        
                        if(huexy_0==TRUE){
                            midC14=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexy_1==TRUE){
                            midC14=4*(message.value-63.0)/63.0f;
                        }
                        if(huexy_2==TRUE){
                            midC14=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC14=(message.value-63.0)/63.0f;
                        
                        if(huexy_0==TRUE){
                            highC14=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexy_1==TRUE){
                            highC14=4*(message.value-63.0)/63.0f;
                        }
                        if(huexy_2==TRUE){
                            highC14=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    
                    
                    
                }
                
                
                if(message.control==126){
                    if(audioReactiveControlSwitch==0){
                        p_lock[14][p_lock_increment]=(message.value-63.0)/63.0f;
                        
                        if(huexz_0==TRUE){
                            p_lock[14][p_lock_increment]=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexz_1==TRUE){
                            p_lock[14][p_lock_increment]=4*(message.value-63.0)/63.0f;
                        }
                        if(huexz_2==TRUE){
                            p_lock[14][p_lock_increment]=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC15=(message.value-63.0)/63.0f;
                        
                        if(huexz_0==TRUE){
                            lowC15=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexz_1==TRUE){
                            lowC15=4*(message.value-63.0)/63.0f;
                        }
                        if(huexz_2==TRUE){
                            lowC15=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC15=(message.value-63.0)/63.0f;
                        
                        if(huexz_0==TRUE){
                            midC15=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexz_1==TRUE){
                            midC15=4*(message.value-63.0)/63.0f;
                        }
                        if(huexz_2==TRUE){
                            midC15=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC15=(message.value-63.0)/63.0f;
                        
                        if(huexz_0==TRUE){
                            highC15=2*(message.value-63.0)/63.0f;
                        }
                        
                        if(huexz_1==TRUE){
                            highC15=4*(message.value-63.0)/63.0f;
                        }
                        if(huexz_2==TRUE){
                            highC15=8*(message.value-63.0)/63.0f;
                        }
                    }
                    
                    
                }
                
                
                if(message.control==127){
                    if(audioReactiveControlSwitch==0){
                        p_lock[15][p_lock_increment]=(message.value)/127.0;
                    }
                    
                    if(audioReactiveControlSwitch==1){
                        lowC16=(message.value)/127.0;
                    }
                    
                    if(audioReactiveControlSwitch==2){
                        midC16=(message.value)/127.0;
                    }
                    
                    if(audioReactiveControlSwitch==3){
                        highC16=(message.value)/127.0;
                    }
                }
                
                
                
                
                //gots to remap these to 60-61
                //cc43 maps to brightInvert
                if(message.control==60){
                    if(message.value==127){
                        brightInvert=TRUE;
                    }
                    
                    if(message.value==0){
                        brightInvert=FALSE;
                    }
                }
                
                //cc44 maps to saturationInvert
                if(message.control==61){
                    if(message.value==127){
                        saturationInvert=TRUE;
                    }
                    
                    if(message.value==0){
                        saturationInvert=FALSE;
                    }
                }
                
                if(message.control==62){
                    if(message.value==127){
                        //hueInvert=TRUE;
                        hdmi_aspect_ratio_switch=TRUE;
                    }
                    
                    if(message.value==0){
                        //hueInvert=FALSE;
                        hdmi_aspect_ratio_switch=FALSE;
                    }
                }
                
                
                //cc41 maps to horizontalMirror
                if(message.control==41){
                    if(message.value==127){
                        horizontalMirror=TRUE;
                    }
                    
                    if(message.value==0){
                        horizontalMirror=FALSE;
                    }
                }
                //cc45 maps to horizontalMirror
                if(message.control==45){
                    if(message.value==127){
                        verticalMirror=TRUE;
                    }
                    
                    if(message.value==0){
                        verticalMirror=FALSE;
                    }
                }
                if(message.control==59){
                    
                    x_skew=y_skew=0.0;
                    lowC1=lowC2=lowC3=lowC4=lowC5=lowC6=lowC7=lowC8=lowC9=lowC10=lowC11=lowC12=lowC13=lowC14=lowC15=lowC16=0.0f;
                    midC1=midC2=midC3=midC4=midC5=midC6=midC7=midC8=midC9=midC10=midC11=midC12=midC13=midC14=midC15=midC16=0.0f;
                    highC1=highC2=highC3=highC4=highC5=highC6=highC7=highC8=highC9=highC10=highC11=highC12=highC13=highC14=highC15=highC16=0.0f;
                }
            }
        }
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key) {
}
