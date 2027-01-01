#include "bscore/memorymanager.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

BSMultiBound::BSMultiBound() {
    spShape = 0;
    uiBoundFrameCount = 0;
    spShape = 0;
}

BSMultiBound::~BSMultiBound() {
    spShape = 0;
}

NiObject *BSMultiBound::CreateClone(NiCloningProcess &arCloneData) {
    BSMultiBound *pobj = new BSMultiBound;
    NiObject::CopyMembers(pobj, arCloneData);
    pobj->SetShape(static_cast<BSMultiBoundShape *>(spShape->CreateClone(arCloneData)));
    return pobj;
}

void BSMultiBound::CopyMembers(BSMultiBound *pDest, NiCloningProcess &arCloneData) {
    NiObject::CopyMembers(pDest, arCloneData);
    NiObject *pCreateClone = spShape->CreateClone(arCloneData);
    pDest->spShape = static_cast<BSMultiBoundShape *>(pCreateClone);
}

void BSMultiBound::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
    arStream.ReadLinkID();
}

void BSMultiBound::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
    NiObject *pObjectFromLinkID = arStream.GetObjectFromLinkID();
    spShape = static_cast<BSMultiBoundShape *>(pObjectFromLinkID);
}

bool BSMultiBound::RegisterStreamables(NiStream &arStream) {
    if (!NiObject::RegisterStreamables(arStream))
        return false;
    spShape->RegisterStreamables(arStream);
    return true;
}

void BSMultiBound::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    arStream.SaveLinkID(spShape);
}

bool BSMultiBound::IsEqual(NiObject *apObject) {
    NiObject::IsEqual(apObject);
    return spShape == static_cast<BSMultiBound *>(apObject)->spShape &&
        uiBoundFrameCount == static_cast<BSMultiBound *>(apObject)->uiBoundFrameCount;
}

NiObject *BSMultiBound::CreateObject() {
    return new BSMultiBound;
}

namespace CreateNS_BSMultiBound {

NiObject *Create() {
    return BSMultiBound::CreateObject();
}

}  // namespace CreateNS_BSMultiBound

#ifdef BETAVERSION
void BSMultiBound::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    NiObject::GetViewerStrings(apStrings);
}
#endif

bool BSMultiBound::GetPointWithin(const NiPoint3 &aPoint) const {
    if (spShape)
        return spShape->GetPointWithin(aPoint);
    return false;
}
