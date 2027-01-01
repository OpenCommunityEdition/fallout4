#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/gameplay/genericstack.h"

namespace BSScript {

IStackCallbackFunctor::~IStackCallbackFunctor() {}

bool IStackCallbackFunctor::CanSave() const {
    return false;
}

IProfilePolicy::~IProfilePolicy() {}

Stack::Stack(IMemoryPagePolicy &arkPagePolicy, IProfilePolicy *apProfilePolicy, unsigned int auiStackID, Stack::StackType aeStackType,
             const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &akCallback,
             const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &akObjToUnbind) : rkPolicy(arkPagePolicy),
             pProfilePolicy(apProfilePolicy), uiFrames(0), pTop(0), eState(STATE_RUNNING), eFreezeState(FREEZE_UNFROZEN),
             uiStackID(auiStackID), eStackType(aeStackType), kCallback(akCallback), kObjToUnbind(akObjToUnbind) {}

void Stack::DumpDebugInfo(ErrorLogger &arkErrorLogger) const {
    DumpBaseDebugInfo(arkErrorLogger);
    for (StackFrame *pTop2 = pTop; pTop2; pTop2 = pTop2->QPreviousFrame())
        DumpFrameDebugInfo(*pTop2, "\t\t", arkErrorLogger, true);
}

unsigned int Stack::CalculateStackFrameSizeInBytes(unsigned int auiFrameSize) const {
    return static_cast<unsigned __int64>(auiFrameSize) + 4 << 4;
}

}  // namespace BSScript
