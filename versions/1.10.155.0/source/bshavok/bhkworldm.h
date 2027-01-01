#pragma once
#include "bshavok/bhkworld.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class NiPoint3;
class NiRTTI;
struct hknpWorldCinfo;

class bhkWorldM : public bhkWorld {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    bhkWorldM(const hknpWorldCinfo &arInfo, const hkVector4f &arWorldSize, const hkVector4f &arBorderSize);
    virtual ~bhkWorldM();
    const hkVector4f &QWorldTotalSize() const;
    const hkVector4f &QBorderSize() const;
    bool CheckForMove(const hkVector4f &arPos);
    bool CheckForMove(const NiPoint3 &arPos);
protected:
    void CalcNewCenter(hkVector4f &arCenter);
public:
    static const NiRTTI ms_RTTI;
protected:
    hkVector4f WorldTotalSize;
    hkVector4f BorderSize;
    hkVector4f BroadPhaseSize;
};
