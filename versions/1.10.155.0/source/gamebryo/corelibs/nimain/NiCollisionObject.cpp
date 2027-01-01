#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

NiCollisionObject::NiCollisionObject() : m_pkSceneObject(0) {}

NiCollisionObject::~NiCollisionObject() {}

#ifdef BETAVERSION
void NiCollisionObject::GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings) {
    NiObject::GetViewerStrings(pkStrings);
    AddViewerStrings(pkStrings);
}
#endif

void NiCollisionObject::CopyMembers(NiCollisionObject *pDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pDest, kCloning);
}

void NiCollisionObject::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    kStream.ReadLinkID();
}

void NiCollisionObject::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
    m_pkSceneObject = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiCollisionObject::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    if (m_pkSceneObject)
        m_pkSceneObject->RegisterStreamables(kStream);
    return true;
}

void NiCollisionObject::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkSceneObject);
}

bool NiCollisionObject::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if ((m_pkSceneObject && !pkObject) || (!m_pkSceneObject && pkObject))
        return false;
    return true;
}
