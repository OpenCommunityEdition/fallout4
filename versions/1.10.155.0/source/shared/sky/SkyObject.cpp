#include "gamebryo/corelibs/nimain/ninode.h"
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
