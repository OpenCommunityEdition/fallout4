#pragma once
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace BSDeferredDecal { class BSDFDecal; }

namespace DrawWorld {

struct ComputeShaderDecalsInput {
    void Set(const BSDeferredDecal::BSDFDecal * apDecalToCopy, const bool aFindLightDir);
    NiTransform kObjXform;  // 0x0
    NiMatrix3 kProjection;  // 0x40
    NiPoint3 kOrigin;  // 0x70
    float fDecalWidth;  // 0x7c
    float fDecalHeight;  // 0x80
    float fDecalDepth;  // 0x84
    float fAlpha;  // 0x88
    unsigned int uiStencilRef;  // 0x8c
    unsigned int uiSubTex;  // 0x90
    NiPoint3 kWorldLightDir;  // 0x94
};

}  // namespace DrawWorld
