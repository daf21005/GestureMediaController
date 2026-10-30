//
//  FrameTimer.hpp
//  GestureMediaController
//
//  Created by David Flores on 10/29/26.
//

#ifndef FrameTimer_hpp
#define FrameTimer_hpp

#include <stdio.h>
#include <opencv2/core.hpp>

class FrameTimer{
    public:
        void frameStart();     // call at the very top of the loop, before cap.read
        void processStart();   // call right after a frame is read
        void processEnd();     // call after your processing is done

        double fps() const       { return smoothFps; }
        double processMs() const { return smoothMs; }

    private:
        int64 lastFrameTick = 0;
        int64 procStartTick = 0;
        double smoothFps = 0.0;
        double smoothMs  = 0.0;
        // smoothing: lower = steadier, slower to react
        static constexpr double alpha = 0.1;
};


#endif /* FrameTimer_hpp */
