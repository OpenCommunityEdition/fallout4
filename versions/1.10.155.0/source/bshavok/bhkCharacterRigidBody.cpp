#include "bscore/bsspinlock.h"

namespace { extern BSSpinLock CloneCrit; }

namespace {

void CloneCritUnlock() {
    CloneCrit.Unlock();
}

}  // namespace
