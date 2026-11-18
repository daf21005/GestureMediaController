//
//  Calibration.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/23/26.
//

#ifndef Calibration_hpp
#define Calibration_hpp

#include <opencv2/core.hpp>
#include <optional>
#include <vector>
#include <string>
#include "HSVRange.hpp"

// k (the tolerance: how different a pixel can be) can be modified here
HSVRange calibrateFromSamples(const cv::Mat &hsvSamples, double k = 2.2);

class CalibrationSession {
public:
    explicit CalibrationSession(const int calibratingFrames = 45) : calibFrames(calibratingFrames) {}
    
    void start();
    bool active() const { return calibrating; }
    std::string progressText() const;
    std::optional<HSVRange> addSample(const cv::Mat& hsvPatch);
    
private:
    const int calibFrames;
    bool calibrating = false;
    // will store x amount of frames for calibration
    std::vector<cv::Mat> samples;
    
};

#endif /* Calibration_hpp */

