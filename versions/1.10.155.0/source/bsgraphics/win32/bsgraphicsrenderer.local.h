#pragma once
#include <d3dcommon.h>
#include "gamebryo/corelibs/nimain/nicolor.h"

class BSGeometrySegmentData;
class BSMergeInstancedTriShape;
class NiAlphaProperty;
class NiTransform;
namespace BSGraphics { class Texture; class TriShape; }

namespace BSGraphics {

class Include : public ID3DInclude {
public:
    virtual long Open(_D3D_INCLUDE_TYPE, const char *, const void *, const void **, unsigned int *);
    virtual long Close(const void * apData);
};

struct ZPrePassDrawData {
    const BSGraphics::TriShape * pTriShape;  // 0x0
    const NiTransform * pTransform;  // 0x8
    BSGeometrySegmentData * pSegmentData;  // 0x10
    unsigned int uiNumIndices;  // 0x18
    unsigned short CullMode;  // 0x1c
    unsigned short DepthBiasMode;  // 0x1e
};

struct AlphaTestZPrePassDrawData : public BSGraphics::ZPrePassDrawData {
    const BSGraphics::Texture * pTexture;  // 0x20
    const NiAlphaProperty * pAlpha;  // 0x28
    NiColorA TexCoordTransform;  // 0x30
    unsigned int ClampMode;  // 0x40
};

struct MergeInstanceZPrePassDrawData {
    const BSMergeInstancedTriShape * pTriShape;  // 0x0
    unsigned int NumIndices;  // 0x8
    unsigned short CullMode;  // 0xc
    unsigned short DepthBiasMode;  // 0xe
};

struct AlphaTestMergeInstanceZPrePassDrawData : public BSGraphics::MergeInstanceZPrePassDrawData {
    const BSGraphics::Texture * pTexture;  // 0x10
    const NiAlphaProperty * pAlpha;  // 0x18
    NiColorA TexCoordTransform;  // 0x20
    unsigned int ClampMode;  // 0x30
};

}  // namespace BSGraphics
