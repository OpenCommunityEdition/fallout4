#pragma once
#include "bscore/bstscrapset.h"
#include "havok/source/common/base/types/hkrefptr.h"

class HeightFieldCaster;
class NiPoint3A;
class TESObjectCELL;
class TESObjectREFR;
class hknpSphereShape;
struct hknpBSMaterialProperties;
template <class T> class NiPointer;

class HeightFieldCaster {
    HeightFieldCaster(const HeightFieldCaster &);
public:
    HeightFieldCaster(TESObjectCELL * apCell, hknpBSMaterialProperties * apMaterialProperties, float afRadius, float afLen, float afMaxHeight);
    float QCastLen() const;
    void SetCastLen(float);
    float QRadius() const;
    bool operator()(NiPoint3A & arPoint, NiPointer<TESObjectREFR> & aspPickedRef, unsigned short & aMaterialID, bool & arHeightFromStrayedReference);
private:
    HeightFieldCaster & operator=(const HeightFieldCaster &);
protected:
    BSTScrapSet<TESObjectREFR *> WarnedRef;  // 0x0
    TESObjectCELL * pCell;  // 0x20
    TESObjectCELL * pSkyCell;  // 0x28
    hknpBSMaterialProperties * pMaterialProperties;  // 0x30
    hkRefPtr<hknpSphereShape> spShape;  // 0x38
    float fCastLen;  // 0x40
    float fRadius;  // 0x44
    float fMaxHeight;  // 0x48
};
