#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhknicollisionobject.h"
#include "bshavokmigration/bhkpcollisionobject.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

#undef BS_FILE
#define BS_FILE "bhkPCollisionObject.cpp"

NiImplementRTTI(bhkPCollisionObject, bhkNiCollisionObject);

bool bhkPCollisionObject::QKeyframe() {
    return true;
}

void bhkPCollisionObject::CopyMembers(bhkPCollisionObject *apDest, NiCloningProcess &arCloneData) {
    bhkNiCollisionObject::CopyMembers(apDest, arCloneData);
}

void bhkPCollisionObject::LoadBinary(NiStream &arStream) {
    bhkNiCollisionObject::LoadBinary(arStream);
}

void bhkPCollisionObject::LinkObject(NiStream &arStream) {
    bhkNiCollisionObject::LinkObject(arStream);
}

bool bhkPCollisionObject::RegisterStreamables(NiStream &arStream) {
    return bhkNiCollisionObject::RegisterStreamables(arStream);
}

void bhkPCollisionObject::SaveBinary(NiStream &arStream) {
    bhkNiCollisionObject::SaveBinary(arStream);
}

NiObject *bhkPCollisionObject::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_COLLISION, true, BS_FILE, 97);
    return new bhkPCollisionObject;
}

namespace CreateNS_bhkPCollisionObject {

NiObject *Create() {
    return bhkPCollisionObject::CreateObject();
}

}  // namespace CreateNS_bhkPCollisionObject

void bhkPCollisionObject::SetMotionType(hkpMotion::MotionType aeMotionType, bhkWorldObject *apWorldObject, bool abValue) {}

void bhkPCollisionObject::ClearVelocities() {}
