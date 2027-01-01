#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/common/base/object/hkreferencedobject.h"

#undef BS_FILE
#define BS_FILE "bhkRefObject.cpp"

NiImplementRTTI(bhkRefObject, bhkSerializable);

bhkRefObject::bhkRefObject() :
    phkObject(0) {
}

bhkRefObject::~bhkRefObject() {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, BS_FILE, 111);
    if (phkObject)
        phkObject->removeReference();
}

void bhkRefObject::SethkObjectNoRemove(hkReferencedObject *aphkObject) {
    if (phkObject != aphkObject) {
        Link(false);
        phkObject = aphkObject;
        Link(true);
    }
}

void bhkRefObject::Link(bool abAttach) {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, BS_FILE, 111);
    if (phkObject) {
        if (abAttach)
            phkObject->addReference();
        else
            phkObject->removeReference();
    }
}

void bhkRefObject::Kill() {
    if (phkObject)
        SethkObject(0);
    KillCinfo(true);
}
