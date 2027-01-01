#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiCollisionData::SetSceneGraphObject(NiAVObject *pkSceneObject) {
    NiCollisionObject::SetSceneGraphObject(pkSceneObject);
}

NiNode * NiCollisionData::FindAncestorWithCollisionData(NiAVObject *pkObj) {
    if (!pkObj)
        return 0;
    do {
        pkObj = pkObj->GetParent();
        if (!pkObj)
            return 0;
    } while (!pkObj->GetCollisionObject());
    return static_cast<NiNode *>(pkObj);
}

void NiCollisionData::CreateOBB(int __formal) {
}

void NiCollisionData::DestroyOBB() {
    if (m_pkOBBRoot)
        delete m_pkOBBRoot;
    m_pkOBBRoot = 0;
}

void NiCollisionData::SetModelSpaceABV(NiBoundingVolume *pkBV) {
    if (m_pkModelABV)
        delete m_pkModelABV;
    if (m_pkWorldABV)
        delete m_pkWorldABV;
    m_pkModelABV = pkBV;
    if (pkBV) {
        m_pkWorldABV = pkBV->Create();
        if (m_pkSceneObject)
            m_pkWorldABV->UpdateWorldData(*m_pkModelABV, m_pkSceneObject->GetWorldTransform());
    } else {
        m_pkWorldABV = 0;
    }
}

int NiCollisionData::TestCollisionProcessing(NiCollisionData::PropagationMode ePropagationMode1,
    NiCollisionData::PropagationMode ePropagationMode2) {
    return m_bAuxCallbacks || (static_cast<unsigned int>(ePropagationMode1) > 1 && static_cast<unsigned int>(ePropagationMode2) > 1);
}

void NiCollisionData::CreateWorldVertices() {
}

void NiCollisionData::UpdateWorldVertices() {
}

void NiCollisionData::CreateWorldNormals() {
}

void NiCollisionData::UpdateWorldNormals() {
}

bool NiCollisionData::GetWorldTriangle(unsigned short __formal, NiPoint3 *&__formal_, NiPoint3 *&__formal__, NiPoint3 *&__formal___) {
    return false;
}

namespace CreateNS_NiCollisionData {

NiObject * Create() {
    return NiCollisionData::CreateObject();
}

}  // namespace CreateNS_NiCollisionData

void NiCollisionData::LinkObject(NiStream &kStream) {
    NiCollisionObject::LinkObject(kStream);
}

bool NiCollisionData::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiCollisionObject::RegisterStreamables(kStream);
    return bResult != false;
}

void NiCollisionData::SetPrecacheAttributes(NiAVObject *__formal, NiCollisionData::CollisionMode __formal_) {
}
