#include "bshavokmigration/bhkblendcollisionobject.h"
#include "bshavokmigration/bhkcollisionobject.h"
#include "bshavokmigration/bhknicollisionobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

NiImplementRTTI(bhkBlendCollisionObject, bhkCollisionObject);

bhkBlendCollisionObject::bhkBlendCollisionObject() {
    ++iCount;
    fHeirGain = 0.0f;
    pStoredWorld = 0;
    iForceAddCount = 0;
    fVelGain = 1.0f;
    ePrevType = hkpMotion::MOTION_MAX_ID;
    m_uFlags.SetBit(false, 256);
}

bhkBlendCollisionObject::~bhkBlendCollisionObject() {
    --iCount;
}

void bhkBlendCollisionObject::CopyMembers(bhkBlendCollisionObject *apDest, NiCloningProcess &arCloneData) {
    bhkCollisionObject::CopyMembers(apDest, arCloneData);
    apDest->fVelGain = fVelGain;
    apDest->fHeirGain = fHeirGain;
    apDest->pStoredWorld = pStoredWorld;
}

void bhkBlendCollisionObject::LoadBinary(NiStream &arStream) {
    bhkCollisionObject::LoadBinary(arStream);
    NiStreamLoadBinary(arStream.Istr(), fHeirGain);
    NiStreamLoadBinary(arStream.Istr(), fVelGain);
}

bool bhkBlendCollisionObject::RegisterStreamables(NiStream &arStream) {
    return bhkCollisionObject::RegisterStreamables(arStream);
}

void bhkBlendCollisionObject::SaveBinary(NiStream &arStream) {
    bhkCollisionObject::SaveBinary(arStream);
    NiStreamSaveBinary(arStream.Ostr(), fHeirGain);
    NiStreamSaveBinary(arStream.Ostr(), fVelGain);
}

namespace CreateNS_bhkBlendCollisionObject {

NiObject *Create() {
    return bhkBlendCollisionObject::CreateObject();
}

}  // namespace CreateNS_bhkBlendCollisionObject

void bhkBlendCollisionObject::Init() {
    fVelGain = 1.0f;
    ePrevType = hkpMotion::MOTION_MAX_ID;
    fHeirGain = 0.0f;
    pStoredWorld = 0;
    iForceAddCount = 0;
    m_uFlags.SetBit(false, 256);
}

bhkBlendCollisionObject *bhkBlendCollisionObject::GetFirstCollisionObject(NiNode *apBip) {
    if (apBip)
        return GetbhkBlendCollisionObject(apBip);
    return 0;
}
