#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkcollisionobject.h"
#include "bshavokmigration/bhknicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkCollisionObject.cpp"

NiImplementRTTI(bhkCollisionObject, bhkNiCollisionObject);

void bhkCollisionObject::CopyMembers(bhkCollisionObject *apDest, NiCloningProcess &arCloneData) {
    bhkNiCollisionObject::CopyMembers(apDest, arCloneData);
}

void bhkCollisionObject::LoadBinary(NiStream &arStream) {
    bhkNiCollisionObject::LoadBinary(arStream);
}

void bhkCollisionObject::LinkObject(NiStream &arStream) {
    bhkNiCollisionObject::LinkObject(arStream);
}

bool bhkCollisionObject::RegisterStreamables(NiStream &arStream) {
    return bhkNiCollisionObject::RegisterStreamables(arStream);
}

void bhkCollisionObject::SaveBinary(NiStream &arStream) {
    bhkNiCollisionObject::SaveBinary(arStream);
}

NiObject *bhkCollisionObject::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_COLLISION, true, BS_FILE, 109);
    return new bhkCollisionObject;
}

namespace CreateNS_bhkCollisionObject {

NiObject *Create() {
    return bhkCollisionObject::CreateObject();
}

}  // namespace CreateNS_bhkCollisionObject
