#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

void BSSaveGameAVObject(BGSSaveGameBuffer *, const NiAVObject *, bool, bool, unsigned int);

void BSSaveGameAVObject(BGSSaveGameBuffer *apSaveGameBuffer, const NiAVObject &arObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal,
                        unsigned int aiUnusuedMetaDataArg) {
    BSSaveGameAVObject(apSaveGameBuffer, &arObject, aIgnoreDecal, aIgnoreSkinnedDecal, aiUnusuedMetaDataArg);
}
