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
    int hueMin = 0,  hueMax = 15;
    int satMin = 25, satMax = 119;
    int valMin = 146, valMax = 255;

    cv::Scalar lower() const { return cv::Scalar(hueMin, satMin, valMin); }
    cv::Scalar upper() const { return cv::Scalar(hueMax, satMax, valMax); }
};

void createHSVTrackbars(const HSVRange &r);
void readHSVTrackbars(HSVRange &r);

void setHSVTrackbars(const HSVRange& r);

#endif /* HSVRange_hpp */
