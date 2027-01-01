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
        float fFalloffScale;  // 0x0
        float fFalloffBias;  // 0x4
        float fNoiseUVScale;  // 0x8
        float fMaterialUVScale;  // 0xc
        NiPoint3 ProjectionDir;  // 0x10
        float fNormalDampener;  // 0x1c
        float fRed;  // 0x20
        float fGreen;  // 0x24
        float fBlue;  // 0x28
        int biSinglePass;  // 0x2c
    };
    virtual ~BSMaterialObject();
    virtual void EnsureLoaded();
    BSMaterialObject();
    float QDirectionalFalloffScale() const;
    float QDirectionalFalloffBias() const;
    float QDirectionalNoiseUVScale() const;
    float QDirectionalMaterialUVScale() const;
    const NiPoint3 & QDirectionalProjectionDir() const;
    float QDirectionalNormalDampener() const;
    void QDirectionalMaterialColor(NiColor & arOutColor) const;
    int QSinglePass() const;
protected:
    BSMaterialObject::DIRECTIONAL_DATA DirectionalData;  // 0x8
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;  // 0x38
};
