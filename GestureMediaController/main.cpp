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

#include <sstream>
#include <iomanip>

using namespace cv;
using namespace std;

int main() {
    // access the webcam, change value if multiple cameras are being used
    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cerr << "Could not open camera" << endl;
        return 1;
    }
    Mat img, frame;
    int64 start, end;
    int targetW = 640;
    double fps;
    
    
    while (true) {
        cap.read(img);
        if (img.empty()) {
            cerr << "Empty frame" << endl;
            break;
        }
        // pt.1 of obtaining the webcam fps
        start = getTickCount(); // starts the timer
        
        // flips the webcame
        int targetH = img.rows * targetW / img.cols;
        flip(img, img, 1);
        // set a window size
        resize(img, img, Size(targetW, targetH));
        
        // pt.2
        end = getTickCount();
        fps = getTickFrequency() / (end - start);
        ostringstream fpsText;
        fpsText << "FPS: " << fixed << setprecision(2) << fps;
        putText(img, fpsText.str(), Point(10, 30), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 0, 0), 2);  // fps max at 30
    
        imshow("Webcam", img);
        if (waitKey(1) == 'q') break;   // press q to quit
    }
    return 0;
}

