#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSTArrayHeapAllocator;
class NiProperty;
template <class T> class NiPointer;

class BSMaterialObject {
public:
    struct DIRECTIONAL_DATA {
        DIRECTIONAL_DATA() :
            fFalloffScale(0.4f), fFalloffBias(0.4f), fNoiseUVScale(512.0f), fMaterialUVScale(512.0f), ProjectionDir(0.0f, 0.0f, -1.0f),
            fNormalDampener(1.0f), fRed(0.0f), fGreen(0.0f), fBlue(0.0f), biSinglePass(0) {}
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
    float QDirectionalFalloffScale() const { return DirectionalData.fFalloffScale; }
    float QDirectionalFalloffBias() const { return DirectionalData.fFalloffBias; }
    float QDirectionalNoiseUVScale() const { return DirectionalData.fNoiseUVScale; }
    float QDirectionalMaterialUVScale() const { return DirectionalData.fMaterialUVScale; }
    const NiPoint3 &QDirectionalProjectionDir() const { return DirectionalData.ProjectionDir; }
    float QDirectionalNormalDampener() const { return DirectionalData.fNormalDampener; }
    void QDirectionalMaterialColor(NiColor &arOutColor) const {
        arOutColor.r = DirectionalData.fRed;
        arOutColor.g = DirectionalData.fGreen;
        arOutColor.b = DirectionalData.fBlue;
    }
    int QSinglePass() const { return DirectionalData.biSinglePass; }
protected:
    BSMaterialObject::DIRECTIONAL_DATA DirectionalData;
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;
};
