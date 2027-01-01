#include "bscore/bsthread.h"
#include "bsvm/bsvm.h"

namespace BSVM {

char VMBase::GetTerminalChar(unsigned int auiCol, unsigned int auiRow) const {
    if (auiCol < Cols && auiRow < Rows) {
        char *pTerminalMem = TerminalMem();
        if (pTerminalMem)
            return pTerminalMem[auiRow * Cols + auiCol];
        return 0;
    }
    return 0;
}

void VMBase::SetTerminalChar(unsigned int auiCol, unsigned int auiRow, char aChar) const {
    if (auiCol < Cols && auiRow < Rows) {
        char *pTerminalMem = TerminalMem();
        if (pTerminalMem)
            pTerminalMem[auiRow * Cols + auiCol] = aChar;
    }
}

void VMBase::Start(void (*apFunc)(const char *), BSThread::StackSize aeStackSize, int aiPriority) {
    bShutDown = false;
    pOutputFunc = apFunc;
    Initialize(aeStackSize, ThreadName.QString());
    SetThreadPriority(aiPriority);
}

bool VMBase::HasTerminal() {
    return false;
}

const char *VMBase::GetPath() const {
    return "";
}

}  // namespace BSVM
