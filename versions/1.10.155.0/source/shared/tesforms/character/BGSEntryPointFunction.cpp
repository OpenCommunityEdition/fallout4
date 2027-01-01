#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140561340
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140561350 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140561350

// @f4 0x140561390
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405613a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405613a0

// @f4 0x1405613e0
// BGSEntryPointFunction::ExecuteFunction   bgsentrypointfunction.cpp:124
namespace f4m_1405613f0 {
// Dispatches to the handler registered for the given index in a table of 24-byte entries, when there is one.
// src: reasoned name unknown; kept as the placeholder.

typedef void (*Handler1405613f0)(void* target, uint32_t value, bool flag, void* first, void* second);

struct HandlerEntry1405613f0 {
    Handler1405613f0 handler;
    void* unk08;
    void* unk10;
};

extern HandlerEntry1405613f0 DAT_143713430[];

void BGSEntryPointFunction_ExecuteFunction(int32_t index, void* target, uint32_t value, bool flag, void* first, void* second)
{
    Handler1405613f0 handler = DAT_143713430[index].handler;
    if (handler)
        handler(target, value, flag, first, second);
}
}   // namespace f4m_1405613f0

// @f4 0x140561440
// BGSEntryPointFunction::CheckFunctionArguments   bgsentrypointfunction.cpp:167
namespace f4m_140561450 {
struct InputArgument;

class ValidationRule
{
public:
    virtual ~ValidationRule();
    virtual uint32_t Category() const;
};

extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[];

bool BGSEntryPointFunction_CheckFunctionArguments(int32_t operation, uint8_t category, const void* context, int32_t expectedOperation,
                   uint8_t count, InputArgument* const* arguments, const ValidationRule* rule)
{
    if (operation != expectedOperation)
        return false;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[operation] != count)
        return false;

    for (uint32_t index = 0; index < count; ++index) {
        if (!*arguments)
            return false;
        ++arguments;
    }

    if (rule && rule->Category() != category)
        return false;
    return true;
}
}   // namespace f4m_140561450

// @f4 0x1405614b0
// BGSEntryPointFunction::SetValueFunction   bgsentrypointfunction.cpp:203
namespace f4m_1405614c0 {
class ArgumentHandler {
public:
    virtual void Unk00();
    virtual int32_t GetType();

    uint8_t unk08[0x10];
    uint32_t value;
};

extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
void SendPerkEntryRun_f(ArgumentHandler* handler, void* unused, void* vm);

// Native callback: stores the handler's value into the first argument when all arguments are present.
void BGSEntryPointFunction_SetValueFunction(void* vm, uint32_t stackId, uint8_t argumentCount, void** arguments, ArgumentHandler* handler) {
    if (stackId) {
        return;
    }
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != argumentCount) {
        return;
    }
    for (uint32_t i = 0; i < argumentCount; ++i) {
        if (!arguments[i]) {
            return;
        }
    }
    if (handler && handler->GetType() != 1) {
        return;
    }
    *static_cast<uint32_t*>(arguments[0]) = handler->value;
    SendPerkEntryRun_f(handler, 0, vm);
}
}   // namespace f4m_1405614c0

// @f4 0x140561540
// BGSEntryPointFunction::AddValueFunction   bgsentrypointfunction.cpp:221
namespace f4m_140561550 {
extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

struct Obj_140561550
{
    virtual void v0();
    virtual int GetState();
    char pad[0x10];
    float amount;
};

void SendPerkEntryRun_f(Obj_140561550* obj, uint32_t a, void* b);

void BGSEntryPointFunction_AddValueFunction(void* self, uint32_t a, uint8_t count, float** args, Obj_140561550* obj)
{
    if (a != 0)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != count)
        return;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (!args[i])
            return;
    }
    if (obj && obj->GetState() != 1)
        return;
    **args += obj->amount;
    SendPerkEntryRun_f(obj, 0, self);
}
}   // namespace f4m_140561550

// @f4 0x1405615e0
// BGSEntryPointFunction::MultiplyValueFunction   bgsentrypointfunction.cpp:239
namespace f4m_1405615f0 {
extern "C" uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
extern "C" void SendPerkEntryRun_f(void* self, uint32_t a, void* b);

struct Cls_1405615f0 {
    uint8_t unk00[0x18];
    float unk18;
};

extern "C" void BGSEntryPointFunction_MultiplyValueFunction(void* self, uint32_t count, uint8_t flag, void** items, void* arg5)
{
    if (count != 0) {
        return;
    }
    uint32_t r8d = flag;
    void** r9 = items;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != r8d) {
        return;
    }
    if (r8d != 0) {
        void** rax = r9;
        uint32_t edx = count;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++edx;
            ++rax;
        } while (edx < r8d);
    }
    Cls_1405615f0* rbx = static_cast<Cls_1405615f0*>(arg5);
    if (rbx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[1])(rbx);
        if (r != 1) {
            return;
        }
    }
    float* rax2 = *reinterpret_cast<float**>(r9);
    float xmm0 = rbx->unk18;
    xmm0 = xmm0 * *rax2;
    *rax2 = xmm0;
    SendPerkEntryRun_f(rbx, 0, self);
}
}   // namespace f4m_1405615f0

// @f4 0x140561680
// BGSEntryPointFunction::AddRangeToValueFunction   bgsentrypointfunction.cpp:257
namespace f4m_140561690 {
extern int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

float BSRandom_Float(float left, float right);
void SendPerkEntryRun_f(void* object, int unused, void* context);

struct SourceObject_140561690 {
    virtual void unk00();
    virtual int unk08();
    uint64_t field08;              
    uint64_t unk10;              
    float unk18;                 
    float unk1c;                 
};

void BGSEntryPointFunction_AddRangeToValueFunction(void* context, int flag, uint8_t count, float** values, SourceObject_140561690* source)
{
    if (flag)
        return;

    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != count)
        return;

    for (uint32_t index = 0; index < count; ++index) {
        if (values[index] == 0)
            return;
    }

    if (source != 0) {
        if (source->unk08() != 2)
            return;
    }

    float* target = values[0];
    float sum = BSRandom_Float(source->unk18, source->unk1c) + *target;
    *target = sum;
    SendPerkEntryRun_f(source, 0, context);
}
}   // namespace f4m_140561690

// @f4 0x140561720
// BGSEntryPointFunction::AddActorValueMultFunction   bgsentrypointfunction.cpp:276
namespace f4m_140561730 {
extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

struct TargetObj;
struct ActorValueInfo;

class ActorValueOwner
{
public:
    virtual void v0();
    virtual float GetValue(const ActorValueInfo* akInfo) const;
};

class TESObjectREFR
{
public:
    virtual void v0();
    char pad8[0x10];
    char pad18[2];
    uint8_t formType;       // 0x1a
    char pad1b[0x3d];
    ActorValueOwner actorValueOwner;   // 0x58
};

struct Holder
{
    virtual void v0();
    virtual int GetType();
    char pad[0x10];
    ActorValueInfo* pActorValue;    // 0x18
    float fMult;                    // 0x20
    void Run(TargetObj* a, TargetObj* b);
};

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE { kNone = 0 };
    static void AddActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561730
void BGSEntryPointFunction::AddActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != 0)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }
    Holder* h = (Holder*)apData;
    if (h && h->GetType() != 8)
        return;
    float* pValue = (float*)apFunctionArgument[0];
    TESObjectREFR* actor = 0;
    if (apPerkOwner && apPerkOwner->formType == 0x41)
        actor = apPerkOwner;
    float mult = h->fMult;
    ActorValueInfo* av = h->pActorValue;
    if (actor && av)
    {
        *pValue += actor->actorValueOwner.GetValue(av) * mult;
        h->Run(0, (TargetObj*)apPerkOwner);
    }
}
}   // namespace f4m_140561730

// @f4 0x140561810
// BGSEntryPointFunction::SetToActorValueMultFunction   bgsentrypointfunction.cpp:351
namespace f4m_140561820 {
extern "C" {
    extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
    void SendPerkEntryRun_f(void* refObj, void* firstRef, void* secondRef);
}

// Stand-in interfaces: the second virtual slot is the one the engine calls here.
struct IScaleQuery {
    virtual float slot0() { return 0.0f; }
    virtual float slot1(void* guard) { return 0.0f; }
};

struct IStateQuery {
    virtual int slot0() = 0;
    virtual int slot1() = 0;
};

// Object reached through rcx: a flag byte and a nested interface at +0x58.
struct SourceObj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t kind1A;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    IScaleQuery scalePart;
};

