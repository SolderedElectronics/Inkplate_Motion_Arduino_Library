#ifndef __INKPLATE_MOTION_ANIMATION_FRAMES__
#define __INKPLATE_MOTION_ANIMATION_FRAMES__

// The 20 frames of the Soldered logo animation, from the Inkplate_6_Motion_Fast_Animation example
#include "frames/logoAnimation/frame0.h"
#include "frames/logoAnimation/frame1.h"
#include "frames/logoAnimation/frame2.h"
#include "frames/logoAnimation/frame3.h"
#include "frames/logoAnimation/frame4.h"
#include "frames/logoAnimation/frame5.h"
#include "frames/logoAnimation/frame6.h"
#include "frames/logoAnimation/frame0.h"
#include "frames/logoAnimation/frame7.h"
#include "frames/logoAnimation/frame8.h"
#include "frames/logoAnimation/frame9.h"
#include "frames/logoAnimation/frame10.h"
#include "frames/logoAnimation/frame11.h"
#include "frames/logoAnimation/frame12.h"
#include "frames/logoAnimation/frame13.h"
#include "frames/logoAnimation/frame14.h"
#include "frames/logoAnimation/frame15.h"
#include "frames/logoAnimation/frame16.h"
#include "frames/logoAnimation/frame10.h"
#include "frames/logoAnimation/frame17.h"
#include "frames/logoAnimation/frame18.h"
#include "frames/logoAnimation/frame19.h"

// LUT for easy access individual frames with just one variable.
const uint8_t *animationFrames[] =
{
    frame000,
    frame001,
    frame002,
    frame003,
    frame004,
    frame005,
    frame006,
    frame007,
    frame008,
    frame009,
    frame010,
    frame011,
    frame012,
    frame013,
    frame014,
    frame015,
    frame016,
    frame017,
    frame018,
    frame019,
};

// Total number of frames in animation.
int animationFramesTotal = sizeof(animationFrames) / sizeof(animationFrames[0]);

// Each frame size (in px).
int animationW = 1024;
int animaitonH = 758;

#endif