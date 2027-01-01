#include <string.h>
#include "bscore/bscoremath.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"

namespace { extern bool bActive; }

SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);

namespace {

void ReleaseRead(BSTAtomicValue<volatile unsigned int> &aCtrl) { aCtrl.Decrement(); }

void ReleaseWrite(BSTAtomicValue<volatile unsigned int> &aCtrl) {
    _mm_mfence();
    aCtrl.AtomicSet(0);
}

}  // namespace

BSMaterialManager::BSMaterialManager() : ppTable(new BSShaderMaterial *[8192]), TableSize(8192), Active(0), MaxActive(5461),
    UniqueCounter(0), Ctrl(0) {
    BSmemset(ppTable, 0, static_cast<unsigned __int64>(TableSize) * 8);
    bActive = true;
}