// Object passed as the fifth (stack) argument: vtable, guard pointer, scale.
struct ContextObj : IStateQuery {
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    void* guard18;
    float scale20;
};

// src: staging f4blk_140560000_o2 / engine call structure
void BGSEntryPointFunction_SetToActorValueMultFunction(SourceObj* source, uint32_t skip, uint8_t countByte, void** slots, ContextObj* context)
{
    if (skip != 0)
        return;

    const uint32_t count = countByte;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != count)
        return;

    uint32_t i = 0;
    if (count != 0)
    {
        void** cursor = slots;
        do
        {
            if (*cursor == nullptr)
                return;
            ++i;
            ++cursor;
        } while (i < count);
    }

    if (context != nullptr && context->slot1() != 8)
        return;

    void* first = *slots;

    SourceObj* matched = nullptr;
    if (source != nullptr && source->kind1A == 0x41)
        matched = source;

    const float scale = context->scale20;
    void* guard = context->guard18;

    if (matched != nullptr && guard != nullptr)
    {
        const float value = matched->scalePart.slot1(guard) * scale;
        *static_cast<float*>(first) = value;
        SendPerkEntryRun_f(context, nullptr, source);
    }
}
}   // namespace f4m_140561820

// @f4 0x140561900
// BGSEntryPointFunction::MultiplyActorValueMultFunction   bgsentrypointfunction.cpp:301
namespace f4m_140561910 {
extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

class ActorValueInfo;

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint32_t uiFormID;
    uint16_t usUnknown18;   // meaning unknown
    uint8_t cFormType;
    uint8_t cUnknown1B;     // meaning unknown
    uint32_t uiUnknown1C;   // meaning unknown
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    uint32_t uiRefCount;
    uint32_t uiUnknown0C;   // meaning unknown
};

class BSTEventSinkA
{
public:
    virtual ~BSTEventSinkA();
};

class BSTEventSinkB
{
public:
    virtual ~BSTEventSinkB();
};

class BSTEventSinkC
{
public:
    virtual ~BSTEventSinkC();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo* apInfo);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkA, public BSTEventSinkB,
    public BSTEventSinkC, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
};

class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();
    virtual uint32_t GetType();   // guess

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    ActorValueInfo* pActorValueInfo;   // guess
    float fMultiplier;                 // guess
};

// `anonymous namespace'::SendPerkEntryRun
void SendPerkEntryRun_f(BGSPerkEntry* apEntry, TESObjectREFR* apTarget, TESObjectREFR* apOwner);

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE
    {
        ENTRY_POINT_FUNCTION_TYPE_INVALID = 0
    };

protected:
    static void MultiplyActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561910
void BGSEntryPointFunction::MultiplyActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != ENTRY_POINT_FUNCTION_TYPE_INVALID)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }

    BGSPerkEntry* pEntry = static_cast<BGSPerkEntry*>(apData);
    if (pEntry && pEntry->GetType() != 8)
        return;

    float* pfValue = static_cast<float*>(apFunctionArgument[0]);
    TESObjectREFR* pActor = 0;
    if (apPerkOwner && apPerkOwner->cFormType == 0x41)
        pActor = apPerkOwner;

    float fMultiplier = pEntry->fMultiplier;
    ActorValueInfo* pInfo = pEntry->pActorValueInfo;
    if (pActor && pInfo)
    {
        *pfValue = pActor->GetValue(pInfo) * fMultiplier * *pfValue;
        SendPerkEntryRun_f(pEntry, 0, apPerkOwner);
    }
}
}   // namespace f4m_140561910

// @f4 0x1405619f0
// BGSEntryPointFunction::MultiplyOnePlusActorValueMultFunction   bgsentrypointfunction.cpp:326
namespace f4m_140561a00 {
struct TargetObj;
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual void Slot0();
    virtual float GetValue(const ActorValueInfo* av) const;
};

class TESObjectREFR
{
public:
    char pad00[0x1a];
    unsigned char formType;                 // 0x1a
    char pad1b[0x58 - 0x1b];
    ActorValueOwner avOwner;                // 0x58
};

struct Holder
{
    virtual void Slot0();
    virtual int GetType();
    char pad08[0x10];
    const ActorValueInfo* pActorValue;      // 0x18
    float fMult;                            // 0x20
    void Run(TargetObj* a, TargetObj* b);
};

extern int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE { TYPE_0 };
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561a00
void BGSEntryPointFunction::MultiplyOnePlusActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != 0)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (unsigned int i = 0; i < acArgumentCount; i++)
    {
        if (!apFunctionArgument[i])
            return;
    }
    Holder* holder = (Holder*)apData;
    if (holder && holder->GetType() != 8)
        return;
    float* pValue = (float*)apFunctionArgument[0];
    TESObjectREFR* actor = 0;
    if (apPerkOwner && apPerkOwner->formType == 0x41)
        actor = apPerkOwner;
    float mult = holder->fMult;
    const ActorValueInfo* av = holder->pActorValue;
    if (actor && av)
    {
        float value = actor->avOwner.GetValue(av);
        *pValue = (value * mult + 1.0f) * *pValue;
        holder->Run(0, (TargetObj*)apPerkOwner);
    }
}
}   // namespace f4m_140561a00

// @f4 0x140561af0
// BGSEntryPointFunction::AbsoluteValueFunction   bgsentrypointfunction.cpp:376
namespace f4m_140561b00 {
extern "C" int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
extern "C" __m128 DAT_142c48f30;

extern "C" void BGSEntryPointFunction_AbsoluteValueFunction(void* self, int mode, uint8_t count, void** items, void* obj)
{
    if (mode != 0) {
        return;
    }
    uint32_t n = count;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != static_cast<int>(n)) {
        return;
    }
    uint32_t i = 0;
    if (count != 0) {
        void** p = items;
        do {
            if (*p == nullptr) {
                return;
            }
            ++i;
            ++p;
        } while (i < n);
    }
    if (obj != nullptr) {
        void** vt = *static_cast<void***>(obj);
        typedef int (*Fn)(void*);
        if (reinterpret_cast<Fn>(vt[1])(obj) != 0) {
            return;
        }
    }
    float* f = static_cast<float*>(items[0]);
    __m128 v = _mm_load_ss(f);
    v = _mm_and_ps(v, DAT_142c48f30);
    _mm_store_ss(f, v);
}
}   // namespace f4m_140561b00

// @f4 0x140561b60
// BGSEntryPointFunction::NegativeAbsoluteValueFunction   bgsentrypointfunction.cpp:390
namespace f4m_140561b70 {
extern "C" int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
extern "C" __m128 DAT_142c48f30;
extern "C" __m128 DAT_142c49190;

extern "C" void BGSEntryPointFunction_NegativeAbsoluteValueFunction(int a1, int a2, uint8_t a3, void** a4, void* a5)
{
    if (a2 != 0) {
        return;
    }
    uint32_t edx = a3;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != (int)edx) {
        return;
    }
    uint32_t ecx = 0;
    if (a3 != 0) {
        void** rax = a4;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++ecx;
            ++rax;
        } while (ecx < edx);
    }
    if (a5 != nullptr) {
        void** vtable = *static_cast<void***>(a5);
        int result = reinterpret_cast<int(__fastcall*)(void*)>(vtable[1])(a5);
        if (result != 0) {
            return;
        }
    }
    float* rax = static_cast<float*>(*a4);
    __m128 xmm0 = _mm_load_ss(rax);
    xmm0 = _mm_and_ps(xmm0, DAT_142c48f30);
    xmm0 = _mm_xor_ps(xmm0, DAT_142c49190);
    _mm_store_ss(rax, xmm0);
}
}   // namespace f4m_140561b70

// @f4 0x140561da0
// BGSEntryPointFunction::AddActivateChoiceFunction   bgsentrypointfunction.cpp:491
namespace f4m_140561db0 {
class TESObjectREFR;
class MagicItem;
class TESBoundObject;
class BGSEntryPointFunctionDataActivateChoice;

class BGSEntryPointFunction {
public:
    enum ENTRY_POINT_FUNCTION_TYPE { };
protected:
    static void AddActivateChoiceFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual void UnknownVirtual00();
    virtual int GetType();
    void* pUnknown08;
    uint16_t usUnknown10;
    uint16_t usUnknown12;
    uint32_t uiUnknown14;
    uint64_t uiUnknown18;
    MagicItem* pSpell;
    uint16_t usFlags; // meaning unknown (bit 0 and bit 1 tested below)
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem);
};

