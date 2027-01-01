#include "bsscript/bsscriptstack.h"
#include "shared/tesforms/gameplay/genericstack.h"

namespace BSScript {

bool IStackCallbackFunctor::CanSave() const {
    return false;
}

void Stack::DumpDebugInfo(ErrorLogger &arkErrorLogger) const {
    DumpBaseDebugInfo(arkErrorLogger);
    for (StackFrame *pTop2 = pTop; pTop2; pTop2 = pTop2->QPreviousFrame())
        DumpFrameDebugInfo(*pTop2, "\t\t", arkErrorLogger, true);
}

}  // namespace BSScript
