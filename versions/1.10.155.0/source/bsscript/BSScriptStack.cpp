#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/gameplay/genericstack.h"

#undef BS_FILE
#define BS_FILE "BSScriptStack.cpp"

namespace BSScript { namespace {

BSFixedString sEmptyStackTraceC("<empty stack>");
BSFixedString sSaveFilenameC("<savegame>");

const char *StackStateToString(BSScript::Stack::State aeState) {
    const char *sretVal = "<invalid stack state>";
    switch (aeState) {
    case BSScript::Stack::STATE_RUNNING:
        sretVal = "Running";
        break;
    case BSScript::Stack::STATE_FINISHED:
        sretVal = "Finished";
        break;
    case BSScript::Stack::STATE_WAITING_ON_MEMORY:
        sretVal = "Waiting on memory";
        break;
    case BSScript::Stack::STATE_WAITING_ON_LATENT_FUNCTION:
        sretVal = "Waiting on latent function";
        break;
    case BSScript::Stack::STATE_WAITING_ON_OTHER_STACK_FOR_CALL:
        sretVal = "Waiting on other stack for call";
        break;
    case BSScript::Stack::STATE_WAITING_ON_OTHER_STACK_FOR_RETURN:
        sretVal = "Waiting on other stack for return";
        break;
    case BSScript::Stack::STATE_WAITING_ON_OTHER_STACK_FOR_RETURN_NO_POP:
        sretVal = "Waiting on other stack for return - no pop";
        break;
    case BSScript::Stack::STATE_RETRY_RETURN_NO_POP:
        sretVal = "Retry return - no pop";
        break;
    case BSScript::Stack::STATE_RETRY_CALL:
        sretVal = "Retry call";
        break;
    }
    return sretVal;
}

}}  // namespace BSScript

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
             uiStackID(auiStackID), eStackType(aeStackType), kCallback(akCallback), kObjToUnbind(akObjToUnbind) {
    BSASSERT(690, rkPolicy.MaximumPageSize() >= 64, "VM memory policy cannot allocate enough memory to store a stack frame class");
}

}  // namespace BSScript

void BSScript::Stack::SetState(BSScript::Stack::State aeState, BSScript::IVMObjectBindInterface &akVMBindInterface) {
    eState = aeState;
    if (aeState == STATE_FINISHED) {
        if (kCallback.GetPtr()) {
            (*kCallback)(kReturnValue);
            kCallback = 0;
        }
        if (kObjToUnbind.GetPtr()) {
            akVMBindInterface.UnbindObject(kObjToUnbind);
            kObjToUnbind = 0;
        }
    }
}

namespace BSScript {

void Stack::DumpDebugInfo(ErrorLogger &arkErrorLogger) const {
    DumpBaseDebugInfo(arkErrorLogger);
    for (StackFrame *pTop2 = pTop; pTop2; pTop2 = pTop2->QPreviousFrame())
        DumpFrameDebugInfo(*pTop2, "\t\t", arkErrorLogger, true);
}

unsigned int Stack::CalculateStackFrameSizeInBytes(unsigned int auiFrameSize) const {
    return static_cast<unsigned __int64>(auiFrameSize) + 4 << 4;
}

}  // namespace BSScript
