#pragma once
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerAutoPtr;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class AutoMultiDispatchCallback; class ErrorLogger; class IFunction; class IProfilePolicy; class IStackCallbackFunctor; class IStackCallbackSaveInterface; class IVMSaveLoadInterface; class IVirtualMachine; class MemoryPage; class Object; class ObjectTypeInfo; class Stack; class StackFrame; class Variable; struct IMemoryPagePolicy; struct IVMObjectBindInterface; }
namespace BSScript { namespace Internal { class CodeTasklet; class IFuncCallQuery; }}

namespace BSScript {

class IStackCallbackFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IStackCallbackFunctor() {}
    virtual void CallQueued() = 0;
    virtual void CallCanceled() = 0;
    virtual void StartMultiDispatch() = 0;
    virtual void EndMultiDispatch() = 0;
    virtual void operator()(Variable) = 0;
    virtual bool CanSave() const;
};

class AutoMultiDispatchCallback {
    AutoMultiDispatchCallback(const AutoMultiDispatchCallback &aspCallback);
public:
    AutoMultiDispatchCallback(const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &aspCallback) : spCallback(aspCallback) {
            if (spCallback)
                spCallback->StartMultiDispatch();
    }
    ~AutoMultiDispatchCallback() {
        if (spCallback)
            spCallback->EndMultiDispatch();
    }
private:
    AutoMultiDispatchCallback &operator=(const AutoMultiDispatchCallback &);
    BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> spCallback;
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy() {}
    virtual void StackFramePushQueued(unsigned int, unsigned int, const BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void StackFramePushed(unsigned int, unsigned int, const Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &) = 0;
    virtual void StackFramePopQueued(unsigned int, unsigned int, const Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &) = 0;
    virtual void StackFramePopped(unsigned int, unsigned int, const Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &) = 0;
};

class StackFrame {
public:
    Stack &QParentStack() { return rkParent; }
    const Stack &QParentStack() const { return rkParent; }
    StackFrame *QPreviousFrame() { return pPreviousFrame; }
    const StackFrame *QPreviousFrame() const { return pPreviousFrame; }
    void QOwningFunction(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunc) const { apFunc = pOwningFunction; }
    void QOwningObjectType(BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apObjType) const {
        apObjType = pOwningObjectType;
    }
    unsigned int QInstructionPointer() const { return uiIP; }
    void SetInstructionPointer(unsigned int auiNewIP) { uiIP = auiNewIP; }
    Variable &QSelf() { return kSelf; }
    const Variable &QSelf() const { return kSelf; }
    unsigned int QElementCount() const { return uiSize; }
    bool QInstructionsValid() const { return bInstructionsValid; }
    Variable &GetVariable(unsigned int auiVarIndex, unsigned int auiPageHint);
    const Variable &GetVariable(unsigned int auiVarIndex, unsigned int auiPageHint) const;
private:
    StackFrame(const StackFrame &);
    StackFrame(Stack &arkParent, unsigned int auiSize);
    StackFrame &operator=(const StackFrame &);
    void Clear();
    unsigned int QSizeInBytes() const { return static_cast<unsigned int>(sizeof(StackFrame) + uiSize * sizeof(Variable)); }
    bool InitFrame(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunc, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apObjType, const Variable &akSelf, const BSScrapArray<Variable> &akArguments);
    void PreSave(IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) const;
    bool SaveFrame(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM, unsigned int auiStackID, unsigned int auiFrameIndex) const;
    bool LoadFrame(const BSStorage &akStorage, IVMSaveLoadInterface &akSaveLoadInterface, IVirtualMachine &arkVM, const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &akParentStack, unsigned int auiFrameIndex, bool &arbDataValid);
    Stack &rkParent;
    StackFrame *pPreviousFrame;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class Stack : public BSIntrusiveRefCounted {
public:
    enum PushResult {
        PUSH_SUCCESS,
        PUSH_FAIL,
        PUSH_WAIT,
    };
    enum State {
        STATE_RUNNING,
        STATE_FINISHED,
        STATE_WAITING_ON_MEMORY,
        STATE_WAITING_ON_LATENT_FUNCTION,
        STATE_WAITING_ON_OTHER_STACK_FOR_CALL,
        STATE_WAITING_ON_OTHER_STACK_FOR_RETURN,
        STATE_WAITING_ON_OTHER_STACK_FOR_RETURN_NO_POP,
        STATE_RETRY_RETURN_NO_POP,
        STATE_RETRY_CALL,
        STATE_MAX,
    };
    enum FreezeState {
        FREEZE_UNFROZEN,
        FREEZE_FREEZING,
        FREEZE_FROZEN,
        FREEZE_MAX,
    };
    enum StackType {
        TYPE_NORMAL,
        TYPE_PROPERTY_INIT,
        TYPE_INIT_EVENT,
        TYPE_MAX,
    };
    struct MemoryPageData {
    private:
        MemoryPageData(const MemoryPageData &amRhs);
    public:
        MemoryPageData(MemoryPageData &&amRhs);
        MemoryPageData(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> &&ampPage, unsigned int auiAvailableMemory);
    private:
        MemoryPageData &operator=(const MemoryPageData &);
    public:
        MemoryPageData &operator=(MemoryPageData &&);
        ~MemoryPageData();
        BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> pPage;
        unsigned int uiAvailableMemoryInBytes;
    };
private:
    Stack(const Stack &);
public:
    Stack(IMemoryPagePolicy &arkPagePolicy, IProfilePolicy *apProfilePolicy, unsigned int auiStackID, StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &akObjToUnbind);
    ~Stack();
    unsigned int QSize() const { return uiFrames; }
    bool PopFrame();
    PushResult PushFrame(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunc, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apObjType, const Variable &akSelf, const BSScrapArray<Variable> &akArguments);
    const StackFrame *QTopFrame() const { return pTop; }
    StackFrame *QTopFrame() { return pTop; }
    State QState() const { return eState; }
    bool QIsInitStack() const { return eStackType == TYPE_PROPERTY_INIT || eStackType == TYPE_INIT_EVENT; }
    void SetState(State aeState, IVMObjectBindInterface &akVMBindInterface);
    FreezeState QFreezeState() const { return eFreezeState; }
    void SetFreezeState(FreezeState aeState) { eFreezeState = aeState; }
    Variable QReturnValue() const { return kReturnValue; }
    void SetReturnValue(const Variable &akReturn) { kReturnValue = akReturn; }
    unsigned int QStackID() const { return uiStackID; }
    void SetStackID(unsigned int auiNewStackID) { uiStackID = auiNewStackID; }
    StackType QStackType() const { return eStackType; }
    Internal::CodeTasklet *QOwningTasklet() const { return pOwningTasklet.GetPtr(); }
    unsigned int GetPageForFrame(const StackFrame *apFrame) const;
    const Variable &GetStackFrameVariable(const StackFrame *apFrame, unsigned int auiIndex, unsigned int auiPageHint) const;
    Variable &GetStackFrameVariable(const StackFrame *apFrame, unsigned int auiIndex, unsigned int auiPageHint);
    void ConvertToStackTrace(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arkStackTrace) const;
    void GetStackTraceFrame(unsigned int auiFrame, bool abWantFilename, BSFixedString &arsStackFrame) const;
    void GetNext(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &arkNext) const { arkNext = kNextStack; }
    void SetNext(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &akNextStack) { kNextStack = akNextStack; }
    void ClearNext() { kNextStack = 0; }
    void PreSave(IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) const;
    bool SaveStack(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM, const IStackCallbackSaveInterface &akStackCallbackSaveInterface) const;
    static bool SaveEmptyStack(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface, const IStackCallbackSaveInterface &akStackCallbackSaveInterface);
    bool LoadStack(const BSStorage &arkStorage, IVMSaveLoadInterface &akSaveLoadInterface, IVirtualMachine &arkVM, const IStackCallbackSaveInterface &akStackCallbackSaveInterface, bool &arbDataValid);
    void DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger &arkErrorLogger, bool abVerbose) const;
    void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> &akCallQuery, ErrorLogger &arkErrorLogger) const;
    void DumpDebugInfo(ErrorLogger &arkErrorLogger) const;
    void DumpVarsPointingAtObjToLog(const char *apLinePrefix, unsigned __int64 aObject, ErrorLogger &arLogger) const;
private:
    Stack &operator=(const Stack &);
    unsigned int CalculateStackFrameSizeInBytes(unsigned int auiFrameSize) const;
    void CalculateVariablePosition(const StackFrame *apFrame, unsigned int auiIndex, unsigned int &aruiPageIndex, unsigned int &aruiByteOffset) const;
    PushResult PushBlankFrame(unsigned int auiFrameSize, bool abForceAlloc);
    void DumpBaseDebugInfo(ErrorLogger &arkErrorLogger) const;
    void DumpFrameDebugInfo(const StackFrame &akFrame, const char *asPrefix, ErrorLogger &arkErrorLogger, bool abVerbose) const;
    void TranslateStackFrame(const StackFrame &akFrame, BSFixedString &arsTrace, bool abIncludeFilename) const;
    IMemoryPagePolicy &rkPolicy;
    IProfilePolicy *pProfilePolicy;
    BSTSmallArray<MemoryPageData, 3> kPages;
    unsigned int uiFrames;
    StackFrame *pTop;
    State eState;
    FreezeState eFreezeState;
    Variable kReturnValue;
    unsigned int uiStackID;
    StackType eStackType;
    BSTSmartPointer<Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> pOwningTasklet;
    BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> kCallback;
    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> kObjToUnbind;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kNextStack;
};

inline const Variable &StackFrame::GetVariable(unsigned int auiVarIndex, unsigned int auiPageHint) const {
    return rkParent.GetStackFrameVariable(this, auiVarIndex, auiPageHint);
}

inline Variable &StackFrame::GetVariable(unsigned int auiVarIndex, unsigned int auiPageHint) {
    return rkParent.GetStackFrameVariable(this, auiVarIndex, auiPageHint);
}

}  // namespace BSScript
