//
//  Overlay.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/29/26.
//

#ifndef Overlay_hpp
#define Overlay_hpp

#include <stdio.h>
#include <opencv2/core.hpp>
#include <string>

void drawLabel(cv::Mat& img, const std::string& text, cv::Point bottomLeft, cv::Scalar color = cv::Scalar(255, 255, 255), double scale = 0.6);
void drawCenteredLabel(cv::Mat& img, const std::string& text, int y, cv::Scalar color = cv::Scalar(0, 255, 255), double scale = 0.7);

#endif /* Overlay_hpp */
