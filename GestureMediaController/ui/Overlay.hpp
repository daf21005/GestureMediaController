//
//  Overlay.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/29/26.
//

#ifndef Overlay_hpp
#define Overlay_hpp

#include <opencv2/core.hpp>
#include <string>
#include "../gestures/Gesture.hpp"

void drawLabel(cv::Mat& img, const std::string& text, cv::Point bottomLeft, cv::Scalar color = cv::Scalar(255, 255, 255), double scale = 0.6);
void drawCenteredLabel(cv::Mat& img, const std::string& text, int y, cv::Scalar color = cv::Scalar(0, 255, 255), double scale = 0.7);

// hull, palm cirlce, valleys, fingertips
void drawHandFeatures(cv::Mat &img, const HandFeatures &f);

// "Open Palm", "Fist", etc.
std::string gestureName(Gesture g);

#endif /* Overlay_hpp */
