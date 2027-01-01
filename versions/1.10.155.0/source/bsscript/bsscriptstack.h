#pragma once
#include "bscore/bstsmallarray.h"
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
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued() = 0;
    virtual void CallCanceled() = 0;
    virtual void StartMultiDispatch() = 0;
    virtual void EndMultiDispatch() = 0;
    virtual void operator()(BSScript::Variable) = 0;
    virtual bool CanSave() const;
};

class AutoMultiDispatchCallback {
    AutoMultiDispatchCallback(const BSScript::AutoMultiDispatchCallback & aspCallback);
public:
    AutoMultiDispatchCallback(const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback);
    ~AutoMultiDispatchCallback();
private:
    BSScript::AutoMultiDispatchCallback & operator=(const BSScript::AutoMultiDispatchCallback &);
    BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> spCallback;  // 0x0
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
    virtual void StackFramePushQueued(unsigned int, unsigned int, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void StackFramePushed(unsigned int, unsigned int, const BSScript::Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &) = 0;
    virtual void StackFramePopQueued(unsigned int, unsigned int, const BSScript::Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &) = 0;
    virtual void StackFramePopped(unsigned int, unsigned int, const BSScript::Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &) = 0;
};

class StackFrame {
public:
    BSScript::Stack & QParentStack();
    const BSScript::Stack & QParentStack() const;
    BSScript::StackFrame * QPreviousFrame();
    const BSScript::StackFrame * QPreviousFrame() const;
    void QOwningFunction(BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc) const;
    void QOwningObjectType(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apObjType) const;
    unsigned int QInstructionPointer() const;
    void SetInstructionPointer(unsigned int auiNewIP);
    BSScript::Variable & QSelf();
    const BSScript::Variable & QSelf() const;
    unsigned int QElementCount() const;
    bool QInstructionsValid() const;
    BSScript::Variable & GetVariable(unsigned int auiVarIndex, unsigned int auiPageHint);
    const BSScript::Variable & GetVariable(unsigned int auiVarIndex, unsigned int auiPageHint) const;
private:
    StackFrame(const BSScript::StackFrame &);
    StackFrame(BSScript::Stack & arkParent, unsigned int auiSize);
    BSScript::StackFrame & operator=(const BSScript::StackFrame &);
    void Clear();
    unsigned int QSizeInBytes() const;
    bool InitFrame(const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apObjType, const BSScript::Variable & akSelf, const BSScrapArray<BSScript::Variable> & akArguments);
    void PreSave(BSScript::IVMSaveLoadInterface & akSaveLoadInterface, const BSScript::IVirtualMachine & akVM) const;
    bool SaveFrame(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, const BSScript::IVirtualMachine & akVM, unsigned int auiStackID, unsigned int auiFrameIndex) const;
    bool LoadFrame(const BSStorage & akStorage, BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & akParentStack, unsigned int auiFrameIndex, bool & arbDataValid);
    BSScript::Stack & rkParent;  // 0x0
    BSScript::StackFrame * pPreviousFrame;  // 0x8
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;  // 0x10
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pOwningObjectType;  // 0x18
    unsigned int uiIP;  // 0x20
    BSScript::Variable kSelf;  // 0x28
    unsigned int uiSize;  // 0x38
    bool bInstructionsValid;  // 0x3c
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
        MemoryPageData(const BSScript::Stack::MemoryPageData & amRhs);
    public:
        MemoryPageData(BSScript::Stack::MemoryPageData && amRhs);
        MemoryPageData(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> && ampPage, unsigned int auiAvailableMemory);
    private:
        BSScript::Stack::MemoryPageData & operator=(const BSScript::Stack::MemoryPageData &);
    public:
        BSScript::Stack::MemoryPageData & operator=(BSScript::Stack::MemoryPageData &&);
        ~MemoryPageData();
        BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> pPage;  // 0x0
        unsigned int uiAvailableMemoryInBytes;  // 0x8
    };
private:
    Stack(const BSScript::Stack &);
public:
    Stack(BSScript::IMemoryPagePolicy & arkPagePolicy, BSScript::IProfilePolicy * apProfilePolicy, unsigned int auiStackID, BSScript::Stack::StackType aeStackType, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & akCallback, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & akObjToUnbind);
    ~Stack();
    unsigned int QSize() const;
    bool PopFrame();
    BSScript::Stack::PushResult PushFrame(const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apObjType, const BSScript::Variable & akSelf, const BSScrapArray<BSScript::Variable> & akArguments);
    const BSScript::StackFrame * QTopFrame() const;
    BSScript::StackFrame * QTopFrame();
    BSScript::Stack::State QState() const;
    bool QIsInitStack() const;
    void SetState(BSScript::Stack::State aeState, BSScript::IVMObjectBindInterface & akVMBindInterface);
    BSScript::Stack::FreezeState QFreezeState() const;
    void SetFreezeState(BSScript::Stack::FreezeState aeState);
    BSScript::Variable QReturnValue() const;
    void SetReturnValue(const BSScript::Variable & akReturn);
    unsigned int QStackID() const;
    void SetStackID(unsigned int auiNewStackID);
    BSScript::Stack::StackType QStackType() const;
    BSScript::Internal::CodeTasklet * QOwningTasklet() const;
    unsigned int GetPageForFrame(const BSScript::StackFrame * apFrame) const;
    const BSScript::Variable & GetStackFrameVariable(const BSScript::StackFrame * apFrame, unsigned int auiIndex, unsigned int auiPageHint) const;
    BSScript::Variable & GetStackFrameVariable(const BSScript::StackFrame * apFrame, unsigned int auiIndex, unsigned int auiPageHint);
    void ConvertToStackTrace(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arkStackTrace) const;
    void GetStackTraceFrame(unsigned int auiFrame, bool abWantFilename, BSFixedString & arsStackFrame) const;
    void GetNext(BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & arkNext) const;
    void SetNext(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & akNextStack);
    void ClearNext();
    void PreSave(BSScript::IVMSaveLoadInterface & akSaveLoadInterface, const BSScript::IVirtualMachine & akVM) const;
    bool SaveStack(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, const BSScript::IVirtualMachine & akVM, const BSScript::IStackCallbackSaveInterface & akStackCallbackSaveInterface) const;
    static bool SaveEmptyStack(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, const BSScript::IStackCallbackSaveInterface & akStackCallbackSaveInterface);
    bool LoadStack(const BSStorage & arkStorage, BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, const BSScript::IStackCallbackSaveInterface & akStackCallbackSaveInterface, bool & arbDataValid);
    void DumpDebugInfo(unsigned int auiFrameOffset, BSScript::ErrorLogger & arkErrorLogger, bool abVerbose) const;
    void DumpDebugInfo(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & akCallQuery, BSScript::ErrorLogger & arkErrorLogger) const;
    void DumpDebugInfo(BSScript::ErrorLogger & arkErrorLogger) const;
    void DumpVarsPointingAtObjToLog(const char * apLinePrefix, unsigned __int64 aObject, BSScript::ErrorLogger & arLogger) const;
private:
    BSScript::Stack & operator=(const BSScript::Stack &);
    unsigned int CalculateStackFrameSizeInBytes(unsigned int auiFrameSize) const;
    void CalculateVariablePosition(const BSScript::StackFrame * apFrame, unsigned int auiIndex, unsigned int & aruiPageIndex, unsigned int & aruiByteOffset) const;
    BSScript::Stack::PushResult PushBlankFrame(unsigned int auiFrameSize, bool abForceAlloc);
    void DumpBaseDebugInfo(BSScript::ErrorLogger & arkErrorLogger) const;
    void DumpFrameDebugInfo(const BSScript::StackFrame & akFrame, const char * asPrefix, BSScript::ErrorLogger & arkErrorLogger, bool abVerbose) const;
    void TranslateStackFrame(const BSScript::StackFrame & akFrame, BSFixedString & arsTrace, bool abIncludeFilename) const;
    BSScript::IMemoryPagePolicy & rkPolicy;  // 0x8
    BSScript::IProfilePolicy * pProfilePolicy;  // 0x10
    BSTSmallArray<BSScript::Stack::MemoryPageData, 3> kPages;  // 0x18
    unsigned int uiFrames;  // 0x58
    BSScript::StackFrame * pTop;  // 0x60
    BSScript::Stack::State eState;  // 0x68
    BSScript::Stack::FreezeState eFreezeState;  // 0x6c
    BSScript::Variable kReturnValue;  // 0x70
    unsigned int uiStackID;  // 0x80
    BSScript::Stack::StackType eStackType;  // 0x84
    BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> pOwningTasklet;  // 0x88
    BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> kCallback;  // 0x90
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> kObjToUnbind;  // 0x98
    BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> kNextStack;  // 0xa0
};

}  // namespace BSScript
