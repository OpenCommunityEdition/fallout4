#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class MovementErrorTracker;
class NiPoint3;
struct MovementErrorFrame;

class MovementErrorTracker {
    MovementErrorTracker(const MovementErrorTracker &);
public:
    MovementErrorTracker();
    ~MovementErrorTracker();
    void Reset(const NiPoint3 & arCurrentLocation, float afTimeWindow);
    void AddFrame(const NiPoint3 & arPredictedLocation, const NiPoint3 & arActualLocation, float afFrameDelta);
    bool IsActorStuck() const;
    float QError() const { return fTotalError; }
    float QErrorXY() const { return fTotalErrorXY; }
    float QTime() const { return fTotalTime; }
    float QPredictedDisplacement() const { return fTotalPredictedDisplacement; }
    float QActualDisplacement() const { return fTotalActualDisplacement; }
    bool QBuffering() const { return Buffering; }
    unsigned int QNumFrames() const { return Frames.QSize(); }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
private:
    void AddNewFrameInternal(MovementErrorFrame & aNewFrame);
    void IncrementCurrentIndex();
    void WriteFrameBuffer(BSPathingStreamWrite & arStream) const;
    void PostReadInitDerivedData();
    const MovementErrorTracker & operator=(const MovementErrorTracker &);
    BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> Frames;  // 0x0
    float fTimeWindow;  // 0x18
    float fTotalTime;  // 0x1c
    float fTotalError;  // 0x20
    float fTotalErrorXY;  // 0x24
    float fTotalPredictedDisplacement;  // 0x28
    float fTotalActualDisplacement;  // 0x2c
    unsigned short ErrorBufferSize;  // 0x30
    unsigned short ErrorFrameCurrentIndex;  // 0x32
    bool Buffering;  // 0x34
};

struct MovementErrorFrame {
    MovementErrorFrame(const MovementErrorFrame & arError) {
        PredictedLocation.x = arError.PredictedLocation.x;
        PredictedLocation.y = arError.PredictedLocation.y;
        PredictedLocation.z = arError.PredictedLocation.z;
        ActualLocation.x = arError.ActualLocation.x;
        ActualLocation.y = arError.ActualLocation.y;
        ActualLocation.z = arError.ActualLocation.z;
        PredictedDisplacement.x = arError.PredictedDisplacement.x;
        PredictedDisplacement.y = arError.PredictedDisplacement.y;
        PredictedDisplacement.z = arError.PredictedDisplacement.z;
        ActualDisplacement.x = arError.ActualDisplacement.x;
        ActualDisplacement.y = arError.ActualDisplacement.y;
        ActualDisplacement.z = arError.ActualDisplacement.z;
        fFrameDelta = arError.fFrameDelta;
    }
    MovementErrorFrame(const NiPoint3 & arPredictedLocation, const NiPoint3 & arActualLocation, const NiPoint3 & arLastLocation, float afFrameDelta);
    MovementErrorFrame() :
        PredictedLocation(NiPoint3::INFINITY_POINT3),
        ActualLocation(NiPoint3::INFINITY_POINT3),
        PredictedDisplacement(NiPoint3::INFINITY_POINT3),
        ActualDisplacement(NiPoint3::INFINITY_POINT3),
        fFrameDelta(FLT_MAX) {
    }
    const MovementErrorFrame & operator=(const MovementErrorFrame & arError) {
        PredictedLocation.x = arError.PredictedLocation.x;
        PredictedLocation.y = arError.PredictedLocation.y;
        PredictedLocation.z = arError.PredictedLocation.z;
        ActualLocation.x = arError.ActualLocation.x;
        ActualLocation.y = arError.ActualLocation.y;
        ActualLocation.z = arError.ActualLocation.z;
        PredictedDisplacement.x = arError.PredictedDisplacement.x;
        PredictedDisplacement.y = arError.PredictedDisplacement.y;
        PredictedDisplacement.z = arError.PredictedDisplacement.z;
        ActualDisplacement.x = arError.ActualDisplacement.x;
        ActualDisplacement.y = arError.ActualDisplacement.y;
        ActualDisplacement.z = arError.ActualDisplacement.z;
        fFrameDelta = arError.fFrameDelta;
        return *this;
    }
    void GetErrorDelta(NiPoint3 & arRetDelta) const {
        arRetDelta.x = PredictedLocation.x;
        arRetDelta.y = PredictedLocation.y;
        arRetDelta.z = PredictedLocation.z;
        arRetDelta.x = arRetDelta.x - ActualLocation.x;
        arRetDelta.y = arRetDelta.y - ActualLocation.y;
        arRetDelta.z = arRetDelta.z - ActualLocation.z;
    }
    float GetErrorAmount() const;
    float GetErrorAmountXY() const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPoint3 PredictedLocation;  // 0x0
    NiPoint3 ActualLocation;  // 0xc
    NiPoint3 PredictedDisplacement;  // 0x18
    NiPoint3 ActualDisplacement;  // 0x24
    float fFrameDelta;  // 0x30
};
