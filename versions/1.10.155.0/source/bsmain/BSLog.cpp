#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bslog.local.h"

namespace {

void LogWriteThread::SignalWork() {
    HaveWork.Signal();
}

}  // namespace
