#include <intrin.h>
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiGeometry::NiGeometry(NiGeometryData *pkModelData) : m_spModelData(pkModelData), pRendererData(0) {
    if (spProperties[1])
        spProperties[1] = 0;
    if (spProperties[0])
        spProperties[0] = 0;
}

NiGeometry::NiGeometry() : pRendererData(0) {
    spProperties[1] = 0;
    spProperties[0] = 0;
}

void NiGeometry::SetModelData(NiGeometryData *pkModelData) {
    if (!pkModelData)
        return;
    if (m_spCollisionObject) {
        NiUpdateData UpdateData(0.0f, 0);
        m_spCollisionObject->UpdateWorldData(UpdateData);
    }
    m_spModelData = pkModelData;
}

void NiGeometry::CalculateNormals() {
    m_spModelData->CalculateNormals();
}

void NiGeometry::SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid) {
    NiAVObject::SetSelectiveUpdateFlags(bSelectiveUpdate, bSelectiveUpdateTransforms, bRigid);
    if (m_spSkinInstance) {
        m_uFlags.SetBit(true, 4);
        bSelectiveUpdate = true;
        m_uFlags.SetBit(true, 2);
        bRigid = false;
    }
}

void NiGeometry::CalculateConsistency(bool bTool) {
    NiGeometryData::Consistency eConsistency = NiGeometryData::STATIC;
    for (NiTimeController *pkController = m_spControllers; pkController; pkController = pkController->GetNext()) {
        if (pkController->IsVertexController()) {
            eConsistency = NiGeometryData::MUTABLE;
            break;
        }
    }
    m_spModelData->SetConsistency(eConsistency);
}

void NiGeometry::CopyMembers(NiGeometry *pkDest, NiCloningProcess &kCloning) {
    pkDest->SetModelData(m_spModelData);
    NiAVObject::CopyMembers(pkDest, kCloning);
    if (spProperties[1]) {
        NiObject *pCreateSharedClone = spProperties[1]->CreateSharedClone(kCloning);
        pkDest->spProperties[1] = static_cast<NiProperty *>(pCreateSharedClone);
    }
    if (spProperties[0])
        pkDest->AttachProperty(static_cast<NiAlphaProperty *>(spProperties[0]->CreateSharedClone(kCloning)));
}

void NiGeometry::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
    if (spProperties[1] && spProperties[1]->GetControllers())
        m_uFlags.SetBit(true, 0x400000000000);
    if (spProperties[0] && spProperties[0]->GetControllers())
        m_uFlags.SetBit(true, 0x400000000000);
}

bool NiGeometry::RegisterStreamables(NiStream &kStream) {
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;
    m_spModelData->RegisterStreamables(kStream);
    if (m_spSkinInstance)
        m_spSkinInstance->RegisterStreamables(kStream);
    if (spProperties[1])
        spProperties[1]->RegisterStreamables(kStream);
    if (spProperties[0])
        spProperties[0]->RegisterStreamables(kStream);
    return true;
}

void NiGeometry::SaveBinary(NiStream &kStream) {
    NiAVObject::SaveBinary(kStream);
    kStream.SaveLinkID(m_spModelData);
    kStream.SaveLinkID(m_spSkinInstance);
    unsigned int uiNumMaterials = 0;
    NiStreamSaveBinary(kStream, uiNumMaterials);
    NiStreamSaveBinary(kStream, 0);
    bool bDefaultMaterialDirtyFlag = false;
    NiStreamSaveBinary(kStream, bDefaultMaterialDirtyFlag);
    kStream.SaveLinkID(spProperties[1]);
    kStream.SaveLinkID(spProperties[0]);
}

void NiGeometry::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    NiAVObject::UpdateDownwardPass(UpdateData, uFlags);
    if (UpdateData.GetFlag(1))
        UpdatePropertyControllers(UpdateData);
}

unsigned int NiGeometry::GetRenderableTris(unsigned int auiLODMode) {
    return 0;
}
