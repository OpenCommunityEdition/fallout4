#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkcompressedmeshshape.h"
#include "bshavokmigration/bhkcompressedmeshshape.local.h"
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "bshavokmigration/hkpbsmaterial.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshape.h"

#undef BS_FILE
#define BS_FILE "bhkCompressedMeshShape.cpp"

namespace {

CreatehkGeometryFunctor::CreatehkGeometryFunctor(const BSFixedString &arParentName, unsigned int auiFilterInfo) :
                                                 uiFilterInfo(auiFilterInfo), ParentName(arParentName) {}

const hkArray<hkpBSMaterial, hkContainerHeapAllocator> &CreatehkGeometryFunctor::QMaterialA() const {
    return MaterialA;
}

const hkArray<hkGeometry, hkContainerHeapAllocator> &CreatehkGeometryFunctor::QGeometryA() const {
    return GeometryA;
}

void FixupDisplayGeomForSG(BSTriShape &rtriData, float afScale, NiNode &arParentNode, unsigned int uiMaterialCRC,
                           const NiColor &arDefColor) {}

}  // namespace

bhkCompressedMeshShapeData::DebugGeomData::DebugGeomData() : uiMaterial(0) {}

bhkCompressedMeshShapeData::DebugGeomData::DebugGeomData(BSTriShape *apData, unsigned int auiMaterial) : spGeomData(apData),
                                                         uiMaterial(auiMaterial) {}

bhkCompressedMeshShapeData::DebugGeomData::~DebugGeomData() {
    AutoMemContext memContext(MC_HAVOK_SHAPE, true, BS_FILE, 306);
    spGeomData = 0;
}

bool bhkCompressedMeshShapeData::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

namespace CreateNS_bhkCompressedMeshShapeData {

NiObject *Create() {
    return bhkCompressedMeshShapeData::CreateObject();
}

}  // namespace CreateNS_bhkCompressedMeshShapeData

void bhkCompressedMeshShapeData::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool bhkCompressedMeshShapeData::IsEqual(NiObject *apObject) {
    return apObject == this;
}

bhkCompressedMeshShape::~bhkCompressedMeshShape() {
    bhkRefObject::Kill();
    --uiCount;
    spData = 0;
}

namespace CreateNS_bhkCompressedMeshShape {

NiObject *Create() {
    return bhkCompressedMeshShape::CreateObject();
}

}  // namespace CreateNS_bhkCompressedMeshShape

bool bhkCompressedMeshShape::RegisterStreamables(NiStream &arStream) {
    if (spData)
        spData->RegisterStreamables(arStream);
    return bhkShape::RegisterStreamables(arStream);
}

void bhkCompressedMeshShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 1098);
    if (abCreated && pInfo) {
        hkpCompressedMeshShapeCinfo *pcinfo = static_cast<hkpCompressedMeshShapeCinfo *>(pInfo);
        pcinfo->~hkpCompressedMeshShapeCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

bool bhkCompressedMeshShape::CanShare(NiCloningProcess &arCloneData) const {
    return bhkShape::CanShare(arCloneData);
}

void bhkCompressedMeshShape::CacheWeldingInfo() {
    if (spData)
        spData->CacheWeldingInfo(static_cast<hkpCompressedMeshShape *>(phkObject));
}

void hkpCompressedMeshShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    int iValue = 0;
    NiStreamSaveBinary(arStream, iValue);
    NiStreamSaveBinary(arStream, fRadius);
    NiStreamSaveBinary(arStream, iValue);
    NiStreamSaveBinary(arStream, Scale);
}
