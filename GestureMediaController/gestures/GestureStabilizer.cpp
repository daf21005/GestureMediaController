//
//  GestureStabilizer.cpp
//  GestureMediaController
//
//  Created by David Flores on 11/19/26.
//

#include "GestureStabilizer.hpp"
#include <algorithm>

using namespace cv;
using namespace std;


optional<Gesture> GestureStabilizer::update(Gesture current) {
    // track
    if (current == candidate_) {
        // same gesture as previous - adds one more frame in a row
        holdCount_++;
    } else {
        // different/changed gesture - we start tracking and restart count
        candidate_ = current;
        holdCount_ = 1;
        firedForCurrent_ = false;
    }
    

    // neutral gestures never fire
    if (current == Gesture::None || current == Gesture::Fist) {
        return nullopt;
    }

    // decide whether to fire
    if (holdCount_ >= holdFrames && !firedForCurrent_ && !inCooldown()) {
        firedForCurrent_ = true;
        
        // start the cooldown: now + cooldownSeconds
        cooldownUntil_ = chrono::steady_clock::now() + chrono::duration_cast<chrono::steady_clock::duration>(chrono::duration<double>(cooldownSeconds));
        
        return candidate_;
    }

    return nullopt;
}

// true while the current time is before cooldownUntil
bool GestureStabilizer::inCooldown() const {
    return chrono::steady_clock::now() < cooldownUntil_;
}

float GestureStabilizer::holdProgress() const {
    if (candidate_ == Gesture::None || candidate_ == Gesture::Fist) return 0.0f;
    if (firedForCurrent_) return 0.0f;
    
    return min(1.0f, (float)holdCount_ / holdFrames);
}
