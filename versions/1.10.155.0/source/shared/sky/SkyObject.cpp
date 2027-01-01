#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/sky.h"
#include "shared/sky/skyobject.h"

SkyObject::SkyObject() {
    spRoot = 0;
}

SkyObject::~SkyObject() {
    spRoot = 0;
}

NiNode *SkyObject::GetRoot() const {
    return spRoot;
}

void SkyObject::Update(Sky *apSky, float afValue) {}

void SkyObject::SetDisplayObject(bool bDisplay) {
    NiNode *inner = spRoot;
    if (bDisplay)
        inner->SetFlags(inner->QFlags() | 0x20);
    else
        inner->SetFlags(inner->QFlags() & ~0x20);
}
