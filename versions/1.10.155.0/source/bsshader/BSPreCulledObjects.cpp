#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bspreculledobjects.h"

namespace BSPreCulledObjects { extern BSTArray<unsigned int> PreCulledIDA; }
namespace BSPreCulledObjects { extern SettingT<INISettingCollection> bUsePreCulledObjects; }
namespace BSPreCulledObjects { void ClearPreCulledData(bool); }
namespace BSPreCulledObjects { extern BSTArray<unsigned int, BSTArrayHeapAllocator> PreCulledIDA; }
namespace BSPreCulledObjects { extern BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> *pPreCulledDynamicObjectsA; }
namespace BSPreCulledObjects { extern BSTArray<unsigned int, BSTArrayHeapAllocator> PreCulledShadowIDA; }
namespace BSPreCulledObjects { extern BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> *pPreCulledDynamicShadowObjectsA; }
namespace BSPreCulledObjects { extern BSTArray<unsigned int, BSTArrayHeapAllocator> PreCulledRainIDA; }
namespace BSPreCulledObjects { extern BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> *pPreCulledDynamicRainObjectsA; }
namespace BSPreCulledObjects { extern bool bWantEnabled; }
namespace BSPreCulledObjects { extern bool bTempDisabled; }
namespace BSPreCulledObjects { void TriggerAllVisibilityCallbacks(); }

namespace BSPreCulledObjects {

SettingT<INISettingCollection> bUsePreCulledObjects("bUsePreCulledObjects:Display", true);
BSSpinLock IDMapLock;
BSSpinLock CallbackMapsLock;

bool QEnabled() {
    return bWantEnabled && bUsePreCulledObjects.Bool() && !bTempDisabled;
}

bool QWantEnabled() {
    return bWantEnabled;
}

void SetWantEnabled(bool abWantEnable) {
    bWantEnabled = abWantEnable;
    if (!abWantEnable || !bUsePreCulledObjects.Bool() || bTempDisabled)
        TriggerAllVisibilityCallbacks();
}

bool QTempDisabled() {
    return bTempDisabled;
}

void SetTempDisabled(bool abDisable, bool abTriggerCallbacks) {
    bTempDisabled = abDisable;
    if (bWantEnabled && bUsePreCulledObjects.Bool()) {
        if (abDisable && abTriggerCallbacks)
            TriggerAllVisibilityCallbacks();
    } else if (abTriggerCallbacks)
        TriggerAllVisibilityCallbacks();
}

void EndFrame() {
    ClearPreCulledData(false);
}

void AddPreCulledID(unsigned int auiID) {
    if (bUsePreCulledObjects.uValue.b)
        PreCulledIDA.Add(auiID);
}

BSTArray<unsigned int, BSTArrayHeapAllocator> &QPreCulledIDs() {
    return PreCulledIDA;
}

BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> *QPreCulledObjects() {
    return pPreCulledDynamicObjectsA;
}

BSTArray<unsigned int, BSTArrayHeapAllocator> &QPreCulledShadowIDs() {
    return PreCulledShadowIDA;
}

BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> *QPreCulledShadowObjects() {
    return pPreCulledDynamicShadowObjectsA;
}

BSTArray<unsigned int, BSTArrayHeapAllocator> &QPreCulledRainIDs() {
    return PreCulledRainIDA;
}

BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> *QPreCulledRainObjects() {
    return pPreCulledDynamicRainObjectsA;
}

}  // namespace BSPreCulledObjects
