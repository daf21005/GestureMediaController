//
//  HandAnalyzer.cpp
//  GestureMediaController
//
//  Created by David Flores on 11/11/26.
//

#include "HandAnalyzer.hpp"

#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>

#include <cmath>
#include <algorithm>

using namespace cv;
using namespace std;


namespace {
double distanceFormula(Point p1, Point p2){
    double dist_x = p2.x - p1.x;
    double dist_y = p2.y - p1.y;
    
    return sqrt((dist_x * dist_x) + (dist_y * dist_y));
}
}

HandFeatures analyzeHand(const vector<Point> &hand, Size roiSize) {
    HandFeatures features;
    // convex hull as indices into the hand contour store in hull variable
    vector<int> hullIdx;
    convexHull(hand, hullIdx, false, false);
    
    // turn the indicies into actual points so we can draw them
    for (int i : hullIdx) {
        features.hull.push_back(hand[i]);
    }
    
    // find and draw the polygon that is defined by the contour
    vector<Vec4i> defects;
    
    if (hullIdx.size() <= 3) return features;
    
    // calculate the perpendicular distance from the deepest point to the hull line directly above it
    convexityDefects(hand, hullIdx, defects);
    
    // depth threashold relative to hand size
    Rect box = boundingRect(hand);
    double minDepth = 0.15 * box.height;
    
    int validGaps = 0;
    // create a new matrix which will be a hand as a solid white shape on black surface (the background)
    Mat handMask = Mat::zeros(roiSize, CV_8UC1);
    vector<vector<Point>> contoursToDraw;
    contoursToDraw.push_back(hand);
    drawContours(handMask, contoursToDraw, 0, Scalar(255), FILLED);
    
    // obtain the distance between each pixel to the nearest black pixel (the background)
    Mat dist;
    // DIST_L2 = euclidean distance
    distanceTransform(handMask, dist, DIST_L2, 5);
    
    // the white pixel w/ largest distance to a black pixel is the palm center <- the radius becomes the distance
    minMaxLoc(dist, nullptr, &features.palmRadius, nullptr, &features.palmCenter);
    
    // couldnt find a palm
    if (features.palmRadius < 1.0) return features;
        
    // wrist cutoff, below the radius of the palm circle
    int cutoffY = features.palmCenter.y + (int)features.palmRadius;
    
    // points that will be drawn
    for (const Vec4i &d : defects) {
        // d[#] are positions in the hand contour
        Point start = hand[d[0]];
        Point end = hand[d[1]];
        Point farthest = hand[d[2]];
        
        // how far each gap goes into the hand
        double depth = d[3] / 256.0;
        
        // depth filter
        if (depth < minDepth) {
            // rejected values
            continue;
        }
        
        // angle at the valley (law of cosines) - this will help properly count how many fingers are on the ROI
        double a = distanceFormula(start, end);
        double b = distanceFormula(start, farthest);
        double c = distanceFormula(end, farthest);
        
        if (b < 1e-6 || c < 1e-6) continue;
        double cosAngle = (b*b + c*c - a*a) / (2.0 * b * c);
        cosAngle = std::clamp(cosAngle, -1.0, 1.0);
        double angleRad = acos(cosAngle);
        double angleDeg = angleRad * 180.0 / CV_PI;
        
        // labels in the gaps of the fingers (valleys/defects)
        if (angleDeg > 90.0) {
            continue;
        }
        
        // ignore any valleys/gaps well below the palm
        if (farthest.y > cutoffY) {
            continue;
        }
        
        // accepted values that will be drawn
        validGaps++;
        features.valleys.push_back(farthest);
        features.fingertips.push_back(start);
        features.fingertips.push_back(end);
    }
    
    if (validGaps > 0) {
        // do modify this if you have more than 5 fingers!!!
        features.fingerCount = std::min(validGaps + 1, 5);
    } else {
        // no gaps - is anything sticking up above the palm?
        int topY = features.hull[0].y;
        for (const Point &p : features.hull) {
            // grab the highest hull point
            topY = std::min(topY, p.y);
        }
        
        // how far up in the palm radii
        double reach = (features.palmCenter.y - topY) / features.palmRadius;
        features.fingerCount = (reach > 1.8) ? 1 : 0;
    }
    
    features.valid = true;
    return features;
}

Gesture classifyStatic(const HandFeatures &f) {
    if (!f.valid) return Gesture::None;
    switch (f.fingerCount) {
        case 0:
            return Gesture::Fist;
        case 1:
            return Gesture::OneFinger;
        case 2:
            return Gesture::TwoFingers;
        case 3:
            return Gesture::ThreeOrFour;
        case 4:
            return Gesture::ThreeOrFour;
        case 5:
            return Gesture::OpenPalm;
        default:
            return Gesture::None;
    }
}
