#include "f4_common.h"
#include <new>

// @f4 0x14270d430
// BSScript::NF_util::NativeFunctionBase::GetVarNameForStackIndex   bsscriptnativefunction.cpp:124
namespace f4m_14270d440 {
extern "C" int __cdecl atexit(void (__cdecl* func)(void));

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* pString);
    BSFixedString& operator=(const BSFixedString& rhs);
    void* pData;
};

namespace BSScript {

struct VDescEntry_
{
    BSFixedString kName;
    uint64_t kType;
};

}

extern "C" uint32_t DAT_14671e6f8;
extern "C" BSScript::VDescEntry_ DAT_14671e6e8;
extern "C" void __cdecl QEmpty_2_destroy_instance(void);
extern "C" uint32_t DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" void __cdecl QEmptyString_2_destroy_empty(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace NF_util {

class NativeFunctionBase : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t uiParamCount;
        uint16_t uiTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& NativeFunctionBase::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < uiTotalEntries)
        return pEntries[idx];
    if (!(DAT_14671e6f8 & 1))
    {
        DAT_14671e6f8 |= 1;
        new (&DAT_14671e6e8.kName) BSFixedString();
        DAT_14671e6e8.kType = 0;
        *reinterpret_cast<uint32_t*>(&DAT_14671e6e8.kType) = 0;
        atexit(QEmpty_2_destroy_instance);
    }
    return DAT_14671e6e8;
}

// src: PC_PDB_2019 0x14270d440
bool NativeFunctionBase::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const
{
    const bool bValid = auiIndex < kDescTable.uiTotalEntries;
    if (bValid)
    {
        asName = kDescTable.GetEntry(auiIndex).kName;
    }
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        asName = DAT_1458d4170;
    }
    return bValid;
}

} }
}   // namespace f4m_14270d440

// @f4 0x14270d540
// BSScript::NF_util::NativeFunctionBase::Call   bsscriptnativefunction.cpp:216
namespace f4m_14270d550 {
// Calls a native script function: checks that the call can run, marshals the arguments and dispatches, then stores
// the result on the stack or reports why the call failed.

struct Scratch;
// src: symbol map
struct CachedErrorMessage;
namespace BSScript {
class ICachedErrorMessage_1427062f0;
}

int BSsprintf(char* buffer, size_t size, const char* format, ...);
void BSFixedString_ctor(Scratch* scratch);
void BSFixedString_dtor(Scratch* scratch);
void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage_1427062f0* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage_1427062f0* message);
void BSScript_ErrorLogger_PostCachedError(void* items, CachedErrorMessage* message, uint32_t count);

// The vtable of the cached error message that wraps a text buffer.
extern const char DAT_142d8dfc8;
extern const char DAT_14307b998[];
extern const char DAT_14307b9e0[];
extern const char DAT_14307ba40[];
extern const char DAT_14307ba80[];

// The memory context the current thread allocates under.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the life of the object.
struct MemoryContextScope_14270d550 {
    explicit MemoryContextScope_14270d550(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope_14270d550() { etMemContextS = saved; }

    uint32_t saved;
};

// A pooled string.
struct Object_14270d550 {
    const char* data;
};
const char* BSFixedString_QString(const Object_14270d550* string);

// An error message that formats itself lazily from a text buffer: the interface part, the text, the cached string.
struct ErrorMessage_14270d550 {
    explicit ErrorMessage_14270d550(char* text)
    {
        BSScript_ICachedErrorMessage_ctor(reinterpret_cast<BSScript::ICachedErrorMessage_1427062f0*>(this));
        vtable = &DAT_142d8dfc8;
        message = text;
        BSFixedString_ctor(reinterpret_cast<Scratch*>(&cachedValue));
    }

    ~ErrorMessage_14270d550()
    {
        BSFixedString_dtor(reinterpret_cast<Scratch*>(&cachedValue));
        BSScript_ICachedErrorMessage_dtor(reinterpret_cast<BSScript::ICachedErrorMessage_1427062f0*>(this));
    }

    const void* vtable;
    const char* message;
    const char* cachedValue;
};

// The reference count the script objects carry.
struct RefCount_14270d550 {
    uint32_t count;
};

// src: PC_PDB_2019 0x14270d550
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 0x14270d550
template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270d550
class ErrorLogger;
class Stack;
class Variable;

// src: PC_PDB_2019 0x14270d550
class TypeInfo {
public:
    TypeInfo()
    {
        uData.complexType = 0;
        uData.rawType = 0;
    }

    union {
        uint64_t complexType;
        uint32_t rawType;
    } uData;
};

}

int BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type);
void BSScript_Variable_Assign(BSScript::Variable* destination, const BSScript::Variable* source);
void BSScript_Variable_Cleanup(BSScript::Variable* variable);
const BSScript::Variable* BSScript_Variable_QNoneValue();
void BSScript_FormatError(BSScript::Stack* stack, const char* text, uint32_t severity, char* buffer, uint32_t size);

