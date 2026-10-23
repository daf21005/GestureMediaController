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

#include <sstream>
#include <iomanip>

using namespace cv;
using namespace std;


int main() {
    VideoCapture cap(0);    // change the 0 if using a different camera
    // unable to access the webcam
    if (!cap.isOpened()) {
        cerr << "Could not open camera" << endl;
        return 1;
    }
    
    Mat img, imgHSV, mask;
    // int64 start, end;
    int targetW = 640;
    // double fps;
    
    // will be used for detecting skin
    HSVRange hsvSkin;
    createHSVTrackbars(hsvSkin);
    
    while (true) {
        cap.read(img);
        // edge case - any problem arise
        if (img.empty()) {
            cerr << "Empty frame" << endl;
            break;
        }
        
        // pt.1 of obtaining the webcam fps
        // start = getTickCount(); // starts the timer
        
        // flips the webcame
        int targetH = img.rows * targetW / img.cols;
        flip(img, img, 1);
        // set a window size
        resize(img, img, Size(targetW, targetH));
        
        // HSV section - allowing us to easily detect color
        readHSVTrackbars(hsvSkin);
        cvtColor(img, imgHSV, COLOR_BGR2HSV);
        inRange(imgHSV, hsvSkin.lower(), hsvSkin.upper(), mask);
        Mat cleaned = cleanMask(mask);
        
        // crop to only have the hand or our region of interest
        // Rect roi(x (where to crop on x-axis), y(where to crop on the y-axis), width(size of the crop width),
        // height(size of crop height));
        // img.cols is the width and img.rows is the height
        int roiX = img.cols * 3 / 5; // play around on how much of the screen you want to take
        Rect roi(roiX, 0, img.cols - roiX, img.rows);
        
        // highlights the hand with green, the value 3000 can adjusted
        vector<Point>hand = findHandContour(cleaned(roi), 3000);
        if (!hand.empty()){
            Mat imgROI = img(roi);
            drawContours(imgROI, vector<vector<Point>>{hand}, 0, Scalar(0, 255, 0), 2);
        }
        
        rectangle(img, roi, Scalar(255, 0, 0), 2);
        
        
        // pt.2 showcases the fps on the webcam, value might be a bit too high
        // end = getTickCount();
        // fps = getTickFrequency() / (end - start);
        //ostringstream fpsText;
        //fpsText << "FPS: " << fixed << setprecision(2) << fps;
        //putText(img, fpsText.str(), Point(10, 30), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 0, 0), 2);
        
        // the clean up part
        
        // imshow("Mask (raw)", mask);
        imshow("Mask (cleaned)", cleaned);
    
        imshow("Webcam", img);
        
        // imshow("Webcam HSV", imgHSV);
        // imshow("Webcam Mask", mask);
        if (waitKey(1) == 'q') break;   // press q to quit
    }
    return 0;
}
