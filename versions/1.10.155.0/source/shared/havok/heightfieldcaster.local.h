#pragma once
#include "bscore/bstscrapset.h"
#include "havok/common/base/types/hkrefptr.h"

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
    HeightFieldCaster(TESObjectCELL *apCell, hknpBSMaterialProperties *apMaterialProperties, float afRadius, float afLen, float afMaxHeight);
    float QCastLen() const;
    void SetCastLen(float);
    float QRadius() const;
    bool operator()(NiPoint3A &arPoint, NiPointer<TESObjectREFR> &aspPickedRef, unsigned short &aMaterialID, bool &arHeightFromStrayedReference);
private:
    HeightFieldCaster &operator=(const HeightFieldCaster &);
protected:
    BSTScrapSet<TESObjectREFR *> WarnedRef;
    TESObjectCELL *pCell;
    TESObjectCELL *pSkyCell;
    hknpBSMaterialProperties *pMaterialProperties;
    hkRefPtr<hknpSphereShape> spShape;
    float fCastLen;
    float fRadius;
    float fMaxHeight;
};