namespace BSScript {

// A script value: its type and its data.
// src: PC_PDB_2019 0x14270d550
class Variable {
public:
    Variable() : uiValue(0) {}
    Variable(const Variable& source) : uiValue(0) { BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    Variable& operator=(const Variable& source)
    {
        BSScript_Variable_Assign(this, &source);
        return *this;
    }

    // True when the value is a boolean that is set.
    bool IsTrue() const { return BSScript_TypeInfo_GetRawType(&VarType) == 5 ? uiValue != 0 : false; }

    TypeInfo VarType;
    uint64_t uiValue;
};

// The frame of one running function.
// src: PC_PDB_2019 0x14270d550
class StackFrame {
public:
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

// The script stack running the call.
// src: PC_PDB_2019 0x14270d550
class Stack : public RefCount_14270d550 {
public:
    void* rkPolicy;
    void* pProfilePolicy;
    uint8_t kPages[0x40];
    uint32_t uiFrames;
    StackFrame* pTop;
    uint32_t eState;
    uint32_t eFreezeState;
    Variable kReturnValue;
    uint32_t uiStackID;
};

namespace Internal {
class VirtualMachine;
}

}

void Internal_VirtualMachine_SetWaitingForLatent(BSScript::Internal::VirtualMachine* vm, uint32_t stackID);

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 0x14270d550
class VirtualMachine {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void Unk15();
    virtual void Unk16();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188(uint32_t stackID, const Variable& value);
};

}

// src: PC_PDB_2019 0x14270d550
class IFunction : public RefCount_14270d550 {
public:
    enum CallResult_14270d550 {
        kCallDone = 0,
        kCallWaiting = 2,
        kCallFailed = 4
    };

    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual CallResult_14270d550 Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger,
                            Internal::VirtualMachine& arkVM, bool abInScriptTasklet) const = 0;
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
};

namespace NF_util {

// src: PC_PDB_2019 0x14270d550
class NativeFunctionBase : public IFunction {
public:
    virtual CallResult_14270d550 Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger,
                            Internal::VirtualMachine& arkVM, bool abInScriptTasklet) const;
    virtual bool Unk15() const;
    virtual bool Unk16(Variable& self, Internal::VirtualMachine& vm, uint32_t stackID, Variable& result,
                       const StackFrame* frame) const;

    Object_14270d550 sName;
    Object_14270d550 sObjName;
    Object_14270d550 sStateName;
    TypeInfo kRetType;
    void* kDescTable[2];
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    Object_14270d550 sDocString;
};

}
}

// Hands a cached error message to the logger.
static inline void PostError_14270d550(BSScript::ErrorLogger& logger, const ErrorMessage_14270d550& message, uint32_t severity)
{
    BSScript_ErrorLogger_PostCachedError(&logger, reinterpret_cast<CachedErrorMessage*>(const_cast<ErrorMessage_14270d550*>(&message)), severity);
}

// Adds the stack's context to an error text and posts the result.
static inline void LogError_14270d550(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>& stack,
                                      BSScript::ErrorLogger& logger, const char* text, char* fullText, uint32_t severity)
{
    BSScript_FormatError(stack.pPtr, text, severity, fullText, 1024);
    PostError_14270d550(logger, ErrorMessage_14270d550(fullText), severity);
}

namespace BSScript {
namespace NF_util {

// src: PC_PDB_2019 0x14270d550
IFunction::CallResult_14270d550 NativeFunctionBase::Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack,
                                               ErrorLogger& arkErrorLogger, Internal::VirtualMachine& arkVM,
                                               bool abInScriptTasklet) const
{
    MemoryContextScope_14270d550 context(0x12);
    CallResult_14270d550 eresult = kCallFailed;
    char serrorStr[1024];
    char serrorText[1024];

    if (apStack.pPtr) {
        Variable kretVal;
        StackFrame* pframe = apStack->pTop;
        Variable knonConstSelf(pframe->kSelf);

        if (Unk15()) {
            const uint32_t uistackID = apStack->uiStackID;
            if (bLatent) {
                Internal_VirtualMachine_SetWaitingForLatent(&arkVM, uistackID);
                eresult = kCallWaiting;
                bool bstarted = Unk16(knonConstSelf, arkVM, uistackID, kretVal, pframe);
                if (bstarted) {
                    bstarted = kretVal.IsTrue();
                    if (!bstarted)
                        BSsprintf(serrorStr, 1024, DAT_14307b998, BSFixedString_QString(&sName));
                } else {
                    BSsprintf(serrorStr, 1024, DAT_14307b9e0, BSFixedString_QString(&sName));
                }
                if (!bstarted) {
                    LogError_14270d550(apStack, arkErrorLogger, serrorStr, serrorText, 2);
                    arkVM.unk188(uistackID, *BSScript_Variable_QNoneValue());
                }
            } else if (Unk16(knonConstSelf, arkVM, uistackID, kretVal, pframe)) {
                eresult = kCallDone;
                apStack->kReturnValue = kretVal;
            } else {
                BSsprintf(serrorStr, 1024, DAT_14307b9e0, BSFixedString_QString(&sName));
                LogError_14270d550(apStack, arkErrorLogger, serrorStr, serrorText, 2);
            }
        } else {
            BSsprintf(serrorStr, 1024, DAT_14307ba40, BSFixedString_QString(&sName));
            LogError_14270d550(apStack, arkErrorLogger, serrorStr, serrorText, 2);
        }
    } else {
        BSsprintf(serrorStr, 1024, DAT_14307ba80, BSFixedString_QString(&sName));
        LogError_14270d550(apStack, arkErrorLogger, serrorStr, serrorText, 2);
    }
    return eresult;
}

}
}
}   // namespace f4m_14270d550
