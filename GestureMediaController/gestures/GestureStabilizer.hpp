//
//  GestureStabilizer.hpp
//  GestureMediaController
//
//  Created by David Flores on 11/19/26.
//

#ifndef GestureStabilizer_hpp
#define GestureStabilizer_hpp

#include <optional>
#include <chrono>
#include "Gesture.hpp"

// turning per-frame gestures into reliable commands
class GestureStabilizer {
public:
    // these can be set here or within maind
    // holdFrames/numFrames: how long you must hold a gesture before it fires
    // cooldownSeconds/cooldownSec: how long after a command before another can fire
    explicit GestureStabilizer(int numFrames = 15, double cooldownSec = 2.8) : holdFrames(numFrames), cooldownSeconds(cooldownSec) {}
    
    // call once per frame with that frame's gesture;
    // returns a gesture only on the frame its command should fire
    std::optional<Gesture> update(Gesture current);

    // for on-screen feedback
    Gesture candidate() const { return candidate_; }     // what it's currently tracking
    float holdProgress() const;    // 0.0 → 1.0 while holding
    bool inCooldown() const;
    
private:
    // settings
    int holdFrames;
    double cooldownSeconds;

    // state that persists between frames
    Gesture candidate_ = Gesture::None;
    int holdCount_ = 0;
    bool firedForCurrent_ = false;   // the "wait for release" rule
    std::chrono::steady_clock::time_point cooldownUntil_{};   // when commands are allowed again
};

#endif /* GestureStabilizer_hpp */
