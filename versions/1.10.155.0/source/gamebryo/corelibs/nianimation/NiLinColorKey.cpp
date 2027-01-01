#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinColorKeyautoloaderresult;
extern bool bRegistered;

NiLinColorKeyautoloader::NiLinColorKeyautoloader() {
    NiLinColorKeyautoloaderresult = NiLinColorKey::RegisterLoader();
}

int NiLinColorKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[19] = CreateFromStream;
    ms_keysizes[19] = 20;
    ms_saves[19] = SaveToStream;
    ms_curves[19] = 0;
    ms_copies[19] = Copy;
    ms_interpd1s[19] = 0;
    ms_arrays[19] = CreateArray;
    ms_interpd2s[19] = 0;
    ms_deletes[19] = DeleteArray;
    ms_fillderived[19] = 0;
    ms_interps[19] = Interpolate;
    ms_equals[19] = Equal;
    ms_inserts[19] = Insert;
    return 1;
}

void NiLinColorKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}
