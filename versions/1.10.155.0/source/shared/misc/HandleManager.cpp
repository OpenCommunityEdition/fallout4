#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void HandleManager::KillSDM() {
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::KillSDM();
}

void HandleManager::WarnForUndestroyedHandles() {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(HandleManagerLock);
    BSPointerHandleManager<BSUntypedPointerHandle<> >::Entry *handleEntry = HandleEntries;
    for (int i = 0; i < 0x200000; ++i) {
        if (handleEntry->IsInUse()) {
            BSHandleRefObject *object = handleEntry->spPointer;
            if (object) {
                TESObjectREFR *result = static_cast<TESObjectREFR *>(object);
                if (result)
                    result->GetFormEditorID();
            }
        }
        ++handleEntry;
    }
}
