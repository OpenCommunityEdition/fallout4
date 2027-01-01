#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <utility>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"

// @f4 0x14276e220
// BSScript::Internal::CodeTasklet::CodeTasklet   bsscriptinternalcodetasklet.cpp:76
namespace f4m_14276e230 {
namespace BSScript
{
    class ErrorLogger;
    class IVirtualMachine;

    namespace Internal
    {
        class CodeTasklet;
    }

    // src: modding community (BSIntrusiveRefCounted)
    class BSIntrusiveRefCounted
    {
    public:
        BSIntrusiveRefCounted() : refCount(0) {}

        long refCount;  // 00
    };

    // src: RTTI (BSScript::Stack); only the field this function needs
    class Stack
    {
    public:
        char pad0[0x88];
        Internal::CodeTasklet* owningTasklet;  // 88
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CodeTasklet)
        class CodeTasklet : public BSIntrusiveRefCounted
        {
        public:
            enum ResumeReason
            {
                kNotResuming = 0,
                kNotResumingNoIncrement = 1,
                kInitialStart = 2
            };

            CodeTasklet(Stack* a_stack, ErrorLogger* a_errorLogger, IVirtualMachine* a_vm);
            virtual ~CodeTasklet();

            Stack* stack;                  // 10
            ErrorLogger* errorLogger;      // 18
            IVirtualMachine* vm;           // 20
            ResumeReason resumeReason;     // 28
        };

        // src: RTTI (vtable ??_7CodeTasklet@Internal@BSScript@@6B@); ctor stores itself as the stack's owning tasklet
        CodeTasklet::CodeTasklet(Stack* a_stack, ErrorLogger* a_errorLogger, IVirtualMachine* a_vm) :
            stack(a_stack),
            errorLogger(a_errorLogger),
            vm(a_vm),
            resumeReason(kInitialStart)
        {
            CodeTasklet* old = a_stack->owningTasklet;
            if (this != old) {
                _InterlockedIncrement(&refCount);
                a_stack->owningTasklet = this;
                if (old && _InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
    }
}
}   // namespace f4m_14276e230

// @f4 0x14276e290
// BSScript::Internal::CodeTasklet::SaveTasklet   bsscriptinternalcodetasklet.cpp:376
namespace f4m_14276e2a0 {
// Writes the object's byte field (+0x28) to a stream: straight into the stream's buffer when it is buffered,
// otherwise through the stream's virtual write. Returns true on success. Real name unknown.

struct StreamBuffer
{
    char unk00[0x10];
    uint8_t* cursor;   // 10
};

class Stream;
int BSStorage_PrepareStreamBuffer(Stream* stream, size_t size);   // makes room for size bytes; 0 on success

class Stream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int WriteRaw(size_t size, const void* data);

    template <class T> int Write(const T& value)
    {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (error == 0) {
                StreamBuffer* b = buffer;
                *(T*)b->cursor = value;
                b->cursor += sizeof(T);
            }
        } else {
            error = WriteRaw(sizeof(T), &value);
        }
        return error;
    }

    char unk08[0x10 - 0x08];
    StreamBuffer* buffer;   // 10
    bool buffered;          // 18
};

struct ByteFieldOwner
{
    bool Internal_CodeTasklet_SaveTasklet(Stream& stream);

    char unk00[0x28];
    uint8_t value;   // 28
};

bool ByteFieldOwner::Internal_CodeTasklet_SaveTasklet(Stream& stream)
{
    uint8_t v = value;
    return stream.Write(v) == 0;
}
}   // namespace f4m_14276e2a0

// @f4 0x14276e310
// BSScript::Internal::CodeTasklet::LoadTasklet   bsscriptinternalcodetasklet.cpp:386
namespace f4m_14276e320 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };
}
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& value) const
    {
        T buffer;
        BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&buffer));
        if (result == BSStorageDefs::kSuccess)
            value = buffer;
        return result;
    }
};

namespace BSScript
{
    class Stack;
    class ErrorLogger;
    class IVirtualMachine;
    namespace Internal
    {
        class VirtualMachine;
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
        };

        class CodeTasklet : public IFuncCallQuery
        {
        public:
            bool LoadTasklet(const BSStorage& storage, IVirtualMachine& vm);
        private:
            enum State : unsigned int { kStateCount = 6 };
            Stack* stack;
            VirtualMachine& vm;
            ErrorLogger& errorLogger;
            State state;
        };

        // src: PC_PDB_2019 0x14276e320
        bool CodeTasklet::LoadTasklet(const BSStorage& storage, IVirtualMachine&)
        {
            unsigned char savedState = 0;
            bool valid = storage.Read(savedState) == BSStorageDefs::kSuccess && savedState < kStateCount;
            state = static_cast<State>(savedState);
            return valid;
        }
    }
}
}   // namespace f4m_14276e320

// @f4 0x14276e9d0
// BSScript::Internal::CodeTasklet::Process   bsscriptinternalcodetasklet.cpp:85
namespace f4m_14276e9e0 {
struct VirtualMachine;
struct ErrorLogger;
struct CodeTasklet;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct FixedString
{
    const char* text;
};

// A script value: a type word and one payload word.
struct ScriptVariable
{
    union
    {
        uint64_t typeBits;
        uint32_t basicType;
    };
    uint64_t payload;

    void SetNone()
    {
        typeBits = 0;
        basicType = 0;
        payload = 0;
    }
};

// The shared "no value" variable, built on first use and released at exit.
extern ScriptVariable DAT_145a69250;
extern uint32_t DAT_145a69260;
void QNoneValue_2_destroy_noneVar();
int atexit_f(void (*cleanup)());

inline ScriptVariable* GetNoneVariable()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.SetNone();
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return &DAT_145a69250;
}

void BSScript_Variable_Assign(ScriptVariable* destination, const ScriptVariable* source);

struct StackFrame
{
    StackFrame* previous;
    void* owningStack;
    void* owningFunction;
    void* owningType;
    uint32_t instructionPointer;
};

struct StackPage
{
    void* memory;
    uint64_t size;
};

struct ScriptStack
{
    uint64_t referenceCount;
    void* pagePolicy;
    void* profilePolicy;
    uint64_t pageCapacity;
    StackPage pages[3];
    uint64_t pageCount;
    uint32_t frameCount;
    StackFrame* topFrame;
    uint32_t stackId;
    uint32_t freezeState;
    ScriptVariable returnValue;
};

// Position in the packed instruction stream: a 64-bit word and a bit offset inside it.
struct CodeReader
{
    const uint64_t* cursor;
    uint64_t bitOffset;

    int32_t ReadOpcode()
    {
        uint64_t bits = *cursor >> bitOffset;
        const uint64_t endOffset = bitOffset + 6;
        if (endOffset > 64)
        {
            bits += cursor[1] << static_cast<uint8_t>(64 - bitOffset);
        }
        const int32_t opcode = static_cast<int32_t>(bits) & 0x3f;
        bitOffset = endOffset & 0x3f;
        cursor += endOffset >> 6;
        return opcode;
    }
};

struct CodeTasklet
{
    const void* dispatch;
    uint64_t referenceCount;
    ScriptStack* stack;
    VirtualMachine* machine;
    ErrorLogger* errorLogger;
    int32_t resumeReason;
    StackFrame* topFrame;
    void* frameVariables;
    uint32_t codeBitCount;
    uintptr_t codeStart;

    uint32_t GetBitPosition(const CodeReader& reader) const
    {
        return static_cast<uint32_t>(reader.bitOffset) +
               (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(reader.cursor)) - static_cast<uint32_t>(codeStart)) * 8;
    }
};

// The unknown-opcode message is built lazily from the opcode and the tasklet.
struct OpcodeErrorSource
{
    int32_t* opcode;
    CodeTasklet* tasklet;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const OpcodeErrorSource* source;
    FixedString cachedText;
};

