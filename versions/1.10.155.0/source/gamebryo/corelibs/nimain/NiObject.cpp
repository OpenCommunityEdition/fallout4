#include <intrin.h>
#include <string.h>
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nimainsdm.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobject.local.h"
#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

NiMainSDM NiMainSDMObject;
const NiRTTI NiObject::ms_RTTI("NiObject", 0);

NiObject::NiObject() {
}

#ifdef BETAVERSION
void NiObject::AddViewerStrings(NiTPrimitiveArray<const char *> *apTPrimitiveArray) {}
#endif

unsigned int NiObject::GetBlockAllocationSize() const {
    return 0;
}

NiObjectGroup *NiObject::GetGroup() const {
    return 0;
}

void NiObject::SetGroup(NiObjectGroup *) {
}

NiControllerManager *NiObject::IsNiControllerManager() {
    return 0;
}

NiObject *NiObject::Clone() {
    NiCloningProcess kCloning;
    NiObject *pClone = CreateClone(kCloning);
    ProcessClone(kCloning);
    return pClone;
}

NiObject *NiObject::Clone(NiCloningProcess &kCloning) {
    NiObject *pClone = CreateClone(kCloning);
    ProcessClone(kCloning);
    return pClone;
}

NiObject *NiObject::CreateClone(NiCloningProcess &) {
    return this;
}

namespace {

void DeepCopyStream::SaveHeader() {
    unsigned int uiSize = m_kObjects.GetSize();
    NiStreamSaveBinary(*this, uiSize);
}

bool DeepCopyStream::LoadHeader() {
    int iValue;
    NiStreamLoadBinary(*this, iValue);
    m_kObjects.SetSize(iValue);
    return true;
}

}  // namespace

void NiObject::LoadBinary(NiStream &) {
}

void NiObject::LinkObject(NiStream &) {
}

void NiObject::PostLinkObject(NiStream &) {
}

bool NiObject::RegisterStreamables(NiStream &stream) {
    return stream.RegisterSaveObject(this);
}

void NiObject::SaveBinary(NiStream &) {
}

bool NiObject::StreamCanSkip() {
    return false;
}

const NiRTTI *NiObject::GetStreamableRTTI() const {
    return const_cast<NiObject *>(this)->GetRTTI();
}

bool NiObject::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    const char *otherName = pObject->GetRTTI()->GetName();
    if (strcmp(GetRTTI()->GetName(), otherName))
        return false;
    return true;
}
