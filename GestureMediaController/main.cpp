//
//  main.cpp
//  GestureMediaController
//
//  Created by David Flores on 10/13/26.
//

#include <iostream>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/geometry.hpp>

#include "HSVRange.hpp"
#include "HandDetector.hpp"
#include "Calibration.hpp"
#include "FrameTimer.hpp"
#include "Overlay.hpp"


#include <sstream>
#include <iomanip>

using namespace cv;
using namespace std;


int main() {
    // 0 - system default camera
    VideoCapture cap(0);
    // unable to access the webcam
    if (!cap.isOpened()) {
        cerr << "Could not open camera" << endl;
        return 1;
    }
    
    Mat img, imgHSV, mask;
    int targetW = 640;
    int boxSize = 60;
    
    // for calibration:
    bool calibrating = false;
    // will store x amount of frames for calibration
    vector<Mat> samples;
    const int calibFrames = 45;
    
    // detecting skin
    HSVRange hsvSkin;
    createHSVTrackbars(hsvSkin);
    
    // fps and performance
    FrameTimer timer;
    
    while (true) {
        // fps 1
        timer.frameStart();
        
        cap.read(img);
        // edge case - any problem arise
        if (img.empty()) {
            cerr << "Empty frame" << endl;
            break;
        }
        
        // fps 2
        timer.processStart();
        
        // flips the webcame
        int targetH = img.rows * targetW / img.cols;
        flip(img, img, 1);
        // set a window size
        resize(img, img, Size(targetW, targetH));
        timer.processEnd();
        
        // HSV section - allowing us to easily detect color
        readHSVTrackbars(hsvSkin);
        cvtColor(img, imgHSV, COLOR_BGR2HSV);
        inRange(imgHSV, hsvSkin.lower(), hsvSkin.upper(), mask);
        Mat cleaned = cleanMask(mask);
        
        // CALIBRATRION Sections:
        
        // crop to only have the hand or our region of interest
        int roiX = img.cols * 3 / 5; // play around on how much of the screen you want to take
        Rect roi(roiX, 0, img.cols - roiX, img.rows);
        
        // small box within the ROI which will check the pixels, this will be part of the calibration
        // plan to move the box within the middle of the screen of screen instead of within the ROI
        Rect sampleBox(roi.x + roi.width / 2 - boxSize / 2,
                       roi.y + roi.height / 2 - boxSize / 2,
                       boxSize, boxSize);
        rectangle(img, sampleBox, Scalar(0, 255, 255), 2);

        
        if (calibrating) {
            samples.push_back(imgHSV(sampleBox).clone());
            
            string displayMsg = "Hold palm in the box... " + to_string(samples.size()) + "/" + to_string(calibFrames);
            
            int font = FONT_HERSHEY_SIMPLEX;
            double scale = 0.7;
            int thickness = 2, baseline = 0;

            Size textSize = getTextSize(displayMsg, font, scale, thickness, &baseline);
            // centered horizontally & 20 px above the bottom edege
            Point textPos((img.cols - textSize.width) / 2, img.rows - 20);

            // dark background bar so the text is readable on any background
            drawCenteredLabel(img, displayMsg, img.rows - 20);
            
            
            if ((int)samples.size() >= calibFrames){
                Mat allSamples;
                // stacks all images into one tall image - ADD to notes
                vconcat(samples, allSamples);

                // display HSV values
                HSVRange calibrated = calibrateFromSamples(allSamples);
                cout << "Calibrated H " << calibrated.hueMin << "-" << calibrated.hueMax
                     << "  S " << calibrated.satMin << "-" << calibrated.satMax
                     << "  V " << calibrated.valMin << "-" << calibrated.valMax << endl;
                
                hsvSkin = calibrated;
                setHSVTrackbars(hsvSkin);
                
                calibrating = false;
                samples.clear();
            }
        }
        
        // highlights the hand with green, the value 3000 can adjusted
        vector<Point>hand = findHandContour(cleaned(roi), 3000);
        if (!hand.empty()){
            Mat imgROI = img(roi);
            drawContours(imgROI, vector<vector<Point>>{hand}, 0, Scalar(0, 255, 0), 2);
        }
        
        rectangle(img, roi, Scalar(255, 0, 0), 2);
        
        // display FPs & performance
        ostringstream status;
        status << fixed << setprecision(1) << timer.fps() << " FPS | " << timer.processMs() << " ms";
        drawLabel(img, status.str(), Point(10, 25));
        
        
        
        // imshow("Mask (raw)", mask);
        imshow("Mask (cleaned)", cleaned);
        imshow("Webcam", img);
        
        // imshow("Webcam HSV", imgHSV);
        // imshow("Webcam Mask", mask);
        int key = waitKey(1);
        // press q to quit program
        if (key == 'q') break;
        if (key == 'c' && !calibrating) {
            calibrating = true;
            samples.clear();
        }
    }
    return 0;
}