extern const void* const DAT_143080f18[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError(ErrorLogger* logger, CachedErrorMessage* error, uint32_t severity);

void Internal_CodeTasklet_SetupFromStack(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_CompleteFunctionCall(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleIAdd(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleFAdd(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleISubtract(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleFSubtract(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleIMultiply(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleFMultiply(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleIDivide(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleFDivide(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleIMod(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleNot(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleINegate(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleFNegate(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleAssign(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleCast(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleIs(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleCompareEQ(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleCompareLT(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleCompareLTE(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleCompareGT(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleCompareGTE(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleJump(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleJumpT(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleJumpF(CodeTasklet* tasklet, CodeReader* reader);
bool Internal_CodeTasklet_HandleCall(CodeTasklet* tasklet, CodeReader* reader);
bool Internal_CodeTasklet_HandleReturn(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleStrCat(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayCreate(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayLength(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayGetElement(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArraySetElement(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayFindElement(CodeTasklet* tasklet, CodeReader* reader, bool reverse);
void Internal_CodeTasklet_HandleArrayFindStruct(CodeTasklet* tasklet, CodeReader* reader, bool reverse);
void Internal_CodeTasklet_HandleArrayAddElements(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayInsertElement(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayRemoveLastElement(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayRemoveElements(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleArrayClearElements(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleStructCreate(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleStructGet(CodeTasklet* tasklet, CodeReader* reader);
void Internal_CodeTasklet_HandleStructSet(CodeTasklet* tasklet, CodeReader* reader);

void Internal_VirtualMachine_QueueReturn(VirtualMachine* machine, ScriptStack* stack);
void Internal_VirtualMachine_StackIsFrozen(VirtualMachine* machine, ScriptStack* stack);
bool Internal_VirtualMachine_AttemptFunctionReturn(VirtualMachine* machine, ScriptStack* stack, bool keepReturnValue, bool resumeCaller);
void Internal_VirtualMachine_PushTask(VirtualMachine* machine, CodeTasklet* tasklet);

// Returns no value from the current function. True when a calling frame was resumed and the tasklet can go on.
inline bool ReturnNone(CodeTasklet* tasklet, CodeReader* reader)
{
    const ScriptVariable* none = GetNoneVariable();
    bool resumed = false;
    BSScript_Variable_Assign(&tasklet->stack->returnValue, none);
    if (tasklet->stack->frameCount <= 1)
    {
        Internal_VirtualMachine_QueueReturn(tasklet->machine, tasklet->stack);
    }
    else if (Internal_VirtualMachine_AttemptFunctionReturn(tasklet->machine, tasklet->stack, true, true))
    {
        Internal_CodeTasklet_SetupFromStack(tasklet, reader);
        Internal_CodeTasklet_CompleteFunctionCall(tasklet, reader);
        resumed = true;
    }
    return resumed;
}

// Runs up to 100 instructions of the tasklet's current function, then hands the tasklet back to the machine.
void Internal_CodeTasklet_Process(CodeTasklet* tasklet)
{
    AllocationContextScope scope;
    scope.Enter(0x13);

    CodeReader reader;
    reader.cursor = 0;
    reader.bitOffset = 0;
    Internal_CodeTasklet_SetupFromStack(tasklet, &reader);

    if (tasklet->resumeReason == 3)
    {
        Internal_CodeTasklet_CompleteFunctionCall(tasklet, &reader);
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 2)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 5)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 4)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 1)
    {
        tasklet->resumeReason = 0;
    }

    bool keepRunning = true;
    uint32_t instructionCount = 0;
    do
    {
        const uint32_t position = tasklet->GetBitPosition(reader);
        tasklet->topFrame->instructionPointer = position;
        if (tasklet->stack->freezeState == 1)
        {
            Internal_VirtualMachine_StackIsFrozen(tasklet->machine, tasklet->stack);
            scope.Leave();
            return;
        }

        if (position < tasklet->codeBitCount)
        {
            int32_t opcode = reader.ReadOpcode();
            switch (opcode)
            {
            case 0:
                continue;
            case 1:
                Internal_CodeTasklet_HandleIAdd(tasklet, &reader);
                continue;
            case 2:
                Internal_CodeTasklet_HandleFAdd(tasklet, &reader);
                continue;
            case 3:
                Internal_CodeTasklet_HandleISubtract(tasklet, &reader);
                continue;
            case 4:
                Internal_CodeTasklet_HandleFSubtract(tasklet, &reader);
                continue;
            case 5:
                Internal_CodeTasklet_HandleIMultiply(tasklet, &reader);
                continue;
            case 6:
                Internal_CodeTasklet_HandleFMultiply(tasklet, &reader);
                continue;
            case 7:
                Internal_CodeTasklet_HandleIDivide(tasklet, &reader);
                continue;
            case 8:
                Internal_CodeTasklet_HandleFDivide(tasklet, &reader);
                continue;
            case 9:
                Internal_CodeTasklet_HandleIMod(tasklet, &reader);
                continue;
            case 10:
                Internal_CodeTasklet_HandleNot(tasklet, &reader);
                continue;
            case 11:
                Internal_CodeTasklet_HandleINegate(tasklet, &reader);
                continue;
            case 12:
                Internal_CodeTasklet_HandleFNegate(tasklet, &reader);
                continue;
            case 13:
                Internal_CodeTasklet_HandleAssign(tasklet, &reader);
                continue;
            case 14:
                Internal_CodeTasklet_HandleCast(tasklet, &reader);
                continue;
            case 36:
                Internal_CodeTasklet_HandleIs(tasklet, &reader);
                continue;
            case 15:
                Internal_CodeTasklet_HandleCompareEQ(tasklet, &reader);
                continue;
            case 16:
                Internal_CodeTasklet_HandleCompareLT(tasklet, &reader);
                continue;
            case 17:
                Internal_CodeTasklet_HandleCompareLTE(tasklet, &reader);
                continue;
            case 18:
                Internal_CodeTasklet_HandleCompareGT(tasklet, &reader);
                continue;
            case 19:
                Internal_CodeTasklet_HandleCompareGTE(tasklet, &reader);
                continue;
            case 20:
                Internal_CodeTasklet_HandleJump(tasklet, &reader);
                continue;
            case 21:
                Internal_CodeTasklet_HandleJumpT(tasklet, &reader);
                continue;
            case 22:
                Internal_CodeTasklet_HandleJumpF(tasklet, &reader);
                continue;
            case 23:
            case 24:
            case 25:
            case 28:
            case 29:
                keepRunning = Internal_CodeTasklet_HandleCall(tasklet, &reader);
                continue;
            case 26:
                keepRunning = Internal_CodeTasklet_HandleReturn(tasklet, &reader);
                continue;
            case 27:
                Internal_CodeTasklet_HandleStrCat(tasklet, &reader);
                continue;
            case 30:
                Internal_CodeTasklet_HandleArrayCreate(tasklet, &reader);
                continue;
            case 31:
                Internal_CodeTasklet_HandleArrayLength(tasklet, &reader);
                continue;
            case 32:
                Internal_CodeTasklet_HandleArrayGetElement(tasklet, &reader);
                continue;
            case 33:
                Internal_CodeTasklet_HandleArraySetElement(tasklet, &reader);
                continue;
            case 34:
                Internal_CodeTasklet_HandleArrayFindElement(tasklet, &reader, false);
                continue;
            case 35:
                Internal_CodeTasklet_HandleArrayFindElement(tasklet, &reader, true);
                continue;
            case 40:
                Internal_CodeTasklet_HandleArrayFindStruct(tasklet, &reader, false);
                continue;
            case 41:
                Internal_CodeTasklet_HandleArrayFindStruct(tasklet, &reader, true);
                continue;
            case 42:
                Internal_CodeTasklet_HandleArrayAddElements(tasklet, &reader);
                continue;
            case 43:
                Internal_CodeTasklet_HandleArrayInsertElement(tasklet, &reader);
                continue;
            case 44:
                Internal_CodeTasklet_HandleArrayRemoveLastElement(tasklet, &reader);
                continue;
            case 45:
                Internal_CodeTasklet_HandleArrayRemoveElements(tasklet, &reader);
                continue;
            case 46:
                Internal_CodeTasklet_HandleArrayClearElements(tasklet, &reader);
                continue;
            case 37:
                Internal_CodeTasklet_HandleStructCreate(tasklet, &reader);
                continue;
            case 38:
                Internal_CodeTasklet_HandleStructGet(tasklet, &reader);
                continue;
            case 39:
                Internal_CodeTasklet_HandleStructSet(tasklet, &reader);
                continue;
            default:
            {
                ErrorLogger* logger = tasklet->errorLogger;
                OpcodeErrorSource source;
                source.opcode = &opcode;
                source.tasklet = tasklet;
                CachedErrorMessage error;
                BSScript_ICachedErrorMessage_ctor(&error);
                error.dispatch = DAT_143080f18;
                error.source = &source;
                BSFixedString_ctor(&error.cachedText);
                BSScript_ErrorLogger_PostCachedError(logger, &error, 2);
                BSFixedString_dtor(&error.cachedText);
                BSScript_ICachedErrorMessage_dtor(&error);
                break;
            }
            }
        }

        // End of the function body, or an instruction that cannot be run.
        keepRunning = ReturnNone(tasklet, &reader);
    } while (keepRunning && ++instructionCount < 100);

    if (keepRunning)
    {
        tasklet->topFrame->instructionPointer = tasklet->GetBitPosition(reader);
        tasklet->resumeReason = 1;
        Internal_VirtualMachine_PushTask(tasklet->machine, tasklet);
    }
    scope.Leave();
}
}   // namespace f4m_14276e9e0

// @f4 0x14276eff0
// BSScript::Internal::CodeTasklet::ReturnFromFunction   bsscriptinternalcodetasklet.cpp:578
namespace f4m_14276f000 {
struct Context_14276f000
{
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    void* object;
};

struct Data_14276f000
{
    uint8_t unk00[0x58];
    uint32_t state;
};

void BSScript_Variable_Assign(void* target);
void Internal_VirtualMachine_QueueReturn(void* object, void* data);
bool Internal_VirtualMachine_AttemptFunctionReturn(void* object, void* data, uint8_t flag, uint8_t extra);
void Internal_CodeTasklet_SetupFromStack(void* context, void* arg);
void Internal_CodeTasklet_CompleteFunctionCall(void* context, void* arg);

bool Internal_CodeTasklet_ReturnFromFunction(Context_14276f000* context, void* unused, void* arg)
{
    BSScript_Variable_Assign((uint8_t*)context->data + 0x70);
    Data_14276f000* data = (Data_14276f000*)context->data;
    void* object = context->object;
    if (data->state <= 1)
    {
        Internal_VirtualMachine_QueueReturn(object, data);
        return false;
    }
    if (Internal_VirtualMachine_AttemptFunctionReturn(object, data, 1, 1))
    {
        Internal_CodeTasklet_SetupFromStack(context, arg);
        Internal_CodeTasklet_CompleteFunctionCall(context, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_14276f000

// @f4 0x142771940
// BSScript::Internal::CodeTasklet::HandleAssign   bsscriptinternalcodetasklet.cpp:1105
namespace f4m_142771950 {
struct BSBitReader;

struct Argument
{
    uint32_t kind;
    uint32_t textLow;
    uint32_t textHigh;
};

struct Variable
{
    uint32_t type;
    uint8_t pad4[0x4];
    uint64_t value;
};

struct ZeroWord
{
    uint64_t value;
};

struct ScrapHead
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Destroy(bool external);
};

struct ScrapFunction
{
    uint64_t storageLow;
    uint64_t storageMiddle;
    uint64_t storageHigh;
    ScrapHead* head;
};

struct AssignFrame
{
    Argument destination;
    Argument source;
    Variable value;
    ScrapFunction second;
    ScrapFunction first;
    ScrapFunction third;
};

namespace BSScript
{
    namespace Internal
    {
        class CodeTasklet
        {
        public:
            void Internal_CodeTasklet_HandleAssign(BSBitReader& reader);
        };
    }
}

extern Variable DAT_145a69250;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern uint8_t QNoneValue_2_destroy_noneVar;

int __cdecl atexit_f(void (__cdecl* callback)());
uint8_t ByteCode_Argument_ReadBitStream(Argument& argument, BSBitReader& reader,
                     unsigned int argumentBits, unsigned int indexBits);
bool Internal_CodeTasklet_ConvertArgument(const BSScript::Internal::CodeTasklet* task,
                  const Argument& argument, Variable& value);
bool Internal_CodeTasklet_SetVariable(BSScript::Internal::CodeTasklet* __restrict task,
                  const Argument& argument, const Variable& value,
                  bool converted, const ScrapFunction& first,
                  const ScrapFunction& second, const ScrapFunction& third);
void BSScript_Variable_Cleanup(Variable* value);
void BSFixedString_dtor(BSFixedString* text);

static inline void CleanupScrap(ScrapFunction& scrap)
{
    ScrapHead* head = scrap.head;
    if (head != 0)
        head->Destroy(head != reinterpret_cast<ScrapHead*>(&scrap));
}

static inline void DestroyArgument(Argument& argument)
{
    uint32_t kind = argument.kind;
    if (kind - 1u <= 1u || kind == 8u)
        BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&argument.textLow));
}

static inline const Variable& EmptyVariable()
{
    uint32_t flags = DAT_145a69260;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        reinterpret_cast<ZeroWord*>(&DAT_145a69250)->value = 0;
        DAT_145a69250.type = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = flags;
        atexit_f(reinterpret_cast<void (__cdecl*)()>(&QNoneValue_2_destroy_noneVar));
    }
    return DAT_145a69250;
}

void BSScript::Internal::CodeTasklet::Internal_CodeTasklet_HandleAssign(BSBitReader& reader)
{
    
    uint8_t* taskBytes = reinterpret_cast<uint8_t*>(this);

    AssignFrame frame;
    reinterpret_cast<ZeroWord*>(&frame.destination)->value = 0;
    reinterpret_cast<ZeroWord*>(&frame.source)->value = 0;
    memset(&frame.destination.textLow, 0, sizeof(BSFixedString));
    memset(&frame.source.textLow, 0, sizeof(BSFixedString));

    bool destinationRead = ByteCode_Argument_ReadBitStream(
        frame.destination, reader, taskBytes[0x3d], taskBytes[0x3e]) != 0;
    uint8_t sourceRead = ByteCode_Argument_ReadBitStream(
        frame.source, reader, taskBytes[0x3d], taskBytes[0x3e]);

    if (sourceRead != 0 && destinationRead)
    {
        reinterpret_cast<ZeroWord*>(&frame.value)->value = 0;
        frame.value.type = 0;
        frame.value.value = 0;

        bool converted = Internal_CodeTasklet_ConvertArgument(this, frame.source, frame.value);
        (&frame.third.head)[0] = 0;
        frame.second.head = 0;
        frame.first.head = 0;

        if (converted)
        {
            Internal_CodeTasklet_SetVariable(this, frame.destination, frame.value, true,
                          frame.first, frame.second, frame.third);
            CleanupScrap(frame.first);
            CleanupScrap(frame.second);
            CleanupScrap(frame.third);
        }
        else
        {
            Internal_CodeTasklet_SetVariable(this, frame.destination, EmptyVariable(), false,
                          frame.third, frame.second, frame.first);
            CleanupScrap(frame.third);
            CleanupScrap(frame.second);
            CleanupScrap(frame.first);
        }

        BSScript_Variable_Cleanup(&frame.value);
    }

    DestroyArgument(frame.source);
    DestroyArgument(frame.destination);
}
}   // namespace f4m_142771950

// @f4 0x1427735a0
// BSScript::Internal::CodeTasklet::HandleJump   bsscriptinternalcodetasklet.cpp:1579
namespace f4m_1427735b0 {
struct Descriptor_1427735b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk30;
    uint64_t unk28;
    uint32_t unk38;
    uint8_t bitCount;
    uint8_t unk3d;
    uint16_t unk3e;
    uint64_t unk40;
    uint64_t* table;
};

struct BitCursor_1427735b0
{
    uint64_t* words;
    uint64_t bitPos;
};

// src: PC_PDB_2019 0x1427735b0
void Internal_CodeTasklet_HandleJump(Descriptor_1427735b0* descriptor, BitCursor_1427735b0* cursor)
{
    uint64_t bitCount = (&descriptor->bitCount)[0];
    uint64_t bitPos = cursor->bitPos;
    uint64_t* words;
    words = (&cursor->words)[0];
    uint64_t end = bitPos + bitCount;
    uint64_t value = *(words + 0) >> bitPos;

    if (end > 0x40)
    {
        uint64_t highShift = 0x40 - bitPos;
        value += words[1] << highShift;
    }

    cursor->bitPos = end & 0x3f;
    cursor->words = words + (end >> 6);

    uint64_t mask = (1ULL << bitCount) - 1;
    uint64_t selected = value & mask;
    uint64_t* __restrict entry = (descriptor->table) + (selected >> 6);
    BitCursor_1427735b0 result;
    result.words = entry;
    result.bitPos = 0x3f & selected;
    *cursor = result;
}
}   // namespace f4m_1427735b0

// @f4 0x1427742d0
// BSScript::Internal::CodeTasklet::HandleArrayLength   bsscriptinternalcodetasklet.cpp:1833
namespace f4m_1427742e0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};

class BSBitReader
{
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountType>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{

struct ScrapFrame_1427742e0;
class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union
    {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Array;

class Variable
{
    friend struct ScrapFrame_1427742e0;
    friend class Internal::CodeTasklet;

public:
    Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        uiValue = 0;
        VarType.rawType32 = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() {}

    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array
{
public:
    uint32_t refCount;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSSpinLock lock;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiLength;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void BSScript_ErrorLogger_PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction
{
public:
    struct ImplBase
    {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() {}
    void Init() { pImpl = 0; }
    void Destroy()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
};

namespace ByteCode
{

#pragma pack(push, 1)
class Argument
{
public:
    enum Type
    {
        kTypeEmpty = 0,
        kTypeString = 1,
        kTypeInteger = 2,
        kTypeFloat = 3,
        kTypeBool = 4,
        kTypeIdentifier = 5,
        kTypeLocalVar = 6,
        kTypeMemberVar = 7,
        kTypeVar = 8
    };

    union ValUnion
    {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct
        {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static bool ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapFuncs_1427742e0
{
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t1;
    BSScript::BSTThreadScrapFunction<void(BSScript::Variable&)> t2;
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t3;
};

struct ScrapArgs_1427742e0
{
    BSScript::ByteCode::Argument a1;
    BSScript::ByteCode::Argument a2;
};

namespace Internal
{

class IFuncCallQuery
{
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery
{
public:
    Stack* pStack;
    unsigned char pad18[8];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayLength(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool Internal_CodeTasklet_SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_143081170;

void BSScript_Array_dtor(BSScript::Array* apArray);
void MemoryManager_UpdateInitState(uint64_t* pkHeap, int* puiState);
void MemoryManager_Deallocate(uint64_t* pkHeap, void* pvMemory, bool bAligned);

struct CachedMessage_1427742e0
{
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

void BSScript_ICachedErrorMessage_ctor(void* apMessage);
void BSScript_ICachedErrorMessage_dtor(void* apMessage);
void BSFixedString_ctor(char* apText);
void BSFixedString_dtor(char* apText);
void BSScript_ErrorLogger_PostCachedError(void* apLogger, void* apMessage, unsigned int eSeverity);

// src: PC_PDB_2019 0x1427742e0
void BSScript::Internal::CodeTasklet::HandleArrayLength(BSBitReader& akArgStream)
{
    ScrapArgs_1427742e0 args;
    ByteCode::Argument& destArg = args.a1;
    ByteCode::Argument& arrayArg = args.a2;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(arrayArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable arrayVar;
    arrayVar.InitZero();
    if (bRead && ConvertArgument(arrayArg, arrayVar))
    {
        uint32_t uiType = arrayVar.VarType.rawType32;
        if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1)))
        {
            Array* pArray = arrayVar.AsArrayReference().pObject;
            if (pArray)
                _InterlockedIncrement(reinterpret_cast<long*>(&pArray->refCount));

            uint32_t uiLength = 0;
            if (pArray)
            {
                pArray->lock.Lock();
                uiLength = pArray->uiLength;
                pArray->lock.Unlock();
            }

            ScrapFuncs_1427742e0 sf;
            sf.t3.Init();
            sf.t2.Init();
            sf.t1.Init();
            Variable kResult((TypeInfo(TypeInfo::kInt)));
            if (kResult.VarType.GetRawType() == TypeInfo::kInt)
                kResult.uiValue = uiLength;
            Internal_CodeTasklet_SetVariable(destArg, kResult, false, sf.t1, sf.t2, sf.t3);
            kResult.Cleanup();
            sf.t1.Destroy();
            sf.t2.Destroy();
            sf.t3.Destroy();

            if (pArray)
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pArray->refCount)) == 0)
                {
                    BSScript_Array_dtor(pArray);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, pArray, false);
                }
            }
        }
        else
        {
            ErrorLogger* pLogger = pkErrorLogger;
            void* pCapture = this;
            CachedMessage_1427742e0 kMsg;
            BSScript_ICachedErrorMessage_ctor(&kMsg);
            kMsg.vtable = &DAT_143081170;
            kMsg.captured = &pCapture;
            BSFixedString_ctor(kMsg.textBuf);
            BSScript_ErrorLogger_PostCachedError(pLogger, &kMsg, 2);
            BSFixedString_dtor(kMsg.textBuf);
            BSScript_ICachedErrorMessage_dtor(&kMsg);
        }
    }

    arrayVar.Cleanup();
    arrayArg.Destroy();
    destArg.Destroy();
}
}   // namespace f4m_1427742e0

// @f4 0x1427762e0
// BSScript::Internal::CodeTasklet::HandleArrayRemoveLastElement   bsscriptinternalcodetasklet.cpp:2409
namespace f4m_1427762f0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};

class BSBitReader
{
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountType>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{

class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    union
    {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Array;

class Variable
{
    friend class Internal::CodeTasklet;

public:
    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array
{
public:
    volatile long refCount;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSSpinLock lock;
    Variable* pElements;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiLength;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };
};

void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

namespace ByteCode
{

#pragma pack(push, 1)
class Argument
{
public:
    enum Type
    {
        kTypeEmpty = 0,
        kTypeString = 1,
        kTypeInteger = 2,
        kTypeFloat = 3,
        kTypeBool = 4,
        kTypeIdentifier = 5,
        kTypeLocalVar = 6,
        kTypeMemberVar = 7,
        kTypeVar = 8
    };

    union ValUnion
    {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct
        {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static bool ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

namespace Internal
{

class IFuncCallQuery
{
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery
{
public:
    Stack* pStack;
    unsigned char pad18[8];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayRemoveLastElement(BSBitReader& akArgStream);

private:
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
};

}  // namespace Internal
}  // namespace BSScript

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_142d8dfc8;
extern void* DAT_143081368;

void BSScript_Array_dtor(BSScript::Array* apArray);
void MemoryManager_UpdateInitState(uint64_t* pkHeap, int* puiState);
void MemoryManager_Deallocate(uint64_t* pkHeap, void* pvMemory, bool bAligned);
void BSScript_ICachedErrorMessage_ctor(void* apMessage);
void BSScript_ICachedErrorMessage_dtor(void* apMessage);
void BSFixedString_ctor(char* apText);
void BSFixedString_dtor(char* apText);
void BSScript_ErrorLogger_PostCachedError(void* apLogger, void* apMessage, unsigned int eSeverity);

struct CachedMessage_1427762f0
{
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

static inline bool IsArrayType_1427762f0(uint32_t auiType)
{
    return (auiType - 0xb) <= 6 || (auiType >= 0x12 && (auiType & 1) != 0);
}

// src: PC_PDB_2019 0x1427762f0
void BSScript::Internal::CodeTasklet::HandleArrayRemoveLastElement(BSBitReader& akArgStream)
{
    char szMessage[0x400];
    ByteCode::Argument kArg;

    if (ByteCode::Argument::ReadBitStream(kArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount))
    {
        Variable* pVar = 0;
        bool bIsState;
        bool bIsSelf;
        if (GetVarForArgument(kArg, bIsState, bIsSelf, pVar))
        {
            if (pVar == 0 || !IsArrayType_1427762f0(pVar->VarType.rawType32))
            {
                ErrorLogger* pLogger = pkErrorLogger;
                void* pCapture = this;
                CachedMessage_1427762f0 kMsg;
                BSScript_ICachedErrorMessage_ctor(&kMsg);
                kMsg.vtable = &DAT_143081368;
                kMsg.captured = &pCapture;
                BSFixedString_ctor(kMsg.textBuf);
                BSScript_ErrorLogger_PostCachedError(pLogger, &kMsg, 2);
                BSFixedString_dtor(kMsg.textBuf);
                BSScript_ICachedErrorMessage_dtor(&kMsg);
            }
            else
            {
                const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& kRef = pVar->AsArrayReference();
                Array* pArray = 0;
                if (kRef.pObject != 0)
                {
                    pArray = kRef.pObject;
                    _InterlockedIncrement(&pArray->refCount);
                }
                if (pArray != 0)
                {
                    pArray->lock.Lock();
                    uint32_t& ruiLength = pArray->uiLength;
                    if (pArray->uiLength > 0)
                    {
                        uint32_t uiLast = ruiLength - 1;
                        pArray->pElements[uiLast].Cleanup();
                        --ruiLength;
                    }
                    pArray->lock.Unlock();

                    if (_InterlockedDecrement(&pArray->refCount) == 0)
                    {
                        BSScript_Array_dtor(pArray);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, pArray, false);
                    }
                }
                else
                {
                    FormatError(pStack, "Cannot remove elements from a None array", ErrorLogger::kSeverityError, szMessage, sizeof(szMessage));
                    ErrorLogger* pLogger = pkErrorLogger;
                    CachedMessage_1427762f0 kMsg;
                    BSScript_ICachedErrorMessage_ctor(&kMsg);
                    kMsg.vtable = &DAT_142d8dfc8;
                    kMsg.captured = szMessage;
                    BSFixedString_ctor(kMsg.textBuf);
                    BSScript_ErrorLogger_PostCachedError(pLogger, &kMsg, 2);
                    BSFixedString_dtor(kMsg.textBuf);
                    BSScript_ICachedErrorMessage_dtor(&kMsg);
                }
            }
        }
    }
    kArg.Destroy();
}
}   // namespace f4m_1427762f0

// @f4 0x1427772d0
// BSScript::Internal::CodeTasklet::HandleStructSet   bsscriptinternalcodetasklet.cpp:2727
namespace f4m_1427772e0 {
class BSBitReader;
extern void BSFixedString_dtor(BSFixedString __unaligned *) throw();
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);

namespace BSScript {
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned,
                            unsigned) throw();
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      BSFixedString_dtor(reinterpret_cast<BSFixedString __unaligned *>(cValBuffer));
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  union {
    size_t bits;
    unsigned raw;
  } uData;
  TypeInfo() {
    uData.bits = 0;
    uData.raw = 0;
  }
};
class Variable {
  TypeInfo varType;
  size_t value;
  void Cleanup() throw();

public:
  Variable() : value(0) {}
  ~Variable() { Cleanup(); }
};

namespace Internal {
class CodeTasklet;
}
} // namespace BSScript
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_143081708, DAT_1430816c8, DAT_143081688;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(),
                      n * sizeof(T), __alignof(T)));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

struct MemberLookup {
  BSScript::ByteCode::Argument &member;
  BSScript::Internal::CodeTasklet *tasklet;
};
struct LockMember {};
struct UnlockMember {};
inline FunctionMethods *tableOf(const MemberLookup &) { return &DAT_143081688; }
inline FunctionMethods *tableOf(const LockMember &) { return &DAT_1430816c8; }
inline FunctionMethods *tableOf(const UnlockMember &) { return &DAT_143081708; }
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> class BSTThreadScrapFunction {
public:
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
namespace Internal {
class CodeTasklet {
  void *queryState[2];
  class Stack *pStack;
  class VirtualMachine &rkVM;
  class ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  class StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const throw();
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar &, const LockFunc &,
                   const LockFunc &) throw();
  void HandleStructSet(BSBitReader &) throw();
};
// src: PC_PDB_2019 0x1427772e0
void CodeTasklet::HandleStructSet(BSBitReader &arArgStream) throw() {
  ByteCode::Argument structVarArg, memberArg, sourceArg;
  bool valid = true;
  valid = ByteCode::Argument::ReadBitStream(structVarArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  valid = ByteCode::Argument::ReadBitStream(memberArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  valid = ByteCode::Argument::ReadBitStream(sourceArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  Variable source;
  if (valid && ConvertArgument(sourceArg, source)) {
    MemberLookup capture = {memberArg, this};
    const LockFunc unlock = LockFunc(UnlockMember());
    const LockFunc lock = LockFunc(LockMember());
    SetVariable(structVarArg, source, false, GetDestVar(capture), lock, unlock);
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_1427772e0

// @f4 0x142777a50
// BSScript::Internal::CodeTasklet::SetVariable   bsscriptinternalcodetasklet.cpp:2973
namespace f4m_142777a60 {
struct BSScript_TypeInfo {
    unsigned int eRawType;
};

struct BSScript_VarType {
    union {
        BSScript_TypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } uData;
};

struct BSScript_Variable {
    BSScript_VarType VarType;
    unsigned __int64 uiValue;
};

struct BSScript_ByteCode_Argument;
struct BSScript_Internal_CodeTasklet;
struct BSThreadScrapFunction_void_Var;
struct BSThreadScrapFunction_pVar_Var;

bool Internal_CodeTasklet_ConvertArgument(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* arg, BSScript_Variable* pVariable);
bool Internal_CodeTasklet_SetVariable(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* destArg, BSScript_Variable* pVariable, bool bIsLocal, BSThreadScrapFunction_pVar_Var* p_aGetDestVar, BSThreadScrapFunction_void_Var* p_aLockFunc, BSThreadScrapFunction_void_Var* p_aUnlockFunc);
void BSScript_Variable_Cleanup(BSScript_Variable* pVariable);

bool Internal_CodeTasklet_SetVariable_2(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* destArg, const BSScript_ByteCode_Argument* srcArg, bool bIsLocal, BSThreadScrapFunction_pVar_Var* p_aGetDestVar, BSThreadScrapFunction_void_Var* p_aLockFunc, BSThreadScrapFunction_void_Var* p_aUnlockFunc)
{
    BSScript_Variable value;
    value.VarType.uData.pComplexTypeInfo = 0;
    value.VarType.uData.eRawType = 0;
    value.uiValue = 0;
    bool ok = Internal_CodeTasklet_ConvertArgument(pThis, srcArg, &value);
    if (ok)
    {
        ok = Internal_CodeTasklet_SetVariable(pThis, destArg, &value, bIsLocal, p_aGetDestVar, p_aLockFunc, p_aUnlockFunc);
    }
    BSScript_Variable_Cleanup(&value);
    return ok;
}
}   // namespace f4m_142777a60

// @f4 0x142778d00
// BSScript::Internal::CodeTasklet::ConvertArgument   bsscriptinternalcodetasklet.cpp:3356
namespace f4m_142778d10 {
struct FixedString { const char* text; };
struct Argument { int kind; unsigned payload; };
struct TypeInfo {
    union { uintptr_t raw; unsigned type; };
    TypeInfo() {}
    explicit TypeInfo(unsigned value) : raw(0) { type=value; }
};
struct Variable {
    TypeInfo type;
    uintptr_t data;
    explicit Variable(const TypeInfo& kind) : data(0) { type=kind; }
    void exchange(Variable& other) {
        std::swap(type.raw,other.type.raw);
        std::swap(other.data,data);
    }
};
struct Instance { void* type; void* owner; FixedString state; char scriptData[0x18]; Variable fields[1]; };
struct Frame { void* stack; char activation[0x20]; Variable self; };
struct Resolver { char context[0x10]; void* trace; void* owner; void* logger; void* script; Frame* frame; unsigned page; };
extern Variable* BSScript_Variable_QNoneValue();
extern void BSFixedString_ctor(FixedString*);
extern void BSFixedString_dtor(FixedString*);
extern const char* BSFixedString_QString(FixedString*);
extern void ByteCode_Argument_GetVarName(Argument*,FixedString*);
extern void ByteCode_Argument_GetStringLiteral(Argument*,FixedString*);
extern void ByteCode_Argument_GetIntLiteral(Argument*,int*);
extern void ByteCode_Argument_GetFloatLiteral(Argument*,float*);
extern void ByteCode_Argument_GetBoolLiteral(Argument*,bool*);
extern void ByteCode_Argument_GetLocalVarIndex(Argument*,unsigned*);
extern void ByteCode_Argument_GetMemberVarIndex(Argument*,unsigned*);
extern void BSScript_Variable_FromString(Variable*,FixedString*);
extern Instance** BSScript_Variable_AsObjectReference(Variable*);
extern void BSScript_Variable_Cleanup(Variable*);
extern void BSScript_Variable_Assign(Variable*,Variable*);
extern unsigned BSScript_TypeInfo_GetRawType(Variable*);
extern bool BSScript_TypeTraits_TypeMatches(Variable*,void*);
extern bool BSScript_Variable_IsNone(Variable*);
extern Variable* BSScript_Stack_GetStackFrameVariable(void*,Frame*,unsigned,unsigned);
extern int FormatTextBuffer(char*,size_t,const char*,...);
extern void BSScript_FormatError(void*,const char*,unsigned,char*,unsigned);
extern void BSScript_ICachedErrorMessage_ctor(void*);
extern void BSScript_ICachedErrorMessage_dtor(void*);
extern void BSScript_ErrorLogger_PostCachedError(void*,void*,unsigned);
namespace BSScript { namespace Internal {
template<class T> class CachedErrorMessageImpl {
public:
    virtual const char* GetText();
    T text;
    FixedString cache;
};
}}
static inline void report(Resolver* resolver,const char* detail,char* trace) {
    BSScript_FormatError(resolver->trace,detail,2,trace,1024);
    void* logger=resolver->logger;
    typedef BSScript::Internal::CachedErrorMessageImpl<char*> Error;
    union { void* alignment; char bytes[sizeof(Error)]; } storage;
    BSScript_ICachedErrorMessage_ctor(&storage);
    Error* error=new(storage.bytes) Error;
    error->text=trace;
    BSFixedString_ctor(&error->cache);
    BSScript_ErrorLogger_PostCachedError(logger,error,2);
    BSFixedString_dtor(&error->cache);
    BSScript_ICachedErrorMessage_dtor(error);
}
static inline Variable asValue(FixedString* text) {
    TypeInfo kind(2);
    Variable result(kind);
    BSScript_Variable_FromString(&result,text);
    return result;
}
static inline Variable asValue(int number) {
    TypeInfo kind(3);
    Variable result(kind);
    if(BSScript_TypeInfo_GetRawType(&result)==3) result.data=static_cast<unsigned>(number);
    return result;
}
static inline Variable asValue(float number) {
    TypeInfo kind(4);
    Variable result(kind);
    union { unsigned bits; float number; } payload;
    payload.number=number;
    if(BSScript_TypeInfo_GetRawType(&result)==4) result.data=payload.bits;
    return result;
}
static inline Variable asValue(bool flag) {
    TypeInfo kind(5);
    Variable result(kind);
    if(BSScript_TypeInfo_GetRawType(&result)==5) result.data=flag?1:0;
    return result;
}
static inline void assign(Variable* destination,Variable&& source) {
    destination->exchange(source);
    BSScript_Variable_Cleanup(&source);
}
bool Internal_CodeTasklet_ConvertArgument(Resolver* resolver,Argument* argument,Variable* result) {
    bool success=true;
    // Resolve literal operands and references in the current script frame.
    switch(argument->kind) {
    case 0: BSScript_Variable_Assign(result,BSScript_Variable_QNoneValue()); break;
    case 1: {
        FixedString name;
        BSFixedString_ctor(&name);
        ByteCode_Argument_GetVarName(argument,&name);
        char message[1024],trace[1024];
        FormatTextBuffer(message,sizeof(message),"Argument variable \"%s\" was not successfully looked up",BSFixedString_QString(&name));
        report(resolver,message,trace);
        success=false;
        BSFixedString_dtor(&name);
        break;
    }
    case 2: {
        FixedString name;
        BSFixedString_ctor(&name);
        ByteCode_Argument_GetStringLiteral(argument,&name);
        assign(result,asValue(&name));
        BSFixedString_dtor(&name);
        break;
    }
    case 3: {
        int number;
        ByteCode_Argument_GetIntLiteral(argument,&number);
        assign(result,asValue(number));
        break;
    }
    case 4: {
        float number;
        ByteCode_Argument_GetFloatLiteral(argument,&number);
        assign(result,asValue(number));
        break;
    }
    case 5: {
        bool flag;
        ByteCode_Argument_GetBoolLiteral(argument,&flag);
        assign(result,asValue(flag));
        break;
    }
    case 6: {
        unsigned index=0;
        ByteCode_Argument_GetLocalVarIndex(argument,&index);
        Frame* frame=resolver->frame;
        BSScript_Variable_Assign(result,BSScript_Stack_GetStackFrameVariable(frame->stack,frame,index,resolver->page));
        break;
    }
    case 7: {
        unsigned index=0;
        ByteCode_Argument_GetMemberVarIndex(argument,&index);
        switch(index) {
        case 0: BSScript_Variable_Assign(result,&resolver->frame->self); break;
        case 1: {
            Instance* object=*BSScript_Variable_AsObjectReference(&resolver->frame->self);
            if(object) assign(result,asValue(&object->state));
            else {
                char trace[1024];
                report(resolver,"Static functions cannot retrieve object state",trace);
                success=false;
            }
            break;
        }
        default: {
            Variable* receiver=&resolver->frame->self;
            if(BSScript_TypeTraits_TypeMatches(receiver,resolver->owner) && !BSScript_Variable_IsNone(receiver)) {
                Instance* instance=*BSScript_Variable_AsObjectReference(receiver);
                BSScript_Variable_Assign(result,&instance->fields[index-2]);
            } else success=false;
            break;
        }
        }
        break;
    }
    }
    return success;
}
}   // namespace f4m_142778d10

// @f4 0x14277a510
// <lambda_1f3d803f88c5774e6695dfbb76152abf>::operator()   bsscriptinternalcodetasklet.cpp:334
namespace f4m_14277a520 {
// Real name (symbols of the 2019-10-20 PC development build):
// <lambda_1f3d803f88c5774e6695dfbb76152abf>::operator()
// Source: BSScript/BSScriptInternalCodeTasklet.cpp  // src: PC_PDB_2019 0x14277a520

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_14307fe00[];  // "Unimplemented opcode %d - aborting function"  // src: STRING

// Fixed-capacity string: the character buffer is followed by the pointer to
// the text actually in use and its length.  // src: PDB 1.10.155
struct StaticString
{
    char buffer[1024];    // +0x000
    const char* pString;  // +0x400
    uint32_t sLen;        // +0x408
};

// Script run context; only the stack pointer is read.  // src: PDB 1.10.155
struct ScriptRunContext
{
    void* unk00;  // +0x00
    void* unk08;  // +0x08
    void* stack;  // +0x10
};

// State captured by the error-message lambda.  // src: PDB 1.10.155
struct OpcodeError
{
    int* pOpcode;              // +0x00
    ScriptRunContext* context; // +0x08
};

void BSStringT_SPrintF(StaticString* out, const char* fmt, int opcode); // BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF
void BSFixedString_op_shift_left(void* outString, const char* text);              // BSFixedString::operator<<
void BSScript_FormatError(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize); // BSScript::FormatError

void lambda_1f3d803f_op_call(OpcodeError* a_captures, void* a_out)
{
    StaticString serrorBuffer;
    char serrorWithStack[1024];

    serrorBuffer.pString = nullptr;
    serrorBuffer.sLen = 0;
    BSStringT_SPrintF(&serrorBuffer, DAT_14307fe00, *a_captures->pOpcode);

    const char* pString = serrorBuffer.pString;
    const char* errorText = (pString != nullptr) ? pString : (const char*)DAT_142c4bb83;
    BSScript_FormatError(a_captures->context->stack, errorText, 2 /* ERR_ERROR */, serrorWithStack, 0x400);
    BSFixedString_op_shift_left(a_out, serrorWithStack);
}
}   // namespace f4m_14277a520

// @f4 0x14277a5c0
// <lambda_7b19da4d437f57776c7d00a2899d07d0>::operator()   bsscriptinternalcodetasklet.cpp:1254
namespace f4m_14277a5d0 {
// A Fallout 4 string reference; only its body pointer is read here.
class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);

    const char* data;
};

// Parent object of a callback context; only its type info is read.
struct VMCallbackContextOwner {
    uint8_t pad0[0x10];
    void* typeInfo;  // +0x10
};

// A callback context whose first member points at its owner.
struct VMCallbackContext {
    VMCallbackContextOwner* owner;  // +0x00
};

// Reports a runtime error and fills the output buffer with its message.
void BSScript_FormatError(void* context, const char* message, int severity, char* buffer, uint32_t bufferSize);

// Stores the message that two compared values have different types.
void lambda_7b19da4d_op_call(VMCallbackContext* callback, BSFixedString* outValue)
{
    char message[0x400];
    BSScript_FormatError(callback->owner->typeInfo, "Cannot compare non-identical types", 2, message, sizeof(message));
    *outValue = message;
}
}   // namespace f4m_14277a5d0

// @f4 0x14277a620
// <lambda_0bf7f2a013840c8c83f46a5799c25cac>::operator()   bsscriptinternalcodetasklet.cpp:1267
namespace f4m_14277a630 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Arrays cannot be less than another".  src: STRING "Arrays cannot be less than another"
void lambda_0bf7f2a0_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Arrays cannot be less than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a630

// @f4 0x14277a680
// <lambda_732bf4c600b98afda8ae4eec4b5d487b>::operator()   bsscriptinternalcodetasklet.cpp:1277
namespace f4m_14277a690 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Boolean values cannot be less than another".  src: STRING "Boolean values cannot be less than another"
void lambda_732bf4c6_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Boolean values cannot be less than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a690

// @f4 0x14277a6e0
// <lambda_0036e789dfc29f04e3b76a58fd3ed225>::operator()   bsscriptinternalcodetasklet.cpp:1287
namespace f4m_14277a6f0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Object values cannot be less than another".  src: STRING "Object values cannot be less than another"
void lambda_0036e789_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Object values cannot be less than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a6f0

// @f4 0x14277a740
// <lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1>::operator()   bsscriptinternalcodetasklet.cpp:1297
namespace f4m_14277a750 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Struct values cannot be less than another".  src: STRING "Struct values cannot be less than another"
void lambda_3d8bdbfe_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Struct values cannot be less than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a750

// @f4 0x14277a7a0
// <lambda_f2db2796f70b19f4c30c278bc3281ece>::operator()   bsscriptinternalcodetasklet.cpp:1341
namespace f4m_14277a7b0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void lambda_f2db2796_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot compare non-identical types", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a7b0

// @f4 0x14277a800
// <lambda_8862c08c46909a23cce8d7a33c40ca38>::operator()   bsscriptinternalcodetasklet.cpp:1354
namespace f4m_14277a810 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct ErrorLogger;

// Script object whose error logger is at 0x10.
struct ScriptErrorSource
{
    uint8_t pad00[0x10];
    ErrorLogger* logger;  // 0x10
};

void BSScript_FormatError(ErrorLogger* logger, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);
void BSFixedString_op_shift_left(FixedString* string, const char* text);

// Builds the cached error message for comparing arrays.
struct ArrayCompareErrorMessage
{
    ScriptErrorSource* source;

    void lambda_8862c08c_op_call(FixedString* message) const;
};

// Formats the message into a local buffer and stores it in message.
void ArrayCompareErrorMessage::lambda_8862c08c_op_call(FixedString* message) const
{
    char buffer[0x400];
    BSScript_FormatError(source->logger, "Arrays cannot be less than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(message, buffer);
}
}   // namespace f4m_14277a810

// @f4 0x14277a860
// <lambda_5752f5e0f9a89a1dfe55027ce6980f68>::operator()   bsscriptinternalcodetasklet.cpp:1364
namespace f4m_14277a870 {
class BSFixedString_FUN_141b41e70
{
public:
    BSFixedString_FUN_141b41e70& operator=(const char* str);
    const char* data;
};

struct Inner_14277a870 {
    char pad[0x10];
    void* context;
};

struct Owner_14277a870 {
    Inner_14277a870* inner;
    void lambda_5752f5e0_op_call(BSFixedString_FUN_141b41e70* out);
};

void BSScript_FormatError(void* context, const char* fmt, int count, char* buffer, uint32_t size);

void Owner_14277a870::lambda_5752f5e0_op_call(BSFixedString_FUN_141b41e70* out)
{
    char buffer[0x400];
    BSScript_FormatError(inner->context, "Boolean values cannot be less than another", 2, buffer, 0x400);
    *out = buffer;
}
}   // namespace f4m_14277a870

// @f4 0x14277a8c0
// <lambda_d81cd7ed5ded28e18c4da6f6974c8c46>::operator()   bsscriptinternalcodetasklet.cpp:1374
namespace f4m_14277a8d0 {
struct Localization;
struct FixedString;

struct ScriptEnvironment
{
    void* dispatch;
    void* services;
    Localization* localization;
};

struct ObjectComparison
{
    ScriptEnvironment* environment;

    void lambda_d81cd7ed_op_call(FixedString& message) const;
};

void BSScript_FormatError(Localization* localization, const char* message, uint32_t category,
                  char* buffer, uint32_t capacity);
FixedString* BSFixedString_op_shift_left(FixedString* text, const char* value);

void ObjectComparison::lambda_d81cd7ed_op_call(FixedString& message) const
{
    char buffer[1024];
    BSScript_FormatError(environment->localization, "Object values cannot be less than another",
                  2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(&message, buffer);
}
}   // namespace f4m_14277a8d0

// @f4 0x14277a920
// <lambda_ea75c84e5d2afaa7a431055deccf81d1>::operator()   bsscriptinternalcodetasklet.cpp:1384
namespace f4m_14277a930 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Struct values cannot be less than another".  src: STRING "Struct values cannot be less than another"
void lambda_ea75c84e_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Struct values cannot be less than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a930

// @f4 0x14277a980
// <lambda_1f6960099da300d413a1b96512f644fb>::operator()   bsscriptinternalcodetasklet.cpp:1428
namespace f4m_14277a990 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void lambda_1f696009_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot compare non-identical types", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a990

// @f4 0x14277a9e0
// <lambda_7aeb830e2d5a2876b47cd3b64d2d2a89>::operator()   bsscriptinternalcodetasklet.cpp:1441
namespace f4m_14277a9f0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Arrays cannot be greater than another".  src: STRING "Arrays cannot be greater than another"
void lambda_7aeb830e_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277a9f0

// @f4 0x14277aa40
// <lambda_37c06a682adcf3342fb282ac6afd5db7>::operator()   bsscriptinternalcodetasklet.cpp:1451
namespace f4m_14277aa50 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Boolean values cannot be greater than another".  src: STRING "Boolean values cannot be greater than another"
void lambda_37c06a68_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Boolean values cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277aa50

// @f4 0x14277aaa0
// <lambda_03f40d5b7a83646873d4cffcf0f8af1e>::operator()   bsscriptinternalcodetasklet.cpp:1461
namespace f4m_14277aab0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Object values cannot be greater than another".  src: STRING "Object values cannot be greater than another"
void lambda_03f40d5b_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Object values cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277aab0

// @f4 0x14277ab00
// <lambda_b33dd30fb9b734980f23b782f3bebe6a>::operator()   bsscriptinternalcodetasklet.cpp:1471
namespace f4m_14277ab10 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Struct values cannot be greater than another".  src: STRING "Struct values cannot be greater than another"
void lambda_b33dd30f_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Struct values cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277ab10

// @f4 0x14277ab60
// <lambda_99f4dfdd75424bf5d4cf3af2f896c126>::operator()   bsscriptinternalcodetasklet.cpp:1515
namespace f4m_14277ab70 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void lambda_99f4dfdd_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot compare non-identical types", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277ab70

// @f4 0x14277abc0
// <lambda_65e3ac93f1189026038230fd1f852714>::operator()   bsscriptinternalcodetasklet.cpp:1528
namespace f4m_14277abd0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Arrays cannot be greater than another".  src: STRING "Arrays cannot be greater than another"
void lambda_65e3ac93_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277abd0

// @f4 0x14277ac20
// <lambda_a13136b083e1b826292356e960a4a3b3>::operator()   bsscriptinternalcodetasklet.cpp:1538
namespace f4m_14277ac30 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Boolean values cannot be greater than another".  src: STRING "Boolean values cannot be greater than another"
void lambda_a13136b0_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Boolean values cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277ac30

// @f4 0x14277ac80
// <lambda_e13128af6f1cec873d5fc795c32ab6f7>::operator()   bsscriptinternalcodetasklet.cpp:1548
namespace f4m_14277ac90 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Object values cannot be greater than another".  src: STRING "Object values cannot be greater than another"
void lambda_e13128af_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Object values cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277ac90

// @f4 0x14277ace0
// <lambda_05e45791d9c9dae046656640fdcc5915>::operator()   bsscriptinternalcodetasklet.cpp:1558
namespace f4m_14277acf0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Struct values cannot be greater than another".  src: STRING "Struct values cannot be greater than another"
void lambda_05e45791_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Struct values cannot be greater than another", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277acf0

// @f4 0x14277ad40
// <lambda_8faa52d4c5f0e81430a0b2e043af530b>::operator()   bsscriptinternalcodetasklet.cpp:1751
namespace f4m_14277ad50 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array size must be an integer".  src: STRING "Array size must be an integer"
void lambda_8faa52d4_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array size must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277ad50

// @f4 0x14277adb0
// <lambda_3b3fc679c4d2a656a7ca5513e3e141a0>::operator()   bsscriptinternalcodetasklet.cpp:1765
namespace f4m_14277adc0 {
// Real name (Bethesda 1.10.155 PDB, ported by identical body): a lambda's
// operator() used by BSScript::Internal::CachedErrorMessageImpl::GetErrorMsg.
// The lambda captures a pointer to the script run context and the offending
// array size; it formats the "array too small" error message and appends it,
// with the current stack trace, to the output string.  // src: PDB 1.10.155

struct ScriptRunContext {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    void* stack;      // +0x10  // BSScript::Stack
};

// State captured by the error-message lambda.
struct ArraySizeError {
    ScriptRunContext* context; // +0x00
    int arraySize;             // +0x08
};

extern const char DAT_1430802d0[]; // "Array size of %d must be greater then or equal to 0"  // src: STRING

void BSsprintf_f(char* buf, uint32_t bufSize, const char* fmt, ...);   // BSsprintf
void BSFixedString_op_shift_left(void* outString, const char* text);                   // BSFixedString::operator<<
void BSScript_FormatError(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize); // BSScript::FormatError

void lambda_3b3fc679_op_call(ArraySizeError* a_args, void* a_out)
{
    char serror[1024];
    char serrorWithStack[1024];

    BSsprintf_f(serror, 0x400, DAT_1430802d0, a_args->arraySize);
    BSScript_FormatError(a_args->context->stack, serror, 2 /* ERR_ERROR */, serrorWithStack, 0x400);
    BSFixedString_op_shift_left(a_out, serrorWithStack);
}
}   // namespace f4m_14277adc0

// @f4 0x14277ae50
// <lambda_38168a794b3d0ecc11bad366c78afa17>::operator()   bsscriptinternalcodetasklet.cpp:1776
namespace f4m_14277ae60 {
extern const char DAT_143080308[];  // "Array size of %d is too large, must be %u or smaller"

extern int FormatTextBuffer(char* buf, unsigned __int64 size, const char* fmt, ...);
extern void BSScript_FormatError(void* stack, const char* msg, int severity, char* outBuf, unsigned int bufSize);

class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);
};

void lambda_38168a79_op_call(void* a1, BSFixedString* a2)
{
    char serror[1024];
    char serrorWithStack[1024];

    FormatTextBuffer(serror, 0x400, DAT_143080308, *(int*)((char*)a1 + 8), 128);
    BSScript_FormatError(*(void**)((char*)*(void**)a1 + 16), serror, 2, serrorWithStack, 0x400);
    *a2 = serrorWithStack;
}
}   // namespace f4m_14277ae60

// @f4 0x14277aef0
// <lambda_6cc2429acefb064b213f994ad5fddc0f>::operator()   bsscriptinternalcodetasklet.cpp:1811
namespace f4m_14277af00 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot create an array into a non-array variable".  src: STRING "Cannot create an array into a non-array variable"
void lambda_6cc2429a_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot create an array into a non-array variable", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277af00

// @f4 0x14277af50
// <lambda_0d75bd85c27993a12547983c5f26276a>::operator()   bsscriptinternalcodetasklet.cpp:1848
namespace f4m_14277af60 {
struct ScriptErrorSource {
    void* header[2];
    void* translator;
};

struct ScriptErrorContext {
    ScriptErrorSource* source;
};

void BSScript_FormatError(void* translator, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);
void BSFixedString_op_shift_left(void* str, const char* text);

// src: STRING "Cannot get the length of of a non-array variable": formats that script error into a string.
void GetNonArrayLengthError(ScriptErrorContext* context, void* result)
{
    char buffer[1024];
    BSScript_FormatError(context->source->translator, "Cannot get the length of of a non-array variable", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(result, buffer);
}
}   // namespace f4m_14277af60

// @f4 0x14277afb0
// <lambda_e6f311dd80387ab27f02d6370d74f0fe>::operator()   bsscriptinternalcodetasklet.cpp:1888
namespace f4m_14277afc0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array element index must be an integer".  src: STRING "Array element index must be an integer"
void lambda_e6f311dd_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array element index must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277afc0

// @f4 0x14277b010
// <lambda_f264e7f2505fd732903c515b362a8149>::operator()   bsscriptinternalcodetasklet.cpp:1907
namespace f4m_14277b020 {
class BSFixedString;

void BSFixedString_op_shift_left(BSFixedString* string, const char* text); // assigns

struct Logger_14277b020;

void BSScript_FormatError(Logger_14277b020* logger, const char* format, uint32_t severity, char* buffer, uint32_t bufferSize);

struct State_14277b020
{
    uint8_t           unk00[0x10];
    Logger_14277b020* logger; // 0x10
};

struct Context_14277b020
{
    void lambda_f264e7f2_op_call(BSFixedString* message);

    State_14277b020* state; // 0x00
};

// Reports that a non-array variable was indexed and returns the formatted message.
void Context_14277b020::lambda_f264e7f2_op_call(BSFixedString* message)
{
    char buffer[0x400];
    BSScript_FormatError(state->logger, "Variable isn't an array and cannot be indexed", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(message, buffer);
}
}   // namespace f4m_14277b020

// @f4 0x14277b070
// <lambda_e24d17b2ce5946d6143a7c8179e534a9>::operator()   bsscriptinternalcodetasklet.cpp:1956
namespace f4m_14277b080 {
struct ErrorContext {
    uint64_t unk00;
    uint64_t unk08;
    void* messages;
};

struct ErrorReporter {
    ErrorContext* context;
};

void BSScript_FormatError(void* messages, const char* text, uint32_t severity, char* buffer, uint32_t bufferSize);
void BSFixedString_op_shift_left(void* result, const char* text);

// Formats the "index must be an integer" error and hands the text to result.
void lambda_e24d17b2_op_call(ErrorReporter* reporter, void* result) {
    char buffer[1024];
    BSScript_FormatError(reporter->context->messages, "Array element index must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(result, buffer);
}
}   // namespace f4m_14277b080

// @f4 0x14277b0e0
// <lambda_4651b87cc57a2dfcf69d0bfe8de014d9>::operator()   bsscriptinternalcodetasklet.cpp:1966
namespace f4m_14277b0f0 {
// A script variable: its type, then its value.
struct ScriptVariable {
    uint32_t BSScript_TypeInfo_GetRawType() const;

    // The value as an integer, or 0 when the variable holds another type (3 is the integer type).
    int32_t GetInt() const { return BSScript_TypeInfo_GetRawType() == 3 ? intValue : 0; }

    uint64_t type;
    int32_t intValue;
};

struct ResolvedItem;

struct ItemSource {
    void Internal_CodeTasklet_GetArrayElement(void* key, int32_t index, ResolvedItem** result);
};

// Looks an item up by a key and an index taken from a script variable.
struct IndexedLookup {
    ResolvedItem* lambda_4651b87c_op_call(void* key);

    ScriptVariable* index;
    ItemSource* source;
};

// Returns the item the source has for the key at the variable's integer index, or null.
ResolvedItem* IndexedLookup::lambda_4651b87c_op_call(void* key)
{
    int32_t itemIndex = index->GetInt();
    ResolvedItem* result = 0;
    source->Internal_CodeTasklet_GetArrayElement(key, itemIndex, &result);
    return result;
}
}   // namespace f4m_14277b0f0

// @f4 0x14277b150
// <lambda_c295031e45e4f267597ff5b253b39cd7>::operator()   bsscriptinternalcodetasklet.cpp:1976
namespace f4m_14277b160 {
struct Object_14277b160;
struct Object2_14277b160;

struct Object_14277b160
{
    Object2_14277b160* m0; // +0x0
};

struct Object2_14277b160
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSSpinLock_Lock(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object_14277b160* BSScript_Variable_AsArrayReference(void*);
void* BSScript_Array_dtor(void*);

void lambda_c295031e_op_call(void* apArg1, void* apArg2)
{
    Object_14277b160* result = (Object_14277b160*)BSScript_Variable_AsArrayReference(apArg2);
    void* value6 = result->m0;
    if (result->m0 != 0)
    {
        Object2_14277b160* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m0);
        if (value2 != 0)
        {
            BSSpinLock_Lock(&value2->m10, 0);
            if (_InterlockedDecrement((long*)&value2->m0) == 0)
            {
                BSScript_Array_dtor(value2);
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
                return;
            }
        }
        value6 = value2;
    }
}
}   // namespace f4m_14277b160

// @f4 0x14277b1d0
// <lambda_c295031e45e4f267597ff5b253b39cd7>::<helper_func_cdecl>   bsscriptinternalcodetasklet.cpp:1982
namespace f4m_14277b1e0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// An intrusively counted object (count at +0) with a member at +0x10 that is reset below.
struct CountedObject_14277b1e0
{
	volatile long m_refCount;  // 00
	uint32_t      m_unk04;     // 04
	void*         m_unk08;     // 08
	void*         m_member10;  // 10
};

// Returns the global smart pointer to the object.
struct CountedPointer_14277b1e0;
CountedPointer_14277b1e0* BSScript_Variable_AsArrayReference();
// The member's reset, given 0.
void BSSpinLock_Lock(void* a_member, unsigned int a_value);
// The object's destructor (not bound by name in the symbol map).
void BSScript_Array_dtor(CountedObject_14277b1e0* a_object);

// A smart pointer to the object: copying it takes a reference (the release is written out below).
struct CountedPointer_14277b1e0
{
	CountedObject_14277b1e0* m_object;

	CountedPointer_14277b1e0(const CountedPointer_14277b1e0& a_rhs) : m_object(a_rhs.m_object)
	{
		if (a_rhs.m_object)
			_InterlockedIncrement(&a_rhs.m_object->m_refCount);
	}
};

// Takes a reference to the current object, resets its member at +0x10, and drops the reference again; the last
// reference destroys the object and gives its memory back to the game's memory manager.
void lambda_c295031e_f()
{
	CountedPointer_14277b1e0 pointer(*BSScript_Variable_AsArrayReference());

	if (pointer.m_object) {
		CountedObject_14277b1e0* object = pointer.m_object;
		BSSpinLock_Lock(&object->m_member10, 0);
		if (_InterlockedDecrement(&object->m_refCount) == 0) {
			BSScript_Array_dtor(object);
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(object, false);
		}
	}
}
}   // namespace f4m_14277b1e0

// @f4 0x14277b260
// <lambda_a448cbea5ffdafd16e8859655e50e0dd>::operator()   bsscriptinternalcodetasklet.cpp:1984
namespace f4m_14277b270 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

struct BSScriptVariable;
struct BSScriptArray;
struct BSScriptArrayPtr;

const BSScriptArrayPtr& BSScript_Variable_AsArrayReference(const BSScriptVariable* apVar);
void BSScript_Array_dtor(BSScriptArray* apArray);
void MemoryManager_UpdateInitState(void* apManager, int32_t* apInitState);
void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned);

struct BSScriptArray {
    volatile long uiRefCount;
    uint32_t uiPad04[3];
    BSSpinLock kLock;
};

struct BSScriptArrayPtr {
    BSScriptArray* pObject;

    BSScriptArrayPtr(const BSScriptArrayPtr& arOther) {
        if (arOther.pObject) {
            pObject = arOther.pObject;
            _InterlockedIncrement(&pObject->uiRefCount);
        } else {
            pObject = 0;
        }
    }

    void Release() {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0) {
                BSScript_Array_dtor(pObject);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, pObject, false);
            }
        }
    }
};

void lambda_a448cbea_op_call(void* apSelf, const BSScriptVariable& arLockVar)
{
    (void)apSelf;
    BSScriptArrayPtr spArray(BSScript_Variable_AsArrayReference(&arLockVar));
    if (spArray.pObject) {
        spArray.pObject->kLock.Unlock();
    }
    spArray.Release();
}
}   // namespace f4m_14277b270

// @f4 0x14277b320
// <lambda_b32fc1eceb5384f98388d8230715e120>::operator()   bsscriptinternalcodetasklet.cpp:2019
namespace f4m_14277b330 {
struct ScriptErrorSource
{
    void* unk00;
    void* unk08;
    void* stack;
};

void BSScript_FormatError(void* stack, const char* text, int severity, char* buffer, uint32_t bufferSize);
void BSFixedString_op_shift_left(BSFixedString& message, const char* text);

struct ArrayStartIndexError
{
    const ScriptErrorSource* source;

    void lambda_b32fc1ec_op_call(BSFixedString& message) const;
};

// Builds the error text for a non-integer array start index.
void ArrayStartIndexError::lambda_b32fc1ec_op_call(BSFixedString& message) const
{
    char buffer[1024];
    BSScript_FormatError(source->stack, "Array start index must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(message, buffer);
}
}   // namespace f4m_14277b330

// @f4 0x14277b380
// <lambda_71627b815f4f38b6c6be3e97252d45c2>::operator()   bsscriptinternalcodetasklet.cpp:2035
namespace f4m_14277b390 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be searched".  src: STRING "Variable isn't an array and cannot be searched"
void lambda_71627b81_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't an array and cannot be searched", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b390

// @f4 0x14277b3e0
// <lambda_c27e0645b30443d4ea5952b73f0bf516>::operator()   bsscriptinternalcodetasklet.cpp:2050
namespace f4m_14277b3f0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Type of element to find doesn't match array element type".  src: STRING "Type of element to find doesn't match array element type"
void lambda_c27e0645_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Type of element to find doesn't match array element type", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b3f0

// @f4 0x14277b4f0
// <lambda_5442fb5b4d9b249244bebb10cb7a4409>::operator()   bsscriptinternalcodetasklet.cpp:2096
namespace f4m_14277b500 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Struct variable name must be a string".  src: STRING "Struct variable name must be a string"
void lambda_5442fb5b_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Struct variable name must be a string", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b500

// @f4 0x14277b550
// <lambda_ab282576f91eb23b1eb0a56da0565e22>::operator()   bsscriptinternalcodetasklet.cpp:2105
namespace f4m_14277b560 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array start index must be an integer".  src: STRING "Array start index must be an integer"
void lambda_ab282576_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array start index must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b560

// @f4 0x14277b5b0
// <lambda_c940b58bab0630feeb6feb9d3751fdff>::operator()   bsscriptinternalcodetasklet.cpp:2121
namespace f4m_14277b5c0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't an array of structs and cannot be searched".  src: STRING "Variable isn't an array of structs and cannot be searched"
void lambda_c940b58b_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't an array of structs and cannot be searched", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b5c0

// @f4 0x14277b600
// <lambda_231cc2d7ae491f358fb3115e4f4ab8d7>::<lambda_231cc2d7ae491f358fb3115e4f4ab8d7>   bsscriptinternalcodetasklet.cpp:2142
namespace f4m_14277b610 {
void BSFixedString_ctor_2(void*, void*);

void* lambda_231cc2d7_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_2(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277b610

// @f4 0x14277b630
// <lambda_231cc2d7ae491f358fb3115e4f4ab8d7>::operator()   bsscriptinternalcodetasklet.cpp:2135
namespace f4m_14277b640 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, const char* text, int mode, void* out, int size);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* text);
extern "C" const char DAT_143080540;

struct FUN_14277b640_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void lambda_231cc2d7_op_call(FUN_14277b640_Struct* self, void* out)
{
    char buffer[0x400];
    char result[0x400];

    void* text = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 8);
    BSsprintf_f(buffer, 0x400, &DAT_143080540, text);

    void* obj = *reinterpret_cast<void**>(self);
    void* vtableObj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    BSScript_FormatError(vtableObj, buffer, 2, result, 0x400);

    BSFixedString_op_shift_left(out, result);
}
}   // namespace f4m_14277b640

// @f4 0x14277b6d0
// <lambda_135c095b11613df466acaa235bb1737e>::operator()   bsscriptinternalcodetasklet.cpp:2152
namespace f4m_14277b6e0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Type of variable to find doesn't match struct variable type".  src: STRING "Type of variable to find doesn't match struct variable type"
void lambda_135c095b_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Type of variable to find doesn't match struct variable type", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b6e0

// @f4 0x14277b740
// <lambda_14bc8f35ebd88d5bb2deba19bd34df54>::operator()   bsscriptinternalcodetasklet.cpp:2163
namespace f4m_14277b750 {
// Compares two script variables captured by a BSScriptInternalCodeTasklet lambda.

struct BSScriptStruct;

struct BSScriptVariable {
    struct ComplexTypeInfo {
        unsigned int variableIndex; // src: reasoned
    };
    union {
        ComplexTypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } VarType;
    unsigned __int64 uiValue;
};

struct StructSmartPointer {
    BSScriptStruct* pPtr;
};

struct BSScriptStruct {
    volatile long uiRefCount;
    BSSpinLock StructLock;
    void* pType;
    unsigned char bConstructed;
    unsigned char bValid;
};

extern "C" {
StructSmartPointer* BSScript_Variable_AsStructReference(BSScriptVariable* var);
int BSScript_TypeInfo_GetRawType(BSScriptVariable* var);
int Internal_CodeTasklet_CompareVariables(void* tasklet, BSScriptVariable* var, const BSScriptVariable* other);
void BSScript_Struct_dtor(BSScriptStruct* self);
void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
void MemoryManager_Deallocate(void* manager, void* memory, bool zero);
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
}

// src: PC_PDB_2019 0x14277b750 (real symbol <lambda_14bc8f35ebd88d5bb2deba19bd34df54>::operator(), BSScriptInternalCodeTasklet.obj;
// un-nameable static-lambda operator, so a reasoned name is used)
bool CompareBSScriptVariables(const BSScriptVariable* arVar, BSScriptVariable* a2)
{
    StructSmartPointer* ref = BSScript_Variable_AsStructReference(a2);
    BSScriptStruct* pPtr = nullptr;
    if (ref->pPtr != nullptr) {
        pPtr = ref->pPtr;
        _InterlockedIncrement(&pPtr->uiRefCount);
    }
    if (pPtr == nullptr)
        goto notFound;

    pPtr->StructLock.Lock();

    BSScriptVariable* compared = (BSScriptVariable*)pPtr
        + (unsigned __int64)arVar->VarType.pComplexTypeInfo->variableIndex + 2;

    int rawType = 0;
    bool equal = (*(const unsigned char*)arVar->uiValue != 0
                  && ((rawType = BSScript_TypeInfo_GetRawType(compared)) == 0
                      || (((unsigned int)(compared->VarType.eRawType - 11) <= 6
                            || (compared->VarType.eRawType >= 0x12
                                && (compared->VarType.eRawType & 1) != 0)
                            || rawType == 1
                            || (unsigned int)(rawType - 6) <= 1)
                          && compared->uiValue == 0)))
                 || Internal_CodeTasklet_CompareVariables(arVar[1].VarType.pComplexTypeInfo, compared,
                                  (const BSScriptVariable*)arVar[1].uiValue) == 0;

    pPtr->StructLock.Unlock();

    if (_InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        BSScript_Struct_dtor(pPtr);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, pPtr, false);
    }
    return equal;

notFound:
    return false;
}
}   // namespace f4m_14277b750

// @f4 0x14277b890
// <lambda_bd382ebe2d29447078b65b1df3fa26c1>::operator()   bsscriptinternalcodetasklet.cpp:2203
namespace f4m_14277b8a0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array add count must be an integer".  src: STRING "Array add count must be an integer"
void lambda_bd382ebe_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array add count must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b8a0

// @f4 0x14277b8f0
// <lambda_eaaf9a1e013254da6429b6dc662caae0>::operator()   bsscriptinternalcodetasklet.cpp:2220
namespace f4m_14277b900 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be added to".  src: STRING "Variable isn't an array and cannot be added to"
void lambda_eaaf9a1e_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't an array and cannot be added to", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277b900

// @f4 0x14277b950
// <lambda_2a657124b2613bc4f82ab44d0b334ddc>::operator()   bsscriptinternalcodetasklet.cpp:2232
namespace f4m_14277b960 {
struct ScriptErrorContext;
struct InternedString
{
    const char* text;
};

struct ScriptRuntime
{
    void* dispatch;
    void* scriptPolicy;
    ScriptErrorContext* errors;
};

struct ScriptInvocation
{
    ScriptRuntime* runtime;
};

void BSScript_FormatError(ScriptErrorContext* errors, const char* message, uint32_t severity,
                  char* buffer, uint32_t capacity);
InternedString& BSFixedString_op_shift_left(InternedString* result, const char* text);

void lambda_2a657124_op_call(ScriptInvocation* invocation, InternedString* result)
{
    char message[1024];
    BSScript_FormatError(invocation->runtime->errors,
                  "Cannot add values to an array with a negative or zero count",
                  2, message, sizeof(message));
    BSFixedString_op_shift_left(result, message);
}
}   // namespace f4m_14277b960

// @f4 0x14277b9c0
// <lambda_7ee7fcb491e4741902b16b8f32a92ecc>::operator()   bsscriptinternalcodetasklet.cpp:2249
namespace f4m_14277b9d0 {
class BSFixedString;

int  FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(BSFixedString* string, const char* text); // assigns

struct Logger_14277b9d0;

void BSScript_FormatError(Logger_14277b9d0* logger, const char* format, uint32_t severity, char* buffer, uint32_t bufferSize);

struct State_14277b9d0
{
    uint8_t           unk00[0x10];
    Logger_14277b9d0* logger; // 0x10
};

struct Array_14277b9d0
{
    uint8_t  unk00[0x28];
    uint32_t size; // 0x28
};

struct Context_14277b9d0
{
    void lambda_7ee7fcb4_op_call(BSFixedString* message);

    Array_14277b9d0** array; // 0x00
    uint32_t*         count; // 0x08
    State_14277b9d0*  state; // 0x10
};

// Reports that the array cannot grow by the requested count and returns the formatted message.
void Context_14277b9d0::lambda_7ee7fcb4_op_call(BSFixedString* message)
{
    char format[0x400];
    FormatTextBuffer(format, sizeof(format), "Array has %u elements out of a maximum of %u and cannot be expanded to add %u more items",
                     (*array)->size, 0x80, *count);
    char buffer[0x400];
    BSScript_FormatError(state->logger, format, 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(message, buffer);
}
}   // namespace f4m_14277b9d0

// @f4 0x14277ba70
// <lambda_b223b0b06990ca72d0f0d072b1d5d19a>::operator()   bsscriptinternalcodetasklet.cpp:2306
namespace f4m_14277ba80 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array insert position must be an integer".  src: STRING "Array insert position must be an integer"
void lambda_b223b0b0_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array insert position must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277ba80

// @f4 0x14277bad0
// <lambda_8f75d0740b5c1921ac319b8ae7fec9d8>::operator()   bsscriptinternalcodetasklet.cpp:2323
namespace f4m_14277bae0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be inserted into".  src: STRING "Variable isn't an array and cannot be inserted into"
void lambda_8f75d074_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't an array and cannot be inserted into", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277bae0

// @f4 0x14277bb30
// <lambda_de09c78a4229023cf45e56cac56fa01c>::operator()   bsscriptinternalcodetasklet.cpp:2336
namespace f4m_14277bb40 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot insert a value into an array with a negative index".  src: STRING "Cannot insert a value into an array with a negative index"
void lambda_de09c78a_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot insert a value into an array with a negative index", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277bb40

// @f4 0x14277bb90
// <lambda_f096702f25223fa3b599c8bf13f939fd>::operator()   bsscriptinternalcodetasklet.cpp:2354
namespace f4m_14277bba0 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct BSFixedString;
struct ScriptStack;

struct ErrorSource
{
    void* unk00;
    void* unk08;
    ScriptStack* stack;
};

void BSScript_FormatError(ScriptStack* stack, const char* text, uint32_t severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(BSFixedString* string, const char* text);

struct ArrayFullError
{
    const ErrorSource* source;

    void lambda_f096702f_op_call(BSFixedString* message) const;
};

// Builds the "array is full" error text (128-element limit), decorates it with the
// script stack, and stores the result in the message string.
void ArrayFullError::lambda_f096702f_op_call(BSFixedString* message) const
{
    char text[1024];
    FormatTextBuffer(text, sizeof(text), "Array is full with %u elements and cannot be expanded to add more items", 128);
    char buffer[1024];
    BSScript_FormatError(source->stack, text, 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(message, buffer);
}
}   // namespace f4m_14277bba0

// @f4 0x14277bc30
// <lambda_9685fa74d0b4cd35e0a012cb13d9f54f>::operator()   bsscriptinternalcodetasklet.cpp:2366
namespace f4m_14277bc40 {
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, const char* src, int mode, char* out, int outSize);
extern "C" void BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_143080830[];

struct FUN_14277bc40_Struct {
    uint32_t* unk00;
    uint32_t* unk08;
    uint64_t unk10;
};

extern "C" void lambda_9685fa74_op_call(FUN_14277bc40_Struct* self, void* out)
{
    uint32_t* p8 = self->unk08;
    uint32_t count = *p8;
    if (count != 0) {
        count = count - 1;
    } else {
        count = 0;
    }

    uint32_t* p0 = self->unk00;
    uint32_t value = *p0;

    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, DAT_143080830, value, count);

    uint64_t* p10 = reinterpret_cast<uint64_t*>(self->unk10);
    void* obj = reinterpret_cast<void*>(p10[2]);

    char outBuffer[0x400];
    BSScript_FormatError(obj, buffer, 2, outBuffer, 0x400);

    BSFixedString_op_shift_left(out, outBuffer);
}
}   // namespace f4m_14277bc40

// @f4 0x14277bce0
// <lambda_fffb0ebd51131490b2c1433b88f00147>::operator()   bsscriptinternalcodetasklet.cpp:2425
namespace f4m_14277bcf0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be removed from".  src: STRING "Variable isn't an array and cannot be removed from"
void lambda_fffb0ebd_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't an array and cannot be removed from", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277bcf0

// @f4 0x14277bd40
// <lambda_713d9943db73cdb801da7341722ad9a2>::operator()   bsscriptinternalcodetasklet.cpp:2471
namespace f4m_14277bd50 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array remove position must be an integer".  src: STRING "Array remove position must be an integer"
void lambda_713d9943_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array remove position must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277bd50

// @f4 0x14277bda0
// <lambda_3961a85e44cb6cac9ccd75dcc6db6833>::operator()   bsscriptinternalcodetasklet.cpp:2480
namespace f4m_14277bdb0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Array remove count must be an integer".  src: STRING "Array remove count must be an integer"
void lambda_3961a85e_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Array remove count must be an integer", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277bdb0

// @f4 0x14277be00
// <lambda_e70861b18baf45189c3e68218d25319f>::operator()   bsscriptinternalcodetasklet.cpp:2497
namespace f4m_14277be10 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be removed from".  src: STRING "Variable isn't an array and cannot be removed from"
void lambda_e70861b1_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't an array and cannot be removed from", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277be10

// @f4 0x14277be60
// <lambda_2694ca287ec6da7f9b47c8132d87907b>::operator()   bsscriptinternalcodetasklet.cpp:2511
namespace f4m_14277be70 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot remove values from an array with a negative index".  src: STRING "Cannot remove values from an array with a negative index"
void lambda_2694ca28_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot remove values from an array with a negative index", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277be70

// @f4 0x14277bec0
// <lambda_20df7b2a95b034a263939c11825c18b0>::operator()   bsscriptinternalcodetasklet.cpp:2520
namespace f4m_14277bed0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot remove values from an array with a negative or zero count".  src: STRING "Cannot remove values from an array with a negative or zero count"
void lambda_20df7b2a_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot remove values from an array with a negative or zero count", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277bed0

// @f4 0x14277bf30
// <lambda_aa90b4a2ed4bb178d0cb7ef422babf77>::operator()   bsscriptinternalcodetasklet.cpp:2538
namespace f4m_14277bf40 {
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, const char* src, int mode, char* out, int outSize);
extern "C" void BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_1430809c8[];

struct FUN_14277bc40_Struct {
    uint32_t* unk00;
    uint32_t* unk08;
    uint64_t unk10;
};

extern "C" void lambda_aa90b4a2_op_call(FUN_14277bc40_Struct* self, void* out)
{
    uint32_t* p8 = self->unk08;
    uint32_t count = *p8;
    if (count != 0) {
        count = count - 1;
    } else {
        count = 0;
    }

    uint32_t* p0 = self->unk00;
    uint32_t value = *p0;

    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, DAT_1430809c8, value, count);

    uint64_t* p10 = reinterpret_cast<uint64_t*>(self->unk10);
    void* obj = reinterpret_cast<void*>(p10[2]);

    char outBuffer[0x400];
    BSScript_FormatError(obj, buffer, 2, outBuffer, 0x400);

    BSFixedString_op_shift_left(out, outBuffer);
}
}   // namespace f4m_14277bf40

// @f4 0x14277bfe0
// <lambda_cb6ba69900f6b169d1ff78cedb6e3c0b>::operator()   bsscriptinternalcodetasklet.cpp:2596
namespace f4m_14277bff0 {
struct ScriptStack;
struct BSFixedString;

void BSScript_FormatError(ScriptStack* stack, const char* text, int severity, char* buffer, uint32_t bufferSize);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);

struct StackHolder
{
    void* unk00;
    void* unk08;
    ScriptStack* stack;
};

struct ClearArrayErrorCapture
{
    const StackHolder* source;

    void lambda_cb6ba699_op_call(BSFixedString* message) const;
};

// Formats the "cannot clear a non-array variable" script error for the captured stack into a message string.
void ClearArrayErrorCapture::lambda_cb6ba699_op_call(BSFixedString* message) const
{
    char buffer[1024];
    BSScript_FormatError(source->stack, "Variable isn't an array and cannot cleared", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(message, buffer);
}
}   // namespace f4m_14277bff0

// @f4 0x14277c040
// <lambda_31d423451e709a3813235b0bc31fab03>::operator()   bsscriptinternalcodetasklet.cpp:2661
namespace f4m_14277c050 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot create a struct into a non-struct variable".  src: STRING "Cannot create a struct into a non-struct variable"
void lambda_31d42345_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot create a struct into a non-struct variable", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277c050

// @f4 0x14277c0a0
// <lambda_3ec8a23c50d51adfa49836b5c1935944>::operator()   bsscriptinternalcodetasklet.cpp:2699
namespace f4m_14277c0b0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Variable isn't a struct and therefore has no member variables".  src: STRING "Variable isn't a struct and therefore has no member variables"
void lambda_3ec8a23c_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Variable isn't a struct and therefore has no member variables", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277c0b0

// @f4 0x14277c110
// <lambda_b39e63306dfe21c8d851a1aba608fa50>::operator()   bsscriptinternalcodetasklet.cpp:2740
namespace f4m_14277c120 {
struct Context_14277c120 {
    void* names;   // 00
    void* table;   // 08
};
void BSFixedString_ctor(void* name);
void ByteCode_Argument_GetStringLiteral(void* names, void* name);
void Internal_CodeTasklet_GetStructVariable(void* table, void* key, void* name, void** result);
void BSFixedString_dtor(void* name);

// Looks the key up (Internal_CodeTasklet_GetStructVariable) under the context's current name (ByteCode_Argument_GetStringLiteral); null when not found.
void* lambda_b39e6330_op_call(Context_14277c120* context, void* key)
{
    char name[8];
    BSFixedString_ctor(name);
    ByteCode_Argument_GetStringLiteral(context->names, name);
    void* result = 0;
    Internal_CodeTasklet_GetStructVariable(context->table, key, name, &result);
    BSFixedString_dtor(name);
    return result;
}
}   // namespace f4m_14277c120

// @f4 0x14277c180
// <lambda_76127435f1e52d9569cb10294889d615>::operator()   bsscriptinternalcodetasklet.cpp:2750
namespace f4m_14277c190 {
struct Object_14277c190;
struct Object2_14277c190;

struct Object_14277c190
{
    Object2_14277c190* m0; // +0x0
};

struct Object2_14277c190
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSSpinLock_Lock(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object_14277c190* BSScript_Variable_AsStructReference(void*);
void* BSScript_Struct_dtor(void*);

void lambda_76127435_op_call(void* apArg1, void* apArg2)
{
    Object_14277c190* result = (Object_14277c190*)BSScript_Variable_AsStructReference(apArg2);
    void* value6 = result->m0;
    if (result->m0 != 0)
    {
        Object2_14277c190* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m0);
        if (value2 != 0)
        {
            BSSpinLock_Lock(&value2->m4, 0);
            if (_InterlockedDecrement((long*)&value2->m0) == 0)
            {
                BSScript_Struct_dtor(value2);
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
                return;
            }
        }
        value6 = value2;
    }
}
}   // namespace f4m_14277c190

// @f4 0x14277c200
// <lambda_76127435f1e52d9569cb10294889d615>::<helper_func_cdecl>   bsscriptinternalcodetasklet.cpp:2756
namespace f4m_14277c210 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// An intrusively counted object (count at +0) with a member at +4 that is reset below.
struct CountedObject_14277c210
{
	volatile long m_refCount;  // 00
	uint32_t      m_member04;  // 04
};

// Returns the global smart pointer to the object.
struct CountedPointer_14277c210;
CountedPointer_14277c210* BSScript_Variable_AsStructReference();
// The member's reset, given 0.
void BSSpinLock_Lock(void* a_member, unsigned int a_value);
// The object's destructor (not bound by name in the symbol map).
void BSScript_Struct_dtor(CountedObject_14277c210* a_object);

// A smart pointer to the object: copying it takes a reference (the release is written out below).
struct CountedPointer_14277c210
{
	CountedObject_14277c210* m_object;

	CountedPointer_14277c210(const CountedPointer_14277c210& a_rhs) : m_object(a_rhs.m_object)
	{
		if (a_rhs.m_object)
			_InterlockedIncrement(&a_rhs.m_object->m_refCount);
	}
};

// Takes a reference to the current object, resets its member at +4, and drops the reference again; the last
// reference destroys the object and gives its memory back to the game's memory manager.
void lambda_76127435_f()
{
	CountedPointer_14277c210 pointer(*BSScript_Variable_AsStructReference());

	if (pointer.m_object) {
		CountedObject_14277c210* object = pointer.m_object;
		BSSpinLock_Lock(&object->m_member04, 0);
		if (_InterlockedDecrement(&object->m_refCount) == 0) {
			BSScript_Struct_dtor(object);
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(object, false);
		}
	}
}
}   // namespace f4m_14277c210

// @f4 0x14277c290
// <lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>::operator()   bsscriptinternalcodetasklet.cpp:2758
namespace f4m_14277c2a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSScript_Struct_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct Struct {
    long refCount;
    BSSpinLock lock;
};

struct StructPtr {
    Struct* ptr;
};

StructPtr* BSScript_Variable_AsStructReference(void* var);

void lambda_d2f89bfd_op_call(void* closure, void* var)
{
    StructPtr* result = BSScript_Variable_AsStructReference(var);
    Struct* value6 = result->ptr;
    if (result->ptr != 0)
    {
        Struct* value2 = result->ptr;
        _InterlockedIncrement(&result->ptr->refCount);
        if (value2 != 0)
        {
            value2->lock.Unlock();
            if (_InterlockedDecrement(&value2->refCount) == 0)
            {
                BSScript_Struct_dtor(value2);
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
            }
        }
        value6 = value2;
    }
}
}   // namespace f4m_14277c2a0

// @f4 0x14277c340
// <lambda_c78f3e46052c1effbaed723d3a0a4245>::<lambda_c78f3e46052c1effbaed723d3a0a4245>   bsscriptinternalcodetasklet.cpp:2841
namespace f4m_14277c350 {
void BSFixedString_ctor_2(void*, void*);

void* lambda_c78f3e46_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_2(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277c350

// @f4 0x14277c370
// <lambda_c78f3e46052c1effbaed723d3a0a4245>::operator()   bsscriptinternalcodetasklet.cpp:2835
namespace f4m_14277c380 {
struct LocalizationService;

struct FixedString
{
    const void* entry;
};

struct ScriptMessageOwner
{
    void* dispatch;
    void* scriptState;
    LocalizationService* localization;
};

struct AssignmentError
{
    ScriptMessageOwner* owner;
    FixedString variableName;
};

const char* BSFixedString_QString(const FixedString* string);
int BSsprintf_f(char* buffer, size_t capacity, const char* format, ...);
void BSScript_FormatError(LocalizationService* localization, const char* source,
                   uint32_t options, char* destination, uint32_t capacity);
FixedString* BSFixedString_op_shift_left(FixedString* string, const char* text);

void lambda_c78f3e46_op_call(const AssignmentError* error, FixedString& message)
{
    char source[1024];
    char translated[1024];
    BSsprintf_f(source, sizeof(source),
                  "Assigning None to a non-object variable named \"%s\"",
                  BSFixedString_QString(&error->variableName));
    BSScript_FormatError(error->owner->localization, source, 1, translated, sizeof(translated));
    BSFixedString_op_shift_left(&message, translated);
}
}   // namespace f4m_14277c380

// @f4 0x14277c400
// <lambda_b27aa35e62aed7fdf548ae3121233188>::<lambda_b27aa35e62aed7fdf548ae3121233188>   bsscriptinternalcodetasklet.cpp:2856
namespace f4m_14277c410 {
void BSFixedString_ctor_2(void*, void*);

void* lambda_b27aa35e_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_2(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277c410

// @f4 0x14277c430
// <lambda_b27aa35e62aed7fdf548ae3121233188>::operator()   bsscriptinternalcodetasklet.cpp:2850
namespace f4m_14277c440 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, const char* text, int mode, void* out, int size);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* text);
extern "C" const char DAT_143080b08;

struct FUN_14277b640_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void lambda_b27aa35e_op_call(FUN_14277b640_Struct* self, void* out)
{
    char buffer[0x400];
    char result[0x400];

    void* text = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 8);
    BSsprintf_f(buffer, 0x400, &DAT_143080b08, text);

    void* obj = *reinterpret_cast<void**>(self);
    void* vtableObj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    BSScript_FormatError(vtableObj, buffer, 2, result, 0x400);

    BSFixedString_op_shift_left(out, result);
}
}   // namespace f4m_14277c440

// @f4 0x14277c4c0
// <lambda_be5583c8170254d249223e895b42877f>::<lambda_be5583c8170254d249223e895b42877f>   bsscriptinternalcodetasklet.cpp:2870
namespace f4m_14277c4d0 {
void BSFixedString_ctor_2(void*, void*);

void* lambda_be5583c8_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_2(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277c4d0

// @f4 0x14277c4f0
// <lambda_be5583c8170254d249223e895b42877f>::operator()   bsscriptinternalcodetasklet.cpp:2863
namespace f4m_14277c500 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, void* a, uint32_t b, void* c, uint32_t d);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" char DAT_143080b40;

struct Cls_14277c500 {
    void* vtable;
};

extern "C" void* lambda_be5583c8_op_call(Cls_14277c500* self, void* out)
{
    void* rax = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 8);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, &DAT_143080b40, rax);
    void* vtable = self->vtable;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    char buffer2[0x400];
    BSScript_FormatError(fn, buffer, 1, buffer2, 0x400);
    return BSFixedString_op_shift_left(out, buffer2);
}
}   // namespace f4m_14277c500

// @f4 0x14277c590
// <lambda_87f131a239ae71be3ebd263eba470384>::operator()   bsscriptinternalcodetasklet.cpp:2909
namespace f4m_14277c5a0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Self variable is read-only, cannot assign a value to it".  src: STRING "Self variable is read-only, cannot assign a value to it"
void lambda_87f131a2_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Self variable is read-only, cannot assign a value to it", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277c5a0

// @f4 0x14277c5f0
// <lambda_82350808aee40d100b72cd39ca845d3f>::operator()   bsscriptinternalcodetasklet.cpp:2929
namespace f4m_14277c600 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot set an object to a non-string state".  src: STRING "Cannot set an object to a non-string state"
void lambda_82350808_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot set an object to a non-string state", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277c600

// @f4 0x14277c640
// <lambda_dc3cd416a2837e453f35a6b8fbc48ea4>::<lambda_dc3cd416a2837e453f35a6b8fbc48ea4>   bsscriptinternalcodetasklet.cpp:3267
namespace f4m_14277c650 {
// A small list header: cleared as a pointer and as a count.
struct List_14277c650
{
    void Clear()
    {
        head = NULL;
        count = 0;
        tail = NULL;
    }

    union
    {
        void*    head;  // 0x00
        uint32_t count; // 0x00
    };
    void* tail;         // 0x08
};

void BSScript_Variable_Assign(List_14277c650* list, void* source);

struct Object_14277c650
{
    Object_14277c650* lambda_dc3cd416_ctor(void* owner, void* source, void* const* extra); // constructor

    void*          owner; // 0x00
    List_14277c650 list;  // 0x08
    void*          extra; // 0x18
};

Object_14277c650* Object_14277c650::lambda_dc3cd416_ctor(void* o, void* source, void* const* e)
{
    owner = o;
    list.Clear();
    BSScript_Variable_Assign(&list, source);
    extra = *e;
    return this;
}
}   // namespace f4m_14277c650

// @f4 0x14277c690
// <lambda_dc3cd416a2837e453f35a6b8fbc48ea4>::operator()   bsscriptinternalcodetasklet.cpp:3256
namespace f4m_14277c6a0 {
extern uint8_t DAT_143080bf0[];

void BSsprintf_f(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_ctor(uint64_t);
void BSFixedString_dtor(uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSScript_FormatError(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);
void BSScript_TypeAsString(uint64_t, uint64_t);

void lambda_dc3cd416_op_call(int64_t *arg1, uint64_t arg2)
{
    uint64_t value1;
    uint64_t value2;
    uint8_t value3 [8];
    uint8_t value4 [8];
    uint8_t value5 [1024];
    uint8_t value6 [1024];

    BSFixedString_ctor((uint64_t)(value4));
    BSFixedString_ctor((uint64_t)(value3));
    BSScript_TypeAsString((uint64_t)(arg1 + 1), (uint64_t)(value4));
    BSScript_TypeAsString((uint64_t)(arg1 + 3), (uint64_t)(value3));
    value1 = BSFixedString_QString((uint64_t)(value3));
    value2 = BSFixedString_QString((uint64_t)(value4));
    BSsprintf_f((uint64_t)(value5), (uint64_t)(0x400), (uint64_t)(DAT_143080bf0), (uint64_t)(value2), (uint64_t)(value1));
    BSScript_FormatError((uint64_t)(*(uint64_t *)(*arg1 + 0x10)), (uint64_t)(value5), (uint64_t)(2), (uint64_t)(value6), (uint32_t)(0x400));
    BSFixedString_op_shift_left((uint64_t)(arg2), (uint64_t)(value6));
    BSFixedString_dtor((uint64_t)(value3));
    BSFixedString_dtor((uint64_t)(value4));
    return;
}
}   // namespace f4m_14277c6a0

// @f4 0x14277c7a0
// <lambda_db105bbcf6b344a998e2a712c4aaf918>::operator()   bsscriptinternalcodetasklet.cpp:3633
namespace f4m_14277c7b0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot access a variable of a None struct".  src: STRING "Cannot access a variable of a None struct"
void lambda_db105bbc_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot access a variable of a None struct", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277c7b0

// @f4 0x14277c810
// <lambda_df72233bb555817fc5d61a5aef375967>::operator()   bsscriptinternalcodetasklet.cpp:3643
namespace f4m_14277c820 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct FUN_14277c820_Name {
    char unknown0[0x10];
    char text[8];
};

struct FUN_14277c820_Sink {
    char unknown0[0x10];
    void* handler;
};

struct FUN_14277c820_Owner {
    FUN_14277c820_Name** name;
    void* object;
    FUN_14277c820_Sink* sink;

    void lambda_df72233b_op_call(BSFixedString* result);
};

const char* BSFixedString_QString(void* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_FormatError(void* handler, const char* text, int mode, char* output, uint32_t outputSize);

extern const char DAT_143080da8[];

// Builds a formatted description from the object and owner names, passes it through the handler and stores the result.
void FUN_14277c820_Owner::lambda_df72233b_op_call(BSFixedString* result)
{
    char formatted[0x400];
    char output[0x400];
    const char* objectName = BSFixedString_QString(object);
    const char* ownerName = BSFixedString_QString((char*)*name + 0x10);
    FormatTextBuffer(formatted, sizeof(formatted), DAT_143080da8, ownerName, objectName);
    BSScript_FormatError(sink->handler, formatted, 2, output, sizeof(output));
    *result = output;
}
}   // namespace f4m_14277c820

// @f4 0x14277c8d0
// <lambda_55b0c554b1350278029c169d86615681>::operator()   bsscriptinternalcodetasklet.cpp:3656
namespace f4m_14277c8e0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void BSScript_FormatError(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_op_shift_left(Output* out, const char* text);

// Reports "Cannot access a member variable of a non-struct variable".  src: STRING "Cannot access a member variable of a non-struct variable"
void lambda_55b0c554_op_call(Caller* caller, Output* out)
{
    char buffer[0x400];
    BSScript_FormatError(caller->machine->log, "Cannot access a member variable of a non-struct variable", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14277c8e0

// @f4 0x14277c940
// <lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26>::operator()   bsscriptinternalcodetasklet.cpp:3924
namespace f4m_14277c950 {
// Real name (Bethesda 1.10.155 PDB, ported by identical body): the error-message
// lambda of BSScript::Internal::CodeTasklet::FindArrayElementImpl. It formats the
// "array start index out of range" error with the current stack trace and appends
// it to the cached message string.  // src: PDB 1.10.155

extern const char DAT_143080e20[];  // "Array start index %d is out of range (%d-%u)"  // src: STRING

// The dynamic array of script variables at the tail of BSScript::Array.
// src: PDB 1.10.155
struct ScriptArrayElements
{
    void* data;             // +0x00
    uint32_t capacity;      // +0x08
    uint32_t pad0C;         // +0x0C
    uint32_t size;          // +0x10 element count
    uint32_t pad14;         // +0x14
};

// BSScript::Array, as far as the element count is concerned.  // src: PDB 1.10.155
struct ScriptArray
{
    uint32_t uiRefCount;            // +0x00 BSIntrusiveRefCounted
    uint32_t pad04;                 // +0x04
    uint64_t elementType;           // +0x08 BSScript::TypeInfo
    uint32_t owningThread;          // +0x10 BSSpinLock::owningThread
    uint32_t lockCount;             // +0x14 BSSpinLock::lockCount
    ScriptArrayElements elements;   // +0x18
};

// BSTSmartPointer<BSScript::Array> is just the pointer.  // src: PDB 1.10.155
struct ScriptArrayPtr
{
    ScriptArray* pPtr;  // +0x00
};

// BSScript::Internal::CodeTasklet; only the stack pointer is read.  // src: PDB 1.10.155
struct CodeTasklet
{
    uint32_t uiRefCount;  // +0x00 BSIntrusiveRefCounted
    uint32_t pad04;       // +0x04
    void* vftable;        // +0x08 IFuncCallQuery
    void* pStack;         // +0x10 BSScript::Stack
};

// What the error-message lambda captured.  // src: PDB 1.10.155
struct FindArrayElementError
{
    int* aStartIndex;                    // +0x00
    bool* aReverseFind;                  // +0x08
    const ScriptArrayPtr* aspArray;      // +0x10
    CodeTasklet* __this;                 // +0x18
};

int BSsprintf_f(char* buf, uint64_t bufSize, const char* fmt, ...);  // BSsprintf
void BSFixedString_op_shift_left(void* outString, const char* text);                 // BSFixedString::operator<<
void BSScript_FormatError(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize);  // BSScript::FormatError

void lambda_59e0bd90_op_call(FindArrayElementError* a_captures, void* a_out)
{
    char error[1024];
    char errorWithStack[1024];

    BSsprintf_f(error, 0x400, DAT_143080e20,
        *a_captures->aStartIndex,
        *a_captures->aReverseFind ? -1 : 0,
        a_captures->aspArray->pPtr->elements.size - 1);
    BSScript_FormatError(a_captures->__this->pStack, error, 2 /* ERR_ERROR */, errorWithStack, 0x400);
    BSFixedString_op_shift_left(a_out, errorWithStack);
}
}   // namespace f4m_14277c950

// @f4 0x14277d9a0
// BSScript::ErrorLogger::PostError<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >   bsscripterrorlogger.h:236
namespace f4m_14277d9b0 {
extern char DAT_143080f78;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080f78;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277d9b0

// @f4 0x14277da20
// BSScript::ErrorLogger::PostError<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >   bsscripterrorlogger.h:236
namespace f4m_14277da30 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_143081068[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_2(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.dispatch = DAT_143081068;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError(log, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_14277da30

// @f4 0x14277daa0
// BSScript::ErrorLogger::PostError<<lambda_05e45791d9c9dae046656640fdcc5915> >   bsscripterrorlogger.h:236
namespace f4m_14277dab0 {
extern char DAT_1430810f8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430810f8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277dab0

// @f4 0x14277db20
// BSScript::ErrorLogger::PostError<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >   bsscripterrorlogger.h:236
namespace f4m_14277db30 {
extern char DAT_143080f48;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_4(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080f48;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277db30

// @f4 0x14277dba0
// BSScript::ErrorLogger::PostError<<lambda_0d75bd85c27993a12547983c5f26276a> >   bsscripterrorlogger.h:236
namespace f4m_14277dbb0 {
extern char DAT_143081170;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_5(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081170;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277dbb0

// @f4 0x14277dc20
// BSScript::ErrorLogger::PostError<<lambda_135c095b11613df466acaa235bb1737e> >   bsscripterrorlogger.h:236
namespace f4m_14277dc30 {
extern char DAT_143081278;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_6(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081278;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277dc30

// @f4 0x14277dca0
// BSScript::ErrorLogger::PostError<<lambda_1f3d803f88c5774e6695dfbb76152abf> >   bsscripterrorlogger.h:236
namespace f4m_14277dcb0 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* vtable;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_143080f18[];

CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
FixedString* BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_7(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.vtable = DAT_143080f18;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError(log, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_14277dcb0

// @f4 0x14277dd20
// BSScript::ErrorLogger::PostError<<lambda_1f6960099da300d413a1b96512f644fb> >   bsscripterrorlogger.h:236
namespace f4m_14277dd30 {
// Forward declarations for types not in shared headers

struct BSScript_ICachedErrorMessage_vtbl;  // src: PDB 1.10.155

struct BSScript_ICachedErrorMessage  // src: PDB 1.10.155
{
    BSScript_ICachedErrorMessage_vtbl *__vftable;
};

struct CachedErrorMessageImpl_lambda : BSScript_ICachedErrorMessage  // src: reasoned
{
    const void *m_functor;
};

struct BSScript_ErrorLogger;  // src: PDB 1.10.155

struct PostErrorLocals  // src: reasoned
{
    CachedErrorMessageImpl_lambda cachedMsg;
    BSFixedString fixedStr;
};

// Callee declarations
extern void __fastcall BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage *pThis);
extern void __fastcall BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage *pThis);
extern void __fastcall BSFixedString_ctor(BSFixedString *pThis);
extern void __fastcall BSFixedString_dtor(BSFixedString *pThis);
extern void __fastcall BSScript_ErrorLogger_PostCachedError(BSScript_ErrorLogger *pThis, BSScript_ICachedErrorMessage *pError, unsigned int aSeverity);

// Vtable for CachedErrorMessageImpl lambda
extern const void *DAT_143081020;

void __fastcall BSScript_ErrorLogger_PostError_8(
    BSScript_ErrorLogger *pThis,
    const void *aFunctorOrString,
    unsigned int aSeverity)
{
    PostErrorLocals locals;

    BSScript_ICachedErrorMessage_ctor(&locals.cachedMsg);
    locals.cachedMsg.__vftable = (BSScript_ICachedErrorMessage_vtbl *)&DAT_143081020;
    locals.cachedMsg.m_functor = aFunctorOrString;
    BSFixedString_ctor(&locals.fixedStr);
    BSScript_ErrorLogger_PostCachedError(pThis, &locals.cachedMsg, aSeverity);
    BSFixedString_dtor(&locals.fixedStr);
    BSScript_ICachedErrorMessage_dtor(&locals.cachedMsg);
}
}   // namespace f4m_14277dd30

// @f4 0x14277dda0
// BSScript::ErrorLogger::PostError<<lambda_20df7b2a95b034a263939c11825c18b0> >   bsscripterrorlogger.h:236
namespace f4m_14277ddb0 {
extern char DAT_1430813e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_9(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430813e0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277ddb0

// @f4 0x14277de20
// BSScript::ErrorLogger::PostError<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >   bsscripterrorlogger.h:236
namespace f4m_14277de30 {
extern char DAT_143081260;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_10(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081260;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277de30

// @f4 0x14277dea0
// BSScript::ErrorLogger::PostError<<lambda_2694ca287ec6da7f9b47c8132d87907b> >   bsscripterrorlogger.h:236
namespace f4m_14277deb0 {
extern char DAT_1430813c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_11(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430813c8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277deb0

// @f4 0x14277df20
// BSScript::ErrorLogger::PostError<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >   bsscripterrorlogger.h:236
namespace f4m_14277df30 {
extern char DAT_1430812c0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_12(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430812c0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277df30

// @f4 0x14277dfa0
// BSScript::ErrorLogger::PostError<<lambda_31d423451e709a3813235b0bc31fab03> >   bsscripterrorlogger.h:236
namespace f4m_14277dfb0 {
extern char DAT_143081428;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_13(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081428;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277dfb0

// @f4 0x14277e020
// BSScript::ErrorLogger::PostError<<lambda_37c06a682adcf3342fb282ac6afd5db7> >   bsscripterrorlogger.h:236
namespace f4m_14277e030 {
extern char DAT_143081050;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_14(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081050;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e030

// @f4 0x14277e0a0
// BSScript::ErrorLogger::PostError<<lambda_38168a794b3d0ecc11bad366c78afa17> >   bsscripterrorlogger.h:236
namespace f4m_14277e0b0 {
extern char DAT_143081140;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_15(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081140;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e0b0

// @f4 0x14277e120
// BSScript::ErrorLogger::PostError<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >   bsscripterrorlogger.h:236
namespace f4m_14277e130 {
extern char DAT_143081398;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_16(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081398;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e130

// @f4 0x14277e1a0
// BSScript::ErrorLogger::PostError<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >   bsscripterrorlogger.h:236
namespace f4m_14277e1b0 {
extern char DAT_143081128;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_17(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081128;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e1b0

// @f4 0x14277e220
// BSScript::ErrorLogger::PostError<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >   bsscripterrorlogger.h:236
namespace f4m_14277e230 {
extern char DAT_143080f90;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_18(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080f90;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e230

// @f4 0x14277e2a0
// BSScript::ErrorLogger::PostError<<lambda_3ec8a23c50d51adfa49836b5c1935944> >   bsscripterrorlogger.h:236
namespace f4m_14277e2b0 {
extern char DAT_143081440;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_19(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081440;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e2b0

// @f4 0x14277e320
// BSScript::ErrorLogger::PostError<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >   bsscripterrorlogger.h:236
namespace f4m_14277e330 {
extern char DAT_143081218;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_20(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081218;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e330

// @f4 0x14277e3a0
// BSScript::ErrorLogger::PostError<<lambda_55b0c554b1350278029c169d86615681> >   bsscripterrorlogger.h:236
namespace f4m_14277e3b0 {
extern char DAT_143081518;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_21(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081518;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e3b0

// @f4 0x14277e420
// BSScript::ErrorLogger::PostError<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >   bsscripterrorlogger.h:236
namespace f4m_14277e430 {
extern char DAT_143080fd8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_22(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080fd8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e430

// @f4 0x14277e4a0
// BSScript::ErrorLogger::PostError<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >   bsscripterrorlogger.h:236
namespace f4m_14277e4b0 {
extern char DAT_143081530;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_23(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081530;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e4b0

// @f4 0x14277e520
// BSScript::ErrorLogger::PostError<<lambda_65e3ac93f1189026038230fd1f852714> >   bsscripterrorlogger.h:236
namespace f4m_14277e530 {
extern char DAT_1430810b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_24(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430810b0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e530

// @f4 0x14277e5a0
// BSScript::ErrorLogger::PostError<<lambda_6cc2429acefb064b213f994ad5fddc0f> >   bsscripterrorlogger.h:236
namespace f4m_14277e5b0 {
extern char DAT_143081158;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_25(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081158;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e5b0

// @f4 0x14277e620
// BSScript::ErrorLogger::PostError<<lambda_713d9943db73cdb801da7341722ad9a2> >   bsscripterrorlogger.h:236
namespace f4m_14277e630 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_143081380[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_26(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.dispatch = DAT_143081380;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError(log, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_14277e630

// @f4 0x14277e6a0
// BSScript::ErrorLogger::PostError<<lambda_71627b815f4f38b6c6be3e97252d45c2> >   bsscripterrorlogger.h:236
namespace f4m_14277e6b0 {
extern char DAT_1430811e8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_27(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430811e8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e6b0

// @f4 0x14277e720
// BSScript::ErrorLogger::PostError<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >   bsscripterrorlogger.h:236
namespace f4m_14277e730 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_143080f60[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_28(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.dispatch = DAT_143080f60;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError(log, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_14277e730

// @f4 0x14277e7a0
// BSScript::ErrorLogger::PostError<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >   bsscripterrorlogger.h:236
namespace f4m_14277e7b0 {
extern char DAT_143081038;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_29(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081038;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e7b0

// @f4 0x14277e820
// BSScript::ErrorLogger::PostError<<lambda_7b19da4d437f57776c7d00a2899d07d0> >   bsscripterrorlogger.h:236
namespace f4m_14277e830 {
extern char DAT_143080f30;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080f30;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e830

// @f4 0x14277e8a0
// BSScript::ErrorLogger::PostError<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >   bsscripterrorlogger.h:236
namespace f4m_14277e8b0 {
extern char DAT_1430812d8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_31(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430812d8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e8b0

// @f4 0x14277e920
// BSScript::ErrorLogger::PostError<<lambda_82350808aee40d100b72cd39ca845d3f> >   bsscripterrorlogger.h:236
namespace f4m_14277e930 {
extern char DAT_1430814b8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_32(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430814b8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e930

// @f4 0x14277e9a0
// BSScript::ErrorLogger::PostError<<lambda_87f131a239ae71be3ebd263eba470384> >   bsscripterrorlogger.h:236
namespace f4m_14277e9b0 {
extern char DAT_1430814a0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_33(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430814a0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277e9b0

// @f4 0x14277ea20
// BSScript::ErrorLogger::PostError<<lambda_8862c08c46909a23cce8d7a33c40ca38> >   bsscripterrorlogger.h:236
namespace f4m_14277ea30 {
extern char DAT_143080fc0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_34(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080fc0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277ea30

// @f4 0x14277eaa0
// BSScript::ErrorLogger::PostError<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >   bsscripterrorlogger.h:236
namespace f4m_14277eab0 {
extern char DAT_143081308;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_35(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081308;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277eab0

// @f4 0x14277eb20
// BSScript::ErrorLogger::PostError<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >   bsscripterrorlogger.h:236
namespace f4m_14277eb30 {
extern char DAT_143081110;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_36(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081110;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277eb30

// @f4 0x14277eba0
// BSScript::ErrorLogger::PostError<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >   bsscripterrorlogger.h:236
namespace f4m_14277ebb0 {
extern char DAT_143081350;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_37(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081350;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277ebb0

// @f4 0x14277ec20
// BSScript::ErrorLogger::PostError<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >   bsscripterrorlogger.h:236
namespace f4m_14277ec30 {
extern char DAT_143081098;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_38(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081098;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277ec30

// @f4 0x14277eca0
// BSScript::ErrorLogger::PostError<<lambda_a13136b083e1b826292356e960a4a3b3> >   bsscripterrorlogger.h:236
namespace f4m_14277ecb0 {
extern char DAT_1430810c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_39(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430810c8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277ecb0

// @f4 0x14277ed20
// BSScript::ErrorLogger::PostError<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >   bsscripterrorlogger.h:236
namespace f4m_14277ed30 {
extern char DAT_1430813f8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_40(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430813f8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277ed30

// @f4 0x14277eda0
// BSScript::ErrorLogger::PostError<<lambda_ab282576f91eb23b1eb0a56da0565e22> >   bsscripterrorlogger.h:236
namespace f4m_14277edb0 {
extern char DAT_143081230;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_41(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081230;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace f4m_14277edb0

// @f4 0x14277ee20
// BSScript::ErrorLogger::PostError<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >   bsscripterrorlogger.h:236
namespace f4m_14277ee30 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* vtable;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_1430812f0[];

CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
FixedString* BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_42(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.vtable = DAT_1430812f0;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError(log, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_14277ee30

// @f4 0x14277eea0
// BSScript::ErrorLogger::PostError<<lambda_b27aa35e62aed7fdf548ae3121233188> >   bsscripterrorlogger.h:236
namespace f4m_14277eeb0 {
extern char DAT_143081470;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_43(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081470;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace f4m_14277eeb0

// @f4 0x14277ef20
// BSScript::ErrorLogger::PostError<<lambda_b32fc1eceb5384f98388d8230715e120> >   bsscripterrorlogger.h:236
namespace f4m_14277ef30 {
extern char DAT_1430811d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_44(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430811d0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace f4m_14277ef30

// @f4 0x14277efa0
// BSScript::ErrorLogger::PostError<<lambda_b33dd30fb9b734980f23b782f3bebe6a> >   bsscripterrorlogger.h:236
namespace f4m_14277efb0 {
extern char DAT_143081080;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_45(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081080;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace f4m_14277efb0

// @f4 0x14277f020
// BSScript::ErrorLogger::PostError<<lambda_bd382ebe2d29447078b65b1df3fa26c1> >   bsscripterrorlogger.h:236
namespace f4m_14277f030 {
extern char DAT_143081290;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_46(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081290;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f030

// @f4 0x14277f0a0
// BSScript::ErrorLogger::PostError<<lambda_be5583c8170254d249223e895b42877f> >   bsscripterrorlogger.h:236
namespace f4m_14277f0b0 {
extern char DAT_143081488;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_47(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081488;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f0b0

// @f4 0x14277f120
// BSScript::ErrorLogger::PostError<<lambda_c27e0645b30443d4ea5952b73f0bf516> >   bsscripterrorlogger.h:236
namespace f4m_14277f130 {
extern char DAT_143081200;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_48(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081200;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f130

// @f4 0x14277f1a0
// BSScript::ErrorLogger::PostError<<lambda_c78f3e46052c1effbaed723d3a0a4245> >   bsscripterrorlogger.h:236
namespace f4m_14277f1b0 {
extern char DAT_143081458;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_49(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081458;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f1b0

// @f4 0x14277f220
// BSScript::ErrorLogger::PostError<<lambda_c940b58bab0630feeb6feb9d3751fdff> >   bsscripterrorlogger.h:236
namespace f4m_14277f230 {
extern char DAT_143081248;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_50(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081248;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f230

// @f4 0x14277f2a0
// BSScript::ErrorLogger::PostError<<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b> >   bsscripterrorlogger.h:236
namespace f4m_14277f2b0 {
extern char DAT_143081410;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_51(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081410;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f2b0

// @f4 0x14277f320
// BSScript::ErrorLogger::PostError<<lambda_d81cd7ed5ded28e18c4da6f6974c8c46> >   bsscripterrorlogger.h:236
namespace f4m_14277f330 {
extern char DAT_143080ff0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_52(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080ff0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f330

// @f4 0x14277f3a0
// BSScript::ErrorLogger::PostError<<lambda_db105bbcf6b344a998e2a712c4aaf918> >   bsscripterrorlogger.h:236
namespace f4m_14277f3b0 {
extern char DAT_1430814e8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_53(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430814e8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f3b0

// @f4 0x14277f420
// BSScript::ErrorLogger::PostError<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >   bsscripterrorlogger.h:236
namespace f4m_14277f430 {
extern char DAT_1430814d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_54(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430814d0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f430

// @f4 0x14277f4a0
// BSScript::ErrorLogger::PostError<<lambda_de09c78a4229023cf45e56cac56fa01c> >   bsscripterrorlogger.h:236
namespace f4m_14277f4b0 {
extern char DAT_143081320;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_55(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081320;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f4b0

// @f4 0x14277f520
// BSScript::ErrorLogger::PostError<<lambda_df72233bb555817fc5d61a5aef375967> >   bsscripterrorlogger.h:236
namespace f4m_14277f530 {
extern char DAT_143081500;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_56(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081500;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f530

// @f4 0x14277f5a0
// BSScript::ErrorLogger::PostError<<lambda_e13128af6f1cec873d5fc795c32ab6f7> >   bsscripterrorlogger.h:236
namespace f4m_14277f5b0 {
extern char DAT_1430810e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_57(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430810e0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f5b0

// @f4 0x14277f620
// BSScript::ErrorLogger::PostError<<lambda_e24d17b2ce5946d6143a7c8179e534a9> >   bsscripterrorlogger.h:236
namespace f4m_14277f630 {
extern char DAT_1430811b8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_58(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430811b8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f630

// @f4 0x14277f6a0
// BSScript::ErrorLogger::PostError<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >   bsscripterrorlogger.h:236
namespace f4m_14277f6b0 {
extern char DAT_143081188;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_59(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081188;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f6b0

// @f4 0x14277f720
// BSScript::ErrorLogger::PostError<<lambda_e70861b18baf45189c3e68218d25319f> >   bsscripterrorlogger.h:236
namespace f4m_14277f730 {
extern char DAT_1430813b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_60(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430813b0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f730

// @f4 0x14277f7a0
// BSScript::ErrorLogger::PostError<<lambda_ea75c84e5d2afaa7a431055deccf81d1> >   bsscripterrorlogger.h:236
namespace f4m_14277f7b0 {
extern char DAT_143081008;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_61(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081008;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f7b0

// @f4 0x14277f820
// BSScript::ErrorLogger::PostError<<lambda_eaaf9a1e013254da6429b6dc662caae0> >   bsscripterrorlogger.h:236
namespace f4m_14277f830 {
extern char DAT_1430812a8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_62(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430812a8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f830

// @f4 0x14277f8a0
// BSScript::ErrorLogger::PostError<<lambda_f096702f25223fa3b599c8bf13f939fd> >   bsscripterrorlogger.h:236
namespace f4m_14277f8b0 {
extern char DAT_143081338;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_63(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081338;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f8b0

// @f4 0x14277f920
// BSScript::ErrorLogger::PostError<<lambda_f264e7f2505fd732903c515b362a8149> >   bsscripterrorlogger.h:236
namespace f4m_14277f930 {
extern char DAT_1430811a0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_64(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430811a0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f930

// @f4 0x14277f9a0
// BSScript::ErrorLogger::PostError<<lambda_f2db2796f70b19f4c30c278bc3281ece> >   bsscripterrorlogger.h:236
namespace f4m_14277f9b0 {
extern char DAT_143080fa8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_65(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143080fa8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277f9b0

// @f4 0x14277fa20
// BSScript::ErrorLogger::PostError<<lambda_fffb0ebd51131490b2c1433b88f00147> >   bsscripterrorlogger.h:236
namespace f4m_14277fa30 {
extern char DAT_143081368;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_66(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143081368;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14277fa30

// @f4 0x14277faa0
// std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>::_ApplyX<BSScript::Variable *,BSScript::Variable &>   xrefwrap:431
namespace f4m_14277fab0 {
extern "C" int BSScript_TypeInfo_GetRawType(void* self);
extern "C" void Internal_CodeTasklet_GetArrayElement(void* self, void* a, uint32_t b, void* out);

struct Cls_14277fab0 {
    void* unk00;
    void* unk08;
};

extern "C" void* std_Callable_obj_ApplyX(Cls_14277fab0* self, void* arg)
{
    void* rbx = self->unk00;
    uint32_t r8d;
    if (BSScript_TypeInfo_GetRawType(rbx) == 3) {
        r8d = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rbx) + 8);
    } else {
        r8d = 0;
    }
    void* out = nullptr;
    Internal_CodeTasklet_GetArrayElement(self->unk08, arg, r8d, &out);
    return out;
}
}   // namespace f4m_14277fab0

// @f4 0x14277fb00
// std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>::_ApplyX<BSScript::Variable *,BSScript::Variable &>   xrefwrap:431
namespace f4m_14277fb10 {
struct Context_14277fb10 {
    void* names;   // 00
    void* table;   // 08
};
void BSFixedString_ctor(void* name);
void ByteCode_Argument_GetStringLiteral(void* names, void* name);
void Internal_CodeTasklet_GetStructVariable(void* table, void* key, void* name, void** result);
void BSFixedString_dtor(void* name);

// Looks the key up (Internal_CodeTasklet_GetStructVariable) under the context's current name (ByteCode_Argument_GetStringLiteral); null when not found.
void* std_Callable_obj_ApplyX_2(Context_14277fb10* context, void* key)
{
    char name[8];
    BSFixedString_ctor(name);
    ByteCode_Argument_GetStringLiteral(context->names, name);
    void* result = 0;
    Internal_CodeTasklet_GetStructVariable(context->table, key, name, &result);
    BSFixedString_dtor(name);
    return result;
}
}   // namespace f4m_14277fb10

// @f4 0x14277fc70
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>   functional:515
namespace f4m_14277fc80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081608;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_16114c1d {
    explicit ScriptArrayCallbackImpl_16114c1d(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_143081608), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_16114c1d_ResetAlloc_14277fc80(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_16114c1d));
    function->impl = new (block) ScriptArrayCallbackImpl_16114c1d(*lambda);
}
}   // namespace f4m_14277fc80

// @f4 0x14277ff80
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_16114c1d7b79d596669e1fd2b8827eef> &,BSTThreadScrapSTLAllocator<void>   functional:515
namespace f4m_14277ff90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081608;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_16114c1d {
    explicit ScriptArrayCallbackImpl_16114c1d(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_143081608), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_16114c1d_ResetAlloc_14277ff90(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_16114c1d));
    function->impl = new (block) ScriptArrayCallbackImpl_16114c1d(*lambda);
}
}   // namespace f4m_14277ff90

// @f4 0x1427801a0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_c295031e45e4f267597ff5b253b39cd7> &,BSTThreadScrapSTLAllocator<void> >   functional:515
namespace f4m_14260e840 {
struct StringState_14260e840
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    uint64_t unk58;                  
    uint64_t unk60;                  
    uint64_t unk68;                  
    uint64_t unk70;                  
    uint64_t unk78;                  
    uint64_t unk80;                  
    uint64_t unk88;                  
    uint64_t unk90;                  
    uint64_t unk98;                  
    int64_t unka0;                  
    uint64_t unka8;                  
    uint64_t unkb0;                  
    uint64_t unkb8;                  
    uint64_t unkc0;                  
    uint64_t unkc8;                  
    uint64_t unkd0;                  
    uint64_t unkd8;                  
    uint64_t unke0;                  
    uint64_t unke8;                  
    uint64_t unkf0;                  
    uint64_t unkf8;                  
    uint64_t unk100;                 
    uint64_t unk108;                 
    uint64_t unk110;                 
    uint64_t unk118;                 
    uint64_t unk120;                 
    uint64_t unk128;                 
    uint64_t unk130;                 
    uint64_t unk138;                 
    uint64_t unk140;                 
    uint64_t unk148;                 
    uint64_t unk150;                 
    uint64_t unk158;                 
    uint64_t unk160;                 
    uint64_t unk168;                 
    uint64_t unk170;                 
    uint64_t unk178;                 
    uint64_t unk180;                 
    uint64_t unk188;                 
    uint64_t unk190;                 
    uint64_t unk198;                 
    uint16_t* volatile data;
    uint64_t unk1a8;
    uint16_t* volatile end;
    uint64_t unk1b8;
    uint16_t inlineBuffer;
    StringState_14260e840& operator=(const StringState_14260e840& rhs_) { unk00 = rhs_.unk00; unk08 = rhs_.unk08; unk10 = rhs_.unk10; unk18 = rhs_.unk18; unk20 = rhs_.unk20; unk28 = rhs_.unk28; unk30 = rhs_.unk30; unk38 = rhs_.unk38; unk40 = rhs_.unk40; unk48 = rhs_.unk48; unk50 = rhs_.unk50; unk58 = rhs_.unk58; unk60 = rhs_.unk60; unk68 = rhs_.unk68; unk70 = rhs_.unk70; unk78 = rhs_.unk78; unk80 = rhs_.unk80; unk88 = rhs_.unk88; unk90 = rhs_.unk90; unk98 = rhs_.unk98; unka0 = rhs_.unka0; unka8 = rhs_.unka8; unkb0 = rhs_.unkb0; unkb8 = rhs_.unkb8; unkc0 = rhs_.unkc0; unkc8 = rhs_.unkc8; unkd0 = rhs_.unkd0; unkd8 = rhs_.unkd8; unke0 = rhs_.unke0; unke8 = rhs_.unke8; unkf0 = rhs_.unkf0; unkf8 = rhs_.unkf8; unk100 = rhs_.unk100; unk108 = rhs_.unk108; unk110 = rhs_.unk110; unk118 = rhs_.unk118; unk120 = rhs_.unk120; unk128 = rhs_.unk128; unk130 = rhs_.unk130; unk138 = rhs_.unk138; unk140 = rhs_.unk140; unk148 = rhs_.unk148; unk150 = rhs_.unk150; unk158 = rhs_.unk158; unk160 = rhs_.unk160; unk168 = rhs_.unk168; unk170 = rhs_.unk170; unk178 = rhs_.unk178; unk180 = rhs_.unk180; unk188 = rhs_.unk188; unk190 = rhs_.unk190; unk198 = rhs_.unk198; data = rhs_.data; unk1a8 = rhs_.unk1a8; end = rhs_.end; unk1b8 = rhs_.unk1b8; inlineBuffer = rhs_.inlineBuffer; return *this; }
};

uint16_t* std_Func_class_Reset_alloc(StringState_14260e840* self)
{
    uint16_t* data = self->data;
    int64_t size = self->end - data;
    return size ? data : &self->inlineBuffer;
}
}   // namespace f4m_14260e840

// @f4 0x1427801c0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe> &,BSTThreadScrapSTLAllocator<void> >   functional:515
namespace f4m_14260e860 {
struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};

struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* std_Func_class_Reset_alloc_2(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
}   // namespace f4m_14260e860

// @f4 0x142780210
// std::forward<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0> &>   type_traits:1775
namespace f4m_14260e8b0 {
void* std_forward(void* value)
{
    return value;
}
}   // namespace f4m_14260e8b0

// @f4 0x142780220
// std::forward<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0> &>   type_traits:1775
namespace f4m_14260e8c0 {
struct Struct_8
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct Struct_22648
{
    uint8_t unknown000[0x22648];
    Struct_8* unknown22648;
};

void* std_forward_2(Struct_22648* object)
{
    return object->unknown22648->unknown008;
}
}   // namespace f4m_14260e8c0

// @f4 0x142780230
// std::forward<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0> &>   type_traits:1775
namespace f4m_14260e8d0 {
// Returns the value it is given unchanged.
void* std_forward_3(void* value)
{
    return value;
}
}   // namespace f4m_14260e8d0

// @f4 0x142780240
// std::forward<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0> &>   type_traits:1775
namespace f4m_14260e8e0 {
// Returns the value it is given unchanged.
void* std_forward_4(void* value)
{
    return value;
}
}   // namespace f4m_14260e8e0

// @f4 0x142780250
// std::forward<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0> &>   type_traits:1775
namespace f4m_14260e8f0 {
void* std_forward_5(void* value)
{
    return value;
}
}   // namespace f4m_14260e8f0

// @f4 0x142780260
// std::forward<<lambda_14bc8f35ebd88d5bb2deba19bd34df54> &>   type_traits:1775
namespace f4m_14260e900 {
void* std_forward_6(void* value)
{
    return value;
}
}   // namespace f4m_14260e900

// @f4 0x142780270
// std::forward<<lambda_16114c1d7b79d596669e1fd2b8827eef> &>   type_traits:1775
namespace f4m_14260e910 {
// Returns its argument unchanged.
void* std_forward_7(void* object)
{
    return object;
}
}   // namespace f4m_14260e910

// @f4 0x142780280
// std::forward<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9> &>   type_traits:1775
namespace f4m_14260e920 {
void* std_forward_8(void* value)
{
    return value;
}
}   // namespace f4m_14260e920

// @f4 0x142780290
// std::forward<<lambda_76127435f1e52d9569cb10294889d615> &>   type_traits:1775
namespace f4m_14260e930 {
void* std_forward_9(void* value)
{
    return value;
}
}   // namespace f4m_14260e930

// @f4 0x1427802a0
// std::forward<<lambda_a448cbea5ffdafd16e8859655e50e0dd> &>   type_traits:1775
namespace f4m_14260e940 {
void* std_forward_10(void* value)
{
    return value;
}
}   // namespace f4m_14260e940

// @f4 0x1427802b0
// std::forward<<lambda_b39e63306dfe21c8d851a1aba608fa50> &>   type_traits:1775
namespace f4m_14260e950 {
// Returns its argument unchanged.
void* std_forward_11(void* object)
{
    return object;
}
}   // namespace f4m_14260e950

// @f4 0x142780480
// BSAutoLock<BSScript::Struct,BSAutoLockDefaultPolicy>::BSAutoLock<BSScript::Struct,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_142780490 {
uint64_t BSSpinLock_Lock(uint64_t, uint32_t);

uint64_t BSAutoLock_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    BSSpinLock_Lock(arg2 + 0x4, 0);
    return arg1;
}
}   // namespace f4m_142780490

// @f4 0x1427805b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >::CachedErrorMessageImpl<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >   bsscripterrorlogger.h:159
namespace f4m_1427805c0 {
extern void* DAT_143080f78[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f78;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427805c0

// @f4 0x1427805f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >::CachedErrorMessageImpl<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >   bsscripterrorlogger.h:159
namespace f4m_142780600 {
extern void* DAT_143081068[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081068;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780600

// @f4 0x142780630
// BSScript::Internal::CachedErrorMessageImpl<<lambda_05e45791d9c9dae046656640fdcc5915> >::CachedErrorMessageImpl<<lambda_05e45791d9c9dae046656640fdcc5915> >   bsscripterrorlogger.h:159
namespace f4m_142780640 {
extern void* DAT_1430810f8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_3(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810f8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780640

// @f4 0x142780670
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >::CachedErrorMessageImpl<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >   bsscripterrorlogger.h:159
namespace f4m_142780680 {
extern void* DAT_143080f48[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f48;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780680

// @f4 0x1427806b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0d75bd85c27993a12547983c5f26276a> >::CachedErrorMessageImpl<<lambda_0d75bd85c27993a12547983c5f26276a> >   bsscripterrorlogger.h:159
namespace f4m_1427806c0 {
extern void* DAT_143081170[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081170;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427806c0

// @f4 0x1427806f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_135c095b11613df466acaa235bb1737e> >::CachedErrorMessageImpl<<lambda_135c095b11613df466acaa235bb1737e> >   bsscripterrorlogger.h:159
namespace f4m_142780700 {
extern void* DAT_143081278[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081278;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780700

// @f4 0x142780730
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f3d803f88c5774e6695dfbb76152abf> >::CachedErrorMessageImpl<<lambda_1f3d803f88c5774e6695dfbb76152abf> >   bsscripterrorlogger.h:159
namespace f4m_142780740 {
extern void* DAT_143080f18[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_7(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f18;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780740

// @f4 0x142780770
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f6960099da300d413a1b96512f644fb> >::CachedErrorMessageImpl<<lambda_1f6960099da300d413a1b96512f644fb> >   bsscripterrorlogger.h:159
namespace f4m_142780780 {
extern void* DAT_143081020[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_8(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081020;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780780

// @f4 0x1427807b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_20df7b2a95b034a263939c11825c18b0> >::CachedErrorMessageImpl<<lambda_20df7b2a95b034a263939c11825c18b0> >   bsscripterrorlogger.h:159
namespace f4m_1427807c0 {
extern void* DAT_1430813e0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_9(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813e0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427807c0

// @f4 0x1427807f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >::CachedErrorMessageImpl<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >   bsscripterrorlogger.h:159
namespace f4m_142780800 {
extern void* DAT_143081260[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_10(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081260;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780800

// @f4 0x142780830
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2694ca287ec6da7f9b47c8132d87907b> >::CachedErrorMessageImpl<<lambda_2694ca287ec6da7f9b47c8132d87907b> >   bsscripterrorlogger.h:159
namespace f4m_142780840 {
extern void* DAT_1430813c8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_11(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813c8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780840

// @f4 0x142780870
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >::CachedErrorMessageImpl<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >   bsscripterrorlogger.h:159
namespace f4m_142780880 {
extern void* DAT_1430812c0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_12(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430812c0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780880

// @f4 0x1427808b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_31d423451e709a3813235b0bc31fab03> >::CachedErrorMessageImpl<<lambda_31d423451e709a3813235b0bc31fab03> >   bsscripterrorlogger.h:159
namespace f4m_1427808c0 {
extern void* DAT_143081428[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_13(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081428;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427808c0

// @f4 0x1427808f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37c06a682adcf3342fb282ac6afd5db7> >::CachedErrorMessageImpl<<lambda_37c06a682adcf3342fb282ac6afd5db7> >   bsscripterrorlogger.h:159
namespace f4m_142780900 {
// Storage for the message text a cached error builds; only its address is used here.
struct CachedMessageText {
    void* data;  // 0x00
};

// A cached error message: a vtable, the callable that produces the text, and the text itself.
struct CachedErrorMessageImpl {
    void* vtable;               // 0x00
    void* callable;             // 0x08
    CachedMessageText text;     // 0x10
};

// The class's vtable.
extern char DAT_143081050;

// Initialises the shared error-message base.
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageImpl* self);
// Constructs the message text storage.
void BSFixedString_ctor(CachedMessageText* text);

CachedErrorMessageImpl* Internal_CachedErrorMessageImpl_ctor_14(CachedErrorMessageImpl* self, void* callable)
{
    BSScript_ICachedErrorMessage_ctor(self);
    self->callable = callable;
    self->vtable = &DAT_143081050;
    BSFixedString_ctor(&self->text);
    return self;
}
}   // namespace f4m_142780900

// @f4 0x142780930
// BSScript::Internal::CachedErrorMessageImpl<<lambda_38168a794b3d0ecc11bad366c78afa17> >::CachedErrorMessageImpl<<lambda_38168a794b3d0ecc11bad366c78afa17> >   bsscripterrorlogger.h:159
namespace f4m_142780940 {
extern void* DAT_143081140[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_15(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081140;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780940

// @f4 0x142780970
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >::CachedErrorMessageImpl<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >   bsscripterrorlogger.h:159
namespace f4m_142780980 {
extern void* DAT_143081398[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_16(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081398;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780980

// @f4 0x1427809b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >::CachedErrorMessageImpl<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >   bsscripterrorlogger.h:159
namespace f4m_1427809c0 {
extern void* DAT_143081128[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_17(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081128;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427809c0

// @f4 0x1427809f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >::CachedErrorMessageImpl<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >   bsscripterrorlogger.h:159
namespace f4m_142780a00 {
extern void* DAT_143080f90[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_18(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f90;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780a00

// @f4 0x142780a30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3ec8a23c50d51adfa49836b5c1935944> >::CachedErrorMessageImpl<<lambda_3ec8a23c50d51adfa49836b5c1935944> >   bsscripterrorlogger.h:159
namespace f4m_142780a40 {
extern void* DAT_143081440[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_19(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081440;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780a40

// @f4 0x142780a70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >::CachedErrorMessageImpl<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >   bsscripterrorlogger.h:159
namespace f4m_142780a80 {
extern void* DAT_143081218[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_20(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081218;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780a80

// @f4 0x142780ab0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_55b0c554b1350278029c169d86615681> >::CachedErrorMessageImpl<<lambda_55b0c554b1350278029c169d86615681> >   bsscripterrorlogger.h:159
namespace f4m_142780ac0 {
extern void* DAT_143081518[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_21(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081518;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780ac0

// @f4 0x142780af0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >::CachedErrorMessageImpl<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >   bsscripterrorlogger.h:159
namespace f4m_142780b00 {
extern void* DAT_143080fd8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_22(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080fd8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780b00

// @f4 0x142780b30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >::CachedErrorMessageImpl<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >   bsscripterrorlogger.h:159
namespace f4m_142780b40 {
extern void* DAT_143081530[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_23(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081530;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780b40

// @f4 0x142780b70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65e3ac93f1189026038230fd1f852714> >::CachedErrorMessageImpl<<lambda_65e3ac93f1189026038230fd1f852714> >   bsscripterrorlogger.h:159
namespace f4m_142780b80 {
extern void* DAT_1430810b0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_24(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810b0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780b80

// @f4 0x142780bb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6cc2429acefb064b213f994ad5fddc0f> >::CachedErrorMessageImpl<<lambda_6cc2429acefb064b213f994ad5fddc0f> >   bsscripterrorlogger.h:159
namespace f4m_142780bc0 {
extern void* DAT_143081158[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_25(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081158;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780bc0

// @f4 0x142780bf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_713d9943db73cdb801da7341722ad9a2> >::CachedErrorMessageImpl<<lambda_713d9943db73cdb801da7341722ad9a2> >   bsscripterrorlogger.h:159
namespace f4m_142780c00 {
extern void* DAT_143081380[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_26(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081380;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780c00

// @f4 0x142780c30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71627b815f4f38b6c6be3e97252d45c2> >::CachedErrorMessageImpl<<lambda_71627b815f4f38b6c6be3e97252d45c2> >   bsscripterrorlogger.h:159
namespace f4m_142780c40 {
extern void* DAT_1430811e8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_27(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430811e8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780c40

// @f4 0x142780c70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >::CachedErrorMessageImpl<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >   bsscripterrorlogger.h:159
namespace f4m_142780c80 {
extern void* DAT_143080f60[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_28(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f60;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780c80

// @f4 0x142780cb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >::CachedErrorMessageImpl<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >   bsscripterrorlogger.h:159
namespace f4m_142780cc0 {
extern void* DAT_143081038[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_29(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081038;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780cc0

// @f4 0x142780cf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b19da4d437f57776c7d00a2899d07d0> >::CachedErrorMessageImpl<<lambda_7b19da4d437f57776c7d00a2899d07d0> >   bsscripterrorlogger.h:159
namespace f4m_142780d00 {
extern void* DAT_143080f30[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_30(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080f30;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780d00

// @f4 0x142780d30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >::CachedErrorMessageImpl<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >   bsscripterrorlogger.h:159
namespace f4m_142780d40 {
extern void* DAT_1430812d8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_31(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430812d8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780d40

// @f4 0x142780d70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82350808aee40d100b72cd39ca845d3f> >::CachedErrorMessageImpl<<lambda_82350808aee40d100b72cd39ca845d3f> >   bsscripterrorlogger.h:159
namespace f4m_142780d80 {
extern void* DAT_1430814b8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_32(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430814b8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780d80

// @f4 0x142780db0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87f131a239ae71be3ebd263eba470384> >::CachedErrorMessageImpl<<lambda_87f131a239ae71be3ebd263eba470384> >   bsscripterrorlogger.h:159
namespace f4m_142780dc0 {
extern void* DAT_1430814a0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_33(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430814a0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780dc0

// @f4 0x142780df0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8862c08c46909a23cce8d7a33c40ca38> >::CachedErrorMessageImpl<<lambda_8862c08c46909a23cce8d7a33c40ca38> >   bsscripterrorlogger.h:159
namespace f4m_142780e00 {
extern void* DAT_143080fc0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_34(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080fc0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780e00

// @f4 0x142780e30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >::CachedErrorMessageImpl<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >   bsscripterrorlogger.h:159
namespace f4m_142780e40 {
extern void* DAT_143081308[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_35(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081308;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780e40

// @f4 0x142780e70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >::CachedErrorMessageImpl<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >   bsscripterrorlogger.h:159
namespace f4m_142780e80 {
extern void* DAT_143081110[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_36(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081110;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780e80

// @f4 0x142780eb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >::CachedErrorMessageImpl<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >   bsscripterrorlogger.h:159
namespace f4m_142780ec0 {
extern void* DAT_143081350[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_37(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081350;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780ec0

// @f4 0x142780ef0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >::CachedErrorMessageImpl<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >   bsscripterrorlogger.h:159
namespace f4m_142780f00 {
extern void* DAT_143081098[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_38(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081098;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780f00

// @f4 0x142780f30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a13136b083e1b826292356e960a4a3b3> >::CachedErrorMessageImpl<<lambda_a13136b083e1b826292356e960a4a3b3> >   bsscripterrorlogger.h:159
namespace f4m_142780f40 {
extern void* DAT_1430810c8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_39(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810c8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780f40

// @f4 0x142780f70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >::CachedErrorMessageImpl<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >   bsscripterrorlogger.h:159
namespace f4m_142780f80 {
extern void* DAT_1430813f8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_40(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813f8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780f80

// @f4 0x142780fb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ab282576f91eb23b1eb0a56da0565e22> >::CachedErrorMessageImpl<<lambda_ab282576f91eb23b1eb0a56da0565e22> >   bsscripterrorlogger.h:159
namespace f4m_142780fc0 {
extern void* DAT_143081230[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_41(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081230;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142780fc0

// @f4 0x142780ff0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >::CachedErrorMessageImpl<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >   bsscripterrorlogger.h:159
namespace f4m_142781000 {
extern void* DAT_1430812f0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_42(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430812f0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781000

// @f4 0x142781030
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b27aa35e62aed7fdf548ae3121233188> >::CachedErrorMessageImpl<<lambda_b27aa35e62aed7fdf548ae3121233188> >   bsscripterrorlogger.h:159
namespace f4m_142781040 {
extern void* DAT_143081470[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_43(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081470;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781040

// @f4 0x142781070
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b32fc1eceb5384f98388d8230715e120> >::CachedErrorMessageImpl<<lambda_b32fc1eceb5384f98388d8230715e120> >   bsscripterrorlogger.h:159
namespace f4m_142781080 {
extern void* DAT_1430811d0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_44(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430811d0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781080

// @f4 0x1427810b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b33dd30fb9b734980f23b782f3bebe6a> >::CachedErrorMessageImpl<<lambda_b33dd30fb9b734980f23b782f3bebe6a> >   bsscripterrorlogger.h:159
namespace f4m_1427810c0 {
extern void* DAT_143081080[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_45(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081080;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427810c0

// @f4 0x1427810f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bd382ebe2d29447078b65b1df3fa26c1> >::CachedErrorMessageImpl<<lambda_bd382ebe2d29447078b65b1df3fa26c1> >   bsscripterrorlogger.h:159
namespace f4m_142781100 {
extern void* DAT_143081290[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_46(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081290;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781100

// @f4 0x142781130
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be5583c8170254d249223e895b42877f> >::CachedErrorMessageImpl<<lambda_be5583c8170254d249223e895b42877f> >   bsscripterrorlogger.h:159
namespace f4m_142781140 {
extern void* DAT_143081488[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_47(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081488;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781140

// @f4 0x142781170
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c27e0645b30443d4ea5952b73f0bf516> >::CachedErrorMessageImpl<<lambda_c27e0645b30443d4ea5952b73f0bf516> >   bsscripterrorlogger.h:159
namespace f4m_142781180 {
extern void* DAT_143081200[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_48(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081200;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781180

// @f4 0x1427811b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c78f3e46052c1effbaed723d3a0a4245> >::CachedErrorMessageImpl<<lambda_c78f3e46052c1effbaed723d3a0a4245> >   bsscripterrorlogger.h:159
namespace f4m_1427811c0 {
extern void* DAT_143081458[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_49(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081458;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427811c0

// @f4 0x1427811f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c940b58bab0630feeb6feb9d3751fdff> >::CachedErrorMessageImpl<<lambda_c940b58bab0630feeb6feb9d3751fdff> >   bsscripterrorlogger.h:159
namespace f4m_142781200 {
extern void* DAT_143081248[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_50(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081248;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781200

// @f4 0x142781230
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b> >::CachedErrorMessageImpl<<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b> >   bsscripterrorlogger.h:159
namespace f4m_142781240 {
extern void* DAT_143081410[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_51(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081410;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781240

// @f4 0x142781270
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d81cd7ed5ded28e18c4da6f6974c8c46> >::CachedErrorMessageImpl<<lambda_d81cd7ed5ded28e18c4da6f6974c8c46> >   bsscripterrorlogger.h:159
namespace f4m_142781280 {
extern void* DAT_143080ff0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_52(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143080ff0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781280

// @f4 0x1427812b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_db105bbcf6b344a998e2a712c4aaf918> >::CachedErrorMessageImpl<<lambda_db105bbcf6b344a998e2a712c4aaf918> >   bsscripterrorlogger.h:159
namespace f4m_1427812c0 {
extern void* DAT_1430814e8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_53(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430814e8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427812c0

// @f4 0x1427812f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >::CachedErrorMessageImpl<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >   bsscripterrorlogger.h:159
namespace f4m_142781300 {
extern void* DAT_1430814d0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_54(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430814d0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781300

// @f4 0x142781330
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de09c78a4229023cf45e56cac56fa01c> >::CachedErrorMessageImpl<<lambda_de09c78a4229023cf45e56cac56fa01c> >   bsscripterrorlogger.h:159
namespace f4m_142781340 {
extern void* DAT_143081320[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_55(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081320;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781340

// @f4 0x142781370
// BSScript::Internal::CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >::CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >   bsscripterrorlogger.h:159
namespace f4m_142781380 {
extern void* DAT_143081500[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_56(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081500;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781380

// @f4 0x1427813b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e13128af6f1cec873d5fc795c32ab6f7> >::CachedErrorMessageImpl<<lambda_e13128af6f1cec873d5fc795c32ab6f7> >   bsscripterrorlogger.h:159
namespace f4m_1427813c0 {
extern void* DAT_1430810e0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_57(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430810e0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427813c0

// @f4 0x1427813f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e24d17b2ce5946d6143a7c8179e534a9> >::CachedErrorMessageImpl<<lambda_e24d17b2ce5946d6143a7c8179e534a9> >   bsscripterrorlogger.h:159
namespace f4m_142781400 {
extern void* DAT_1430811b8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_58(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430811b8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781400

// @f4 0x142781430
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >::CachedErrorMessageImpl<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >   bsscripterrorlogger.h:159
namespace f4m_142781440 {
struct ErrorContext;
struct CachedErrorMessage;

struct FixedString
{
    const char* text;
};

extern const void* const DAT_143081188[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_ctor_59(const ErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_ctor_59(const ErrorContext* source)
{
    BSScript_ICachedErrorMessage_ctor(this);
    context = source;
    dispatch = DAT_143081188;
    BSFixedString_ctor(&cachedText);
    return this;
}
}   // namespace f4m_142781440

// @f4 0x142781470
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e70861b18baf45189c3e68218d25319f> >::CachedErrorMessageImpl<<lambda_e70861b18baf45189c3e68218d25319f> >   bsscripterrorlogger.h:159
namespace f4m_142781480 {
extern void* DAT_1430813b0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_60(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430813b0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781480

// @f4 0x1427814b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ea75c84e5d2afaa7a431055deccf81d1> >::CachedErrorMessageImpl<<lambda_ea75c84e5d2afaa7a431055deccf81d1> >   bsscripterrorlogger.h:159
namespace f4m_1427814c0 {
extern void* DAT_143081008[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_61(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081008;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427814c0

// @f4 0x1427814f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eaaf9a1e013254da6429b6dc662caae0> >::CachedErrorMessageImpl<<lambda_eaaf9a1e013254da6429b6dc662caae0> >   bsscripterrorlogger.h:159
namespace f4m_142781500 {
extern void* DAT_1430812a8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_62(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430812a8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781500

// @f4 0x142781530
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >::CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >   bsscripterrorlogger.h:159
namespace f4m_142781540 {
extern void* DAT_143081338[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_63(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081338;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781540

// @f4 0x142781570
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f264e7f2505fd732903c515b362a8149> >::CachedErrorMessageImpl<<lambda_f264e7f2505fd732903c515b362a8149> >   bsscripterrorlogger.h:159
namespace f4m_142781580 {
extern void* DAT_1430811a0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_64(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430811a0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781580

// @f4 0x1427815b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2db2796f70b19f4c30c278bc3281ece> >::CachedErrorMessageImpl<<lambda_f2db2796f70b19f4c30c278bc3281ece> >   bsscripterrorlogger.h:159
namespace f4m_1427815c0 {
// The engine's interned string handle; built empty by BSFixedString_ctor.
struct CachedMessageString
{
    void* data;
};

void BSFixedString_ctor(CachedMessageString* string);

// The lambda that builds the error text; it captures one pointer.
struct ErrorMessageBuilder
{
    const void* capture;
};

extern const void* DAT_143080fa8[];

// Stands in for BSScript::Internal::CachedErrorMessageImpl<lambda> (src: RTTI): an ICachedErrorMessage that builds
// its text on first use and keeps it.
struct CachedErrorMessageImpl
{
    const void* const* vtable;
    ErrorMessageBuilder builder;
    CachedMessageString message;

    CachedErrorMessageImpl* Internal_CachedErrorMessageImpl_ctor_65(const void* capture);
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageImpl* message);

// Constructor: runs the ICachedErrorMessage constructor, keeps the builder's capture and starts with an empty message.
CachedErrorMessageImpl* CachedErrorMessageImpl::Internal_CachedErrorMessageImpl_ctor_65(const void* capture)
{
    BSScript_ICachedErrorMessage_ctor(this);
    vtable = DAT_143080fa8;
    builder.capture = capture;
    BSFixedString_ctor(&message);
    return this;
}
}   // namespace f4m_1427815c0

// @f4 0x1427815f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fffb0ebd51131490b2c1433b88f00147> >::CachedErrorMessageImpl<<lambda_fffb0ebd51131490b2c1433b88f00147> >   bsscripterrorlogger.h:159
namespace f4m_142781600 {
extern void* DAT_143081368[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_66(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143081368;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142781600

// @f4 0x142781800
// BSScript::Internal::`anonymous namespace'::ScopedVariableLock::ScopedVariableLock   bsscriptinternalcodetasklet.cpp:45
namespace f4m_142781810 {
class Ref_142781810 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void AddRef();  // slot 2
};
struct Owner_142781810 {
    char pad00[0x18];
    Ref_142781810* ref;  // 18
};
struct Object_142781810 {
    void* a;               // 00
    Owner_142781810* b;    // 08
    void* c;               // 10
};

// Constructs the object from its three parts, adding a use to the owner's +0x18 object when a is set.
Object_142781810* Internal_ScopedVariableLock_ctor(Object_142781810* object, void* a, Owner_142781810* b, void* c)
{
    object->a = a;
    object->b = b;
    object->c = c;
    if (a && b->ref) {
        b->ref->AddRef();
    }
    return object;
}
}   // namespace f4m_142781810

// @f4 0x1427818d0
// BSTThreadScrapFunction<BSScript::Variable * __cdecl(BSScript::Variable &)>::~BSTThreadScrapFunction<BSScript::Variable * __cdecl(BSScript::Variable &)>   bstscrapfunction.h:95
namespace f4m_1427818e0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor();
};

void ObjectStub::BSTThreadScrapFunction_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1427818e0

// @f4 0x142781920
// BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)>::~BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)>   bstscrapfunction.h:95
namespace f4m_142781930 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_2();
};

void ObjectStub::BSTThreadScrapFunction_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142781930

// @f4 0x142781970
// BSTThreadScrapFunction<bool __cdecl(BSScript::Variable const &)>::~BSTThreadScrapFunction<bool __cdecl(BSScript::Variable const &)>   bstscrapfunction.h:95
namespace f4m_142781980 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_3();
};

void ObjectStub::BSTThreadScrapFunction_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142781980

// @f4 0x142781a40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >::~CachedErrorMessageImpl<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >
namespace f4m_142781a50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781a50

// @f4 0x142781a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >::~CachedErrorMessageImpl<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >
namespace f4m_142781a70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781a70

// @f4 0x142781a80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_05e45791d9c9dae046656640fdcc5915> >::~CachedErrorMessageImpl<<lambda_05e45791d9c9dae046656640fdcc5915> >
namespace f4m_142781a90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781a90

// @f4 0x142781aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >::~CachedErrorMessageImpl<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >
namespace f4m_142781ab0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781ab0

// @f4 0x142781ac0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0d75bd85c27993a12547983c5f26276a> >::~CachedErrorMessageImpl<<lambda_0d75bd85c27993a12547983c5f26276a> >
namespace f4m_142781ad0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781ad0

// @f4 0x142781ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_135c095b11613df466acaa235bb1737e> >::~CachedErrorMessageImpl<<lambda_135c095b11613df466acaa235bb1737e> >
namespace f4m_142781af0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781af0

// @f4 0x142781b00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f3d803f88c5774e6695dfbb76152abf> >::~CachedErrorMessageImpl<<lambda_1f3d803f88c5774e6695dfbb76152abf> >
namespace f4m_142781b10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781b10

// @f4 0x142781b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f6960099da300d413a1b96512f644fb> >::~CachedErrorMessageImpl<<lambda_1f6960099da300d413a1b96512f644fb> >
namespace f4m_142781b30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781b30

// @f4 0x142781b40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_20df7b2a95b034a263939c11825c18b0> >::~CachedErrorMessageImpl<<lambda_20df7b2a95b034a263939c11825c18b0> >
namespace f4m_142781b50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781b50

// @f4 0x142781b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >::~CachedErrorMessageImpl<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >
namespace f4m_142781b70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_10();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_10()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781b70

// @f4 0x142781b80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2694ca287ec6da7f9b47c8132d87907b> >::~CachedErrorMessageImpl<<lambda_2694ca287ec6da7f9b47c8132d87907b> >
namespace f4m_142781b90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_11();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_11()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781b90

// @f4 0x142781ba0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >::~CachedErrorMessageImpl<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >
namespace f4m_142781bb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_12();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_12()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781bb0

// @f4 0x142781bc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_31d423451e709a3813235b0bc31fab03> >::~CachedErrorMessageImpl<<lambda_31d423451e709a3813235b0bc31fab03> >
namespace f4m_142781bd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_13();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_13()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781bd0

// @f4 0x142781be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37c06a682adcf3342fb282ac6afd5db7> >::~CachedErrorMessageImpl<<lambda_37c06a682adcf3342fb282ac6afd5db7> >
namespace f4m_142781bf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_14();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_14()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781bf0

// @f4 0x142781c00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_38168a794b3d0ecc11bad366c78afa17> >::~CachedErrorMessageImpl<<lambda_38168a794b3d0ecc11bad366c78afa17> >
namespace f4m_142781c10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_15();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_15()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781c10

// @f4 0x142781c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >::~CachedErrorMessageImpl<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >
namespace f4m_142781c30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_16();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_16()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781c30

// @f4 0x142781c40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >::~CachedErrorMessageImpl<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >
namespace f4m_142781c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_17();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_17()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781c50

// @f4 0x142781c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >::~CachedErrorMessageImpl<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >
namespace f4m_142781c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_18();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_18()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781c70

// @f4 0x142781c80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3ec8a23c50d51adfa49836b5c1935944> >::~CachedErrorMessageImpl<<lambda_3ec8a23c50d51adfa49836b5c1935944> >
namespace f4m_142781c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_19();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_19()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781c90

// @f4 0x142781ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >::~CachedErrorMessageImpl<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >
namespace f4m_142781cb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_20();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_20()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781cb0

// @f4 0x142781cc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_55b0c554b1350278029c169d86615681> >::~CachedErrorMessageImpl<<lambda_55b0c554b1350278029c169d86615681> >
namespace f4m_142781cd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_21();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_21()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781cd0

// @f4 0x142781ce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >::~CachedErrorMessageImpl<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >
namespace f4m_142781cf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_22();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_22()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781cf0

// @f4 0x142781d00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >::~CachedErrorMessageImpl<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >
namespace f4m_142781d10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_23();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_23()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781d10

// @f4 0x142781d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65e3ac93f1189026038230fd1f852714> >::~CachedErrorMessageImpl<<lambda_65e3ac93f1189026038230fd1f852714> >
namespace f4m_142781d30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_24();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_24()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781d30

// @f4 0x142781d40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6cc2429acefb064b213f994ad5fddc0f> >::~CachedErrorMessageImpl<<lambda_6cc2429acefb064b213f994ad5fddc0f> >
namespace f4m_142781d50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_25();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_25()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781d50

// @f4 0x142781d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_713d9943db73cdb801da7341722ad9a2> >::~CachedErrorMessageImpl<<lambda_713d9943db73cdb801da7341722ad9a2> >
namespace f4m_142781d70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_26();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_26()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781d70

// @f4 0x142781d80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71627b815f4f38b6c6be3e97252d45c2> >::~CachedErrorMessageImpl<<lambda_71627b815f4f38b6c6be3e97252d45c2> >
namespace f4m_142781d90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_27();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_27()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781d90

// @f4 0x142781da0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >::~CachedErrorMessageImpl<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >
namespace f4m_142781db0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_28();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_28()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781db0

// @f4 0x142781dc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >::~CachedErrorMessageImpl<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >
namespace f4m_142781dd0 {
// Pooled string handle held by the message.
struct CachedString {
    const char* data;
};

void BSFixedString_dtor(CachedString* string);

// Script error message object that keeps its text in a cached string.
struct CachedErrorMessage {
    const void* const* vtable;
    uint64_t unk08;
    CachedString message;

    void Internal_CachedErrorMessageImpl_dtor_29();
};

void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* object);

// Releases the cached message text, then runs the base destructor.
void CachedErrorMessage::Internal_CachedErrorMessageImpl_dtor_29()
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781dd0

// @f4 0x142781de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b19da4d437f57776c7d00a2899d07d0> >::~CachedErrorMessageImpl<<lambda_7b19da4d437f57776c7d00a2899d07d0> >
namespace f4m_142781df0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_30();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_30()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781df0

// @f4 0x142781e00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >::~CachedErrorMessageImpl<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >
namespace f4m_142781e10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_31();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_31()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781e10

// @f4 0x142781e20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82350808aee40d100b72cd39ca845d3f> >::~CachedErrorMessageImpl<<lambda_82350808aee40d100b72cd39ca845d3f> >
namespace f4m_142781e30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_32();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_32()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781e30

// @f4 0x142781e40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87f131a239ae71be3ebd263eba470384> >::~CachedErrorMessageImpl<<lambda_87f131a239ae71be3ebd263eba470384> >
namespace f4m_142781e50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_33();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_33()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781e50

// @f4 0x142781e60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8862c08c46909a23cce8d7a33c40ca38> >::~CachedErrorMessageImpl<<lambda_8862c08c46909a23cce8d7a33c40ca38> >
namespace f4m_142781e70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_34();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_34()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781e70

// @f4 0x142781e80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >::~CachedErrorMessageImpl<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >
namespace f4m_142781e90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_35();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_35()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781e90

// @f4 0x142781ea0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >::~CachedErrorMessageImpl<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >
namespace f4m_142781eb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_36();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_36()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781eb0

// @f4 0x142781ec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >::~CachedErrorMessageImpl<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >
namespace f4m_142781ed0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_37();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_37()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781ed0

// @f4 0x142781ee0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >::~CachedErrorMessageImpl<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >
namespace f4m_142781ef0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_38();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_38()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781ef0

// @f4 0x142781f00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a13136b083e1b826292356e960a4a3b3> >::~CachedErrorMessageImpl<<lambda_a13136b083e1b826292356e960a4a3b3> >
namespace f4m_142781f10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_39();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_39()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781f10

// @f4 0x142781f20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >::~CachedErrorMessageImpl<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >
namespace f4m_142781f30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_40();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_40()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781f30

// @f4 0x142781f40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ab282576f91eb23b1eb0a56da0565e22> >::~CachedErrorMessageImpl<<lambda_ab282576f91eb23b1eb0a56da0565e22> >
namespace f4m_142781f50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_41();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_41()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781f50

// @f4 0x142781f60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >::~CachedErrorMessageImpl<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >
namespace f4m_142781f70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_42();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_42()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781f70

// @f4 0x142781f80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b27aa35e62aed7fdf548ae3121233188> >::~CachedErrorMessageImpl<<lambda_b27aa35e62aed7fdf548ae3121233188> >
namespace f4m_142781f90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_43();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_43()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781f90

// @f4 0x142781fa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b32fc1eceb5384f98388d8230715e120> >::~CachedErrorMessageImpl<<lambda_b32fc1eceb5384f98388d8230715e120> >
namespace f4m_142781fb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_44();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_44()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781fb0

// @f4 0x142781fc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b33dd30fb9b734980f23b782f3bebe6a> >::~CachedErrorMessageImpl<<lambda_b33dd30fb9b734980f23b782f3bebe6a> >
namespace f4m_142781fd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_45();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_45()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142781fd0

// @f4 0x142781fe0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bd382ebe2d29447078b65b1df3fa26c1> >::~CachedErrorMessageImpl<<lambda_bd382ebe2d29447078b65b1df3fa26c1> >
namespace f4m_142781ff0 {
// Destructor of BSScript::Internal::CachedErrorMessageImpl // src: PDB 1.10.155
extern void BSFixedString_dtor(void* aString);
extern void BSScript_ICachedErrorMessage_dtor(void* aMessage);

struct CachedErrorMessage {
    char m_base[0x10];
    char m_cachedValue;  // BSFixedString at offset 0x10
};

void Internal_CachedErrorMessageImpl_dtor_46(CachedErrorMessage* self) {
    BSFixedString_dtor(&self->m_cachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
}
}   // namespace f4m_142781ff0

// @f4 0x142782000
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be5583c8170254d249223e895b42877f> >::~CachedErrorMessageImpl<<lambda_be5583c8170254d249223e895b42877f> >
namespace f4m_142782010 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_47();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_47()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782010

// @f4 0x142782020
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c27e0645b30443d4ea5952b73f0bf516> >::~CachedErrorMessageImpl<<lambda_c27e0645b30443d4ea5952b73f0bf516> >
namespace f4m_142782030 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_48();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_48()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782030

// @f4 0x142782040
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c78f3e46052c1effbaed723d3a0a4245> >::~CachedErrorMessageImpl<<lambda_c78f3e46052c1effbaed723d3a0a4245> >
namespace f4m_142782050 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_49();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_49()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782050

// @f4 0x142782060
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c940b58bab0630feeb6feb9d3751fdff> >::~CachedErrorMessageImpl<<lambda_c940b58bab0630feeb6feb9d3751fdff> >
namespace f4m_142782070 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_50();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_50()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782070

// @f4 0x142782080
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b> >::~CachedErrorMessageImpl<<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b> >
namespace f4m_142782090 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_51();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_51()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782090

// @f4 0x1427820a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d81cd7ed5ded28e18c4da6f6974c8c46> >::~CachedErrorMessageImpl<<lambda_d81cd7ed5ded28e18c4da6f6974c8c46> >
namespace f4m_1427820b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_52();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_52()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427820b0

// @f4 0x1427820c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_db105bbcf6b344a998e2a712c4aaf918> >::~CachedErrorMessageImpl<<lambda_db105bbcf6b344a998e2a712c4aaf918> >
namespace f4m_1427820d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_53();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_53()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427820d0

// @f4 0x1427820e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >::~CachedErrorMessageImpl<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >
namespace f4m_1427820f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_54();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_54()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427820f0

// @f4 0x142782100
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de09c78a4229023cf45e56cac56fa01c> >::~CachedErrorMessageImpl<<lambda_de09c78a4229023cf45e56cac56fa01c> >
namespace f4m_142782110 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_55();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_55()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782110

// @f4 0x142782120
// BSScript::Internal::CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >::~CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >
namespace f4m_142782130 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_56();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_56()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782130

// @f4 0x142782140
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e13128af6f1cec873d5fc795c32ab6f7> >::~CachedErrorMessageImpl<<lambda_e13128af6f1cec873d5fc795c32ab6f7> >
namespace f4m_142782150 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_57();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_57()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782150

// @f4 0x142782160
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e24d17b2ce5946d6143a7c8179e534a9> >::~CachedErrorMessageImpl<<lambda_e24d17b2ce5946d6143a7c8179e534a9> >
namespace f4m_142782170 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_58();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_58()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782170

// @f4 0x142782180
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >::~CachedErrorMessageImpl<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >
namespace f4m_142782190 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_59();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_59()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782190

// @f4 0x1427821a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e70861b18baf45189c3e68218d25319f> >::~CachedErrorMessageImpl<<lambda_e70861b18baf45189c3e68218d25319f> >
namespace f4m_1427821b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_60();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_60()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427821b0

// @f4 0x1427821c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ea75c84e5d2afaa7a431055deccf81d1> >::~CachedErrorMessageImpl<<lambda_ea75c84e5d2afaa7a431055deccf81d1> >
namespace f4m_1427821d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_61();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_61()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427821d0

// @f4 0x1427821e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eaaf9a1e013254da6429b6dc662caae0> >::~CachedErrorMessageImpl<<lambda_eaaf9a1e013254da6429b6dc662caae0> >
namespace f4m_1427821f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_62();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_62()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427821f0

// @f4 0x142782200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >::~CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >
namespace f4m_142782210 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_63();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_63()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782210

// @f4 0x142782220
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f264e7f2505fd732903c515b362a8149> >::~CachedErrorMessageImpl<<lambda_f264e7f2505fd732903c515b362a8149> >
namespace f4m_142782230 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_64();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_64()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782230

// @f4 0x142782240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2db2796f70b19f4c30c278bc3281ece> >::~CachedErrorMessageImpl<<lambda_f2db2796f70b19f4c30c278bc3281ece> >
namespace f4m_142782250 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_65();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_65()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782250

// @f4 0x142782260
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fffb0ebd51131490b2c1433b88f00147> >::~CachedErrorMessageImpl<<lambda_fffb0ebd51131490b2c1433b88f00147> >
namespace f4m_142782270 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_66();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_66()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142782270

// @f4 0x1427822b0
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std:   functional:515
namespace f4m_1427822c0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427822c0

// @f4 0x1427822e0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:515
namespace f4m_1427822f0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427822f0

// @f4 0x142782310
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:515
namespace f4m_142782320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142782320

// @f4 0x1427823c0
// std::function<BSScript::Variable * __cdecl(BSScript::Variable &)>::~function<BSScript::Variable * __cdecl(BSScript::Variable &)>   functional:637
namespace f4m_1427823d0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1427823d0

// @f4 0x142782410
// std::function<void __cdecl(BSScript::Variable &)>::~function<void __cdecl(BSScript::Variable &)>   functional:637
namespace f4m_142782420 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142782420

// @f4 0x142782460
// std::function<bool __cdecl(BSScript::Variable const &)>::~function<bool __cdecl(BSScript::Variable const &)>   functional:637
namespace f4m_142782470 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_3();
};

void ObjectStub::std_function_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142782470

// @f4 0x1427824c0
// BSScript::Internal::`anonymous namespace'::ScopedVariableLock::~ScopedVariableLock   bsscriptinternalcodetasklet.cpp:54
namespace f4m_1427824d0 {
// src: PC_PDB_2019 0x1427824d0
namespace BSScript
{
	struct Variable
	{
		void* data[2];
	};

	namespace Internal
	{
		template <class F>
		struct BSTThreadScrapFunction
		{
			std::function<F> Functor;
		};

		namespace
		{
			struct ScopedVariableLock
			{
				Variable* pVariable;                                      // 00
				const BSTThreadScrapFunction<void(Variable&)>* LockFunc;   // 08
				const BSTThreadScrapFunction<void(Variable&)>* UnlockFunc; // 10

				~ScopedVariableLock();
			};

			ScopedVariableLock::~ScopedVariableLock()
			{
				if (pVariable != nullptr && !UnlockFunc->Functor._Empty())
					UnlockFunc->Functor(*pVariable);
			}
		}
	}
}
}   // namespace f4m_1427824d0

// @f4 0x142782530
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_142782540 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_142782540

// @f4 0x142782550
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_142782560 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_142782560

// @f4 0x142782570
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_142782580 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }

struct FuncImpl_142782580 {
    virtual void dummy0();
    virtual void dummy1();
    virtual void Invoke();
};

struct Holder_142782580 {
    char pad[0x18];
    FuncImpl_142782580* impl;
};

void std_Func_class_op_call_3(Holder_142782580* self) {
    if (!self->impl)
        std::_Xbad_function_call();
    self->impl->Invoke();
}
}   // namespace f4m_142782580

// @f4 0x142782590
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >::`scalar deleting destructor'
namespace f4m_1427825a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0036e789 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0036e789* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0036e789* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0036e789* CachedErrorMessageImpl_0036e789::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427825a0

// @f4 0x142782600
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >::`scalar deleting destructor'
namespace f4m_142782610 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_03f40d5b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_03f40d5b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_03f40d5b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_03f40d5b* CachedErrorMessageImpl_03f40d5b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782610

// @f4 0x142782670
// BSScript::Internal::CachedErrorMessageImpl<<lambda_05e45791d9c9dae046656640fdcc5915> >::`scalar deleting destructor'
namespace f4m_142782680 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_05e45791 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_05e45791* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_05e45791* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_05e45791* CachedErrorMessageImpl_05e45791::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782680

// @f4 0x1427826e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >::`scalar deleting destructor'
namespace f4m_1427826f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0bf7f2a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0bf7f2a0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0bf7f2a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0bf7f2a0* CachedErrorMessageImpl_0bf7f2a0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427826f0

// @f4 0x142782750
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0d75bd85c27993a12547983c5f26276a> >::`scalar deleting destructor'
namespace f4m_142782760 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0d75bd85 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0d75bd85* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0d75bd85* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0d75bd85* CachedErrorMessageImpl_0d75bd85::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782760

// @f4 0x1427827c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_135c095b11613df466acaa235bb1737e> >::`scalar deleting destructor'
namespace f4m_1427827d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_135c095b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_135c095b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_135c095b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_135c095b* CachedErrorMessageImpl_135c095b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427827d0

// @f4 0x142782830
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f3d803f88c5774e6695dfbb76152abf> >::`scalar deleting destructor'
namespace f4m_142782840 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1f3d803f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1f3d803f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1f3d803f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1f3d803f* CachedErrorMessageImpl_1f3d803f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782840

// @f4 0x1427828a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f6960099da300d413a1b96512f644fb> >::`scalar deleting destructor'
namespace f4m_1427828b0 {
struct MemoryManager;
struct ScriptStringData;
struct ErrorMessageDispatch;

struct CachedErrorMessage {
    const ErrorMessageDispatch* dispatch;
    uint32_t referenceCount;
    ScriptStringData* message;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t destructionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(ScriptStringData** string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t destructionFlags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427828b0

// @f4 0x142782910
// BSScript::Internal::CachedErrorMessageImpl<<lambda_20df7b2a95b034a263939c11825c18b0> >::`scalar deleting destructor'
namespace f4m_142782920 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_20df7b2a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_20df7b2a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_20df7b2a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_20df7b2a* CachedErrorMessageImpl_20df7b2a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782920

// @f4 0x142782980
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >::`scalar deleting destructor'
namespace f4m_142782990 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_231cc2d7 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_231cc2d7* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_231cc2d7* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_231cc2d7* CachedErrorMessageImpl_231cc2d7::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782990

// @f4 0x1427829f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2694ca287ec6da7f9b47c8132d87907b> >::`scalar deleting destructor'
namespace f4m_142782a00 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2694ca28 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2694ca28* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2694ca28* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2694ca28* CachedErrorMessageImpl_2694ca28::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782a00

// @f4 0x142782a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >::`scalar deleting destructor'
namespace f4m_142782a70 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2a657124 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2a657124* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2a657124* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2a657124* CachedErrorMessageImpl_2a657124::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142782a70

// @f4 0x142782ad0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_31d423451e709a3813235b0bc31fab03> >::`scalar deleting destructor'
namespace f4m_142782ae0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_31d423451e709a3813235b0bc31fab03>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_31d42345 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_31d42345* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_31d42345...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_31d42345* CachedErrorMessageImpl_31d42345::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_31d42345::~CachedErrorMessageImpl_31d42345();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782ae0

// @f4 0x142782b40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37c06a682adcf3342fb282ac6afd5db7> >::`scalar deleting destructor'
namespace f4m_142782b50 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_37c06a682adcf3342fb282ac6afd5db7>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_37c06a68 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_37c06a68* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_37c06a68...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_37c06a68* CachedErrorMessageImpl_37c06a68::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_37c06a68::~CachedErrorMessageImpl_37c06a68();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782b50

// @f4 0x142782bb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_38168a794b3d0ecc11bad366c78afa17> >::`scalar deleting destructor'
namespace f4m_142782bc0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_38168a794b3d0ecc11bad366c78afa17>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_38168a79 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_38168a79* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_38168a79...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_38168a79* CachedErrorMessageImpl_38168a79::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_38168a79::~CachedErrorMessageImpl_38168a79();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782bc0

// @f4 0x142782c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >::`scalar deleting destructor'
namespace f4m_142782c30 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3961a85e44cb6cac9ccd75dcc6db6833>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3961a85e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3961a85e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3961a85e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3961a85e* CachedErrorMessageImpl_3961a85e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3961a85e::~CachedErrorMessageImpl_3961a85e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782c30

// @f4 0x142782c90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >::`scalar deleting destructor'
namespace f4m_142782ca0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3b3fc679c4d2a656a7ca5513e3e141a0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3b3fc679 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3b3fc679* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3b3fc679...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3b3fc679* CachedErrorMessageImpl_3b3fc679::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3b3fc679::~CachedErrorMessageImpl_3b3fc679();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782ca0

// @f4 0x142782d00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >::`scalar deleting destructor'
namespace f4m_142782d10 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3d8bdbfe : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3d8bdbfe* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3d8bdbfe...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3d8bdbfe* CachedErrorMessageImpl_3d8bdbfe::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3d8bdbfe::~CachedErrorMessageImpl_3d8bdbfe();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782d10

// @f4 0x142782d70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3ec8a23c50d51adfa49836b5c1935944> >::`scalar deleting destructor'
namespace f4m_142782d80 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3ec8a23c50d51adfa49836b5c1935944>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3ec8a23c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3ec8a23c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3ec8a23c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3ec8a23c* CachedErrorMessageImpl_3ec8a23c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3ec8a23c::~CachedErrorMessageImpl_3ec8a23c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782d80

// @f4 0x142782de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >::`scalar deleting destructor'
namespace f4m_142782df0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_5442fb5b4d9b249244bebb10cb7a4409>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_5442fb5b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_5442fb5b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_5442fb5b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_5442fb5b* CachedErrorMessageImpl_5442fb5b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_5442fb5b::~CachedErrorMessageImpl_5442fb5b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782df0

// @f4 0x142782e50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_55b0c554b1350278029c169d86615681> >::`scalar deleting destructor'
namespace f4m_142782e60 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_55b0c554b1350278029c169d86615681>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_55b0c554 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_55b0c554* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_55b0c554...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_55b0c554* CachedErrorMessageImpl_55b0c554::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_55b0c554::~CachedErrorMessageImpl_55b0c554();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782e60

// @f4 0x142782ec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >::`scalar deleting destructor'
namespace f4m_142782ed0 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern void BSFixedString_dtor(void* str);
// BSScript::ICachedErrorMessage::~ICachedErrorMessage  // src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_dtor(void* self);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

// Layout of BSScript::Internal::CachedErrorMessageImpl<...>  // src: PDB 1.10.155
struct CachedErrorMessageImpl
{
    void* vtable;        // 0x00
    __int64 reserved08;  // 0x08
    void* sCachedValue;  // 0x10  BSFixedString
};

// BSScript::Internal::CachedErrorMessageImpl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
CachedErrorMessageImpl* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_2(CachedErrorMessageImpl* thisPtr, int flags)
{
    BSFixedString_dtor(&thisPtr->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(thisPtr);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_142782ed0

// @f4 0x142782f30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >::`scalar deleting destructor'
namespace f4m_142782f40 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_59e0bd90 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_59e0bd90* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_59e0bd90...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_59e0bd90* CachedErrorMessageImpl_59e0bd90::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_59e0bd90::~CachedErrorMessageImpl_59e0bd90();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782f40

// @f4 0x142782fa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65e3ac93f1189026038230fd1f852714> >::`scalar deleting destructor'
namespace f4m_142782fb0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_65e3ac93f1189026038230fd1f852714>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_65e3ac93 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_65e3ac93* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_65e3ac93...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_65e3ac93* CachedErrorMessageImpl_65e3ac93::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_65e3ac93::~CachedErrorMessageImpl_65e3ac93();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142782fb0

// @f4 0x142783010
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6cc2429acefb064b213f994ad5fddc0f> >::`scalar deleting destructor'
namespace f4m_142783020 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_6cc2429acefb064b213f994ad5fddc0f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_6cc2429a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_6cc2429a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_6cc2429a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_6cc2429a* CachedErrorMessageImpl_6cc2429a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_6cc2429a::~CachedErrorMessageImpl_6cc2429a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783020

// @f4 0x142783080
// BSScript::Internal::CachedErrorMessageImpl<<lambda_713d9943db73cdb801da7341722ad9a2> >::`scalar deleting destructor'
namespace f4m_142783090 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_713d9943db73cdb801da7341722ad9a2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_713d9943 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_713d9943* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_713d9943...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_713d9943* CachedErrorMessageImpl_713d9943::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_713d9943::~CachedErrorMessageImpl_713d9943();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783090

// @f4 0x1427830f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71627b815f4f38b6c6be3e97252d45c2> >::`scalar deleting destructor'
namespace f4m_142783100 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_71627b815f4f38b6c6be3e97252d45c2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_71627b81 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_71627b81* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_71627b81...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_71627b81* CachedErrorMessageImpl_71627b81::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_71627b81::~CachedErrorMessageImpl_71627b81();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783100

// @f4 0x142783160
// BSScript::Internal::CachedErrorMessageImpl<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >::`scalar deleting destructor'
namespace f4m_142783170 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_732bf4c600b98afda8ae4eec4b5d487b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_732bf4c6 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_732bf4c6* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_732bf4c6...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_732bf4c6* CachedErrorMessageImpl_732bf4c6::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_732bf4c6::~CachedErrorMessageImpl_732bf4c6();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783170

// @f4 0x1427831d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >::`scalar deleting destructor'
namespace f4m_1427831e0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7aeb830e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7aeb830e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7aeb830e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7aeb830e* CachedErrorMessageImpl_7aeb830e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7aeb830e::~CachedErrorMessageImpl_7aeb830e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427831e0

// @f4 0x142783240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b19da4d437f57776c7d00a2899d07d0> >::`scalar deleting destructor'
namespace f4m_142783250 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7b19da4d437f57776c7d00a2899d07d0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7b19da4d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7b19da4d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7b19da4d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7b19da4d* CachedErrorMessageImpl_7b19da4d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7b19da4d::~CachedErrorMessageImpl_7b19da4d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783250

// @f4 0x1427832b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >::`scalar deleting destructor'
namespace f4m_1427832c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7ee7fcb491e4741902b16b8f32a92ecc>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7ee7fcb4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7ee7fcb4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7ee7fcb4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7ee7fcb4* CachedErrorMessageImpl_7ee7fcb4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7ee7fcb4::~CachedErrorMessageImpl_7ee7fcb4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427832c0

// @f4 0x142783320
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82350808aee40d100b72cd39ca845d3f> >::`scalar deleting destructor'
namespace f4m_142783330 {
// Deleting destructor of a cached script error message: releases the owned
// message storage, restores the base interface vtable and frees the block when
// the caller asks for deletion.

void BSFixedString_dtor(void* storage);
void BSScript_ICachedErrorMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;

void* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_3(void* object, unsigned int flags)
{
    BSFixedString_dtor((char*)object + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142783330

// @f4 0x142783390
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87f131a239ae71be3ebd263eba470384> >::`scalar deleting destructor'
namespace f4m_1427833a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_87f131a239ae71be3ebd263eba470384>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_87f131a2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_87f131a2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_87f131a2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_87f131a2* CachedErrorMessageImpl_87f131a2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_87f131a2::~CachedErrorMessageImpl_87f131a2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427833a0

// @f4 0x142783400
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8862c08c46909a23cce8d7a33c40ca38> >::`scalar deleting destructor'
namespace f4m_142783410 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8862c08c46909a23cce8d7a33c40ca38>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8862c08c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8862c08c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8862c08c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8862c08c* CachedErrorMessageImpl_8862c08c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8862c08c::~CachedErrorMessageImpl_8862c08c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783410

// @f4 0x142783470
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >::`scalar deleting destructor'
namespace f4m_142783480 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8f75d0740b5c1921ac319b8ae7fec9d8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8f75d074 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8f75d074* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8f75d074...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8f75d074* CachedErrorMessageImpl_8f75d074::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8f75d074::~CachedErrorMessageImpl_8f75d074();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783480

// @f4 0x1427834e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >::`scalar deleting destructor'
namespace f4m_1427834f0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8faa52d4c5f0e81430a0b2e043af530b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8faa52d4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8faa52d4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8faa52d4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8faa52d4* CachedErrorMessageImpl_8faa52d4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8faa52d4::~CachedErrorMessageImpl_8faa52d4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427834f0

// @f4 0x142783550
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >::`scalar deleting destructor'
namespace f4m_142783560 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9685fa74d0b4cd35e0a012cb13d9f54f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9685fa74 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9685fa74* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9685fa74...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9685fa74* CachedErrorMessageImpl_9685fa74::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9685fa74::~CachedErrorMessageImpl_9685fa74();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783560

// @f4 0x1427835c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >::`scalar deleting destructor'
namespace f4m_1427835d0 {
struct MemoryManager;
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    void* vtable;
    uint32_t referenceCount;
    FixedString message;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_4(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_scalar_deleting_destructor_4(uint32_t deletionFlags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427835d0

// @f4 0x142783630
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a13136b083e1b826292356e960a4a3b3> >::`scalar deleting destructor'
namespace f4m_142783640 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a13136b083e1b826292356e960a4a3b3>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a13136b0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a13136b0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a13136b0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a13136b0* CachedErrorMessageImpl_a13136b0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a13136b0::~CachedErrorMessageImpl_a13136b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783640

// @f4 0x1427836a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >::`scalar deleting destructor'
namespace f4m_1427836b0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_aa90b4a2ed4bb178d0cb7ef422babf77>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_aa90b4a2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_aa90b4a2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_aa90b4a2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_aa90b4a2* CachedErrorMessageImpl_aa90b4a2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_aa90b4a2::~CachedErrorMessageImpl_aa90b4a2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427836b0

// @f4 0x142783710
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ab282576f91eb23b1eb0a56da0565e22> >::`scalar deleting destructor'
namespace f4m_142783720 {
struct MemoryManager;
struct ManagedObject;
struct FixedString
{
    const char* text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(FixedString* name);
void BSScript_ICachedErrorMessage_dtor(ManagedObject* object);

struct ManagedObject
{
    void* dispatch;
    uint64_t state;
    FixedString name;

    ManagedObject* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_5(uint32_t flags);
};

ManagedObject* ManagedObject::Internal_CachedErrorMessageImpl_scalar_deleting_destructor_5(uint32_t flags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142783720

// @f4 0x142783780
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >::`scalar deleting destructor'
namespace f4m_142783790 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b223b0b06990ca72d0f0d072b1d5d19a>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b223b0b0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b223b0b0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b223b0b0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b223b0b0* CachedErrorMessageImpl_b223b0b0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b223b0b0::~CachedErrorMessageImpl_b223b0b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783790

// @f4 0x1427837f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b27aa35e62aed7fdf548ae3121233188> >::`scalar deleting destructor'
namespace f4m_142783800 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b27aa35e62aed7fdf548ae3121233188>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b27aa35e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b27aa35e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b27aa35e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b27aa35e* CachedErrorMessageImpl_b27aa35e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b27aa35e::~CachedErrorMessageImpl_b27aa35e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783800

// @f4 0x142783860
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b32fc1eceb5384f98388d8230715e120> >::`scalar deleting destructor'
namespace f4m_142783870 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b32fc1eceb5384f98388d8230715e120>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b32fc1ec : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b32fc1ec* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b32fc1ec...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b32fc1ec* CachedErrorMessageImpl_b32fc1ec::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b32fc1ec::~CachedErrorMessageImpl_b32fc1ec();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783870

// @f4 0x1427838d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b33dd30fb9b734980f23b782f3bebe6a> >::`scalar deleting destructor'
namespace f4m_1427838e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1427838e0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1427838e0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1427838e0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1427838e0* CachedErrorMessageImpl1427838e0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427838e0

// @f4 0x142783940
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bd382ebe2d29447078b65b1df3fa26c1> >::`scalar deleting destructor'
namespace f4m_142783950 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_bd382ebe2d29447078b65b1df3fa26c1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_bd382ebe : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_bd382ebe* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_bd382ebe...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_bd382ebe* CachedErrorMessageImpl_bd382ebe::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_bd382ebe::~CachedErrorMessageImpl_bd382ebe();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783950

// @f4 0x1427839b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be5583c8170254d249223e895b42877f> >::`scalar deleting destructor'
namespace f4m_1427839c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_be5583c8170254d249223e895b42877f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_be5583c8 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_be5583c8* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_be5583c8...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_be5583c8* CachedErrorMessageImpl_be5583c8::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_be5583c8::~CachedErrorMessageImpl_be5583c8();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427839c0

// @f4 0x142783a20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c27e0645b30443d4ea5952b73f0bf516> >::`scalar deleting destructor'
namespace f4m_142783a30 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c27e0645b30443d4ea5952b73f0bf516>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c27e0645 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c27e0645* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c27e0645...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c27e0645* CachedErrorMessageImpl_c27e0645::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c27e0645::~CachedErrorMessageImpl_c27e0645();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783a30

// @f4 0x142783a90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c78f3e46052c1effbaed723d3a0a4245> >::`scalar deleting destructor'
namespace f4m_142783aa0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c78f3e46052c1effbaed723d3a0a4245>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c78f3e46 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c78f3e46* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c78f3e46...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c78f3e46* CachedErrorMessageImpl_c78f3e46::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c78f3e46::~CachedErrorMessageImpl_c78f3e46();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783aa0

// @f4 0x142783b00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c940b58bab0630feeb6feb9d3751fdff> >::`scalar deleting destructor'
namespace f4m_142783b10 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c940b58bab0630feeb6feb9d3751fdff>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c940b58b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c940b58b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c940b58b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c940b58b* CachedErrorMessageImpl_c940b58b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c940b58b::~CachedErrorMessageImpl_c940b58b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783b10

// @f4 0x142783b70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b> >::`scalar deleting destructor'
namespace f4m_142783b80 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_cb6ba699 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_cb6ba699* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_cb6ba699...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_cb6ba699* CachedErrorMessageImpl_cb6ba699::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_cb6ba699::~CachedErrorMessageImpl_cb6ba699();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783b80

// @f4 0x142783be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d81cd7ed5ded28e18c4da6f6974c8c46> >::`scalar deleting destructor'
namespace f4m_142783bf0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d81cd7ed5ded28e18c4da6f6974c8c46>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d81cd7ed : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d81cd7ed* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d81cd7ed...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d81cd7ed* CachedErrorMessageImpl_d81cd7ed::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d81cd7ed::~CachedErrorMessageImpl_d81cd7ed();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783bf0

// @f4 0x142783c50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_db105bbcf6b344a998e2a712c4aaf918> >::`scalar deleting destructor'
namespace f4m_142783c60 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_db105bbcf6b344a998e2a712c4aaf918>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_db105bbc : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_db105bbc* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_db105bbc...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_db105bbc* CachedErrorMessageImpl_db105bbc::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_db105bbc::~CachedErrorMessageImpl_db105bbc();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783c60

// @f4 0x142783cc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >::`scalar deleting destructor'
namespace f4m_142783cd0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_dc3cd416a2837e453f35a6b8fbc48ea4>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_dc3cd416 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_dc3cd416* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_dc3cd416...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_dc3cd416* CachedErrorMessageImpl_dc3cd416::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_dc3cd416::~CachedErrorMessageImpl_dc3cd416();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783cd0

// @f4 0x142783d30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de09c78a4229023cf45e56cac56fa01c> >::`scalar deleting destructor'
namespace f4m_142783d40 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_de09c78a4229023cf45e56cac56fa01c>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_de09c78a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_de09c78a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_de09c78a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_de09c78a* CachedErrorMessageImpl_de09c78a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_de09c78a::~CachedErrorMessageImpl_de09c78a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783d40

// @f4 0x142783da0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >::`scalar deleting destructor'
namespace f4m_142783db0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_df72233bb555817fc5d61a5aef375967>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_df72233b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_df72233b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_df72233b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_df72233b* CachedErrorMessageImpl_df72233b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_df72233b::~CachedErrorMessageImpl_df72233b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783db0

// @f4 0x142783e10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e13128af6f1cec873d5fc795c32ab6f7> >::`scalar deleting destructor'
namespace f4m_142783e20 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e13128af6f1cec873d5fc795c32ab6f7>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e13128af : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e13128af* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e13128af...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e13128af* CachedErrorMessageImpl_e13128af::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e13128af::~CachedErrorMessageImpl_e13128af();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783e20

// @f4 0x142783e80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e24d17b2ce5946d6143a7c8179e534a9> >::`scalar deleting destructor'
namespace f4m_142783e90 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e24d17b2ce5946d6143a7c8179e534a9>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e24d17b2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e24d17b2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e24d17b2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e24d17b2* CachedErrorMessageImpl_e24d17b2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e24d17b2::~CachedErrorMessageImpl_e24d17b2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783e90

// @f4 0x142783ef0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >::`scalar deleting destructor'
namespace f4m_142783f00 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e6f311dd80387ab27f02d6370d74f0fe>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e6f311dd : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e6f311dd* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e6f311dd...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e6f311dd* CachedErrorMessageImpl_e6f311dd::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e6f311dd::~CachedErrorMessageImpl_e6f311dd();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783f00

// @f4 0x142783f60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e70861b18baf45189c3e68218d25319f> >::`scalar deleting destructor'
namespace f4m_142783f70 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e70861b18baf45189c3e68218d25319f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e70861b1 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e70861b1* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e70861b1...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e70861b1* CachedErrorMessageImpl_e70861b1::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e70861b1::~CachedErrorMessageImpl_e70861b1();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783f70

// @f4 0x142783fd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ea75c84e5d2afaa7a431055deccf81d1> >::`scalar deleting destructor'
namespace f4m_142783fe0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ea75c84e5d2afaa7a431055deccf81d1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ea75c84e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ea75c84e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ea75c84e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ea75c84e* CachedErrorMessageImpl_ea75c84e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ea75c84e::~CachedErrorMessageImpl_ea75c84e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783fe0

// @f4 0x142784040
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eaaf9a1e013254da6429b6dc662caae0> >::`scalar deleting destructor'
namespace f4m_142784050 {
// Deleting destructor: releases the fixed string at +0x10, runs the base destructor and frees the object on the
// engine heap when asked.
// src: reasoned name unknown; kept as the placeholder.

struct FixedString142784050 {
    const char* data;
};

struct Object142784050 {
    uint8_t unk00[0x10];
    FixedString142784050 name;
};

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
void BSFixedString_dtor(FixedString142784050* string);   // fixed-string release
void BSScript_ICachedErrorMessage_dtor(Object142784050* object);         // base destructor

Object142784050* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_6(Object142784050* object, uint32_t flags)
{
    BSFixedString_dtor(&object->name);
    BSScript_ICachedErrorMessage_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142784050

// @f4 0x1427840b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >::`scalar deleting destructor'
namespace f4m_1427840c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f096702f25223fa3b599c8bf13f939fd>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f096702f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f096702f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f096702f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f096702f* CachedErrorMessageImpl_f096702f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f096702f::~CachedErrorMessageImpl_f096702f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427840c0

// @f4 0x142784120
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f264e7f2505fd732903c515b362a8149> >::`scalar deleting destructor'
namespace f4m_142784130 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f264e7f2505fd732903c515b362a8149>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f264e7f2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f264e7f2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f264e7f2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f264e7f2* CachedErrorMessageImpl_f264e7f2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f264e7f2::~CachedErrorMessageImpl_f264e7f2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142784130

// @f4 0x142784190
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2db2796f70b19f4c30c278bc3281ece> >::`scalar deleting destructor'
namespace f4m_1427841a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f2db2796f70b19f4c30c278bc3281ece>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f2db2796 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f2db2796* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f2db2796...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f2db2796* CachedErrorMessageImpl_f2db2796::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f2db2796::~CachedErrorMessageImpl_f2db2796();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427841a0

// @f4 0x142784200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fffb0ebd51131490b2c1433b88f00147> >::`scalar deleting destructor'
namespace f4m_142784210 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

// Cached string handle released by its out-of-line destructor.
struct CachedString {
    const char* data;
};
void BSFixedString_dtor(CachedString* text);

// Script error message holder: vtable, lambda capture, cached message text.
struct CachedErrorMessageImpl {
    const void* const* vtable;
    const void* capture;
    CachedString message;

    CachedErrorMessageImpl* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_7(uint32_t flags);
};
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl* message);

CachedErrorMessageImpl* CachedErrorMessageImpl::Internal_CachedErrorMessageImpl_scalar_deleting_destructor_7(uint32_t flags) {
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142784210

// @f4 0x142784270
// std::_Func_base<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142784280 {
// The event sink's virtual table.
extern const void* const DAT_143080e58[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* std_Func_base_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_143080e58;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142784280

// @f4 0x1427842c0
// std::_Func_base<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1427842d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427842d0

// @f4 0x142784310
// std::_Func_base<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142784320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080ed8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143080ed8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784320

// @f4 0x142784360
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::
namespace f4m_142784370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080ed8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143080ed8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784370

// @f4 0x1427843b0
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::
namespace f4m_1427843c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080ed8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143080ed8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427843c0

// @f4 0x142784400
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::
namespace f4m_142784410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e58[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143080e58;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784410

// @f4 0x142784450
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:
namespace f4m_142784460 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784460

// @f4 0x1427844a0
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:
namespace f4m_1427844b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427844b0

// @f4 0x1427844f0
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::
namespace f4m_142784500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e58[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_143080e58;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784500

// @f4 0x142784540
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:
namespace f4m_142784550 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784550

// @f4 0x142784590
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:
namespace f4m_1427845a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427845a0

// @f4 0x1427845e0
// BSScript::Internal::CodeTasklet::`scalar deleting destructor'
namespace f4m_1427845f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307d548[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* Internal_CodeTasklet_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307d548;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427845f0

// @f4 0x142784630
// BSScript::Array::AddElement   bsscriptarray.h:75
namespace f4m_142784640 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142784640Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A count of references kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(const TypeInfo& aType) : uData(aType.uData) {}

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 BSScript::Variable
class Variable {
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}

    void Swap(Variable& aOther)
    {
        TypeInfo type(VarType);
        VarType = aOther.VarType;
        aOther.VarType = type;
        uint64_t value = uiValue;
        uiValue = aOther.uiValue;
        aOther.uiValue = value;
    }

    TypeInfo VarType;
    uint64_t uiValue;
};

// A BSTArray<Variable> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown142784640Array {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A script array.  src: PC_PDB_2019 BSScript::Array
class Array : public BSIntrusiveRefCounted {
public:
    void AddElement(Variable&& arNewValue);

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    Unknown142784640Array ElementsA;
};

// Moves arNewValue to the end of the array.
// src: PC_PDB_2019 0x142784640
void Array::AddElement(Variable&& arNewValue)
{
    Unknown142784640Array& elements = ElementsA;
    Unknown142784640Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &elements.allocator;
    uint32_t index = elements.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), elements.allocator.capacity, sizeof(Variable));
    functor.vtable = DAT_142c496c8;
    Variable* slot = static_cast<Variable*>(elements.allocator.data) + index;
    if (slot) {
        Variable* added = new (slot) Variable();
        arNewValue.Swap(*added);
    }
}

}
}   // namespace f4m_142784640

// @f4 0x1427846d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::AddN   bstarray.inl:714
namespace f4m_1427846e0 {
namespace BSScript
{
    // A value's type: a small type code, or a pointer to a complex type.
    union TypeInfo_1427846e0
    {
        TypeInfo_1427846e0(uint32_t code)
        {
            raw = 0;
            this->code = code;
        }

        uint32_t code;
        uint64_t raw;
    };

    // src: RTTI
    class Variable
    {
    public:
        Variable(const Variable& other) : type(0), value(0) { BSScript_Variable_Assign(other); }
        void BSScript_Variable_Assign(const Variable& other) throw(); // assignment

        TypeInfo_1427846e0 type;  // 0x00
        uint64_t           value; // 0x08
    };
}

// Grows the array to hold at least count items.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct VariableArray_1427846e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    int32_t BSTArray_AddN(const BSScript::Variable& value, uint32_t count);
};

// Appends count copies of the value; returns the index of the first one, or -1 when the array cannot grow.
int32_t VariableArray_1427846e0::BSTArray_AddN(const BSScript::Variable& value, uint32_t count)
{
    uint32_t first = size;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, capacity, first + count, sizeof(BSScript::Variable)))
    {
        return -1;
    }
    BSScript::Variable* item = static_cast<BSScript::Variable*>(data) + size;
    if (count)
    {
        uint64_t remaining = count;
        do
        {
            new (item) BSScript::Variable(value);
            ++item;
        } while (--remaining);
    }
    size += count;
    return first;
}
}   // namespace f4m_1427846e0

// @f4 0x1427847a0
// BSScript::Array::ClearElements   bsscriptarray.h:98
namespace f4m_1427847b0 {
// src: PC_PDB_2019 0x1427847b0
// void BSScript::Array::ClearElements() (BSScript/BSScriptInternalCodeTasklet.cpp): releases every element value and
// frees the element list.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 00
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    uintptr_t uiRawType;
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    TypeInfo VarType;   // 00
    void* pValue;       // 08

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Array)
class Array : public BSIntrusiveRefCounted
{
public:
    void ClearElements();

    TypeInfo ElementType;                                   // 08
    BSSpinLock ElementsLock;                                // 10
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;    // 18
};

void Array::ClearElements()
{
    ElementsA.Clear(true);
}

}   // namespace BSScript
}   // namespace f4m_1427847b0

// @f4 0x142784830
// BSScript::Object::GetBoundToSameCObject   bsscriptobject.h:409
namespace f4m_142784840 {
namespace BSScript {

class Object {
public:
    uint64_t GetHandle() const;                 // 0x1426ec110
    bool GetBoundToSameCObject(const Object& akOther) const;
};

}  // namespace BSScript

// The binding table consulted through its virtual slot 6.  src: reasoned name
struct BindingHost {
    virtual uint64_t slot0() = 0;
    virtual uint64_t slot1() = 0;
    virtual uint64_t slot2() = 0;
    virtual uint64_t slot3() = 0;
    virtual uint64_t slot4() = 0;
    virtual uint64_t slot5() = 0;
    virtual uint64_t slot6() = 0;
};

extern "C" BindingHost* BSScript_Object_pHandlePolicy;

// src: PC_PDB_2019 0x142784840
bool BSScript::Object::GetBoundToSameCObject(const Object& akOther) const
{
    const uint64_t handle = GetHandle();
    const uint64_t bound = BSScript_Object_pHandlePolicy->slot6();
    if (handle != bound && handle == akOther.GetHandle())
        return true;
    return false;
}
}   // namespace f4m_142784840

// @f4 0x142784880
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0036e789dfc29f04e3b76a58fd3ed225> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784890 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784890 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Object values cannot be less than another")
void CachedErrorMessage_142784890::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Object values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142784890

// @f4 0x142784930
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f40d5b7a83646873d4cffcf0f8af1e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784940 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784940 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Object values cannot be greater than another")
void CachedErrorMessage_142784940::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Object values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142784940

// @f4 0x1427849e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_05e45791d9c9dae046656640fdcc5915> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427849f0 {
struct FixedString
{
    const char* text;
};

struct DiagnosticContext;
struct DiagnosticOwner
{
    void* methods;
    void* owner;
    DiagnosticContext* diagnostics;
};

struct DiagnosticSource
{
    DiagnosticOwner* owner;
};

struct DiagnosticCache
{
    void* methods;
    DiagnosticSource* source;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor_3(FixedString* text, const char* value);
void BSFixedString_op_shift_left(FixedString* text, const char* value);
FixedString* BSFixedString_op_assign(FixedString* target, const FixedString* source);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());
void BSScript_FormatError(DiagnosticContext* context, const char* message, uint32_t severity,
                   char* output, uint32_t capacity);

FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg(DiagnosticCache* cache, FixedString* result)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (cache->message.text == DAT_1458d4170.text)
    {
        char diagnostic[1024];
        BSScript_FormatError(cache->source->owner->diagnostics,
            "Struct values cannot be greater than another", 2, diagnostic, sizeof(diagnostic));
        BSFixedString_op_shift_left(&cache->message, diagnostic);
    }

    return BSFixedString_op_assign(result, &cache->message);
}
}   // namespace f4m_1427849f0

// @f4 0x142784a90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0bf7f2a013840c8c83f46a5799c25cac> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784aa0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784aa0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage_142784aa0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142784aa0

// @f4 0x142784b40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0d75bd85c27993a12547983c5f26276a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784b50 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080378;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080378, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142784b50

// @f4 0x142784bf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_135c095b11613df466acaa235bb1737e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784c00 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080598;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080598, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142784c00

// @f4 0x142784ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f3d803f88c5774e6695dfbb76152abf> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784cb0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_1f3d803f_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_1f3d803f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142784cb0

// @f4 0x142784d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1f6960099da300d413a1b96512f644fb> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784d30 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784d30 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage_142784d30::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142784d30

// @f4 0x142784dd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_20df7b2a95b034a263939c11825c18b0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784de0 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080980;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080980, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142784de0

// @f4 0x142784e80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_231cc2d7ae491f358fb3115e4f4ab8d7> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784e90 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_231cc2d7_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_6(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_231cc2d7_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142784e90

// @f4 0x142784f00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2694ca287ec6da7f9b47c8132d87907b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784f10 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080938;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_7(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080938, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142784f10

// @f4 0x142784fb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a657124b2613bc4f82ab44d0b334ddc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142784fc0 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor_3(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString* source);
void BSScript_FormatError(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    FixedString message;

    FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_8(FixedString* output);
};

FixedString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_8(FixedString* output)
{
    if (message.text == EmptyMessage().text)
    {
        char buffer[1024];
        BSScript_FormatError((*context)->formatter, "Cannot add values to an array with a negative or zero count", 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }

    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142784fc0

// @f4 0x142785060
// BSScript::Internal::CachedErrorMessageImpl<<lambda_31d423451e709a3813235b0bc31fab03> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785070 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080a58;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_9(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080a58, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142785070

// @f4 0x142785110
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37c06a682adcf3342fb282ac6afd5db7> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785120 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785120 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be greater than another")
void CachedErrorMessage_142785120::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Boolean values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785120

// @f4 0x1427851c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_38168a794b3d0ecc11bad366c78afa17> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427851d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_38168a79_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_10(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_38168a79_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427851d0

// @f4 0x142785240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3961a85e44cb6cac9ccd75dcc6db6833> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785250 {
extern const unsigned char DAT_142c4bb83[];   // string data the shared empty name is built from
extern const char DAT_143080910[];            // "Array remove count must be an integer"
extern unsigned DAT_1458d4178;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString DAT_1458d4170;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct ScriptTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	ScriptTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void BSFixedString_ctor_3(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void BSFixedString_op_shift_left(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void BSFixedString_op_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void BSScript_FormatError(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void atexit_f(void (*apCallback)(void));                               // atexit
void QEmptyString_2_destroy_empty();                                                       // dynamic atexit destructor for 'empty'

// CachedErrorMessageImpl<lambda>::GetErrorMsg // src: PDB 1.10.155
// Formats the array-remove error the first time it is asked and caches the text.
void Internal_CachedErrorMessageImpl_GetErrorMsg_11(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
		atexit_f(QEmptyString_2_destroy_empty);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == DAT_1458d4170._data)
		{
			BSScript_FormatError(apError->Functor->__this->pStack, DAT_143080910, 2, apOut, 0x400);
			BSFixedString_op_shift_left(&apError->sCachedValue, apOut);
		}
	}

	return BSFixedString_op_assign(arMessage, &apError->sCachedValue);
}
}   // namespace f4m_142785250

// @f4 0x1427852f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3b3fc679c4d2a656a7ca5513e3e141a0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785300 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_3b3fc679_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_12(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_3b3fc679_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142785300

// @f4 0x142785370
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785380 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785380 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Struct values cannot be less than another")
void CachedErrorMessage_142785380::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Struct values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785380

// @f4 0x142785420
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3ec8a23c50d51adfa49836b5c1935944> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785430 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080a90;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_13(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080a90, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142785430

// @f4 0x1427854d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5442fb5b4d9b249244bebb10cb7a4409> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427854e0 {
extern int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char QEmptyString_2_destroy_empty_2[];

void BSFixedString_ctor_3(BSFixedString* object, const char* text);
void BSFixedString_op_shift_left(BSFixedString* object, const char* text);
BSFixedString& BSFixedString_op_assign(BSFixedString* destination, const BSFixedString* source);
void atexit_f(void* destructor);
void BSScript_FormatError(void* formatter, const char* reason, int kind, char* buffer, int size);

struct MessageInner {
    char pad[0x10];
    void* formatter;
};

struct MessageOuter {
    MessageInner* inner;
};

struct CachedErrorMessage {
    void* vtable;
    MessageOuter* outer;
    BSFixedString cachedMessage;
};

BSFixedString& Internal_CachedErrorMessageImpl_GetErrorMsg_14(CachedErrorMessage* self, BSFixedString& out)
{
    int initialized = DAT_1458d4178;
    if (!(initialized & 1)) {
        DAT_1458d4178 = initialized | 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->cachedMessage.pData == DAT_1458d4170.pData) {
        char buffer[0x400];
        MessageOuter* outer = self->outer;
        MessageInner* inner = outer->inner;
        BSScript_FormatError(inner->formatter, "Struct variable name must be a string", 2, buffer, 0x400);
        BSFixedString_op_shift_left(&self->cachedMessage, buffer);
    }
    return BSFixedString_op_assign(&out, &self->cachedMessage);
}
}   // namespace f4m_1427854e0

// @f4 0x142785580
// BSScript::Internal::CachedErrorMessageImpl<<lambda_55b0c554b1350278029c169d86615681> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785590 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080de0;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_15(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080de0, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142785590

// @f4 0x142785630
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5752f5e0f9a89a1dfe55027ce6980f68> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785640 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785640 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage_142785640::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785640

// @f4 0x1427856e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427856f0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_59e0bd90_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_16(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_59e0bd90_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427856f0

// @f4 0x142785760
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65e3ac93f1189026038230fd1f852714> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785770 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor_3(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString* source);
void BSScript_FormatError(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    FixedString message;

    FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_17(FixedString* output);
};

FixedString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_17(FixedString* output)
{
    if (message.text == EmptyMessage().text)
    {
        char buffer[1024];
        BSScript_FormatError((*context)->formatter, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }

    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142785770

// @f4 0x142785810
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6cc2429acefb064b213f994ad5fddc0f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785820 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080340;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_18(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080340, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142785820

// @f4 0x1427858c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_713d9943db73cdb801da7341722ad9a2> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427858d0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_1427858d0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array remove position must be an integer")
void CachedErrorMessage_1427858d0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Array remove position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_1427858d0

// @f4 0x142785970
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71627b815f4f38b6c6be3e97252d45c2> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785980 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785980 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Variable isn't an array and cannot be searched")
void CachedErrorMessage_142785980::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Variable isn't an array and cannot be searched", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785980

// @f4 0x142785a20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_732bf4c600b98afda8ae4eec4b5d487b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785a30 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785a30 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage_142785a30::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785a30

// @f4 0x142785ad0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785ae0 {
extern const unsigned char DAT_142c4bb83[];   // string data the shared empty name is built from
extern const char DAT_1430801d8[];            // "Arrays cannot be greater than another"
extern unsigned DAT_1458d4178;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString DAT_1458d4170;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct ScriptTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	ScriptTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void BSFixedString_ctor_3(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void BSFixedString_op_shift_left(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void BSFixedString_op_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void BSScript_FormatError(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void atexit_f(void (*apCallback)(void));                               // atexit
void QEmptyString_2_destroy_empty();                                                       // dynamic atexit destructor for 'empty'

// CachedArrayErrorMessage::GetErrorMsg // src: PDB 1.10.155
// Formats "Arrays cannot be greater than another" the first time it is asked and caches the text.
void Internal_CachedErrorMessageImpl_GetErrorMsg_19(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
		atexit_f(QEmptyString_2_destroy_empty);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == DAT_1458d4170._data)
		{
			BSScript_FormatError(apError->Functor->__this->pStack, DAT_1430801d8, 2, apOut, 0x400);
			BSFixedString_op_shift_left(&apError->sCachedValue, apOut);
		}
	}

	return BSFixedString_op_assign(arMessage, &apError->sCachedValue);
}
}   // namespace f4m_142785ae0

// @f4 0x142785b80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b19da4d437f57776c7d00a2899d07d0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785b90 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785b90 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage_142785b90::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785b90

// @f4 0x142785c30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ee7fcb491e4741902b16b8f32a92ecc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785c40 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_7ee7fcb4_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_20(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_7ee7fcb4_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142785c40

// @f4 0x142785cb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82350808aee40d100b72cd39ca845d3f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785cc0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785cc0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot set an object to a non-string state")
void CachedErrorMessage_142785cc0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Cannot set an object to a non-string state", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785cc0

// @f4 0x142785d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87f131a239ae71be3ebd263eba470384> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785d70 {
extern int32_t DAT_1458d4178;
extern void* DAT_1458d4170;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty_2;
extern char DAT_143080b88;

extern void BSFixedString_ctor_3(void*, const char*);
extern void atexit_f(void*);
extern void BSScript_FormatError(void*, const char*, int, char*, int);
extern void BSFixedString_op_shift_left(void*, const char*);
extern void BSFixedString_op_assign(void*, void*);

struct Str {
    void* ptr;
};

struct Node {
    char pad00[0x10];
    void* data;
};

struct Holder {
    Node* node;
};

struct Self {
    char pad00[8];
    Holder* holder;
    Str str;
};

struct Lambda {
    Str str;
};

void Internal_CachedErrorMessageImpl_GetErrorMsg_21(Self* self, Lambda* lambda)
{
    int32_t guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty_2);
    }

    if (self->str.ptr == DAT_1458d4170) {
        char buffer[0x400];
        Node* node = self->holder->node;
        BSScript_FormatError(node->data, &DAT_143080b88, 2, buffer, 0x400);
        BSFixedString_op_shift_left(&self->str, buffer);
    }

    BSFixedString_op_assign(lambda, &self->str);
}
}   // namespace f4m_142785d70

// @f4 0x142785e10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8862c08c46909a23cce8d7a33c40ca38> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785e20 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785e20 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage_142785e20::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785e20

// @f4 0x142785ec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8f75d0740b5c1921ac319b8ae7fec9d8> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785ed0 {
struct FixedString { const char* value; };
struct ErrorDetails { void* context; void* source; void* arguments; };
struct ErrorSource { ErrorDetails* details; };
struct CachedErrorMessage
{
    void* dispatch;
    ErrorSource* source;
    FixedString message;

    FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_22(FixedString* result);
};

extern FixedString DAT_1458d4170;
extern int32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern const char DAT_143080760[];
void QEmptyString_2_destroy_empty();
void atexit_f(void (*cleanup)());
void BSFixedString_ctor_3(FixedString*, const char*);
void BSFixedString_op_shift_left(FixedString*, const char*);
FixedString* BSFixedString_op_assign(FixedString*, const FixedString*);
void BSScript_FormatError(void*, const char*, uint32_t, char*, uint32_t);

FixedString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_22(FixedString* result)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.value == DAT_1458d4170.value)
    {
        char buffer[1024];
        BSScript_FormatError(source->details->arguments, DAT_143080760, 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }
    return BSFixedString_op_assign(result, &message);
}
}   // namespace f4m_142785ed0

// @f4 0x142785f70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8faa52d4c5f0e81430a0b2e043af530b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142785f80 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142785f80 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array size must be an integer")
void CachedErrorMessage_142785f80::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Array size must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142785f80

// @f4 0x142786020
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9685fa74d0b4cd35e0a012cb13d9f54f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786030 {
struct StringEntry;
struct ErrorContext;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    ErrorContext* context;
    FixedString message;

    FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_23(FixedString* output);
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void BSFixedString_ctor_3(FixedString* string, const char* text);
FixedString* BSFixedString_op_assign(FixedString* output, const FixedString* source);
void lambda_9685fa74_op_call(ErrorContext* context, FixedString* message);
int atexit_f(void (*cleanup)());
void QEmptyString_2_destroy_empty();

FixedString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_23(FixedString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.entry == DAT_1458d4170.entry)
        lambda_9685fa74_op_call(context, &message);
    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142786030

// @f4 0x1427860a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_99f4dfdd75424bf5d4cf3af2f896c126> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427860b0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_1427860b0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage_1427860b0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_1427860b0

// @f4 0x142786200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aa90b4a2ed4bb178d0cb7ef422babf77> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786210 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_aa90b4a2_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_24(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_aa90b4a2_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142786210

// @f4 0x142786330
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b223b0b06990ca72d0f0d072b1d5d19a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786340 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142786340 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array insert position must be an integer")
void CachedErrorMessage_142786340::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        BSScript_FormatError((*source)->translator, "Array insert position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142786340

// @f4 0x1427863e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b27aa35e62aed7fdf548ae3121233188> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427863f0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_b27aa35e_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_25(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_b27aa35e_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427863f0

// @f4 0x142786460
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b32fc1eceb5384f98388d8230715e120> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786470 {
struct StringEntry;
struct ErrorFormatter;

struct ScriptString
{
    StringEntry* entry;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    ScriptString message;

    ScriptString* Internal_CachedErrorMessageImpl_GetErrorMsg_26(ScriptString* output);
};

extern ScriptString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void BSFixedString_ctor_3(ScriptString* string, const char* text);
void BSFixedString_op_shift_left(ScriptString* string, const char* text);
ScriptString* BSFixedString_op_assign(ScriptString* output, const ScriptString* source);
void BSScript_FormatError(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int atexit_f(void (*callback)());
void QEmptyString_2_destroy_empty();

ScriptString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_26(ScriptString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.entry == DAT_1458d4170.entry)
    {
        char buffer[1024];
        BSScript_FormatError((*context)->formatter, "Array start index must be an integer", 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }
    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142786470

// @f4 0x142786670
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be5583c8170254d249223e895b42877f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786680 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_be5583c8_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_27(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_be5583c8_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142786680

// @f4 0x1427866f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c27e0645b30443d4ea5952b73f0bf516> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786700 {
struct StringEntry;
struct ErrorFormatter;

struct ScriptString
{
    StringEntry* entry;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    ScriptString message;

    ScriptString* Internal_CachedErrorMessageImpl_GetErrorMsg_28(ScriptString* output);
};

extern ScriptString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void BSFixedString_ctor_3(ScriptString* string, const char* text);
void BSFixedString_op_shift_left(ScriptString* string, const char* text);
ScriptString* BSFixedString_op_assign(ScriptString* output, const ScriptString* source);
void BSScript_FormatError(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int atexit_f(void (*callback)());
void QEmptyString_2_destroy_empty();

ScriptString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_28(ScriptString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.entry == DAT_1458d4170.entry)
    {
        char buffer[1024];
        BSScript_FormatError((*context)->formatter, "Type of element to find doesn't match array element type", 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }
    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142786700

// @f4 0x1427867a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c78f3e46052c1effbaed723d3a0a4245> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427867b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_c78f3e46_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_29(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_c78f3e46_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427867b0

// @f4 0x142786820
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c940b58bab0630feeb6feb9d3751fdff> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786830 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_1430804f8;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_30(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_1430804f8, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142786830

// @f4 0x142786ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dc3cd416a2837e453f35a6b8fbc48ea4> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786af0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_dc3cd416_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_31(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_dc3cd416_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142786af0

// @f4 0x142786b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de09c78a4229023cf45e56cac56fa01c> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786b70 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080798;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_32(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_143080798, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142786b70

// @f4 0x142786c10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786c20 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_df72233b_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_33(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_df72233b_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142786c20

// @f4 0x142786df0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e6f311dd80387ab27f02d6370d74f0fe> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786e00 {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    void** provider;        // +0x08
    BSFixedString message;  // +0x10
};

// The "array element index must be an integer" text.  src: string in the executable
extern "C" char DAT_142c4bb83[];

// The format text handed to the formatter.  src: string in the executable
extern "C" char DAT_1430803e0[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* DAT_1458d4170;
extern "C" int DAT_1458d4178;

// The runtime's exit-handler table.  src: CRT
extern "C" char QEmptyString_2_destroy_empty_2[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void BSFixedString_ctor_3(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int atexit_f(void* table);

// Formats the detailed message for the offending element.  src: reasoned name
extern "C" void BSScript_FormatError(void* owner, const char* format, int argument, char* buffer, uint32_t size);

// Assigns text to an interned string.  src: reasoned name
extern "C" void BSFixedString_op_shift_left(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void BSFixedString_op_assign(void* dest, const void* source);

// Builds the "array element index must be an integer" diagnostic and hands the
// caller the message.  src: reasoned name
void Internal_CachedErrorMessageImpl_GetErrorMsg_34(ErrorContext* self, BSFixedString* out)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }

    if (self->message.data == DAT_1458d4170)
    {
        char buffer[0x400];
        BSScript_FormatError(*reinterpret_cast<void**>(static_cast<char*>(*self->provider) + 0x10),
                      DAT_1430803e0, 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&self->message, buffer);
    }

    BSFixedString_op_assign(out, &self->message);
}
}   // namespace f4m_142786e00

// @f4 0x142786ea0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e70861b18baf45189c3e68218d25319f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786eb0 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_1430808a8;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds the cached error text on first use and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_35(CachedErrorMessage* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_1430808a8, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_142786eb0

// @f4 0x1427870b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427870c0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f096702f_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_36(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f096702f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427870c0

// @f4 0x142787290
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fffb0ebd51131490b2c1433b88f00147> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427872a0 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_1430808a8;
void BSFixedString_ctor_3(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_37(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        BSScript_FormatError(cached->holder->context->sink, &DAT_1430808a8, 2, buffer, 1024);
        BSFixedString_op_shift_left(&cached->message, buffer);
    }
    return BSFixedString_op_assign(result, &cached->message);
}
}   // namespace f4m_1427872a0

// @f4 0x1427873e0
// BSScript::Array::InsertElement   bsscriptarray.h:86
namespace f4m_1427873f0 {
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

namespace BSScript
{
    class ObjectTypeInfo;

    struct TypeInfo
    {
        union
        {
            int eRawType;
            ObjectTypeInfo* pComplexTypeInfo;
        } uData;

        TypeInfo() throw() { uData.pComplexTypeInfo = 0; uData.eRawType = 0; }
    };

    class Variable
    {
    public:
        Variable() throw() : uiValue(0) {}
        Variable(Variable&& aRhs) throw() : uiValue(0)
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uiValue, uiValue);
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    class BSIntrusiveRefCounted
    {
    public:
        volatile long uiRefCount;
    };

    class Array : public BSIntrusiveRefCounted
    {
    public:
        void InsertElement(unsigned int auiPos, Variable&& arNewValue);

        struct VariableArray
        {
            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;

            bool InsertUninitialized(uint32_t index) throw()
            {
                uint32_t cap = allocator.capacity;
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
                return BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, cap, index, sizeof(Variable));
            }
        };

        TypeInfo ElementType;               // 0x08
        BSSpinLock ElementsLock;            // 0x10
        VariableArray ElementsA;            // 0x18
    };
}

// src: PC_PDB_2019 0x1427873f0
void BSScript::Array::InsertElement(unsigned int auiPos, Variable&& arNewValue)
{
    if (ElementsA.InsertUninitialized(auiPos))
    {
        Variable* slot = static_cast<Variable*>(ElementsA.allocator.data) + auiPos;
        if (slot)
        {
            new (slot) Variable(std::move(arNewValue));
        }
    }
}
}   // namespace f4m_1427873f0

// @f4 0x142787470
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_142787480 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_142787480

// @f4 0x1427874d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1427874e0 {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_VariableArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427874e0

// @f4 0x142787570
// BSScript::Stack::QReturnValue   bsscriptstack.h:341
namespace f4m_142787580 {
struct Value_142787580 {
    uint32_t type;   // 00
    char pad04[4];
    void* data;      // 08
};
struct Object_142787580 {
    char pad00[0x70];
    char member[1];  // 70
};
void BSScript_Variable_Assign(Value_142787580* value, void* member);

// Builds the value from the member at +0x70.
Value_142787580* BSScript_Stack_QReturnValue(Object_142787580* object, Value_142787580* value)
{
    *reinterpret_cast<uint64_t*>(value) = 0;
    value->type = 0;
    value->data = 0;
    BSScript_Variable_Assign(value, object->member);
    return value;
}
}   // namespace f4m_142787580

// @f4 0x1427875a0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1427875b0 {
// One script value: its type (a raw type id or a pointer to a complex type) and the raw value.  src: PDB 1.10.155
namespace BSScript
{
	struct Variable
	{
		struct TypeInfo
		{
			void* uData; // union of a raw type enum and a complex type pointer
		};

		TypeInfo VarType;
		uint64_t uiValue;
	};
}

// The engine's dynamic array of script values: the heap block first, then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* pBuffer() { return static_cast<T*>(data); }
};

// Releases one script value's contents.  src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* value);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_Remove(BSTArray<BSScript::Variable, BSTArrayHeapAllocator>* array, unsigned int aiIndex, unsigned int aiHowMany)
{
	unsigned int iSize = array->size;
	if (aiHowMany == iSize) {
		BSScript::Variable* pBuffer = array->pBuffer();
		if (pBuffer != nullptr) {
			if (iSize != 0) {
				for (__int64 i = iSize; i != 0; --i)
					BSScript_Variable_Cleanup(pBuffer++);
			}
			array->size = 0;
		}
	} else {
		BSScript::Variable* pBuffer = array->pBuffer() + aiIndex;
		if (aiHowMany != 0) {
			for (__int64 j = aiHowMany; j != 0; --j)
				BSScript_Variable_Cleanup(pBuffer++);
		}
		array->MoveItems(array->pBuffer(), aiIndex, aiIndex + aiHowMany, array->size - aiIndex - aiHowMany, sizeof(BSScript::Variable));
		array->size -= aiHowMany;
	}
}
}   // namespace f4m_1427875b0

// @f4 0x142787670
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_142787680 {
struct Entry_142787680 {
    char data[0x10];
};
struct Array_142787680 {
    Entry_142787680* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};
void BSScript_Variable_Cleanup(Entry_142787680* entry);

// Destroys the last entry and drops it.
void BSTArray_RemoveLast(Array_142787680* array)
{
    BSScript_Variable_Cleanup(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace f4m_142787680

// @f4 0x1427876a0
// BSScript::Array::RemoveLastElement   bsscriptarray.h:95
namespace f4m_1427876b0 {
struct ScriptValue {
    uint64_t type;
    uint64_t payload;
};

void BSScript_Variable_Cleanup(ScriptValue*);

struct ScriptValueStack {
    uint64_t stackState[3];
    ScriptValue* values;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t size;

    void BSScript_Array_RemoveLastElement();
};

void ScriptValueStack::BSScript_Array_RemoveLastElement()
{
    BSScript_Variable_Cleanup(&values[size - 1]);
    --size;
}
}   // namespace f4m_1427876b0

// @f4 0x1427876d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1427876e0 {
struct BSScript_Variable;  // BSScript::Variable
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427876e0

// @f4 0x142787800
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787810 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081648;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_143081648;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_142787810

// @f4 0x142787890
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1427878a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081608;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143081608;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1427878a0

// @f4 0x142787920
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787930 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081548;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081548;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142787930

// @f4 0x1427879a0
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_1427879b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430816c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430816c8), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(where);
}
}   // namespace f4m_1427879b0

// @f4 0x142787a10
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787a20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430815c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430815c8), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(where);
}
}   // namespace f4m_142787a20

// @f4 0x142787a80
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787a90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081688;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081688;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142787a90

// @f4 0x142787b00
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787b10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081588;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081588), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(where);
}
}   // namespace f4m_142787b10

// @f4 0x142787b70
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787b80 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081708;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081708), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(where);
}
}   // namespace f4m_142787b80

// @f4 0x142787be0
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787bf0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_14bc8f35...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda14bc8f35FuncImpl
{
    virtual Lambda14bc8f35FuncImpl* _Copy(void* where) = 0;
    virtual Lambda14bc8f35FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda14bc8f35FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda14bc8f35FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787bf0

// @f4 0x142787c40
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787c50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_16114c1d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda16114c1dFuncImpl
{
    virtual Lambda16114c1dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda16114c1dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda16114c1dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda16114c1dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787c50

// @f4 0x142787ca0
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787cb0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4651b87c...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4651b87cFuncImpl
{
    virtual Lambda4651b87cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda4651b87cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4651b87cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4651b87cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787cb0

// @f4 0x142787d00
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787d10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435FuncImpl
{
    virtual Lambda76127435FuncImpl* _Copy(void* where) = 0;
    virtual Lambda76127435FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda76127435FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda76127435FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787d10

// @f4 0x142787d60
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787d70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbeaFuncImpl
{
    virtual Lambdaa448cbeaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa448cbeaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa448cbeaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa448cbeaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787d70

// @f4 0x142787dc0
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787dd0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b39e6330...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab39e6330FuncImpl
{
    virtual Lambdab39e6330FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab39e6330FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab39e6330FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab39e6330FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787dd0

// @f4 0x142787e20
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787e30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031eFuncImpl
{
    virtual Lambdac295031eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac295031eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac295031eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac295031eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787e30

// @f4 0x142787e80
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787e90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfdFuncImpl
{
    virtual Lambdad2f89bfdFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad2f89bfdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad2f89bfdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad2f89bfdFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787e90

// @f4 0x142787ee0
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_14bc8f35_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_14bc8f35_op_call(&apArg1->m8);
}
}   // namespace f4m_142787ef0

// @f4 0x142787ef0
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787f00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_16114c1d_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_16114c1d_op_call(&apArg1->m8);
}
}   // namespace f4m_142787f00

// @f4 0x142787f00
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787f10 {
// src: reasoned (the captured form)
struct Form_142787f10
{
    uint64_t unk00;
    uint32_t formID; // 0x08
};

int32_t BSScript_TypeInfo_GetRawType(Form_142787f10* form);                                            // the form's kind
void    Internal_CodeTasklet_GetArrayElement(void* vm, void* variable, uint32_t formID, void** result);       // binds the variable

// src: reasoned (the lambda object of a std::function: captures at 0x08 and 0x10)
struct BindLambda_142787f10
{
    void* std_Func_impl_Do_call_3(void* variable);

    void*           vtable;
    Form_142787f10* form; // 0x08
    void*           vm;   // 0x10
};

// The std::function call: binds the variable to the captured form (id 0 unless the form is of kind 3).
void* BindLambda_142787f10::std_Func_impl_Do_call_3(void* variable)
{
    Form_142787f10* f = form;
    uint32_t formID = BSScript_TypeInfo_GetRawType(f) == 3 ? f->formID : 0;
    void* result = NULL;
    Internal_CodeTasklet_GetArrayElement(vm, variable, formID, &result);
    return result;
}
}   // namespace f4m_142787f10

// @f4 0x142787f60
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787f70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_76127435_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_76127435_op_call(&apArg1->m8);
}
}   // namespace f4m_142787f70

// @f4 0x142787f70
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142787f80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_a448cbea_op_call(void*);

void std_Func_impl_Do_call_5(Object* apArg1)
{
    lambda_a448cbea_op_call(&apArg1->m8);
}
}   // namespace f4m_142787f80

// @f4 0x142787f80
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142787f90 {
// An interned engine string: just the pointer to its shared block.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString() throw();

private:
    void* m_data;
};

// Builds the default (empty) string.  src: traced callee
extern "C" void* BSFixedString_ctor(BSFixedString* string);

// Assigns the string stored in a tagged source record.  src: traced callee
extern "C" void ByteCode_Argument_GetStringLiteral(void* source, BSFixedString* string);

// Looks the name up in the owner's table and returns the record.  src: traced callee
extern "C" void Internal_CodeTasklet_GetStructVariable(void* table, void* key, BSFixedString* name, void** result);

// The object that owns the name source and the lookup table.  src: reasoned name
struct NameOwner {
    char pad00[8];
    void* source;   // +0x08
    void* table;    // +0x10
};

// Resolves a key to the record stored under its name.  src: reasoned name
void* std_Func_impl_Do_call_6(NameOwner* self, void* key)
{
    void* result;
    {
        BSFixedString name;
        BSFixedString_ctor(&name);

        ByteCode_Argument_GetStringLiteral(self->source, &name);

        result = NULL;
        Internal_CodeTasklet_GetStructVariable(self->table, key, &name, &result);
    }

    return result;
}
}   // namespace f4m_142787f90

// @f4 0x142787ff0
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788000 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c295031e_op_call(void*);

void std_Func_impl_Do_call_7(Object* apArg1)
{
    lambda_c295031e_op_call(&apArg1->m8);
}
}   // namespace f4m_142788000

// @f4 0x142788000
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788010 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_d2f89bfd_op_call(void*);

void std_Func_impl_Do_call_8(Object* apArg1)
{
    lambda_d2f89bfd_op_call(&apArg1->m8);
}
}   // namespace f4m_142788010

// @f4 0x142788010
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:515
namespace f4m_142788020 {
class NiRefObject {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::IsNull()
{
    return reference == 0;
}
}   // namespace f4m_142788020

// @f4 0x142788020
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:515
namespace f4m_142788030 {
class NiRefObject {
public:
    bool std_Func_class_Empty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty()
{
    return reference == 0;
}
}   // namespace f4m_142788030

// @f4 0x142788030
// std::_Callable_base<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>::_Get   xrefwrap:326
namespace f4m_142788040 {
// Returns its argument unchanged.
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_142788040

// @f4 0x142788040
// std::_Callable_base<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>::_Get   xrefwrap:321
namespace f4m_142788050 {
// Returns its argument unchanged.
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_142788050

// @f4 0x142788050
// std::_Callable_base<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>::_Get   xrefwrap:326
namespace f4m_142788060 {
// Returns its argument unchanged.
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_142788060

// @f4 0x142788060
// std::_Callable_base<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>::_Get   xrefwrap:321
namespace f4m_142788070 {
// Returns its argument unchanged.
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_142788070

// @f4 0x142788070
// std::_Callable_base<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>::_Get   xrefwrap:326
namespace f4m_142788080 {
// Returns its argument unchanged.
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_142788080

// @f4 0x142788080
// std::_Callable_base<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>::_Get   xrefwrap:321
namespace f4m_142788090 {
// Returns its argument unchanged.
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_142788090

// @f4 0x142788090
// std::_Callable_base<<lambda_76127435f1e52d9569cb10294889d615>,0>::_Get   xrefwrap:326
namespace f4m_1427880a0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_1427880a0

// @f4 0x1427880a0
// std::_Callable_base<<lambda_76127435f1e52d9569cb10294889d615>,0>::_Get   xrefwrap:321
namespace f4m_1427880b0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_1427880b0

// @f4 0x1427880b0
// std::_Callable_base<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>::_Get   xrefwrap:326
namespace f4m_1427880c0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_1427880c0

// @f4 0x1427880c0
// std::_Callable_base<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>::_Get   xrefwrap:321
namespace f4m_1427880d0 {
// std_Callable_base_Get_10: hands its argument back unchanged.
void* std_Callable_base_Get_10(void* self)
{
    return self;
}
}   // namespace f4m_1427880d0

// @f4 0x1427880d0
// std::_Callable_base<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>::_Get   xrefwrap:326
namespace f4m_1427880e0 {
void* std_Callable_base_Get_11(void* self) {
    return self;
}
}   // namespace f4m_1427880e0

// @f4 0x1427880e0
// std::_Callable_base<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>::_Get   xrefwrap:321
namespace f4m_1427880f0 {
void* std_Callable_base_Get_12(void* self) {
    return self;
}
}   // namespace f4m_1427880f0

// @f4 0x1427880f0
// std::_Callable_base<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>::_Get   xrefwrap:326
namespace f4m_142788100 {
void* std_Callable_base_Get_13(void* self) {
    return self;
}
}   // namespace f4m_142788100

// @f4 0x142788100
// std::_Callable_base<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>::_Get   xrefwrap:321
namespace f4m_142788110 {
void* std_Callable_base_Get_14(void* self) {
    return self;
}
}   // namespace f4m_142788110

// @f4 0x142788110
// std::_Callable_base<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>::_Get   xrefwrap:326
namespace f4m_142788120 {
void* std_Callable_base_Get_15(void* self) {
    return self;
}
}   // namespace f4m_142788120

// @f4 0x142788120
// std::_Callable_base<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>::_Get   xrefwrap:321
namespace f4m_142788130 {
void* std_Callable_base_Get_16(void* self) {
    return self;
}
}   // namespace f4m_142788130

// @f4 0x142788130
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788140 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788140

// @f4 0x142788140
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788150

// @f4 0x142788150
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788160 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788160

// @f4 0x142788160
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788170

// @f4 0x142788170
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788180

// @f4 0x142788180
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788190 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788190

// @f4 0x142788190
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_1427881a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427881a0

// @f4 0x1427881a0
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_1427881b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427881b0

// @f4 0x1427881b0
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1427881c0 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_1427881c0

// @f4 0x1427881c0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1427881d0 {
class NiPointer {
public:
    bool std_Func_class_Local_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_2()
{
    return pointer == this;
}
}   // namespace f4m_1427881d0

// @f4 0x1427881d0
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1427881e0 {
class NiPointer {
public:
    bool std_Func_class_Local_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_3()
{
    return pointer == this;
}
}   // namespace f4m_1427881e0

// @f4 0x1427881e0
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_1427881f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081648;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_143081648;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_1427881f0

// @f4 0x142788270
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788280 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081608;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143081608;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_142788280

// @f4 0x142788300
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788310 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081548;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081548;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142788310

// @f4 0x142788380
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788390 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430816c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430816c8), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(where);
}
}   // namespace f4m_142788390

// @f4 0x1427883f0
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788400 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430815c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430815c8), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(where);
}
}   // namespace f4m_142788400

// @f4 0x142788460
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788470 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081688;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081688;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142788470

// @f4 0x1427884e0
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_1427884f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081588;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081588), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(where);
}
}   // namespace f4m_1427884f0

// @f4 0x142788550
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788560 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081708;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081708), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(where);
}
}   // namespace f4m_142788560

// @f4 0x142788610
// std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788620 {
// src: reasoned name

extern unsigned char DAT_1438c03a0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438c03a0;
}
}   // namespace f4m_142788620

// @f4 0x142788620
// std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788630 {
// src: reasoned name

extern unsigned char DAT_1438c0360[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438c0360;
}
}   // namespace f4m_142788630

// @f4 0x142788630
// std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788640 {
// src: reasoned name

extern unsigned char DAT_1438c02a0[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438c02a0;
}
}   // namespace f4m_142788640

// @f4 0x142788640
// std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788650 {
// src: RTTI - virtual slot 3 of std::_Func_impl, the _Target_type() accessor:
// it returns the type_info of the stored closure type, which is data.
extern "C" char DAT_1438c0420;

void* std_Func_impl_Target_type_4()
{
    return &DAT_1438c0420;
}
}   // namespace f4m_142788650

// @f4 0x142788650
// std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788660 {
// src: reasoned name

extern unsigned char DAT_1438c0320[];

void* std_Func_impl_Target_type_5()
{
    return DAT_1438c0320;
}
}   // namespace f4m_142788660

// @f4 0x142788660
// std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:239
namespace f4m_142788670 {
// src: reasoned name

extern unsigned char DAT_1438c03e0[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1438c03e0;
}
}   // namespace f4m_142788670

// @f4 0x142788670
// std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788680 {
// src: reasoned name

extern unsigned char DAT_1438c02e0[];

void* std_Func_impl_Target_type_7()
{
    return DAT_1438c02e0;
}
}   // namespace f4m_142788680

// @f4 0x142788680
// std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   functional:239
namespace f4m_142788690 {
// src: reasoned name

extern unsigned char DAT_1438c0460[];

void* std_Func_impl_Target_type_8()
{
    return DAT_1438c0460;
}
}   // namespace f4m_142788690

// @f4 0x142788690
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_1427886a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427886a0

// @f4 0x1427886c0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_1427886d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427886d0

// @f4 0x1427886f0
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_142788700 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142788700

// @f4 0x142788720
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Ni   bstscrapstlallocator.h:105
namespace f4m_142788730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142788730

// @f4 0x142788770
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Ni   bstscrapstlallocator.h:105
namespace f4m_142788780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142788780

// @f4 0x1427887c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Ni   bstscrapstlallocator.h:105
namespace f4m_1427887d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1427887d0

// @f4 0x142788810
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:105
namespace f4m_142788820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142788820

// @f4 0x142788860
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:105
namespace f4m_142788870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142788870

// @f4 0x1427888b0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Ni   bstscrapstlallocator.h:105
namespace f4m_1427888c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1427888c0

// @f4 0x142788900
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:105
namespace f4m_142788910 {
struct MemoryManager;
struct ScrapHeap;
struct ScratchAllocator;
struct Entry
{
    void* key;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_7(ScratchAllocator*, size_t count)
{
    size_t bytes = count * sizeof(Entry);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), bytes, __alignof(Entry));
}
}   // namespace f4m_142788910

// @f4 0x142788950
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:105
namespace f4m_142788960 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142788960

// @f4 0x1427889a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_14bc8f35ebd88d5bb2deba19bd34df54>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Ni   bstscrapstlallocator.h:114
namespace f4m_1427889b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1427889b0

// @f4 0x1427889f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_16114c1d7b79d596669e1fd2b8827eef>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Ni   bstscrapstlallocator.h:114
namespace f4m_142788a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788a00

// @f4 0x142788a40
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Ni   bstscrapstlallocator.h:114
namespace f4m_142788a50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_3(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788a50

// @f4 0x142788a90
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_76127435f1e52d9569cb10294889d615>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:114
namespace f4m_142788aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_4(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788aa0

// @f4 0x142788ae0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_a448cbea5ffdafd16e8859655e50e0dd>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:114
namespace f4m_142788af0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_5(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788af0

// @f4 0x142788b30
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b39e63306dfe21c8d851a1aba608fa50>,0>,BSTThreadScrapSTLAllocator<void>,BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Ni   bstscrapstlallocator.h:114
namespace f4m_142788b40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_6(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788b40

// @f4 0x142788b80
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c295031e45e4f267597ff5b253b39cd7>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:114
namespace f4m_142788b90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_7(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788b90

// @f4 0x142788bd0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_d2f89bfdd29a4ce6fb98ac28cd2146fe>,0>,BSTThreadScrapSTLAllocator<void>,void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std:   bstscrapstlallocator.h:114
namespace f4m_142788be0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_8(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142788be0

// @f4 0x142b48fe0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b48ff0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b48ff0

// @f4 0x142b49010
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b49020 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b49020

// @f4 0x142b49040
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b49050 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_3(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b49050

// @f4 0x142b49070
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b49080 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b49080

// @f4 0x142b490a0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b490b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b490b0

// @f4 0x142c07b00
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07b10

// @f4 0x142c07b10
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07b20

// @f4 0x142c07b20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07b30

// @f4 0x142c07b30
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07b40

// @f4 0x142c07b40
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07b50