extern uint32_t DAT_1437135a8;
class TESObjectREFR {
public:
    void QuickRelease(MagicItem* apSpell, TESObjectREFR* apTarget, TESBoundObject* apObject);
};

extern TESObjectREFR* pPlayer;

void SendPerkEntryRun_f(BGSEntryPointFunctionDataActivateChoice* apData, TESObjectREFR* apTarget, TESObjectREFR* apOwner);

// src: PC_PDB_2019 0x140561db0
void BGSEntryPointFunction::AddActivateChoiceFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != 2 || DAT_1437135a8 != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i) {
        if (!apFunctionArgument[i])
            return;
    }
    BGSEntryPointFunctionDataActivateChoice* pData = (BGSEntryPointFunctionDataActivateChoice*)apData;
    if (pData && pData->GetType() != 4)
        return;
    BSTArray<BGSEntryPointFunctionDataActivateChoice*, BSTSmallArrayHeapAllocator<32> >* pArray = (BSTArray<BGSEntryPointFunctionDataActivateChoice*, BSTSmallArrayHeapAllocator<32> >*)apFunctionArgument[0];
    TESObjectREFR* pTarget = (TESObjectREFR*)apFunctionArgument[1];
    float* pResult = (float*)apFunctionArgument[2];
    BGSEntryPointFunctionDataActivateChoice* pfunctionData = pData;
    if (!pArray || !pData)
        return;
    if (pData->usFlags & 1) {
        SendPerkEntryRun_f(pData, pTarget, apPerkOwner);
        if (pData->pSpell && pTarget)
            pPlayer->QuickRelease(pData->pSpell, pTarget, 0);
    } else {
        pArray->Add(pfunctionData);
    }
    bool bSetResult = (pData->usFlags & 2) != 0;
    if (bSetResult && pResult)
        *pResult = 1.0f;
}
}   // namespace f4m_140561db0

// @f4 0x140561ea0
// BGSEntryPointFunction::SelectSpellFunction   bgsentrypointfunction.cpp:435
namespace f4m_140561eb0 {
extern "C" int DAT_1437135b0;

struct Cls_140561eb0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BGSEntryPointFunction_SelectSpellFunction(void* a1, int a2, uint8_t a3, void** a4, Cls_140561eb0* a5)
{
    if (a2 != 4) {
        return;
    }
    uint32_t edx = a3;
    if (DAT_1437135b0 != static_cast<int>(edx)) {
        return;
    }
    uint32_t ecx = 0;
    if (a3 != 0) {
        void** rax = a4;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++ecx;
            ++rax;
        } while (ecx < edx);
    }
    if (a5 != nullptr) {
        int r = reinterpret_cast<int(*)(Cls_140561eb0*)>((*reinterpret_cast<void***>(a5))[1])(a5);
        if (r != 5) {
            return;
        }
    }
    *static_cast<void**>(*a4) = a5->unk18;
}
}   // namespace f4m_140561eb0

// @f4 0x140561fe0
// BGSEntryPointFunction::SetTextFunction   bgsentrypointfunction.cpp:475
namespace f4m_140561ff0 {
namespace detail {
template <class CharT, bool CaseSensitive>
class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

struct MessageTarget;
void BSStringT_Set(MessageTarget* target, const char* text, uint32_t flags);

extern int32_t DAT_1437135b8;

// A script-visible object carrying a name.
class NamedSource {
public:
    virtual void Unk00();
    virtual int32_t GetKind();

    uint64_t unk08;
    uint64_t unk10;
    detail::BSFixedString<char, true>* nameStart;
};

inline const detail::BSFixedString<char, true>& Name(NamedSource* source) {
    return *reinterpret_cast<const detail::BSFixedString<char, true>*>(reinterpret_cast<char*>(source) + 0x18);
}

// Shows source's name on the first argument for kind-6 events whose arguments are all present.
void BGSEntryPointFunction_SetTextFunction(void* handler, int32_t kind, uint8_t argCount, MessageTarget** args, NamedSource* source) {
    if (kind == 6 && DAT_1437135b8 == argCount) {
        for (uint32_t i = 0; i < argCount; ++i) {
            if (!args[i]) {
                return;
            }
        }
        if (!source || source->GetKind() == 7) {
            MessageTarget* target = args[0];
            BSStringT_Set(target, GetTextAfterLocalizationId_1401b2e10(Name(source)), 0);
        }
    }
}
}   // namespace f4m_140561ff0

// @f4 0x140562060
// BGSEntryPointFunctionData::Load   bgsentrypointfunction.cpp:564
namespace f4m_140562070 {
uint32_t TESFile_GetTESChunk(void* stream);
void TESFile_GetChunkData(void* stream, void* buf, uint32_t size);

struct Rec_140562070
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool Load(void* stream);

    char pad[8];
    uint16_t data;

    bool BGSEntryPointFunctionData_Load(void* stream);
};

bool Rec_140562070::BGSEntryPointFunctionData_Load(void* stream)
{
    bool result = true;
    if (TESFile_GetTESChunk(stream) != 0x42465045)
        result = Load(stream);
    else
        TESFile_GetChunkData(stream, &data, 2);
    return result;
}
}   // namespace f4m_140562070

// @f4 0x1405620c0
// BGSEntryPointFunctionData::ApplyOnAdd   bgsentrypointfunction.cpp:586
namespace f4m_1405620d0 {
// src: RTTI .?AVBGSEntryPointFunctionData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionData {
public:
    virtual void BGSEntryPointFunctionData_InitItem();  // vtable slot 2
    virtual void BGSEntryPointFunctionData_ApplyOnAdd();  // vtable slot 3
};

// Does nothing in this class.
void BGSEntryPointFunctionData::BGSEntryPointFunctionData_ApplyOnAdd()
{
}
}   // namespace f4m_1405620d0

