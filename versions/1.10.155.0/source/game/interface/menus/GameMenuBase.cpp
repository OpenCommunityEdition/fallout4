#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menus/gamemenubase.h"

SettingT<INISettingCollection> bShowShaderQuads("bShowShaderQuads:Interface", false);

bool GameMenuBase::CacheShaderFXQuadsForRenderer_Impl() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> quadLock(CachedQuadsLock);
    CachedColorFXInfosA.Clear();
    CachedBackgroundFXInfosA.Clear();
    AppendShaderFXInfos(CachedColorFXInfosA, CachedBackgroundFXInfosA);
    return CachedColorFXInfosA.QSize() || CachedBackgroundFXInfosA.QSize();
}
