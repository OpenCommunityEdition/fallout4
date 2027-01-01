#include <float.h>
#include "bspathfinding/movementerror.h"

MovementErrorTracker::MovementErrorTracker() : fTimeWindow(2.0f), fTotalTime(FLT_MAX), fTotalError(FLT_MAX), fTotalErrorXY(FLT_MAX),
                                           fTotalPredictedDisplacement(FLT_MAX), fTotalActualDisplacement(FLT_MAX), ErrorBufferSize(0),
                                           ErrorFrameCurrentIndex(0), Buffering(false) {}

MovementErrorTracker::~MovementErrorTracker() {}

void MovementErrorTracker::IncrementCurrentIndex() {
    ++ErrorFrameCurrentIndex;
    if (ErrorFrameCurrentIndex >= ErrorBufferSize) {
        Buffering = true;
        ErrorFrameCurrentIndex = 0;
    }
}
