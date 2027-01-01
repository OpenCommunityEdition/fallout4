#pragma once
#include <directxmath.h>
#include "gamebryo/corelibs/nimain/bsskininstance.h"

class BSDynamicTriShape;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiGeometry;
class NiPSysMeshEmitter;
template <class T, class U> class BSTArray;
namespace BSGraphics { class TriShape; class TriShapeDataAccess; }
namespace BSSkin { class BoneData; }

namespace BSGraphics {

namespace Utility {

struct EmitTarget {
    NiGeometry * pNiGeom;  // 0x0
    NiPSysMeshEmitter * pEmitter;  // 0x8
};

struct SoftwareSkinningData {
    BSGraphics::TriShape * ptrishape;  // 0x0
    BSGraphics::TriShapeDataAccess * ptridata;  // 0x8
    BSDynamicTriShape * pdtrishape;  // 0x10
    unsigned int uivertcount;  // 0x18
    unsigned char * pvertices;  // 0x20
    unsigned int uiposstream;  // 0x28
    const unsigned char * ppositions;  // 0x30
    unsigned int uibonecount;  // 0x38
    unsigned char * pbones;  // 0x40
    unsigned int uiskindataoffset;  // 0x48
    unsigned int uivertstride;  // 0x4c
    unsigned int uiposstride;  // 0x50
    DirectX::XMMATRIX * pbonetransf;  // 0x58
};

struct CustomizationRemapBoneData {
    char kBoneName[128];  // 0x0
    BSSkin::BoundTransform kBoundTransform;  // 0x80
};

class BSExtendableSkinInstance : public BSSkin::Instance {
public:
    void AppendBones(const BSTArray<const NiAVObject *, BSTArrayHeapAllocator> & aNewBones, const BSSkin::BoneData & aNewBoneData);
};

}  // namespace Utility

}  // namespace BSGraphics