// @f4 0x1405620d0
// BGSEntryPointFunctionData::GetID   bgsentrypointfunction.cpp:591
namespace f4m_1405620e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int BGSEntryPointFunctionData_GetID(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1405620e0

// @f4 0x1405620e0
// BGSEntryPointFunctionData::SetParentPerk   bgsentrypointfunction.cpp:598
namespace f4m_1405620f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void BGSEntryPointFunctionData_SetParentPerk(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_1405620f0

// @f4 0x1405620f0
// BGSEntryPointFunctionData::GetParentPerk   bgsentrypointfunction.cpp:605
namespace f4m_140562100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSEntryPointFunctionData_GetParentPerk(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140562100

// @f4 0x140562100
// BGSEntryPointFunctionData::CreateFunctionDataOfType   bgsentrypointfunction.cpp:542
namespace f4m_140562110 {
struct TESLevItem;
struct SpellItem;
struct ActorValueInfo;
void *AllocateDefaultAlignedBytes(size_t size);
struct BGSEntryPointFunctionData {
  void *owner;
  unsigned short entry;
  BGSEntryPointFunctionData(void *source, unsigned short index)
      : owner(source), entry(index) {}
  virtual ~BGSEntryPointFunctionData();
  static void *operator new(size_t bytes) {
    return AllocateDefaultAlignedBytes(bytes);
  }
};
struct BGSEntryPointFunctionDataOneValue : BGSEntryPointFunctionData {
  float value;
  virtual ~BGSEntryPointFunctionDataOneValue();
  BGSEntryPointFunctionDataOneValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), value(0) {}
};
struct BGSEntryPointFunctionDataTwoValue : BGSEntryPointFunctionData {
  float first, second;
  virtual ~BGSEntryPointFunctionDataTwoValue();
  BGSEntryPointFunctionDataTwoValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), first(0), second(0) {}
};
struct BGSEntryPointFunctionDataLeveledList : BGSEntryPointFunctionData {
  TESLevItem *list;
  virtual ~BGSEntryPointFunctionDataLeveledList();
  BGSEntryPointFunctionDataLeveledList(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), list(0) {}
};
struct BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData {
  void *label;
  void *activation;
  unsigned short flags;
  virtual ~BGSEntryPointFunctionDataActivateChoice();
};
struct BGSEntryPointFunctionDataSpellItem : BGSEntryPointFunctionData {
  SpellItem *spell;
  virtual ~BGSEntryPointFunctionDataSpellItem();
  BGSEntryPointFunctionDataSpellItem(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), spell(0) {}
};
struct BGSEntryPointFunctionDataBooleanGraphVariable
    : BGSEntryPointFunctionData {
  const char *variable;
  unsigned value;
  virtual ~BGSEntryPointFunctionDataBooleanGraphVariable();
  BGSEntryPointFunctionDataBooleanGraphVariable(void *owner,
                                                unsigned short index)
      : BGSEntryPointFunctionData(owner, index), variable(0), value(0) {}
};
struct BGSEntryPointFunctionDataText : BGSEntryPointFunctionData {
  const char *text;
  virtual ~BGSEntryPointFunctionDataText();
};
struct BGSEntryPointFunctionDataAVAndValue : BGSEntryPointFunctionData {
  ActorValueInfo *actorValue;
  float value;
  virtual ~BGSEntryPointFunctionDataAVAndValue();
  BGSEntryPointFunctionDataAVAndValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), actorValue(0), value(0) {}
};
extern BGSEntryPointFunctionDataActivateChoice *
BGSEntryPointFunctionDataActivateChoice_ctor(BGSEntryPointFunctionDataActivateChoice *, void *,
              unsigned short);
extern BGSEntryPointFunctionDataText *
BGSEntryPointFunctionDataText_ctor(BGSEntryPointFunctionDataText *, void *, unsigned short);

BGSEntryPointFunctionData *BGSEntryPointFunctionData_CreateFunctionDataOfType(int type, void *owner,
                                         unsigned short index) {
  switch (type) {
  case 1:
    return new BGSEntryPointFunctionDataOneValue(owner, index);
  case 2:
    return new BGSEntryPointFunctionDataTwoValue(owner, index);
  case 3:
    return new BGSEntryPointFunctionDataLeveledList(owner, index);
  case 4: {
    BGSEntryPointFunctionDataActivateChoice *data =
        static_cast<BGSEntryPointFunctionDataActivateChoice *>(
            AllocateDefaultAlignedBytes(
                sizeof(BGSEntryPointFunctionDataActivateChoice)));
    return data ? BGSEntryPointFunctionDataActivateChoice_ctor(data, owner, index) : 0;
  }
  case 5:
    return new BGSEntryPointFunctionDataSpellItem(owner, index);
  case 6:
    return new BGSEntryPointFunctionDataBooleanGraphVariable(owner, index);
  case 7: {
    BGSEntryPointFunctionDataText *data =
        static_cast<BGSEntryPointFunctionDataText *>(
            AllocateDefaultAlignedBytes(sizeof(BGSEntryPointFunctionDataText)));
    return data ? BGSEntryPointFunctionDataText_ctor(data, owner, index) : 0;
  }
  case 8:
    return new BGSEntryPointFunctionDataAVAndValue(owner, index);
  }
  return 0;
}
}   // namespace f4m_140562110

// @f4 0x140562370
// BGSEntryPointFunctionDataOneValue::LoadImpl   bgsentrypointfunction.cpp:630
namespace f4m_140562380 {
struct Source_140562380
{
    char unk000[0x2B8];
    uint32_t mode;
};

struct Target_140562380
{
    char unk00[0x18];
    uint32_t value;
};

bool TESFile_GetChunkData(Source_140562380* source, void* destination, uint32_t size);

bool BGSEntryPointFunctionDataOneValue_LoadImpl(Target_140562380* target, Source_140562380* source)
{
    bool matched = source->mode == 4;
    if (matched)
        TESFile_GetChunkData(source, &target->value, 4);
    return matched;
}
}   // namespace f4m_140562380

// @f4 0x1405623b0
// BGSEntryPointFunctionDataTwoValue::CheckConvert   bgsentrypointfunction.cpp:675
namespace f4m_1405623c0 {
class BGSPerk;

class ActorValueInfo {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int index);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BGSEntryPointFunctionData {
public:
    BGSEntryPointFunctionData() : pParent(nullptr), ID(0) {}
    BGSEntryPointFunctionData(BGSPerk* parent, unsigned short id) : pParent(parent), ID(id) {}
    virtual ~BGSEntryPointFunctionData() {}
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual BGSEntryPointFunctionData* CheckConvert(unsigned char aucFunction) const;

    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    BGSPerk* pParent;
    unsigned short ID;
};

class BGSEntryPointFunctionDataAVAndValue : public BGSEntryPointFunctionData {
public:
    BGSEntryPointFunctionDataAVAndValue(const BGSEntryPointFunctionData& other)
        : BGSEntryPointFunctionData(other.pParent, other.ID), pActorValue(nullptr), fValue(0.0f) {}

    const ActorValueInfo* pActorValue;
    float fValue;
};

class BGSEntryPointFunctionDataTwoValue : public BGSEntryPointFunctionData {
public:
    virtual BGSEntryPointFunctionData* CheckConvert(unsigned char aucFunction) const;

    float fValue1;
    float fValue2;
};

// src: PC_PDB_2019 0x1405623c0
BGSEntryPointFunctionData* BGSEntryPointFunctionDataTwoValue::CheckConvert(unsigned char aucFunction) const {
    BGSEntryPointFunctionDataAVAndValue* converted = nullptr;
    if (aucFunction == 5 || aucFunction == 12 || aucFunction == 13 || aucFunction == 14) {
        converted = new BGSEntryPointFunctionDataAVAndValue(*this);
        converted->fValue = fValue2;
        const ActorValueInfo* av = ActorValue::RemapActorValueIndex(static_cast<int>(fValue1));
        uint32_t formID = av ? av->formID : 0;
        converted->pActorValue = reinterpret_cast<const ActorValueInfo*>(static_cast<uintptr_t>(formID));
    }
    return converted;
}
}   // namespace f4m_1405623c0

// @f4 0x140562480
// BGSEntryPointFunctionDataTwoValue::LoadImpl   bgsentrypointfunction.cpp:655
namespace f4m_140562490 {
extern "C" bool TESFile_GetChunkData(void* source, void* destination, uint32_t size);

struct ConvertibleNode_140562490 {
    uint8_t unk00[0x2b8];
    uint32_t kind;
};

struct NodeOutput_140562490 {
    uint8_t unk00[0x18];
    float x;
    float y;
};

struct PointPair_140562490 {
    float x;
    float y;
};

bool BGSEntryPointFunctionDataTwoValue_LoadImpl(NodeOutput_140562490* output, ConvertibleNode_140562490* node)
{
    bool matches = node->kind == 8;
    if (matches) {
        PointPair_140562490 point;
        TESFile_GetChunkData(node, &point, 8);
        output->x = point.x;
        output->y = point.y;
    }
    return matches;
}
}   // namespace f4m_140562490

// @f4 0x1405624e0
// BGSEntryPointFunctionDataAVAndValue::InitItem   bgsentrypointfunction.cpp:706
namespace f4m_1405624f0 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cfbd0[];
extern unsigned char DAT_1436cb140[];

void BGSEntryPointFunctionDataAVAndValue_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfbd0), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult881;
        }
    }
}
}   // namespace f4m_1405624f0

// @f4 0x140562550
// BGSEntryPointFunctionDataAVAndValue::LoadImpl   bgsentrypointfunction.cpp:718
namespace f4m_140562560 {
extern "C" void TESFile_GetChunkData(void* self, void* out, uint32_t count);

struct Cls_140562560 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    float unk20;
};

extern "C" bool BGSEntryPointFunctionDataAVAndValue_LoadImpl(Cls_140562560* self, void* other)
{
    bool bl = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(other) + 0x2b8) == 8;
    if (bl) {
        struct { uint32_t a; float b; } out;
        TESFile_GetChunkData(other, &out, 8);
        self->unk18 = static_cast<uint64_t>(out.a);
        self->unk20 = out.b;
    }
    return bl;
}
}   // namespace f4m_140562560

