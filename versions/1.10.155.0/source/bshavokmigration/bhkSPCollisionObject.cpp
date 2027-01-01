#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkpcollisionobject.h"
#include "bshavokmigration/bhkspcollisionobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkSPCollisionObject.cpp"

NiImplementRTTI(bhkSPCollisionObject, bhkPCollisionObject);

void bhkSPCollisionObject::CopyMembers(bhkSPCollisionObject *apDest, NiCloningProcess &arCloneData) {
    bhkPCollisionObject::CopyMembers(apDest, arCloneData);
}

void bhkSPCollisionObject::LoadBinary(NiStream &arStream) {
    bhkPCollisionObject::LoadBinary(arStream);
}

void bhkSPCollisionObject::LinkObject(NiStream &arStream) {
    bhkPCollisionObject::LinkObject(arStream);
}

bool bhkSPCollisionObject::RegisterStreamables(NiStream &arStream) {
    return bhkPCollisionObject::RegisterStreamables(arStream);
}

void bhkSPCollisionObject::SaveBinary(NiStream &arStream) {
    bhkPCollisionObject::SaveBinary(arStream);
}

NiObject *bhkSPCollisionObject::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_COLLISION, true, BS_FILE, 90);
    return new bhkSPCollisionObject;
}

namespace CreateNS_bhkSPCollisionObject {

NiObject *Create() {
    return bhkSPCollisionObject::CreateObject();
}

}  // namespace CreateNS_bhkSPCollisionObject
