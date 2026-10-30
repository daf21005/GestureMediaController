//
//  HSVRange.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/16/26.
//

#include "HSVRange.hpp"
#include <opencv2/highgui.hpp>

using namespace cv;

// creates a window with sliders to control the hue, saturation, and value
void createHSVTrackbars(const HSVRange &r){
    namedWindow("Trackbars", WINDOW_NORMAL);
    
    // hue range: 0-179, saturation & value: 0-255
    createTrackbar("Hue Min", "Trackbars", nullptr, 179);
    createTrackbar("Hue Max", "Trackbars", nullptr, 179);
    createTrackbar("Sat Min", "Trackbars", nullptr, 255);
    createTrackbar("Sat Max", "Trackbars", nullptr, 255);
    createTrackbar("Val Min", "Trackbars", nullptr, 255);
    createTrackbar("Val Max", "Trackbars", nullptr, 255);
    
    setHSVTrackbars(r);
    
    resizeWindow("Trackbars", 800, 50);
}

void readHSVTrackbars(HSVRange &r){
    r.hueMin = getTrackbarPos("Hue Min", "Trackbars");
    r.hueMax = getTrackbarPos("Hue Max", "Trackbars");
    r.valMin = getTrackbarPos("Val Min", "Trackbars");
    r.valMax = getTrackbarPos("Val Max", "Trackbars");
    r.satMin = getTrackbarPos("Sat Min", "Trackbars");
    r.satMax = getTrackbarPos("Sat Max", "Trackbars");
}

void setHSVTrackbars(const HSVRange &r){
    setTrackbarPos("Hue Min", "Trackbars", r.hueMin);
    setTrackbarPos("Hue Max", "Trackbars", r.hueMax);
    setTrackbarPos("Sat Min", "Trackbars", r.satMin);
    setTrackbarPos("Sat Max", "Trackbars", r.satMax);
    setTrackbarPos("Val Min", "Trackbars", r.valMin);
    setTrackbarPos("Val Max", "Trackbars", r.valMax);
}
