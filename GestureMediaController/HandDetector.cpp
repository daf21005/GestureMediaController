//
//  HandDetector.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/20/26.
//

#include "HandDetector.hpp"
#include <opencv2/imgproc.hpp>


using namespace cv;

Mat cleanMask(const Mat &mask) {
    Mat cleaned;
    
    // should remove small amount of noise
    medianBlur(mask, cleaned, 5);
    
    // the shape that will be used (opening/closing)
    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(5, 5));
    
    // opening: remove small white speckes outside the hand
    morphologyEx(cleaned, cleaned, MORPH_OPEN, kernel);
    // closing: fill small black holes inside the hand
    morphologyEx(cleaned, cleaned, MORPH_CLOSE, kernel);
    
    return cleaned;
}
