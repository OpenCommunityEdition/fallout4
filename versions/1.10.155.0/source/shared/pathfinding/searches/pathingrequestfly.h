#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestFly;
class TESIdleForm;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class PathingRequestFly : public PathingRequest {
public:
    PathingRequestFly(const PathingRequestFly & aRequest);
    PathingRequestFly();
    PathingRequestFly & operator=(const PathingRequestFly & aRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    void SetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahRef) { hRef = ahRef; }
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & QRef() const { return hRef; }
    void SetIdle(const TESIdleForm * apIdle) { pIdle = apIdle; }
    const TESIdleForm * QIdle() const { return pIdle; }
    void SetIdleTargetSpeed(float afSpeed) { fIdleTargetSpeed = afSpeed; }
    const float QIdleTargetSpeed() const;
    void SetUseHeightOffset(bool abUseOffset) { bUseHeightOffset = abUseOffset; }
    const bool QUseHeightOffset() const { return bUseHeightOffset; }
    void SetHeightOffsetMin(float afOffset) { fHeightOffsetMin = afOffset; }
    const float QHeightOffsetMin() const { return fHeightOffsetMin; }
    void SetHeightOffsetMax(float afOffset) { fHeightOffsetMax = afOffset; }
    const float QHeightOffsetMax() const { return fHeightOffsetMax; }
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x140
    const TESIdleForm * pIdle;  // 0x148
    float fIdleTargetSpeed;  // 0x150
    float fHeightOffsetMin;  // 0x154
    float fHeightOffsetMax;  // 0x158
    bool bUseHeightOffset;  // 0x15c
};
