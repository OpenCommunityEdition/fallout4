#include "bshavokmigration/bhkentity.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiImplementRTTI(bhkEntity, bhkWorldObject);

bhkEntity::~bhkEntity() {
    Kill();
    --iCount;
}

void bhkEntity::LoadBinary(NiStream &arStream) {
    bhkWorldObject::LoadBinary(arStream);
}

void bhkEntity::SaveBinary(NiStream &arStream) {
    bhkWorldObject::SaveBinary(arStream);
}

void hkEntityCinfo::WriteCInfo(NiStream &arStream) const {
    hkWorldObjectCinfo::WriteCInfo(arStream);
    unsigned char ctmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), m_collisionResponse);
    NiStreamSaveBinary(arStream.Ostr(), ctmp);
    NiStreamSaveBinary(arStream.Ostr(), m_processContactCallbackDelay);
}

bool bhkEntity::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkEntityCinfo &cinfo = static_cast<hkEntityCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
