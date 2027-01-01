#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint3.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiNode;
class NiRTTI;
template <class T> class BSTPointDefaultOps;
namespace BSDismember { struct Blade; }

namespace BSDismember {

struct Blade {
    NiTransform kSharedBoneXForm;  // 0x0
    NiTransform kOriginOffset;  // 0x40
    BSTPoint3<float, BSTPointDefaultOps<float> > f3BonePos;  // 0x80
    BSTPoint3<float, BSTPointDefaultOps<float> > f3BonePosAdj;  // 0x8c
    BSTPoint3<float, BSTPointDefaultOps<float> > f3Direction;  // 0x98
    BSTPoint3<float, BSTPointDefaultOps<float> > f3RefPoseBinormal;  // 0xa4
    BSTPoint3<float, BSTPointDefaultOps<float> > f3RefPoseTangent;  // 0xb0
    NiNode * pHitBone;  // 0xc0
#ifdef BETAVERSION
    NiPointer<NiAVObject> spDebugPlane;
#endif
    float fWidth;  // 0xc8
    float fRadius;  // 0xcc
    float fBaseTessellation;  // 0xd0
    bool bSeveredLimb;  // 0xd4
};

class BSShaderDismembermentExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSShaderDismembermentExtraData(BSDismember::Blade & abSeveredLimb);
    BSShaderDismembermentExtraData(bool abSeveredLimb = false);
    virtual ~BSShaderDismembermentExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void AddHitData(BSDismember::Blade & arHitData);
    const BSDismember::Blade & QHitData(unsigned int auiIndex) const { return kHitData[auiIndex]; }
    const unsigned int QHitCount() const { return kHitData.QSize(); }
    const bool QSeveredLimb() const;
    void ChangeHitBone(unsigned int auiIndex, NiNode * apBone);
    static const BSFixedString & Tag() { return sTag; }
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString sTag;
    BSTArray<BSDismember::Blade, BSTArrayHeapAllocator> kHitData;  // 0x18
    bool bSeveredLimb;  // 0x30
};

}  // namespace BSDismember