// @f4 0x1405625b0
// BGSEntryPointFunctionDataLeveledList::InitItem   bgsentrypointfunction.cpp:765
namespace f4m_1405625c0 {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef_1405625c0
{
    void* item;
    unsigned int id;
};

struct Holder_1405625c0
{
    char unk00[0x18];
    CompiledRef_1405625c0 ref;
};

// The game's own type descriptors: TESForm (the source type) and TESLevItem (the target).
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436d64d0[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void BGSEntryPointFunctionDataLeveledList_InitItem(Holder_1405625c0* a_self, TESForm* a_form)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = a_form->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = (void*)RTDynamicCast(TESForm_GetFormByNumericID(id), 0,
                                               (const void*)DAT_1436cb140,
                                               (const void*)DAT_1436d64d0, 0);
        if (a_self->ref.item == nullptr) {
            a_form->vt1c8();
        }
    }
}
}   // namespace f4m_1405625c0

// @f4 0x140562640
// BGSEntryPointFunctionDataLeveledList::LoadImpl   bgsentrypointfunction.cpp:748
namespace f4m_140562650 {
struct Object {
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint8_t unknown020[0x298];
    uint32_t unknown2b8;
};

void TESFile_GetChunkData(Object* object, uint32_t* value, uint32_t count);

uint8_t BGSEntryPointFunctionDataLeveledList_LoadImpl(Object* object, Object* source)
{
    bool equal = (source->unknown2b8 == 4);
    uint8_t result = equal;
    if (equal)
    {
        uint32_t value = 0;
        TESFile_GetChunkData(source, &value, 4);
        object->unknown018 = value;
    }
    return result;
}
}   // namespace f4m_140562650

// @f4 0x1405626a0
// BGSEntryPointFunctionDataSpellItem::InitItem   bgsentrypointfunction.cpp:819
namespace f4m_1405626b0 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cec50[];
extern unsigned char DAT_1436cb140[];

void BGSEntryPointFunctionDataSpellItem_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cec50), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult881;
        }
    }
}
}   // namespace f4m_1405626b0

// @f4 0x140562710
// BGSEntryPointFunctionDataSpellItem::LoadImpl   bgsentrypointfunction.cpp:802
namespace f4m_140562720 {
struct Object {
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint8_t unknown020[0x298];
    uint32_t unknown2b8;
};

void TESFile_GetChunkData(Object* object, uint32_t* value, uint32_t count);

uint8_t BGSEntryPointFunctionDataSpellItem_LoadImpl(Object* object, Object* source)
{
    bool equal = (source->unknown2b8 == 4);
    uint8_t result = equal;
    if (equal)
    {
        uint32_t value = 0;
        TESFile_GetChunkData(source, &value, 4);
        object->unknown018 = value;
    }
    return result;
}
}   // namespace f4m_140562720

// @f4 0x140562770
// BGSEntryPointFunctionDataBooleanGraphVariable::ApplyOnAdd   bgsentrypointfunction.cpp:862
namespace f4m_140562780 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_140562780
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct NiPointer_140562780
{
    NiPointer_140562780() : object(NULL) {}

    // Drops the reference (written out by hand at the end of the scope).
    void Release()
    {
        NiRefObject_140562780* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    NiRefObject_140562780* object;
};

struct Actor_140562780;

// The arguments handed to the handler.
struct Arguments_140562780
{
    Actor_140562780* actor; // 0x00
    uint32_t         value; // 0x08
};

void BSAnimationGraphManager_ForEachAnimationGraph(NiRefObject_140562780* object, const Arguments_140562780* arguments) throw();

struct Lookup_140562780
{
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual bool Find(NiPointer_140562780* result) throw(); // slot 4
};

struct Actor_140562780
{
    uint8_t          unk00[0x1A];
    uint8_t          formType; // 0x1A
    uint8_t          unk1B[0x2D];
    Lookup_140562780 lookup;   // 0x48
};

struct Data_140562780
{
    uint8_t unk00[0x10];
    uint8_t value; // 0x10
};

struct Handler_140562780
{
    void BGSEntryPointFunctionDataBooleanGraphVariable_ApplyOnAdd(Actor_140562780* reference, const Data_140562780* data);
};

// For an actor with data: finds its object and hands it the actor and the value.
void Handler_140562780::BGSEntryPointFunctionDataBooleanGraphVariable_ApplyOnAdd(Actor_140562780* reference, const Data_140562780* data)
{
    if (reference)
    {
        Actor_140562780* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor && data)
        {
            Arguments_140562780 arguments;
            arguments.actor = actor;
            arguments.value = data->value;
            NiPointer_140562780 found;
            if (actor->lookup.Find(&found))
            {
                BSAnimationGraphManager_ForEachAnimationGraph(found.object, &arguments);
            }
            found.Release();
        }
    }
}
}   // namespace f4m_140562780

// @f4 0x140562890
// BGSEntryPointFunctionDataText::LoadImpl   bgsentrypointfunction.cpp:1001
namespace f4m_1405628a0 {
// The thread-local form type.  src: reasoned name (TLS offset 0x9c0)
extern "C" __declspec(thread) int etMemContextS;

// The entry-point text builder.  src: traced callee
extern "C" void BGSLocalizedString_LoadChunk(void* p, void* a2);

// The entry-point function data.  src: RTTI (BGSEntryPointFunctionDataText)
struct EntryPointData {
    uint8_t m_pad000[0x18];
};

// Builds the text with the thread-local form type overridden.  src: reasoned name
bool BGSEntryPointFunctionDataText_LoadImpl(EntryPointData* self, void* a2)
{
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BGSLocalizedString_LoadChunk((char*)self + 0x18, a2);
    etMemContextS = saved;
    return true;
}
}   // namespace f4m_1405628a0

// @f4 0x1405628e0
// BGSEntryPointFunctionDataActivateChoice::InitItem   bgsentrypointfunction.cpp:987
namespace f4m_1405628f0 {
// src: RTTI (BGSEntryPointFunctionDataActivateChoice, virtual slot 2) and the shared symbol map.
class TESFile;
class TESForm;
class SpellItem;

class TESForm {
public:
    virtual void unkVirtual();
    TESFile* GetFile(int fileIndex);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
};

class SpellItem : public TESForm {
public:
    virtual void unkVirtual();
};

TESForm* TESForm_GetFormByNumericID(int formID);

class BGSEntryPointFunctionDataActivateChoice {
public:
    void ResolveSpellItem(TESForm* owner);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    union {
        unsigned int formID;
        SpellItem* spellItem;
    } form;
};

void BGSEntryPointFunctionDataActivateChoice::ResolveSpellItem(TESForm* owner)
{
    unsigned int formID = this->form.formID;
    if (formID == 0 || owner == NULL)
        return;
    TESFile* file = owner->GetFile(-1);
    TESForm::AddCompileIndex(formID, file);
    TESForm* resolved = TESForm_GetFormByNumericID(formID);
    this->form.spellItem = dynamic_cast<SpellItem*>(resolved);
}
}   // namespace f4m_1405628f0

// @f4 0x140562980
// BGSEntryPointFunctionDataActivateChoice::LoadImpl   bgsentrypointfunction.cpp:921
namespace f4m_140562990 {
class BSFile;
class BGSPerk;
class SpellItem;
class TESObjectCELL;
class TESBitArrayFile;

// src: PC_PDB_2019 (CHUNK_ID: subrecord codes as the four bytes read from the file)
enum CHUNK_ID
{
    CHUNK_EPF2 = '2FPE',
    CHUNK_EPF3 = '3FPE',
    CHUNK_EPFD = 'DFPE'
};

// src: PC_PDB_2019 (FORM: the header of the record being read)
struct FORM
{
    unsigned int form;            // 00
    unsigned int length;          // 04
    unsigned int flags;           // 08
    unsigned int formID;          // 0c
    unsigned int versionControl;  // 10
    unsigned short formVersion;   // 14
    unsigned short vcVersion;     // 16
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, TESFile*>, the scatter table's fields)
struct TESFileMap
{
    unsigned int uiPad00;      // 00
    unsigned int uiPad04;      // 04
    unsigned int uiSize;       // 08
    unsigned int uiFree;       // 0c
    unsigned int uiFreeOffset; // 10
    unsigned int uiPad14;      // 14
    void* pEOL;                // 18
    void* pAllocator;          // 20
    void* pEntries;            // 28
};

// src: PC_PDB_2019 (TESFile, the members up to the current chunk)
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);

