#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiCollisionData.cpp"

void NiCollisionData::SetSceneGraphObject(NiAVObject *pkSceneObject) {
    NiCollisionObject::SetSceneGraphObject(pkSceneObject);
}

NiNode *NiCollisionData::FindAncestorWithCollisionData(NiAVObject *pkObj) {
    if (!pkObj)
        return 0;
    do {
        pkObj = pkObj->GetParent();
        if (!pkObj)
            return 0;
    } while (!pkObj->GetCollisionObject());
    return static_cast<NiNode *>(pkObj);
}

void NiCollisionData::CreateOBB(int) {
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

void NiCollisionData::DestroyWorldNormals() {
    NiPoint3 *worldNormal = m_pkWorldNormal;
    MemoryManager::Instance().Deallocate(worldNormal);
    m_pkWorldNormal = 0;
    m_bWorldNormalsNeedUpdate = false;
}

void NiCollisionData::Convert(unsigned int uiVersion, void *pkData) {
    if (uiVersion < 0xA000106) {
        switch (m_ePropagationMode) {
        case PROPAGATIONMODE_POS:
            m_ePropagationMode = PROPAGATE_ALWAYS;
            break;
        case PROPAGATE_NEVER:
            m_ePropagationMode = PROPAGATE_ALWAYS;
            m_eCollisionMode = m_pkModelABV ? USE_ABV : USE_OBB;
            break;
        case PROPAGATE_ALWAYS:
            m_ePropagationMode = PROPAGATE_ON_SUCCESS;
            m_eCollisionMode = m_pkModelABV ? USE_ABV : USE_OBB;
            break;
        case PROPAGATE_ON_FAILURE:
            m_ePropagationMode = PROPAGATE_NEVER;
            break;
        case PROPAGATE_ON_SUCCESS:
            m_ePropagationMode = PROPAGATE_NEVER;
            m_eCollisionMode = m_pkModelABV ? USE_ABV : USE_OBB;
            break;
        }
    }
}

bool NiCollisionData::GetWorldTriangle(unsigned short, NiPoint3 *&, NiPoint3 *&, NiPoint3 *&) {
    return false;
}

void NiCollisionData::CopyMembers(NiCollisionData *pkDest, NiCloningProcess &kCloning) {
    NiCollisionObject::CopyMembers(pkDest, kCloning);
    pkDest->m_ePropagationMode = m_ePropagationMode;
    pkDest->m_eCollisionMode = m_eCollisionMode;
    if (m_pkModelABV)
        pkDest->SetModelSpaceABV(m_pkModelABV->Clone());
    if (m_pkOBBRoot) {
        if (!pkDest->m_pkWorldVertex) {
            BSASSERT(453, false, "unused");
            BSASSERT(458, false, "unused");
        }
        BSASSERT(175, false, "unused");
    }
}

namespace CreateNS_NiCollisionData {

NiObject *Create() {
    return NiCollisionData::CreateObject();
}

}  // namespace CreateNS_NiCollisionData

NiObject *NiCollisionData::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_SYSTEM, false, __FILE__, __LINE__);
    return new NiCollisionData;
}

void NiCollisionData::LinkObject(NiStream &kStream) {
    NiCollisionObject::LinkObject(kStream);
}

bool NiCollisionData::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiCollisionObject::RegisterStreamables(kStream);
    return bResult != false;
}

void NiCollisionData::SetPrecacheAttributes(NiAVObject *, NiCollisionData::CollisionMode) {
}
