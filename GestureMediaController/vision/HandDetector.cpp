//
//  HandDetector.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/20/26.
//

#include "HandDetector.hpp"
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>

using namespace std;
using namespace cv;

Mat cleanMask(const Mat &mask) {
    Mat cleaned;
    
    // this showed no difference on helping
    // should remove small amount of noise - question to self: should i had used GaussianBlur instead?
    // medianBlur(mask, cleaned, 5);
    
    // the shape that will be used (opening/closing)
    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(5, 5));
    
    // opening: remove small white speckes outside the hand
    morphologyEx(mask, cleaned, MORPH_OPEN, kernel);
    // closing: fill small black holes inside the hand
    morphologyEx(cleaned, cleaned, MORPH_CLOSE, kernel);
    
    return cleaned;
}

// this program will find a big area from our mask which would identify that as a hand
vector<Point> findHandContour(const Mat& mask, double minArea){
    vector<vector<Point>> contours;
    // every white area will be highlighted
    findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    
    
    int bestIndx = -1;
    double bestArea = minArea;
    
    // will iterate through all contours and select the biggest mask shown (the hand should take up most of the screen)
    for (int i = 0; i < (int)contours.size(); i++){
        double area = contourArea(contours[i]);
        if (area > bestArea){
            bestArea = area;
            bestIndx = i;
        }
    }
    
    // when no hand is detected
    if (bestIndx == -1) return {};
    return contours[bestIndx];
}