    int m_lastError;                          // 000
    TESFile* pThreadSafeParent;               // 008
    TESFileMap ThreadSafeFileMap;             // 010
    void* spPageCache;                        // 040
    BSFile* m_pLockedFile;                    // 048
    BSFile* m_pFile;                          // 050
    TESBitArrayFile* pFormUserDataBitArray;   // 058
    TESBitArrayFile* pFormVersionBitArray;    // 060
    TESBitArrayFile* pFormIDBitArray;         // 068
    char m_Filename[260];                     // 070
    char m_Path[260];                         // 174
    char* m_pBuffer;                          // 278
    unsigned int m_uiBufferAllocSize;         // 280
    unsigned int m_firstCellOffset;           // 284
    unsigned int m_currCellOffset;            // 288
    TESObjectCELL* m_pCurrCell;               // 290
    unsigned int m_currRefOffset;             // 298
    FORM m_currentform;                       // 29c
    CHUNK_ID m_currentchunkID;                // 2b4
    unsigned int m_actualChunkSize;           // 2b8
};

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString
{
public:
    void LoadChunk(TESFile& arFile);

    void* pData;
};

// src: PC_PDB_2019 (BGSEntryPointFunctionData; the ID is the one CreateFunctionDataOfType takes, name reasoned)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();

    BGSPerk* pPerk;          // 08
    unsigned short usID;     // 10
};

// src: PC_PDB_2019 (BGSEntryPointFunctionDataActivateChoice)
class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData
{
public:
    virtual bool LoadImpl(TESFile* apFile);

    BGSLocalizedString ActivateChoiceLabel;   // 18
    SpellItem* pSpell;                        // 20 (the form ID until the form is resolved)
    unsigned short usFlags;                   // 28
};

// src: PC_PDB_2019 0x140562990 (Shared/TESForms/Character/BGSEntryPointFunction.cpp)
// Reads the label (EPF2), flags (EPF3, whose layout changed with the form version) and spell (EPFD) subrecords.
bool BGSEntryPointFunctionDataActivateChoice::LoadImpl(TESFile* apFile)
{
    bool bResult = true;
    switch (apFile->GetTESChunk())
    {
    case CHUNK_EPF2:
        ActivateChoiceLabel.LoadChunk(*apFile);
        break;

    case CHUNK_EPF3:
        if (apFile->m_currentform.formVersion < 35)
        {
            apFile->GetChunkData(&usFlags, sizeof(usFlags));
            usID = 0xffff;
        }
        else if (apFile->m_currentform.formVersion < 127)
        {
            bResult = apFile->m_actualChunkSize == 4;
            if (bResult)
            {
                struct
                {
                    unsigned short usFlags;
                    unsigned short usID;
                } saveData;
                apFile->GetChunkData(&saveData, apFile->m_actualChunkSize);
                usFlags = saveData.usFlags;
                usID = saveData.usID;
            }
        }
        else
        {
            bResult = apFile->m_actualChunkSize == 2;
            if (bResult)
                apFile->GetChunkData(&usFlags, sizeof(usFlags));
        }
        break;

    case CHUNK_EPFD:
        bResult = apFile->m_actualChunkSize == 4;
        if (bResult)
        {
            unsigned int spellID = 0;
            apFile->GetChunkData(&spellID, sizeof(spellID));
            pSpell = (SpellItem*)(unsigned __int64)spellID;
        }
        break;
    }
    return bResult;
}
}   // namespace f4m_140562990

// @f4 0x140562af0
// <lambda_ba46875e7112ed555beb59a6da35e91a>::operator()   bgsbasealias.h:166
namespace f4m_140562b00 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_ba46875e_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140562b00

// @f4 0x140562b20
// <lambda_ba46875e7112ed555beb59a6da35e91a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140562b30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_ba46875e(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140562b30

// @f4 0x140562b80
// `anonymous namespace'::SendPerkEntryRun   bgsentrypointfunction.cpp:108
namespace f4m_140562b90 {
struct RefBase {
    virtual void Slot0() throw();
    virtual void ReleaseThis() throw();

    long refCount;
};

struct TargetObj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    RefBase refBase;
};

struct SmartPtr {
    TargetObj* ptr;

    SmartPtr(TargetObj* p) throw() : ptr(p) {
        if (p) {
            _InterlockedIncrement(&p->refBase.refCount);
        }
    }

    ~SmartPtr() throw() {
        if (ptr) {
            RefBase* base = &ptr->refBase;
            if (((_InterlockedExchangeAdd(&base->refCount, -1) - 1) & 0x3ff) == 0) {
                base->ReleaseThis();
            }
        }
    }
};

struct Owner {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t id;
};

class Holder {
public:
    void Run(TargetObj* a, TargetObj* b);

    uint64_t a;
    Owner* owner;
    uint16_t index;
};

extern "C" void TESObjectREFR_Events_SendPerkEntryRun(uint32_t id, uint16_t index, const SmartPtr& a, const SmartPtr& b);

void Holder::Run(TargetObj* a, TargetObj* b)
{
    uint16_t idx = index;
    Owner* o = owner;
    if (idx != 0xffff && o) {
        TESObjectREFR_Events_SendPerkEntryRun(o->id, idx, a, b);
    }
}
}   // namespace f4m_140562b90

// @f4 0x140562c50
// <lambda_5f4105ed25756c87d878139046d3d16f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140562c60 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5f4105ed_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140562c60

// @f4 0x140562cd0
// <lambda_31e227a4f66470e18477e53b34a70728>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140562ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_31e227a4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140562ce0

// @f4 0x140562d50
// <lambda_6ff00726dbc6313defcbc11e903e4d75>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140562d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6ff00726_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140562d60

// @f4 0x140562de0
// <lambda_751befac4970b1e9bab3181d5cf1ac27>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140562df0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_751befac_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140562df0

// @f4 0x140562e00
// <lambda_751befac4970b1e9bab3181d5cf1ac27>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140562e10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_751befac(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140562e10

// @f4 0x140562e30
// <lambda_515b1ebee5bd855d878377ef2055eb67>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140562e40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_515b1ebe_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140562e40

// @f4 0x140562e80
// <lambda_515b1ebee5bd855d878377ef2055eb67>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140562e90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_515b1ebe(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140562e90

// @f4 0x140562f00
// <lambda_bff78e62cbc2b40818eb43062faa7a61>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140562f10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_bff78e62_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140562f10

// @f4 0x140562f50
// <lambda_bff78e62cbc2b40818eb43062faa7a61>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140562f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bff78e62(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140562f60

// @f4 0x1405630e0
// IAnimationGraphManagerHolder::ForEachAnimationGraph<`anonymous namespace'::ApplyOnAddAnimationGraphVisitor>   ianimationgraphmanagerholder.h:98
namespace f4m_1405630f0 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1405630f0 {
public:
    virtual ~Result_1405630f0();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_1405630f0* a_result, void* a_arg);

class Object_1405630f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1405630f0** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_1405630f0::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_1405630f0* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_1405630f0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1405630f0

// @f4 0x140563190
// BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice   bgsentrypointfunction.h:473
namespace f4m_1405631a0 {
// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void BGSLocalizedString_ctor(void* string);
// BGSLocalizedString::SetString  // src: PDB 1.10.155
void BGSLocalizedString_SetString(void* string, const char* value);

// `vftable' of BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
extern const unsigned char DAT_142cb4498[];

struct BGSPerk;    // src: PDB 1.10.155
struct SpellItem;  // src: PDB 1.10.155

// BGSLocalizedString  // src: PDB 1.10.155
struct BGSLocalizedString
{
    const void* StringData;
};

// BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData  // src: PDB 1.10.155
struct BGSEntryPointFunctionDataActivateChoice
{
    const void* vftable;                        // 0x00
    BGSPerk* pParent;                           // 0x08
    unsigned short ID;                          // 0x10
    BGSLocalizedString ActivateChoiceLabel;     // 0x18
    SpellItem* pSpell;                          // 0x20
    unsigned short usFlags;                     // 0x28
};

// BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
BGSEntryPointFunctionDataActivateChoice* BGSEntryPointFunctionDataActivateChoice_ctor(
    BGSEntryPointFunctionDataActivateChoice* self,
    BGSPerk* apParent,
    unsigned short ausID)
{
    self->pParent = apParent;
    self->ID = ausID;
    self->vftable = DAT_142cb4498;
    BGSLocalizedString_ctor(&self->ActivateChoiceLabel);
    self->pSpell = nullptr;
    self->usFlags = 0;
    BGSLocalizedString_SetString(&self->ActivateChoiceLabel, nullptr);
    return self;
}
}   // namespace f4m_1405631a0

