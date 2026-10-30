//
//  Calibration.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/23/26.
//

#ifndef Calibration_hpp
#define Calibration_hpp

#include <opencv2/core.hpp>
#include "HSVRange.hpp"


HSVRange calibrateFromSamples(const cv::Mat &hsvSamples, double k = 2.0);

#endif /* Calibration_hpp */
