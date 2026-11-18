//
//  Calibration.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/23/26.
//

#include "Calibration.hpp"
#include <algorithm>


using namespace cv;

// note to self:
// in order for this to work, the user's palm should be close to the camera but instead far
// the entire palm/hand should be within the yellow box, not too small or not too big

// given HSV pixels known to be skin, compute a range that covers them.
// k = how many standard deviations to allow on each side of the mean - big num looser range, small num tighter range
// in a simpler language how close should the numbers be or how much sampled skin will be used in the range
HSVRange calibrateFromSamples(const cv::Mat &hsvSamples, double k){
    // three separate channels
    std::vector<Mat> ch;
    split(hsvSamples, ch);
    
    // hue wrap around
    Mat hue;
    ch[0].convertTo(hue, CV_32F);
    Mat wrapped = hue > 160;
    subtract(hue, Scalar(180), hue, wrapped);
    
    // mean and standard deviation
    Scalar hMean, hStd, sMean, sStd, vMean, vStd;
    meanStdDev(hue,   hMean, hStd);
    meanStdDev(ch[1], sMean, sStd);
    meanStdDev(ch[2], vMean, vStd);
    
    // mean +- k*std, clamped to the valid range
    auto toRange = [](double v, double lo, double hi) {
        return (int)std::clamp(v, lo, hi);
    };

    // minimum spread for HSV
    double hSpread = std::max(hStd[0], 3.0);
    double sSpread = std::max(sStd[0], 12.0);
    double vSpread = std::max(vStd[0], 15.0);
    
    HSVRange r;
    r.hueMin = toRange(hMean[0] - k * hSpread, 0, 179);
    r.hueMax = toRange(hMean[0] + k * hSpread, 0, 179);
    r.satMin = toRange(sMean[0] - k * sSpread, 0, 255);
    r.satMax = toRange(sMean[0] + k * sSpread, 0, 255);
    // giving extra room for shadows
    r.valMin = toRange(vMean[0] - 1.5 * k * vSpread, 0, 255);
    r.valMax = 255;
    
    return r;
}

void CalibrationSession::start() {
    if (calibrating) return;
    calibrating = true;
    samples.clear();
}

std::string CalibrationSession::progressText() const {
    return "Calibrating... " + std::to_string(samples.size()) + "/" + std::to_string(calibFrames);
}

std::optional<HSVRange> CalibrationSession::addSample(const Mat &hsvPatch) {
    if (!calibrating) return std::nullopt;  // nullopt holds nothing (think about it as -1 or None)
    
    samples.push_back(hsvPatch.clone());
    if ( (int)samples.size() < calibFrames ) return std::nullopt;   // not done yet
    
    Mat allSamples;
    vconcat(samples, allSamples);
    HSVRange result = calibrateFromSamples(allSamples);
    
    calibrating = false;
    samples.clear();
    return result;
}
