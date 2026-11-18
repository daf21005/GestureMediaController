//
//  Overlay.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/29/26.
//

#include "Overlay.hpp"
#include <opencv2/imgproc.hpp>

using namespace cv;


void drawLabel(Mat &img, const std::string& text, Point bottomLeft, Scalar color, double scale) {
    int font = FONT_HERSHEY_SIMPLEX, thickness = 2, baseline = 0;
    Size size = getTextSize(text, font, scale, thickness, &baseline);

    rectangle(img, Rect(bottomLeft.x - 6, bottomLeft.y - size.height - 6,
                        size.width + 12, size.height + 12),
              Scalar(0, 0, 0), FILLED);
    putText(img, text, bottomLeft, font, scale, color, thickness);
}

// calculates the x position and then calls drawLabel
void drawCenteredLabel(Mat &img, const std::string& text, int y, Scalar color, double scale) {
    int baseline = 0;
    Size size = getTextSize(text, FONT_HERSHEY_SIMPLEX, scale, 2, &baseline);
    drawLabel(img, text, Point((img.cols - size.width) / 2, y), color, scale);
}

// this will be used to draw the connections for the hull points
void drawHandFeatures(cv::Mat &img, const HandFeatures &f) {
    // nothing to draw
    if (!f.valid) return;
    
    // our convex hull in red
    polylines(img, f.hull, true, Scalar(0, 0, 255), 2);

    // palm circle and center in blue
    circle(img, f.palmCenter, (int)f.palmRadius, Scalar(255, 0, 0), 2);
    circle(img, f.palmCenter, 4, Scalar(255, 0, 0), FILLED);
    
    // accepted gaps: valley i pairs with fingertips 2i and 2i+1
    for (size_t i = 0; i < f.valleys.size(); i++) {
        const Point &valley = f.valleys[i];
        
        if (2 * i + 1 < f.fingertips.size()) {
            const Point &tipA = f.fingertips[2 * i];
            const Point &tipB = f.fingertips[2 * i + 1];
            
            // cyan
            line(img, tipA, valley, Scalar(255, 255, 0), 1);
            line(img, tipB, valley, Scalar(255, 255, 0), 1);
            // yellow
            circle(img, tipA, 5, Scalar(0, 255, 255), FILLED);
            circle(img, tipB, 5, Scalar(0, 255, 255), FILLED);
        }
        // purple
        circle(img, valley, 5, Scalar(255, 0, 255), FILLED);
    }
}

std::string gestureName(Gesture g) {
    switch (g) {
        case Gesture::Fist:
            return "Fist";
        case Gesture::OneFinger:
            return "One Finger";
        case Gesture::TwoFingers:
            return "Two Fingers";
        case Gesture::ThreeOrFour:
            return "Three/Four";
        case Gesture::OpenPalm:
            return "Open Palm";
        default:
            return "No Hand";
    }
}
