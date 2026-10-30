//
//  Overlay.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/29/26.
//

#include "Overlay.hpp"
#include "Overlay.hpp"
#include <opencv2/imgproc.hpp>

using namespace cv;


void drawLabel(Mat& img, const std::string& text, Point bottomLeft, Scalar color, double scale) {
    int font = FONT_HERSHEY_SIMPLEX, thickness = 2, baseline = 0;
    Size size = getTextSize(text, font, scale, thickness, &baseline);

    rectangle(img, Rect(bottomLeft.x - 6, bottomLeft.y - size.height - 6,
                        size.width + 12, size.height + 12),
              Scalar(0, 0, 0), FILLED);
    putText(img, text, bottomLeft, font, scale, color, thickness);
}

// calculates the x position and then calls drawLabel
void drawCenteredLabel(Mat& img, const std::string& text, int y, Scalar color, double scale) {
    int baseline = 0;
    Size size = getTextSize(text, FONT_HERSHEY_SIMPLEX, scale, 2, &baseline);
    drawLabel(img, text, Point((img.cols - size.width) / 2, y), color, scale);
}
