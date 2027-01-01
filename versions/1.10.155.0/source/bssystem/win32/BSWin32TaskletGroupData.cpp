#include <windows.h>
#include "bscore/bssemaphore.h"
#include "bssystem/bstaskletgroupdata.h"
#include "bssystem/win32/bswin32taskletgroupdata.h"

BSWin32TaskletGroupData::BSWin32TaskletGroupData() : CompletionSemaphore(0, 1), bAttached(false), bAllowTaskAttach(false),
    bCancelled(false), uiPriority(0), uiAttached(0), uiCompleted(0) {
}
