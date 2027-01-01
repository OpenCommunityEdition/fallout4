#include <float.h>
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementerror.h"

const float FRAMES_PER_SECOND = 30.0f;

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

void MovementErrorTracker::PostReadInitDerivedData() {
    ErrorBufferSize = static_cast<unsigned short>(fTimeWindow * FRAMES_PER_SECOND);
    Buffering = ErrorBufferSize == Frames.QSize();
    ErrorFrameCurrentIndex = Buffering ? 0 : static_cast<unsigned short>(Frames.QSize() - 1);
}

void MovementErrorFrame::Write(BSPathingStreamWrite &arStream) const {
    arStream.Write(PredictedLocation);
    arStream.Write(ActualLocation);
    arStream.Write(PredictedDisplacement);
    arStream.Write(ActualDisplacement);
    arStream.Write(fFrameDelta);
}
