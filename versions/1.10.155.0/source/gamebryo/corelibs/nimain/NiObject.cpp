#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

unsigned int NiObject::GetBlockAllocationSize() const {
    return 0;
}

NiObjectGroup * NiObject::GetGroup() const {
    return 0;
}

void NiObject::SetGroup(NiObjectGroup *__formal) {
}

NiControllerManager * NiObject::IsNiControllerManager() {
    return 0;
}

NiObject * NiObject::CreateClone(NiCloningProcess &__formal) {
    return this;
}

void NiObject::LoadBinary(NiStream &__formal) {
}

void NiObject::LinkObject(NiStream &__formal) {
}

void NiObject::PostLinkObject(NiStream &__formal) {
}

void NiObject::SaveBinary(NiStream &__formal) {
}

bool NiObject::StreamCanSkip() {
    return false;
}

const NiRTTI * NiObject::GetStreamableRTTI() const {
    return const_cast<NiObject *>(this)->GetRTTI();
}
