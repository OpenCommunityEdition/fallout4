#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bsmain/bslog.h"
#include "bsmain/bslog.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"

namespace {

void LogWriteThread::SignalWork() {
    HaveWork.Signal();
}

template <int N> void CleanPath(char (&apString)[N]) {
    for (char &rch : apString) {
        if (rch == 0)
            break;
        if (rch == '/')
            rch = '\\';
    }
}
template void CleanPath<260>(char (&apString)[260]);

}  // namespace

BSLog::~BSLog() {
    if (pBuffer)
        BSTSingletonImplicit<LogWriteThread>::QInstance().RemoveLog(this);
    WriteEntry("Log closed\n", true);
    char *pcString = pBuffer;
    delete[] pcString;
    pBuffer = 0;
    pWritePos = 0;
    pReadPos = 0;
}
