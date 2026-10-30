//
//  HandDetector.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/20/26.
//

#ifndef HandDetector_hpp
#define HandDetector_hpp

#include <opencv2/core.hpp>

cv::Mat cleanMask(const cv::Mat &mask);
std::vector<cv::Point> findHandContour(const cv::Mat& mask, double minArea);

#endif /* HandDetector_hpp */