// @f4 0x140563260
// BGSEntryPointFunctionDataText::BGSEntryPointFunctionDataText   bgsentrypointfunction.h:438
namespace f4m_140563270 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	char pad12[0x6];
	Member18_Object k18;
};

extern void* DAT_142cb4460[];
void BGSLocalizedString_ctor(void*);

Object* BGSEntryPointFunctionDataText_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned short auiArg2)
{
	apThis->u8 = auiArg1;
	apThis->u10 = (unsigned short)auiArg2;
	apThis->pVtable = DAT_142cb4460;
	BGSLocalizedString_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_140563270

// @f4 0x1405632d0
// BGSEntryPointFunctionDataActivateChoice::~BGSEntryPointFunctionDataActivateChoice   bgsentrypointfunction.h:474
namespace f4m_1405632e0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cb4498[];
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

void BGSEntryPointFunctionDataActivateChoice_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cb4498;
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
}
}   // namespace f4m_1405632e0

// @f4 0x140563300
// BGSEntryPointFunctionDataBooleanGraphVariable::~BGSEntryPointFunctionDataBooleanGraphVariable
namespace f4m_140563310 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// The vtable restored when the object is torn down.  src: reasoned name
extern "C" char DAT_142cb42d8[];

// An object owning one pointer that is released during teardown.
// src: reasoned name
struct Payload {
    void*   vtable;    // +0x00
    uint8_t pad08[0x10];
    void*   field18;   // +0x18
};

// Releases the owned pointer and restores the vtable.
// src: reasoned name
void BGSEntryPointFunctionDataBooleanGraphVariable_dtor(Payload* self)
{
    void* owned = self->field18;
    if (owned != NULL)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(owned, false);
        self->field18 = NULL;
    }

    self->vtable = DAT_142cb42d8;
}
}   // namespace f4m_140563310

// @f4 0x1405633b0
// BGSEntryPointFunctionDataText::~BGSEntryPointFunctionDataText
namespace f4m_1405633c0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

void BGSEntryPointFunctionDataText_dtor(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
}
}   // namespace f4m_1405633c0

// @f4 0x1405633f0
// `anonymous namespace'::ApplyOnAddAnimationGraphVisitor::operator()   bgsentrypointfunction.cpp:844
namespace f4m_140563400 {
uint64_t BGSEntryPoint_HandleEntryPoint(uint32_t, uint64_t, uint64_t);

uint32_t ApplyOnAddAnimationGraphVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BGSEntryPoint_HandleEntryPoint(value3, value2, value1);
    return 1;
}
}   // namespace f4m_140563400

// @f4 0x140563420
// BGSEntryPointFunctionData::`scalar deleting destructor'
namespace f4m_140563430 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionData_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140563430

// @f4 0x140563470
// BGSEntryPointFunctionDataAVAndValue::`scalar deleting destructor'
namespace f4m_140563480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataAVAndValue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140563480

// @f4 0x1405634c0
// BGSEntryPointFunctionDataActivateChoice::`scalar deleting destructor'
namespace f4m_1405634d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cb4498[];
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

Object* BGSEntryPointFunctionDataActivateChoice_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142cb4498;
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1405634d0

// @f4 0x140563530
// BGSEntryPointFunctionDataBooleanGraphVariable::`scalar deleting destructor'
namespace f4m_140563540 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSEntryPointFunctionDataBooleanGraphVariable_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSEntryPointFunctionDataBooleanGraphVariable_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSEntryPointFunctionDataBooleanGraphVariable_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140563540

// @f4 0x140563590
// BGSEntryPointFunctionDataLeveledList::`scalar deleting destructor'
namespace f4m_1405635a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataLeveledList_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405635a0

// @f4 0x1405635e0
// BGSEntryPointFunctionDataOneValue::`scalar deleting destructor'
namespace f4m_1405635f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataOneValue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405635f0

// @f4 0x140563630
// BGSEntryPointFunctionDataSpellItem::`scalar deleting destructor'
namespace f4m_140563640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataSpellItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140563640

// @f4 0x140563680
// BGSEntryPointFunctionDataText::`scalar deleting destructor'
namespace f4m_140563690 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

Object* BGSEntryPointFunctionDataText_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140563690

// @f4 0x1405636f0
// BGSEntryPointFunctionDataTwoValue::`scalar deleting destructor'
namespace f4m_140563700 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataTwoValue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140563700

// @f4 0x140563740
// BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_140563750 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140563750;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140563750> SmallPointerAllocator_140563750;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140563750 : public SmallPointerStorage_140563750
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(SmallPointerArray_140563750* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140563750 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140563750

// @f4 0x1405637c0
// BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_1405637d0 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct PointerArray_1405637d0 : public BSTSmallArrayHeapAllocator<0x20>
{
    BSTArrayBase base;          // 0x28

    uint32_t BSTArray_AddUninitialized();
};

uint32_t PointerArray_1405637d0::BSTArray_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
}
}   // namespace f4m_1405637d0

// @f4 0x140563800
// BGSEntryPointFunctionData::CheckConvert   bgsentrypointfunction.h:179
namespace f4m_140563810 {
class BGSEntryPointFunctionData;

int BGSEntryPointFunctionData_CheckConvert(const BGSEntryPointFunctionData*)
{
    return 0;
}
}   // namespace f4m_140563810

// @f4 0x140563810
// BGSEntryPointPerkEntry::GetEntryPoint   bgsperk.h:308
namespace f4m_140563820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BGSEntryPointPerkEntry_GetEntryPoint(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140563820

// @f4 0x140563820
// BGSEntryPointFunctionDataLeveledList::GetLeveledList   bgsentrypointfunction.h:339
namespace f4m_140563830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointFunctionDataLeveledList_GetLeveledList(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563830

// @f4 0x140563830
// BGSEntryPointFunctionDataActivateChoice::GetReplaceDefault   bgsentrypointfunction.h:487
namespace f4m_140563840 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned short u28;
};



unsigned int BGSEntryPointFunctionDataActivateChoice_GetReplaceDefault(Object* apThis)
{

	return (apThis->u28 >> 1) & 1;
}
}   // namespace f4m_140563840

// @f4 0x140563840
// BGSEntryPointFunctionDataActivateChoice::GetRunImmediately   bgsentrypointfunction.h:484
namespace f4m_140563850 {
struct Record_140563850
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short flags;
};
unsigned int BGSEntryPointFunctionDataActivateChoice_GetRunImmediately(const Record_140563850* record)
{
    return record->flags & 0x1u;
}
}   // namespace f4m_140563850

// @f4 0x140563850
// BGSEntryPointFunctionDataAVAndValue::GetType   bgsentrypointfunction.h:294
namespace f4m_140563860 {
// src: RTTI .?AVBGSEntryPointFunctionDataAVAndValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataAVAndValue {
public:
    virtual uint32_t BGSEntryPointFunctionDataAVAndValue_GetType();  // vtable slot 1
};

// Returns the constant 8 for this class.
uint32_t BGSEntryPointFunctionDataAVAndValue::BGSEntryPointFunctionDataAVAndValue_GetType()
{
    return 8;
}
}   // namespace f4m_140563860

// @f4 0x140563860
// BGSEntryPointFunctionDataActivateChoice::GetType   bgsentrypointfunction.h:476
namespace f4m_140563870 {
// src: RTTI .?AVBGSEntryPointFunctionDataActivateChoice@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual uint32_t BGSEntryPointFunctionDataActivateChoice_GetType();  // vtable slot 1
};

// Returns the constant 4 for this class.
uint32_t BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice_GetType()
{
    return 4;
}
}   // namespace f4m_140563870

// @f4 0x140563870
// BGSEntryPointFunctionDataBooleanGraphVariable::GetType   bgsentrypointfunction.h:408
namespace f4m_140563880 {
// src: RTTI .?AVBGSEntryPointFunctionDataBooleanGraphVariable@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataBooleanGraphVariable {
public:
    virtual uint32_t BGSEntryPointFunctionDataBooleanGraphVariable_GetType();  // vtable slot 1
};

// Returns the constant 6 for this class.
uint32_t BGSEntryPointFunctionDataBooleanGraphVariable::BGSEntryPointFunctionDataBooleanGraphVariable_GetType()
{
    return 6;
}
}   // namespace f4m_140563880

