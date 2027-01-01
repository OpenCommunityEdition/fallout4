#include "game/ai/actorpackagedata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/package.h"

ActorPackageData::~ActorPackageData() {}

ActorPackageLoadFormBuffer::ActorPackageLoadFormBuffer(BGSLoadFormBuffer *apBuffer) : pBuffer(apBuffer), pPackage(0) {}

ActorPackageLoadFormBuffer::ActorPackageLoadFormBuffer(BGSLoadFormBuffer *apBuffer, TESPackage *apPackage) : pBuffer(apBuffer),
                                                       pPackage(apPackage) {}
