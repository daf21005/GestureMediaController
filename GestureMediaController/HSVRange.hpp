//
//  HSVRange.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/16/26.
//

#ifndef HSVRange_hpp
#define HSVRange_hpp

#include <opencv2/core.hpp>

struct HSVRange{
    // these values are found using my skin tone, where only white should appear on top of it
    int hueMin = 0,  hueMax = 13;
    int satMin = 32, satMax = 255;
    int valMin = 46, valMax = 255;

    cv::Scalar lower() const { return cv::Scalar(hueMin, satMin, valMin); }
    cv::Scalar upper() const { return cv::Scalar(hueMax, satMax, valMax); }
};

void createHSVTrackbars(const HSVRange &r);
void readHSVTrackbrs(HSVRange &r);

#endif /* HSVRange_hpp */
