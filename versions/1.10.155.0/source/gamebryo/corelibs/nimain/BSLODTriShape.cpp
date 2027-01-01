#include "gamebryo/corelibs/nimain/bslodtrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void BSLODTriShape::CopyMembers(BSLODTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriShape::CopyMembers(pkDest, kCloning);
    pkDest->uiNumPrimitivesA[0] = uiNumPrimitivesA[0];
    pkDest->uiNumPrimitivesA[1] = uiNumPrimitivesA[1];
    pkDest->uiNumPrimitivesA[2] = uiNumPrimitivesA[2];
}

namespace CreateNS_BSLODTriShape {

NiObject *Create() {
    return BSLODTriShape::CreateObject();
}

}  // namespace CreateNS_BSLODTriShape

void BSLODTriShape::LoadBinary(NiStream &kStream) {
    NiTriShape::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiNumPrimitivesA, 3);
}

void BSLODTriShape::LinkObject(NiStream &kStream) {
    NiTriShape::LinkObject(kStream);
}

bool BSLODTriShape::RegisterStreamables(NiStream &kStream) {
    return NiTriShape::RegisterStreamables(kStream);
}

void BSLODTriShape::SaveBinary(NiStream &kStream) {
    NiTriShape::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiNumPrimitivesA, 3);
}

bool BSLODTriShape::IsEqual(NiObject *pkObject) {
    return NiTriShape::IsEqual(pkObject);
}

BSLODTriShape::BSLODTriShape() {
}

unsigned int BSLODTriShape::GetStartIndex(unsigned int aLodLevel) const {
    int sum = 0;
    if ((aLodLevel & 0x80) > 0) {
        unsigned int uistartPrimitive = aLodLevel & 0xFFFFFF7F;
        for (unsigned int uiactiveindex = 0; uiactiveindex < uistartPrimitive; ++uiactiveindex)
            sum += uiNumPrimitivesA[uiactiveindex];
    }
    return sum * 3;
}

unsigned int BSLODTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const {
    unsigned int uiactivePrimCount = 0;
    if ((auiLODMode & 0x80) > 0) {
        uiactivePrimCount = uiNumPrimitivesA[auiLODMode & 0xFFFFFF7F];
    } else {
        for (unsigned int uiactiveIndex = 0; uiactiveIndex < auiLODMode; ++uiactiveIndex)
            uiactivePrimCount += uiNumPrimitivesA[uiactiveIndex];
    }
    return uiactivePrimCount;
}

unsigned int BSLODTriShape::GetRenderableTris(unsigned int auiLODMode) {
    return GetNumPrimitivesAtLodMode(auiLODMode);
}

bool BSLODTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade) {
    unsigned int uilodIndex = 128;
    bool brender = true;
    bool bmeshlodtorender;
    if (m_spSkinInstance)
        bmeshlodtorender = m_spSkinInstance->GetSkinPartition()->GetLevelActive(auiLODMode >> 7 & 1, auiLODMode & ~uilodIndex);
    else
        bmeshlodtorender = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    bool fadeActive = abMeshLODFade;
    if (abMeshLODFade) {
        if (m_spSkinInstance)
            fadeActive = m_spSkinInstance->GetSkinPartition()->GetLevelActive(auiFadeLOD >> 7 & 1, auiFadeLOD & ~uilodIndex);
        else
            fadeActive = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    }
    if (!bmeshlodtorender && !fadeActive)
        brender = false;
    return brender;
}
