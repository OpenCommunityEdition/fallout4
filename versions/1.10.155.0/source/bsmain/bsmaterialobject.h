#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSTArrayHeapAllocator;
class NiColor;
class NiProperty;
template <class T> class NiPointer;

class BSMaterialObject {
public:
    struct DIRECTIONAL_DATA {
        DIRECTIONAL_DATA();
        float fFalloffScale;
        float fFalloffBias;
        float fNoiseUVScale;
        float fMaterialUVScale;
        NiPoint3 ProjectionDir;
        float fNormalDampener;
        float fRed;
        float fGreen;
        float fBlue;
        int biSinglePass;
    };
    virtual ~BSMaterialObject();
    virtual void EnsureLoaded();
    BSMaterialObject();
    float QDirectionalFalloffScale() const;
    float QDirectionalFalloffBias() const;
    float QDirectionalNoiseUVScale() const;
    float QDirectionalMaterialUVScale() const;
    const NiPoint3 &QDirectionalProjectionDir() const;
    float QDirectionalNormalDampener() const;
    void QDirectionalMaterialColor(NiColor &arOutColor) const;
    int QSinglePass() const;
protected:
    BSMaterialObject::DIRECTIONAL_DATA DirectionalData;
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;
};
