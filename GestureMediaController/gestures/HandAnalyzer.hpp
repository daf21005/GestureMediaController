//
//  HandAnalyzer.hpp
//  GestureMediaController
//
//  Created by David Flores on 11/11/26.
//

#ifndef HandAnalyzer_hpp
#define HandAnalyzer_hpp

#include "Gesture.hpp"

HandFeatures analyzeHand(const std::vector<cv::Point> &hand, cv::Size roiSize);
Gesture classifyStatic(const HandFeatures &f);

#endif /* HandAnalyzer_hpp */
