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

#include "vision/HSVRange.hpp"
#include "vision/HandDetector.hpp"
#include "vision/Calibration.hpp"

#include "ui/FrameTimer.hpp"
#include "ui/Overlay.hpp"

#include "gestures/Gesture.hpp"
#include "gestures/HandAnalyzer.hpp"
#include "gestures/GestureStabilizer.hpp"

#include "platform/MediaController.hpp"

#include <sstream>
#include <iomanip>
#include <cmath>
#include <optional>

using namespace cv;
using namespace std;

// which media ket each gesture sends
optional<MediaKey> mediaKeyFor(Gesture g) {
    switch (g) {
        case Gesture::OpenPalm:
            return MediaKey::PlayPause;
        case Gesture::TwoFingers:
            return MediaKey::NextTrack;
        case Gesture::ThreeOrFour:
            return MediaKey::PreviousTrack;
        default:
            // gesture doesn't send anything: fist, none, one finger
            return nullopt;
    }
}


int main() {
    // 0 - system default camera
    VideoCapture cap(0);
    // unable to access the webcam
    if (!cap.isOpened()) {
        cerr << "Could not open camera" << endl;
        return 1;
    }
    
    // blurred copy of the frame, used for HSV conversion
    Mat img, imgHSV, mask, imgBlur;
    int targetW = 640;
    int boxSize = 60;
    
    // detecting skin
    HSVRange hsvSkin;
    createHSVTrackbars(hsvSkin);
    CalibrationSession calib;
    
    // fps and performance
    FrameTimer timer;
    
    // determine which gesture will fire - you can also set (holdFrames, cooldownSeconds) here
    GestureStabilizer stabilizer;
    
    // allow us to see that a command was sent
    string confirmText;
    int confirmFrames = 0;
    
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
        
        
        // HSV section - allowing us to easily detect color
        readHSVTrackbars(hsvSkin);
        GaussianBlur(img, imgBlur, Size(5, 5), 0);
        cvtColor(imgBlur, imgHSV, COLOR_BGR2HSV);
        inRange(imgHSV, hsvSkin.lower(), hsvSkin.upper(), mask);
        Mat cleaned = cleanMask(mask);
        
        
        // crop screen to  a region of interest (modifiable)
        // this is where we would scan the user's hand
        int roiX = img.cols * 3 / 5;
        Rect roi(roiX, 0, img.cols - roiX, img.rows);
        Rect sampleBox(roi.x + roi.width / 2 - boxSize / 2,
                       roi.y + roi.height / 2 - boxSize / 2,
                       boxSize, boxSize);
        rectangle(img, sampleBox, Scalar(0, 255, 255), 2);

        if (calib.active()) {
            drawCenteredLabel(img, calib.progressText(), img.rows - 20);
            if (auto results = calib.addSample(imgHSV(sampleBox))) {
                hsvSkin = *results;
                setHSVTrackbars(hsvSkin);
                cout << "Calibrated H " << hsvSkin.hueMin << "-" << hsvSkin.hueMax
                    << " S " << hsvSkin.satMin << "-" << hsvSkin.satMax
                    << " V " << hsvSkin.valMin << "-" << hsvSkin.valMax
                    << endl;
            }
        }
        
        // highlights the hand with green, the value 3000 can adjusted
        vector<Point>hand = findHandContour(cleaned(roi), 3000);
        
        // default when no hand is visible
        Gesture gesture = Gesture::None;
        
        // the hand is present within the ROI
        // where we would analyze the hand (num of fingers etc.)
        if (!hand.empty()) {
            Mat imgROI = img(roi);
            HandFeatures features = analyzeHand(hand, imgROI.size());
            gesture = classifyStatic(features);
            
            drawLabel(img, gestureName(gesture), Point(10, 55));
            
            drawContours(imgROI, vector<vector<Point>>{hand}, 0, Scalar(0, 255, 0), 2);
            drawHandFeatures(imgROI, features);
        }
        
        // gesture fire check
        if (auto fired = stabilizer.update(gesture)) {
            if (auto MediaKey = mediaKeyFor(*fired)) {
                // only runs on the frame a command
                sendMediaKey(*MediaKey);
                cout << "FIRED: " << gestureName(*fired) << endl;
                
                // update values for confirmation
                confirmText = "Sent: " + gestureName(*fired);
                confirmFrames = 30;
            }
            
        }
        
        
        timer.processEnd();
        
        rectangle(img, roi, Scalar(255, 0, 0), 2);
        
        // display FPs & performance
        ostringstream status;
        status << fixed << setprecision(1) << timer.fps() << " FPS | " << timer.processMs() << " ms";
        drawLabel(img, status.str(), Point(10, 25));
        
        // showcase the commands fired
        if (confirmFrames > 0) {
            drawCenteredLabel(img, confirmText, img.rows - 20, Scalar(0, 255, 0));
            confirmFrames--;
        }
        
        // COMMENT
        imshow("Mask (raw)", mask);
        imshow("Mask (cleaned)", cleaned);
        imshow("Webcam", img);
        
        // imshow("Webcam HSV", imgHSV);
        // imshow("Webcam Mask", mask);
        int key = waitKey(1);
        // press q to quit program
        if (key == 'q') break;
        if (key == 'c') calib.start();
        
        // temporary test keys:
        if (key == 'p') {
            cout << "p pressed" << endl;
            sendMediaKey(MediaKey::PlayPause);
        }
            
        if (key == 'n') sendMediaKey(MediaKey::NextTrack);
        if (key == 'b') sendMediaKey(MediaKey::PreviousTrack);

    }
    return 0;
}
