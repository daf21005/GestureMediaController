//
//  FrameTimer.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/29/26.
//

#include "FrameTimer.hpp"

using namespace cv;

// blend a new reading into the running average.
// the first reading is used as-is so the average doesn't start from 0.
static double smooth(double current, double sample, double alpha) {
    return (current == 0.0) ? sample : (1.0 - alpha) * current + alpha * sample;
}

void FrameTimer::frameStart() {
    int64 now = getTickCount();
    if (lastFrameTick != 0) {   // need two timestamps before we have an interval
        double seconds = (now - lastFrameTick) / getTickFrequency();
        smoothFps = smooth(smoothFps, 1.0 / seconds, alpha);
    }
    lastFrameTick = now;
}

void FrameTimer::processStart() {
    procStartTick = getTickCount();
}

void FrameTimer::processEnd() {
    double ms = (getTickCount() - procStartTick) * 1000.0 / getTickFrequency();
    smoothMs = smooth(smoothMs, ms, alpha);
}
