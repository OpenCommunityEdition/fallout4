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
    void SetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahRef);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & QRef() const;
    void SetIdle(const TESIdleForm * apIdle);
    const TESIdleForm * QIdle() const;
    void SetIdleTargetSpeed(float afSpeed);
    const float QIdleTargetSpeed() const;
    void SetUseHeightOffset(bool abUseOffset);
    const bool QUseHeightOffset() const;
    void SetHeightOffsetMin(float afOffset);
    const float QHeightOffsetMin() const;
    void SetHeightOffsetMax(float afOffset);
    const float QHeightOffsetMax() const;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x140
    const TESIdleForm * pIdle;  // 0x148
    float fIdleTargetSpeed;  // 0x150
    float fHeightOffsetMin;  // 0x154
    float fHeightOffsetMax;  // 0x158
    bool bUseHeightOffset;  // 0x15c
};
