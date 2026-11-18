//
//  Gesture.hpp
//  GestureMediaController
//
//  Created by David Flores on 11/11/26.
//

#ifndef Gesture_hpp
#define Gesture_hpp

#include <opencv2/core.hpp>
#include <vector>

struct HandFeatures {
    // false if analysis couldn't run
    bool valid = false;
    int fingerCount = 0;
    cv::Point palmCenter;
    double palmRadius = 0.0;
    
    // for drawing
    std::vector<cv::Point> hull;
    // start/end points of accepted gaps
    std::vector<cv::Point> fingertips;
    // far points of accepted gaps
    std::vector<cv::Point> valleys;
};

enum class Gesture {None, Fist, OneFinger, TwoFingers, ThreeOrFour, OpenPalm};

#endif /* Gesture_hpp */