// @f4 0x140563880
// BGSEntryPointFunctionDataLeveledList::GetType   bgsentrypointfunction.h:335
namespace f4m_140563890 {
// src: RTTI .?AVBGSEntryPointFunctionDataLeveledList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataLeveledList {
public:
    virtual uint32_t BGSEntryPointFunctionDataLeveledList_GetType();  // vtable slot 1
};

// Returns the constant 3 for this class.
uint32_t BGSEntryPointFunctionDataLeveledList::BGSEntryPointFunctionDataLeveledList_GetType()
{
    return 3;
}
}   // namespace f4m_140563890

// @f4 0x140563890
// BGSEntryPointFunctionDataOneValue::GetType   bgsentrypointfunction.h:226
namespace f4m_1405638a0 {
// src: RTTI .?AVBGSEntryPointFunctionDataOneValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataOneValue {
public:
    virtual uint32_t BGSEntryPointFunctionDataOneValue_GetType();  // vtable slot 1
};

// Returns the constant 1 for this class.
uint32_t BGSEntryPointFunctionDataOneValue::BGSEntryPointFunctionDataOneValue_GetType()
{
    return 1;
}
}   // namespace f4m_1405638a0

// @f4 0x1405638a0
// BGSEntryPointFunctionDataSpellItem::GetType   bgsentrypointfunction.h:372
namespace f4m_1405638b0 {
// src: RTTI .?AVBGSEntryPointFunctionDataSpellItem@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataSpellItem {
public:
    virtual uint32_t BGSEntryPointFunctionDataSpellItem_GetType();  // vtable slot 1
};

// Returns the constant 5 for this class.
uint32_t BGSEntryPointFunctionDataSpellItem::BGSEntryPointFunctionDataSpellItem_GetType()
{
    return 5;
}
}   // namespace f4m_1405638b0

// @f4 0x1405638b0
// BGSEntryPointFunctionDataText::GetType   bgsentrypointfunction.h:440
namespace f4m_1405638c0 {
// src: RTTI .?AVBGSEntryPointFunctionDataText@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataText {
public:
    virtual uint32_t BGSEntryPointFunctionDataText_GetType();  // vtable slot 1
};

// Returns the constant 7 for this class.
uint32_t BGSEntryPointFunctionDataText::BGSEntryPointFunctionDataText_GetType()
{
    return 7;
}
}   // namespace f4m_1405638c0

// @f4 0x1405638c0
// BGSEntryPointFunctionDataTwoValue::GetType   bgsentrypointfunction.h:258
namespace f4m_1405638d0 {
// src: RTTI .?AVBGSEntryPointFunctionDataTwoValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataTwoValue {
public:
    virtual uint32_t BGSEntryPointFunctionDataTwoValue_GetType();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointFunctionDataTwoValue::BGSEntryPointFunctionDataTwoValue_GetType()
{
    return 2;
}
}   // namespace f4m_1405638d0

// @f4 0x1405638d0
// BGSEntryPointFunctionDataTwoValue::GetValue1   bgsentrypointfunction.h:262
namespace f4m_1405638e0 {
float BGSEntryPointFunctionDataTwoValue_GetValue1(float* param)
{
	return param[6];
}
}   // namespace f4m_1405638e0

// @f4 0x1405638e0
// BGSEntryPointFunctionDataTwoValue::GetValue2   bgsentrypointfunction.h:263
namespace f4m_1405638f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    unsigned char pad18;
    unsigned char pad19;
    unsigned char pad1a;
    unsigned char pad1b;
    float unk1c;
};

float BGSEntryPointFunctionDataTwoValue_GetValue2(C* self)
{
    return self->unk1c;
}
}   // namespace f4m_1405638f0

// @f4 0x1405638f0
// BGSEntryPointFunctionDataOneValue::GetValue   bgsentrypointfunction.h:228
namespace f4m_140563900 {
// Reads the float stored at offset 0x18 and returns it.
struct FUN_140563900_Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    float f18;
};

static_assert(offsetof(FUN_140563900_Owner, f18) == 0x18, "");

float BGSEntryPointFunctionDataOneValue_GetValue(FUN_140563900_Owner* a)
{
    return a->f18;
}
}   // namespace f4m_140563900

// @f4 0x140563900
// BGSEntryPointFunctionData::InitItem   bgsentrypointfunction.h:168
namespace f4m_140563910 {
// src: RTTI .?AVBGSEntryPointFunctionData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionData {
public:
    virtual void BGSEntryPointFunctionData_InitItem();  // vtable slot 2
    virtual void BGSEntryPointFunctionData_ApplyOnAdd();  // vtable slot 3
};

// Does nothing in this class.
void BGSEntryPointFunctionData::BGSEntryPointFunctionData_InitItem()
{
}
}   // namespace f4m_140563910

// @f4 0x140563910
// BGSEntryPointFunctionDataAVAndValue::QActorValue   bgsentrypointfunction.h:296
namespace f4m_140563920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointFunctionDataAVAndValue_QActorValue(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563920

// @f4 0x140563920
// BGSEntryPointFunctionDataActivateChoice::QSpell   bgsentrypointfunction.h:490
namespace f4m_140563930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BGSEntryPointFunctionDataActivateChoice_QSpell(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140563930

// @f4 0x140563930
// BGSEntryPointFunctionDataSpellItem::QSpell   bgsentrypointfunction.h:376
namespace f4m_140563940 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointFunctionDataSpellItem_QSpell(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563940

// @f4 0x140563940
// BGSEntryPointFunctionDataText::QText   bgsentrypointfunction.h:442
namespace f4m_140563950 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void BGSLocalizedString_QString(void*);

void BGSEntryPointFunctionDataText_QText(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m18);
}
}   // namespace f4m_140563950

// @f4 0x140563950
// BGSEntryPointFunctionDataAVAndValue::QValue   bgsentrypointfunction.h:297
namespace f4m_140563960 {
// Unknown class; BGSEntryPointFunctionDataAVAndValue_QValue returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float BGSEntryPointFunctionDataAVAndValue_QValue(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_140563960

// @f4 0x140563960
// BGSEntryPointFunctionDataBooleanGraphVariable::QVariable   bgsentrypointfunction.h:412
namespace f4m_140563970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BGSEntryPointFunctionDataBooleanGraphVariable_QVariable(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140563970

// @f4 0x140563970
// BGSEntryPointFunctionDataAVAndValue::SetActorValue   bgsentrypointfunction.h:299
namespace f4m_140563980 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BGSEntryPointFunctionDataAVAndValue_SetActorValue(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_140563980

// @f4 0x140563980
// BGSEntryPointFunctionDataAVAndValue::SetValue   bgsentrypointfunction.h:300
namespace f4m_140563990 {
// Object touched by this setter; only the field at offset 0x20 is known.
struct Unk563990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

static_assert(offsetof(Unk563990, unk20) == 0x20, "field offset");

// Stores the float argument into the object's field at offset 0x20.
void BGSEntryPointFunctionDataAVAndValue_SetValue(Unk563990* obj, float value)
{
    obj->unk20 = value;
}
}   // namespace f4m_140563990

// @f4 0x1429d38f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d3900 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d3900

// @f4 0x1429d3920
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d3930 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d3930

// @f4 0x1429d3930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d3940 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429d3940

// @f4 0x1429d3940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d3950 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d3950

// @f4 0x1429d3950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d3960 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d3960

// @f4 0x1429d3960
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d3970 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d3970

// @f4 0x1429d3980
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d3990 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d3990

// @f4 0x1429d39a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d39b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d39b0

// @f4 0x1429d39b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d39c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d39c0

// @f4 0x1429d39d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d39e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d39e0

// @f4 0x1429d39f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d3a00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d3a00

// @f4 0x1429d3a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d3a20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d3a20

// @f4 0x1429d3a30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d3a40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da394;
extern float DAT_1459da398;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da394 = fBS2HkScaleSC_f;
	DAT_1459da398 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d3a40

// @f4 0x1429d3a60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d3a70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da384;
extern float DAT_1459da388;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da384 = fHk2BSScaleSC;
	DAT_1459da388 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d3a70

// @f4 0x142b6d230
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6d240 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6d240

// @f4 0x142b6d290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6d2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6d2a0

// @f4 0x142b6d2a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6d2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6d2b0

// @f4 0x142b6d2b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6d2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6d2c0
