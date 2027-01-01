#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

NiImplementRTTI(bhkWorldObject, bhkRefObject);

bhkWorldObject::~bhkWorldObject() {
    Kill();
    --iCount;
}

void bhkWorldObject::SetAVObject(NiAVObject *apObject, unsigned int aiKey) {
    SetAVObject(static_cast<hkpWorldObject *>(phkObject), apObject, aiKey);
}

NiAVObject *bhkWorldObject::GetAVObject(unsigned int aiKey) {
    return GetAVObject(static_cast<hkpWorldObject *>(phkObject), aiKey);
}

void bhkWorldObject::SetUnderwater(bool abValue) {
    if (!abValue) {
        if (uiUnderwaterCount != 0)
            --uiUnderwaterCount;
    } else {
        ++uiUnderwaterCount;
    }
}

bool bhkWorldObject::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkWorldObjectCinfo &cinfo = static_cast<hkWorldObjectCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
