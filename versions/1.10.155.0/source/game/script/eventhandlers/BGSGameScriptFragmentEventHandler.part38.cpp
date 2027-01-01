#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <utility>
#include "Setting.h"
#include <new>
#include <functional>
#include <stdint.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x141307650
// GameScript::FragmentEventHandler::FragmentEventHandler   bgsgamescriptfragmenteventhandler.cpp:136
namespace f4m_141307660 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event* event, void* source) = 0;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long refCount;     // 0x08
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer& operator=(T* p)
    {
        T* old = ptr;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* ptr;
};

namespace GameScript
{
    class FragmentSystem;
    class HandlePolicy;
    class FragmentEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[0x368 - 0x1e0];          // 0x1e0
    char kFragmentSystem[1];                    // 0x368
};
extern GameVM* DAT_1458d3308;       // GameVM* pinstanceS
extern GameScript::FragmentEventHandler* DAT_145adcc80;    // FragmentEventHandler* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145adcc80 = static_cast<T*>(this); }
    char pad;
};

namespace GameScript
{
    class FragmentEventHandler
        : public BSTEventSink<TerminalMenuItemRunEvent>,
          public BSTEventSink<TESPackageEvent>,
          public BSTEventSink<TESPerkEntryRunEvent>,
          public BSTEventSink<TESQuestStageEvent>,
          public BSTEventSink<TESSceneActionEvent>,
          public BSTEventSink<TESSceneEvent>,
          public BSTEventSink<TESScenePhaseEvent>,
          public BSTEventSink<TESTopicInfoEvent>,
          public BSTSingletonSDM<FragmentEventHandler>
    {
    public:
        FragmentEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const TerminalMenuItemRunEvent* event, void* source);
        virtual void ProcessEvent(const TESPackageEvent* event, void* source);
        virtual void ProcessEvent(const TESPerkEntryRunEvent* event, void* source);
        virtual void ProcessEvent(const TESQuestStageEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneActionEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneEvent* event, void* source);
        virtual void ProcessEvent(const TESScenePhaseEvent* event, void* source);
        virtual void ProcessEvent(const TESTopicInfoEvent* event, void* source);

        GameVM& rGameVM;                            // 0x48
        FragmentSystem& rFragmentSystem;            // 0x50
        HandlePolicy& rHandlePolicy;                // 0x58
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x60
    };

    // src: PC_PDB_2019 0x141307660
    FragmentEventHandler::FragmentEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rFragmentSystem(*(FragmentSystem*)apGameVM->kFragmentSystem),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        spVM = DAT_1458d3308->pImpl;
    }
}
}   // namespace f4m_141307660

// @f4 0x141307710
// GameScript::FragmentEventHandler::~FragmentEventHandler   bgsgamescriptfragmenteventhandler.cpp:142
namespace f4m_141307720 {
extern char DAT_142d8ee98[];
extern char DAT_142d8eeb0[];
extern char DAT_142d8eec8[];
extern char DAT_142d8eee0[];
extern char DAT_142d8eef8[];
extern char DAT_142d8ef10[];
extern char DAT_142d8ef28[];
extern char DAT_142d8ef40[];
extern char DAT_142d8ef58[];
extern char DAT_142d8ef70[];
extern char DAT_142d8ef88[];
extern char DAT_142d8efa0[];
extern char DAT_142d8efb8[];
extern char DAT_142d8efd0[];
extern char DAT_142d8efe8[];
extern char DAT_142d8f000[];
extern char* DAT_145adcc80;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_FragmentEventHandler_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d8ef58;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d8ef70;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d8ef88;
    *reinterpret_cast<char**>((arg0 + 0x18)) = DAT_142d8efa0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = DAT_142d8efb8;
    *reinterpret_cast<char**>((arg0 + 0x28)) = DAT_142d8efd0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = DAT_142d8efe8;
    *reinterpret_cast<char**>((arg0 + 0x38)) = DAT_142d8f000;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>((arg0 + 0x38)) = DAT_142d8ef40;
    *reinterpret_cast<char**>((arg0 + 0x30)) = DAT_142d8ef28;
    *reinterpret_cast<char**>((arg0 + 0x28)) = DAT_142d8ef10;
    *reinterpret_cast<char**>((arg0 + 0x20)) = DAT_142d8eef8;
    *reinterpret_cast<char**>((arg0 + 0x18)) = DAT_142d8eee0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d8eec8;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d8eeb0;
    *reinterpret_cast<char**>(arg0) = DAT_142d8ee98;
    DAT_145adcc80 = 0;
}
}   // namespace f4m_141307720

// @f4 0x141307800
// GameScript::FragmentEventHandler::RegisterForAllGameEvents   bgsgamescriptfragmenteventhandler.cpp:148
namespace f4m_141307810 {
struct Obj_141307810 {
    char b0[8];
    char m8[8];
    char m10[8];
    char m18[8];
    char m20[8];
    char m28[8];
    char m30[8];
    char m38[8];
};

void TESObjectREFR_Events_RegisterForPackage(void* p) throw();
void TESObjectREFR_Events_RegisterForPerkEntryRun(void* p) throw();
void TESObjectREFR_Events_RegisterForQuestStage(void* p) throw();
void TESObjectREFR_Events_RegisterForScene(void* p) throw();
void TESObjectREFR_Events_RegisterForSceneAction(void* p) throw();
void TESObjectREFR_Events_RegisterForScenePhase(void* p) throw();
void TESObjectREFR_Events_RegisterForTerminalMenuItemRun(void* p) throw();
void* TESObjectREFR_Events_RegisterForTopicInfo(void* p) throw();

void* GameScript_FragmentEventHandler_RegisterForAllGameEvents(Obj_141307810* self) {
    TESObjectREFR_Events_RegisterForPackage(self ? self->m8 : 0);
    TESObjectREFR_Events_RegisterForPerkEntryRun(self ? self->m10 : 0);
    TESObjectREFR_Events_RegisterForQuestStage(self ? self->m18 : 0);
    TESObjectREFR_Events_RegisterForScene(self ? self->m28 : 0);
    TESObjectREFR_Events_RegisterForSceneAction(self ? self->m20 : 0);
    TESObjectREFR_Events_RegisterForScenePhase(self ? self->m30 : 0);
    TESObjectREFR_Events_RegisterForTerminalMenuItemRun(self);
    return TESObjectREFR_Events_RegisterForTopicInfo(self ? self->m38 : 0);
}
}   // namespace f4m_141307810

// @f4 0x1413078a0
// GameScript::FragmentEventHandler::UnregisterForAllGameEvents   bgsgamescriptfragmenteventhandler.cpp:161
namespace f4m_1413078b0 {
extern "C" void TESObjectREFR_Events_UnregisterForPackage(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForPerkEntryRun(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForQuestStage(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForScene(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForSceneAction(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForScenePhase(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTopicInfo(void* self);

struct Cls_1413078b0 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    uint8_t unk18[8];
    uint8_t unk20[8];
    uint8_t unk28[8];
    uint8_t unk30[8];
    uint8_t unk38[8];
};

extern "C" void GameScript_FragmentEventHandler_UnregisterForAllGameEvents(Cls_1413078b0* self)
{
    void* rcx;
    if (self != nullptr) {
        rcx = self->unk08;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForPackage(rcx);

    if (self != nullptr) {
        rcx = self->unk10;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForPerkEntryRun(rcx);

    if (self != nullptr) {
        rcx = self->unk18;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForQuestStage(rcx);

    if (self != nullptr) {
        rcx = self->unk28;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForScene(rcx);

    if (self != nullptr) {
        rcx = self->unk20;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForSceneAction(rcx);

    if (self != nullptr) {
        rcx = self->unk30;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForScenePhase(rcx);

    TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(self);

    void* rdi;
    if (self != nullptr) {
        rdi = self->unk38;
    } else {
        rdi = nullptr;
    }
    TESObjectREFR_Events_UnregisterForTopicInfo(rdi);
}
}   // namespace f4m_1413078b0

// @f4 0x141308d80
// `anonymous namespace'::TopicInfoEventArguments::operator()   bgsgamescriptfragmenteventhandler.cpp:119
namespace f4m_141308d90 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue(void* var, const void* a1, const void* a2);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx_141308d90 {
    uint32_t saved;
    MemCtx_141308d90(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_141308d90() { etMemContextS = saved; }
};

struct TypeInfo_141308d90 {
    uint64_t raw;
    TypeInfo_141308d90() {}
    TypeInfo_141308d90(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_141308d90 {
    TypeInfo_141308d90 type;
    uint64_t value;
    Variable_141308d90() {}
    Variable_141308d90(TypeInfo_141308d90 ty) : type(ty), value(0) {}
    ~Variable_141308d90() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_141308d90& other) {
        TypeInfo_141308d90 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_141308d90 {
    uint64_t pad;
    Variable_141308d90* data;
};

struct Src_141308d90 {
    const void* p0;
    bool b8;
    uint8_t pad[7];
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x141308d90
bool PackStruct_141308d90(const Src_141308d90& src, VarArray_141308d90& outArr) {
    MemCtx_141308d90 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        Variable_141308d90 tmp;
        BSScript_Internal_CreateVarFromValue(&tmp, src.p0, src.p10);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = src.b8;
        Variable_141308d90 tmp(TypeInfo_141308d90(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_141308d90

// @f4 0x141308ec0
// <lambda_44d85ecd6175de7e9a3f9e6d25689f33>::operator()   bgsgamescriptfragmenteventhandler.cpp:185
namespace f4m_141308ed0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141308ed0
{
    explicit ScopedMemoryContext_141308ed0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141308ed0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class TESObjectREFR;
class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue(void* apVM, TESObjectREFR* apRef) throw();

struct Holder_141308ed0 { char pad[8]; void* pVM; };
struct Event_141308ed0 { char pad[0x60]; TESObjectREFR* pRef; };

// Lambda in BGSGameScriptFragmentEventHandler.cpp; captures by reference.
struct Lambda_141308ed0
{
    Holder_141308ed0& rHolder;
    Event_141308ed0& rEvent;

    bool lambda_44d85ecd_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141308ed0 (<lambda>::operator())
bool Lambda_141308ed0::lambda_44d85ecd_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext_141308ed0 scope(0x12);
    arArgs.SetSize(1);
    BSScript::Variable var = BSScript_Internal_CreateVarFromValue(rHolder.pVM, rEvent.pRef);
    arArgs[0] = std::move(var);
    return true;
}
}   // namespace f4m_141308ed0

// @f4 0x141308fa0
// <lambda_17fdcae3606b8085000ffc56577dac11>::operator()   bgsgamescriptfragmenteventhandler.cpp:193
namespace f4m_141308fb0 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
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
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    TypeInfo(RawType aeType) { uiRawType = 0; eRawType = aeType; }

    RawType GetRawType() const throw();

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup() throw();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;          // 00
    void* pData;               // 08
    unsigned int uiCapacity;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize) throw();
    T& operator[](unsigned int auiIndex) { return ((T*)this->pData)[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The script event whose 16-bit value is sent as the fragment's single int argument (reduced).
struct ScriptFragmentEventData
{
    char unk00[0x14];
    unsigned short usValue;   // 14
};

// Packs the event's value as the script call's single int argument (BGSGameScriptFragmentEventHandler.cpp).
struct ScriptFragmentIntArgument_141308fb0
{
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const ScriptFragmentEventData* pEvent;   // 00
};

// src: reasoned (address 0x141308fb0)
bool ScriptFragmentIntArgument_141308fb0::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope scope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = pEvent->usValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace f4m_141308fb0

// @f4 0x141309380
// <lambda_cd67d97738a4cbd85866e87a679650e3>::operator()   bgsgamescriptfragmenteventhandler.cpp:288
namespace f4m_141309390 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx_141309390 {
    uint32_t saved;
    MemCtx_141309390(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_141309390() { etMemContextS = saved; }
};

struct TypeInfo_141309390 {
    uint64_t raw;
    TypeInfo_141309390() {}
    TypeInfo_141309390(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_141309390 {
    TypeInfo_141309390 type;
    uint64_t value;
    Variable_141309390() {}
    Variable_141309390(TypeInfo_141309390 ty) : type(ty), value(0) {}
    ~Variable_141309390() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_141309390& other) {
        TypeInfo_141309390 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_141309390 {
    uint64_t pad;
    Variable_141309390* data;
};

struct Inner0_141309390 {
    uint8_t pad[0x14];
    uint16_t f14;
};
struct Src_141309390 {
    const Inner0_141309390* p0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x141309390
bool PackStruct_141309390(const Src_141309390& src, VarArray_141309390& outArr) {
    MemCtx_141309390 ctx(0x12);
    BSTArray_SetSize(&outArr, 1);
    {
        uint32_t v0 = src.p0->f14;
        Variable_141309390 tmp(TypeInfo_141309390(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace f4m_141309390

// @f4 0x1413094c0
// <lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>::operator()   bgsgamescriptfragmenteventhandler.cpp:314
namespace f4m_1413094d0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx_1413094d0 {
    uint32_t saved;
    MemCtx_1413094d0(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_1413094d0() { etMemContextS = saved; }
};

struct TypeInfo_1413094d0 {
    uint64_t raw;
    TypeInfo_1413094d0() {}
    TypeInfo_1413094d0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1413094d0 {
    TypeInfo_1413094d0 type;
    uint64_t value;
    Variable_1413094d0() {}
    Variable_1413094d0(TypeInfo_1413094d0 ty) : type(ty), value(0) {}
    ~Variable_1413094d0() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_1413094d0& other) {
        TypeInfo_1413094d0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1413094d0 {
    uint64_t pad;
    Variable_1413094d0* data;
};

struct Inner0_1413094d0 {
    uint8_t pad[0xc];
    uint16_t f0c;
    uint8_t f0e;
};
struct Src_1413094d0 {
    const Inner0_1413094d0* p0;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1413094d0
bool PackStruct_1413094d0(const Src_1413094d0& src, VarArray_1413094d0& outArr) {
    MemCtx_1413094d0 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        uint32_t v0 = src.p0->f0c;
        Variable_1413094d0 tmp(TypeInfo_1413094d0(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.p0->f0e;
        Variable_1413094d0 tmp(TypeInfo_1413094d0(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1413094d0

// @f4 0x1413097a0
// <lambda_2389b5b475484e1f5efbc4d563a90f36>::operator()   bgsgamescriptfragmenteventhandler.cpp:370
namespace f4m_1413097b0 {
// src: PC_PDB_2019 0x1413097b0 (Game/Script/EventHandlers/BGSGameScriptFragmentEventHandler.cpp)
// <lambda>::operator()(BSScrapArray<BSScript::Variable>& arArgs): packs the captured int (the fragment's index) as the
// single script argument, under memory context 0x12.

namespace BSScript {
    class TypeInfo;
    class Variable;
}

uint32_t BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type) throw();   // BSScript::TypeInfo::GetRawType
void BSScript_Variable_Cleanup(BSScript::Variable* variable) throw();          // BSScript::Variable::Cleanup

namespace BSScript {
    // The type word of a Papyrus value.  src: modding community (BSScript::TypeInfo)
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kInt = 3
        };

        TypeInfo(RawType rawType) : raw(0) { type = rawType; }

        RawType GetRawType() const { return static_cast<RawType>(BSScript_TypeInfo_GetRawType(this)); }

        union {
            uint64_t raw;
            uint32_t type;
        };
    };

    // A Papyrus value: its type and its payload.  src: RTTI (BSScrapArray<BSScript::Variable>)
    class Variable {
    public:
        Variable(const TypeInfo& type) : varType(type) { value.raw = 0; }
        ~Variable() { BSScript_Variable_Cleanup(this); }

        void SetInt(uint32_t i)
        {
            if (varType.GetRawType() == TypeInfo::kInt)
                value.raw = i;
        }

        TypeInfo varType;
        union {
            void* object;
            uint64_t raw;
            int32_t i;
        } value;
    };
}

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
class ScriptArgumentArray {
public:
    bool BSTArray_SetSize(uint32_t auiNewSize) throw();   // SetSize

    void* pScrapHeap;
    BSScript::Variable* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct FragmentStageData {
    uint32_t uiQuest;
    uint32_t uiStage;
};

// Files the allocations made in its scope under a memory context.  src: reasoned name
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class FragmentArgsLambda {
public:
    bool lambda_2389b5b4_op_call(ScriptArgumentArray& arArgs) const;

    const FragmentStageData* pData;
};

bool FragmentArgsLambda::lambda_2389b5b4_op_call(ScriptArgumentArray& arArgs) const
{
    MemoryContextScope context(0x12);
    arArgs.BSTArray_SetSize(1);
    uint32_t uiStage = pData->uiStage;
    BSScript::Variable var = BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kInt));
    var.SetInt(uiStage);
    BSScript::Variable& rArg = arArgs.pData[0];
    BSScript::TypeInfo type = var.varType;
    var.varType = rArg.varType;
    rArg.varType = type;
    uint64_t value = var.value.raw;
    var.value.raw = rArg.value.raw;
    rArg.value.raw = value;
    return true;
}
}   // namespace f4m_1413097b0

// @f4 0x1413098d0
// <lambda_c72710460c20a20e886a07d860aed384>::operator()   bgsgamescriptfragmenteventhandler.cpp:383
namespace f4m_1413098e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c96ea0[];   // "<null>"
extern const char DAT_142d8f098[];   // DAT_142d8f098

struct FormatBuffer_1413098e0
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

class Form_1413098e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

struct SceneAction_1413098e0
{
    uint32_t formID;
    uint32_t action;
};

Form_1413098e0* TESForm_GetFormByNumericID(uint32_t id);
void BSStringT_SPrintF(FormatBuffer_1413098e0* out, const char* format, ...);

void lambda_c7271046_op_call(SceneAction_1413098e0** data, BSFixedString* result)
{
    Form_1413098e0* form = TESForm_GetFormByNumericID((*data)->formID);
    FormatBuffer_1413098e0 text;
    text.pString = 0;
    text.length = 0;
    BSStringT_SPrintF(&text, DAT_142d8f098, !form ? DAT_142c96ea0 : form->GetName(), (*data)->formID, (*data)->action);
    *result = text.pString ? text.pString : DAT_142c4bb83;
}
}   // namespace f4m_1413098e0

// @f4 0x141309980
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()   bgsgamescriptfragmenteventhandler.cpp:431
namespace f4m_141309990 {
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()
// src: PC_PDB_2019 0x141309990
extern const char DAT_142c4bb83[]; // ""
extern const char DAT_142c96ea0[]; // "<null>"
extern const char DAT_142d8f0b4[]; // "begin"
extern const char DAT_142d8f0bc[]; // "end"
extern const char DAT_142d8f0c0[]; // "scene %s (%08X) %s"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const; // slot 58 (+0x1d0)
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    operator const char*() const { return pString ? pString : DAT_142c4bb83; }
    T cBuffer[N];
    T* pString;
    unsigned int uiLength;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

struct SceneInfo_141309990
{
    unsigned int uiFormID;
    int iState;
};

struct Lambda_141309990
{
    SceneInfo_141309990* pInfo;
    void operator()(BSFixedString& arOut) const;
};

void Lambda_141309990::operator()(BSFixedString& arOut) const
{
    TESForm* pForm = TESForm::GetFormByNumericID(pInfo->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(DAT_142d8f0c0, !pForm ? DAT_142c96ea0 : pForm->GetFormEditorID(), pInfo->uiFormID, pInfo->iState == 0 ? DAT_142d8f0b4 : DAT_142d8f0bc);
    arOut = buffer;
}
}   // namespace f4m_141309990

// @f4 0x141309a50
// <lambda_10a9a02b0a42abae558918086ec73866>::operator()   bgsgamescriptfragmenteventhandler.cpp:481
namespace f4m_141309a60 {
class BSFixedString
{
public:
	~BSFixedString();
	BSFixedString& operator=(const char* text);

	void* data;
};

extern const char DAT_142c4bb83[];

struct SceneForm_FUN_141309a60;

struct SceneFormVtbl_FUN_141309a60
{
	void* pad[0x3a];
	const char* (*GetEditorName)(SceneForm_FUN_141309a60* form);
};

struct SceneForm_FUN_141309a60
{
	SceneFormVtbl_FUN_141309a60* vt;
};

struct SceneState_FUN_141309a60
{
	uint32_t formId;
	uint32_t phase;
};

struct TextBuffer_FUN_141309a60
{
	TextBuffer_FUN_141309a60() : overflow(0), length(0) {}
	char data[0x400];
	char* overflow;
	int32_t length;
};

SceneForm_FUN_141309a60* TESForm_GetFormByNumericID(uint32_t formId);
void BSStringT_SPrintF(TextBuffer_FUN_141309a60* buffer, const char* format, ...);

static const char* NameOf(SceneForm_FUN_141309a60* form)
{
	if (!form)
		return "<null>";
	return form->vt->GetEditorName(form);
}

struct SceneRef_FUN_141309a60
{
	SceneState_FUN_141309a60* state;

	BSFixedString& lambda_10a9a02b_op_call(BSFixedString* out);
};

BSFixedString& SceneRef_FUN_141309a60::lambda_10a9a02b_op_call(BSFixedString* out)
{
	SceneForm_FUN_141309a60* form = TESForm_GetFormByNumericID(state->formId);
	TextBuffer_FUN_141309a60 buffer;
	const char* name = NameOf(form);
	BSStringT_SPrintF(&buffer, "scene %s (%08X) phase %u", name, state->formId, state->phase + 1);
	return *out = buffer.overflow ? buffer.overflow : DAT_142c4bb83;
}
}   // namespace f4m_141309a60

// @f4 0x141309b00
// <lambda_837b3483dbbb15d73d817d68e2c44104>::operator()   bgsgamescriptfragmenteventhandler.cpp:540
namespace f4m_141309b10 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct FUN_141309b10_Info {
    char unknown0[0x10];
    uint32_t id;
    uint32_t hasText;
};

struct FUN_141309b10_Owner {
    FUN_141309b10_Info* info;

    void lambda_837b3483_op_call(BSFixedString* result);
};

struct FUN_141309b10_Buffer {
    char inlineData[0x400];
    const char* text;
    uint32_t length;
};

void BSStringT_SPrintF(FUN_141309b10_Buffer* buffer, const char* format, uint32_t id, const char* name);

extern const char DAT_142d8f0bc[];
extern const char DAT_142c4bb83[];

// Formats a topic-info description with its id and begin marker into a buffer and stores it in the result string.
void FUN_141309b10_Owner::lambda_837b3483_op_call(BSFixedString* result)
{
    FUN_141309b10_Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF(&buffer, "topic info %08X %s", info->id, info->hasText == 0 ? "begin" : DAT_142d8f0bc);
    *result = buffer.text ? buffer.text : DAT_142c4bb83;
}
}   // namespace f4m_141309b10

// @f4 0x14130c580
// `anonymous namespace'::BuildFragmentEventArgs<<lambda_17fdcae3606b8085000ffc56577dac11>,<lambda_44d85ecd6175de7e9a3f9e6d25689f33> >   bgsgamescriptfragmenteventhandler.cpp:50
namespace f4m_14130c590 {
struct Variable;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t tls_index;

struct AllocationContextScope_14130c930
{
    int32_t previous;   

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct Variable_14130c930
{
    uint64_t unk00;   
    uint64_t unk08;   
};

struct Object_14130c930;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool lambda_17fdcae3_op_call(const void* source, Object_14130c930* destination);
bool lambda_44d85ecd_op_call(const void* source, Object_14130c930* destination);
bool BSTArray_SetSize(Object_14130c930* array, uint32_t count);
void BSScript_Variable_Assign(Variable_14130c930* destination, const Variable_14130c930& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object_14130c930
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c590
bool BuildFragmentEventArgs_f(const void* infoSource, const void* argSource, Object_14130c930* arArgs)
{
    AllocationContextScope_14130c930 scope;
    scope.Enter(0x12);

    Object_14130c930 infoArgs;
    infoArgs.Construct();

    bool succeeded = lambda_17fdcae3_op_call(infoSource, &infoArgs);
    if (succeeded)
    {
        Object_14130c930 fragmentArgs;
        fragmentArgs.Construct();

        succeeded = lambda_44d85ecd_op_call(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace f4m_14130c590

// @f4 0x14130c750
// `anonymous namespace'::BuildFragmentEventArgs<<lambda_2389b5b475484e1f5efbc4d563a90f36>,<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4> >   bgsgamescriptfragmenteventhandler.cpp:50
namespace f4m_14130c760 {
struct Variable;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t tls_index;

struct AllocationContextScope_14130c930
{
    int32_t previous;   

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct Variable_14130c930
{
    uint64_t unk00;   
    uint64_t unk08;   
};

struct Object_14130c930;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool lambda_2389b5b4_op_call(const void* source, Object_14130c930* destination);
bool lambda_53c4cd4f_op_call(const void* source, Object_14130c930* destination);
bool BSTArray_SetSize(Object_14130c930* array, uint32_t count);
void BSScript_Variable_Assign(Variable_14130c930* destination, const Variable_14130c930& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object_14130c930
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c760
bool BuildFragmentEventArgs_2(const void* infoSource, const void* argSource, Object_14130c930* arArgs)
{
    AllocationContextScope_14130c930 scope;
    scope.Enter(0x12);

    Object_14130c930 infoArgs;
    infoArgs.Construct();

    bool succeeded = lambda_2389b5b4_op_call(infoSource, &infoArgs);
    if (succeeded)
    {
        Object_14130c930 fragmentArgs;
        fragmentArgs.Construct();

        succeeded = lambda_53c4cd4f_op_call(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace f4m_14130c760

// @f4 0x14130c920
// `anonymous namespace'::BuildFragmentEventArgs<<lambda_cd67d97738a4cbd85866e87a679650e3>,<lambda_74a5677d8445429941d293114f04ff81> >   bgsgamescriptfragmenteventhandler.cpp:50
namespace f4m_14130c930 {
struct Variable;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t tls_index;

struct AllocationContextScope_14130c930
{
    int32_t previous;   

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct Variable_14130c930
{
    uint64_t unk00;   
    uint64_t unk08;   
};

struct Object_14130c930;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool lambda_cd67d977_op_call(const void* source, Object_14130c930* destination);
bool lambda_74a5677d_op_call(const void* source, Object_14130c930* destination);
bool BSTArray_SetSize(Object_14130c930* array, uint32_t count);
void BSScript_Variable_Assign(Variable_14130c930* destination, const Variable_14130c930& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object_14130c930
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c930
bool BuildFragmentEventArgs_3(const void* infoSource, const void* argSource, Object_14130c930* arArgs)
{
    AllocationContextScope_14130c930 scope;
    scope.Enter(0x12);

    Object_14130c930 infoArgs;
    infoArgs.Construct();

    bool succeeded = lambda_cd67d977_op_call(infoSource, &infoArgs);
    if (succeeded)
    {
        Object_14130c930 fragmentArgs;
        fragmentArgs.Construct();

        succeeded = lambda_74a5677d_op_call(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace f4m_14130c930

// @f4 0x14130d540
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c8   functional:515
namespace f4m_14130d550 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f158;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f158), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*lambda);
}
}   // namespace f4m_14130d550

// @f4 0x14130d6b0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d2568   functional:515
namespace f4m_14130d6c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f118), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc_14130d6c0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*lambda);
}
}   // namespace f4m_14130d6c0

// @f4 0x14130d750
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a004   functional:515
namespace f4m_14130d760 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f2d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc_14130d760(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*lambda);
}
}   // namespace f4m_14130d760

// @f4 0x14130d820
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963   functional:515
namespace f4m_14130d830 {
// src: RTTI. std::function<bool (BSScrapArray<BSScript::Variable>&)> taking a lambda (lambda_672a9e28...) with
// BSTThreadScrapSTLAllocator: VS2012 <functional> _Func_class::_Do_alloc, which allocates the
// _Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&> from the
// thread scrap heap, constructs it from the lambda and stores it as the function's implementation.

extern const void* DAT_142d8f318;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return static_cast<T*>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda672a9e28
{
    void* capture00;
    void* capture08;
};

struct Lambda672a9e28FuncImpl
{
    Lambda672a9e28FuncImpl(const Lambda672a9e28& func,
        const BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>& al = BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>())
        : vftable(&DAT_142d8f318), callee(func), allocator(al)
    {
    }

    const void* vftable;
    Lambda672a9e28 callee;
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> allocator;
};

struct ScrapVariableArrayFunction
{
    void _Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax);

    void* space[3];                  // small-object storage
    Lambda672a9e28FuncImpl* impl;    // 18
};

void ScrapVariableArrayFunction::_Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax)
{
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> al = ax;
    Lambda672a9e28FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) Lambda672a9e28FuncImpl(val);
}
}   // namespace f4m_14130d830

// @f4 0x14130d8c0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04   functional:515
namespace f4m_14130d8d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f218;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f218), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d293114f04ff81>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc_14130d8d0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*lambda);
}
}   // namespace f4m_14130d8d0

// @f4 0x14130d960
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b   functional:515
namespace f4m_14130d970 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f1d8;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f1d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc_14130d970(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*lambda);
}
}   // namespace f4m_14130d970

// @f4 0x14130da60
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055f   functional:515
namespace f4m_14130da70 {
extern const unsigned char DAT_142d8f298[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
void* ScrapHeap_Allocate(void* heap, size_t bytes, size_t alignment);

// Callable layout allocated inside the function implementation.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;
    void* event;
    void* owner;
    unsigned char reserved[8];
};

// Function object holding the implementation pointer at offset 0x18.  // src: PDB 1.10.155
struct FuncClass
{
    unsigned char reserved[0x18];
    FuncImpl* impl;
};

// Two captured pointers of the event-handler lambda.  // src: PDB 1.10.155
struct Callable
{
    void* event;
    void* owner;
};

// Stateless scrap allocator forwarded to the allocation hook.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
};

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// Allocates the callable in a scrap block and installs it in the function object.  // src: PDB 1.10.155
void std_Func_class_Do_alloc_2(FuncClass* self, Callable* value, ThreadScrapAllocator allocator)
{
    FuncClass* p = self;
    Guard guard;
    guard.state = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    FuncImpl* impl = (FuncImpl*)ScrapHeap_Allocate(heap, sizeof(FuncImpl), __alignof(FuncImpl));
    if (impl != nullptr)
    {
        impl->vftable = DAT_142d8f298;
        impl->event = value->event;
        impl->owner = value->owner;
        p->impl = impl;
    }
    else
        p->impl = nullptr;
}
}   // namespace f4m_14130da70

// @f4 0x14130dd80
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_099db76688b3e7d9a1ba0689b7c86b3f> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130dd90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f158;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f158), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc_14130dd90(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*lambda);
}
}   // namespace f4m_14130dd90

// @f4 0x14130de50
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_443487bcb1670fdeccb22dd4dfbf70cd> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130de60 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f258;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_443487bc {
    explicit ScriptArrayCallbackImpl_443487bc(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f258), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_443487bc_ResetAlloc_14130de60(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_443487bc));
    function->impl = new (block) ScriptArrayCallbackImpl_443487bc(*lambda);
}
}   // namespace f4m_14130de60

// @f4 0x14130def0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_44d85ecd6175de7e9a3f9e6d25689f33> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130df00 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f118), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc_14130df00(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*lambda);
}
}   // namespace f4m_14130df00

// @f4 0x14130df90
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130dfa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f2d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc_14130dfa0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*lambda);
}
}   // namespace f4m_14130dfa0

// @f4 0x14130e060
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_672a9e28d3924c6c989b92853963f20f> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130e070 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f318;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_672a9e28 {
    explicit ScriptArrayCallbackImpl_672a9e28(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f318), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_672a9e28_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_672a9e28));
    function->impl = new (block) ScriptArrayCallbackImpl_672a9e28(*lambda);
}
}   // namespace f4m_14130e070

// @f4 0x14130e100
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_74a5677d8445429941d293114f04ff81> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130e110 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f218;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f218), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d293114f04ff81>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc_14130e110(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*lambda);
}
}   // namespace f4m_14130e110

// @f4 0x14130e1a0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_79fdf6b8350d099fe950940aa51b4afc> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130e1b0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f1d8;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f1d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc_14130e1b0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*lambda);
}
}   // namespace f4m_14130e1b0

// @f4 0x14130e2a0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14130e2b0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f298;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_eaa26a7c {
    explicit ScriptArrayCallbackImpl_eaa26a7c(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f298), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_eaa26a7c_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_eaa26a7c));
    function->impl = new (block) ScriptArrayCallbackImpl_eaa26a7c(*lambda);
}
}   // namespace f4m_14130e2b0

// @f4 0x14130fad0
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fae0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14130fae0 {
    const void* const* vftable;

    EventSink14130fae0* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14130fae0* EventSink14130fae0::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14130fae0

// @f4 0x14130fb20
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_14130fb30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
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
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fb30

// @f4 0x14130fb70
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fb80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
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
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fb80

// @f4 0x14130fbc0
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fbd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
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
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fbd0

// @f4 0x14130fc10
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fc20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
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
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fc20

// @f4 0x14130fc60
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_14130fc70 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c9bd48[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14130fc70 {
    const void* const* vftable;

    EventSink14130fc70* std_Func_impl_scalar_deleting_destructor_6(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14130fc70* EventSink14130fc70::std_Func_impl_scalar_deleting_destructor_6(uint32_t flags)
{
    vftable = DAT_142c9bd48;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14130fc70

// @f4 0x14130fcb0
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fcc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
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
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fcc0

// @f4 0x14130fd00
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fd10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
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
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fd10

// @f4 0x14130fd50
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fd60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_9(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fd60

// @f4 0x14130fda0
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_14130fdb0 {
struct StringCallback
{
    const void* vtable;
};

struct MemoryManager;
extern const char DAT_142c9bd48;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

StringCallback* std_Func_impl_scalar_deleting_destructor_10(StringCallback* callback, uint32_t flags)
{
    callback->vtable = &DAT_142c9bd48;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_14130fdb0

// @f4 0x14130fdf0
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_14130fe00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_11(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fe00

// @f4 0x14130fe40
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fe50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ca2068[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArgumentCallable
{
    const void* dispatch;

    ScriptArgumentCallable* std_Func_impl_scalar_deleting_destructor_12(uint8_t deleteFlags);
};

ScriptArgumentCallable* ScriptArgumentCallable::std_Func_impl_scalar_deleting_destructor_12(uint8_t deleteFlags)
{
    dispatch = DAT_142ca2068;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14130fe50

// @f4 0x141310090
// GameScript::FragmentEventHandler::`scalar deleting destructor'
namespace f4m_1413100a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_FragmentEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_FragmentEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_FragmentEventHandler_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413100a0

// @f4 0x141310140
// BSScript::TypeTraits<BGSRefAlias const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_141310150 {
void BSScript_Internal_CreateVarFromValue_2(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_2(apThis);
	return apThis;
}
}   // namespace f4m_141310150

// @f4 0x141310160
// BSScript::TypeTraits<TESPackage const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_141310170 {
void BSScript_Internal_CreateVarFromValue_3(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_3(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_3(apThis);
	return apThis;
}
}   // namespace f4m_141310170

// @f4 0x1413102c0
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413102d0 {
// vtable of std::_Func_impl<_Callable_obj<lambda_099db766...>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f158;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f158;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413102d0

// @f4 0x141310340
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_141310350 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f418;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f418;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141310350

// @f4 0x1413103c0
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413103d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f258;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f258;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413103d0

// @f4 0x141310440
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310450 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f118;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141310450

// @f4 0x1413104c0
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413104d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f2d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413104d0

// @f4 0x141310540
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_141310550 {
class HeapManager;
class ScrapHeap;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142d8f398[];

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, void, BSFixedString&>, written out
// as a stand-in. src: RTTI

// _Func_base: only the vtable pointer.
struct FuncBase {
    const void* const* vtable;
    FuncBase(const void* const* table) : vtable(table) {}
};

// _Callable_obj of a lambda with one 8-byte capture.
struct LambdaCallable {
    const void* capture;
    LambdaCallable(const LambdaCallable& other) : capture(other.capture) {}
};

// BSTThreadScrapSTLAllocator rebound to the 0x18-byte _Func_impl: stateless, allocates from the thread's scrap heap.
// Its user-declared destructor gives the default-argument temporary in the copy an unwind state.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * 0x18, 8);
    }
};

struct LambdaFuncImpl : FuncBase {
    LambdaCallable callee;
    ScrapAllocator allocator;

    LambdaFuncImpl(const LambdaCallable& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(DAT_142d8f398), callee(value), allocator(alloc)
    {
    }

    LambdaFuncImpl* std_Func_impl_Copy(void* where);
};

// _Copy: clones the callable into where, or into a new scrap-heap block when where is null.
LambdaFuncImpl* LambdaFuncImpl::std_Func_impl_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    ::new (where) LambdaFuncImpl(callee);
    return static_cast<LambdaFuncImpl*>(where);
}
}   // namespace f4m_141310550

// @f4 0x1413105c0
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413105d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f318;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f318;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413105d0

// @f4 0x141310640
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310650 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f218;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d293114f04ff81>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f218;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141310650

// @f4 0x1413106c0
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413106d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f1d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f1d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413106d0

// @f4 0x141310740
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_141310750 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f4d8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f4d8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141310750

// @f4 0x1413107c0
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_1413107d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f358;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f358;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413107d0

// @f4 0x141310840
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310850 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f298;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f298;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141310850

// @f4 0x141310b00
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310b10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_099db766...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda099db766FuncImpl
{
    virtual Lambda099db766FuncImpl* _Copy(void* where) = 0;
    virtual Lambda099db766FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda099db766FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda099db766FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310b10

// @f4 0x141310b60
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_141310b70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_10a9a02b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda10a9a02bFuncImpl
{
    virtual Lambda10a9a02bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda10a9a02bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda10a9a02bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda10a9a02bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310b70

// @f4 0x141310bc0
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310bd0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_443487bc...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda443487bcFuncImpl
{
    virtual Lambda443487bcFuncImpl* _Copy(void* where) = 0;
    virtual Lambda443487bcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda443487bcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda443487bcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310bd0

// @f4 0x141310c20
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310c30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_44d85ecd...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda44d85ecdFuncImpl
{
    virtual Lambda44d85ecdFuncImpl* _Copy(void* where) = 0;
    virtual Lambda44d85ecdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda44d85ecdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda44d85ecdFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310c30

// @f4 0x141310c80
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310c90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_53c4cd4f...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda53c4cd4fFuncImpl
{
    virtual Lambda53c4cd4fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda53c4cd4fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda53c4cd4fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda53c4cd4fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310c90

// @f4 0x141310ce0
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_141310cf0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5b7ab3e5...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda5b7ab3e5FuncImpl
{
    virtual Lambda5b7ab3e5FuncImpl* _Copy(void* where) = 0;
    virtual Lambda5b7ab3e5FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5b7ab3e5FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5b7ab3e5FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310cf0

// @f4 0x141310d40
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310d50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_672a9e28...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda672a9e28FuncImpl
{
    virtual Lambda672a9e28FuncImpl* _Copy(void* where) = 0;
    virtual Lambda672a9e28FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda672a9e28FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda672a9e28FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310d50

// @f4 0x141310da0
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310db0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_74a5677d...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda74a5677dFuncImpl
{
    virtual Lambda74a5677dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda74a5677dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda74a5677dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda74a5677dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310db0

// @f4 0x141310e00
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310e10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_79fdf6b8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda79fdf6b8FuncImpl
{
    virtual Lambda79fdf6b8FuncImpl* _Copy(void* where) = 0;
    virtual Lambda79fdf6b8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda79fdf6b8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda79fdf6b8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310e10

// @f4 0x141310e60
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_141310e70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_837b3483...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda837b3483FuncImpl
{
    virtual Lambda837b3483FuncImpl* _Copy(void* where) = 0;
    virtual Lambda837b3483FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda837b3483FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda837b3483FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310e70

// @f4 0x141310ec0
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_141310ed0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c7271046...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac7271046FuncImpl
{
    virtual Lambdac7271046FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac7271046FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac7271046FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac7271046FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310ed0

// @f4 0x141310f20
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310f30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eaa26a7c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaeaa26a7cFuncImpl
{
    virtual Lambdaeaa26a7cFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeaa26a7cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeaa26a7cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeaa26a7cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310f30

// @f4 0x141311100
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311110 {
extern "C" void BuildFragmentEventArgs_f(void* rcx, void* rdx, void* r8);

void std_Func_impl_Do_call(void* rcx, void* rdx, void* r8) {
    void* r8_val = rdx;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    BuildFragmentEventArgs_f(rcx_val, rdx_val, r8_val);
}
}   // namespace f4m_141311110

// @f4 0x141311110
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_141311120 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_10a9a02b_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_10a9a02b_op_call(&apArg1->m8);
}
}   // namespace f4m_141311120

// @f4 0x141311120
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311130 {
// src: PDB 1.10.155
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_call

bool BuildFragmentEventArgs_3(void *arg0, void *arg1, void *arg2);

struct FuncImplStorage {
	void *unk0;
	void *infoArgs;
	void *fragmentArgs;
};

bool std_Func_impl_Do_call_3(FuncImplStorage *func, void *args) {
	return BuildFragmentEventArgs_3(func->infoArgs, func->fragmentArgs, args);
}
}   // namespace f4m_141311130

// @f4 0x141311130
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311140 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_44d85ecd_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_44d85ecd_op_call(&apArg1->m8);
}
}   // namespace f4m_141311140

// @f4 0x141311140
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311150 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_53c4cd4f_op_call(void*);

void std_Func_impl_Do_call_5(Object* apArg1)
{
    lambda_53c4cd4f_op_call(&apArg1->m8);
}
}   // namespace f4m_141311150

// @f4 0x141311150
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_141311160 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_5b7ab3e5_op_call(void*);

void std_Func_impl_Do_call_6(Object* apArg1)
{
    lambda_5b7ab3e5_op_call(&apArg1->m8);
}
}   // namespace f4m_141311160

// @f4 0x141311160
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311170 {
extern "C" void BuildFragmentEventArgs_2(void* rcx, void* rdx, void* r8);

void std_Func_impl_Do_call_7(void* rcx, void* rdx, void* r8) {
    void* r8_val = rdx;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    BuildFragmentEventArgs_2(rcx_val, rdx_val, r8_val);
}
}   // namespace f4m_141311170

// @f4 0x141311170
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311180 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_74a5677d_op_call(void*);

void std_Func_impl_Do_call_8(Object* apArg1)
{
    lambda_74a5677d_op_call(&apArg1->m8);
}
}   // namespace f4m_141311180

// @f4 0x141311180
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311190 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_79fdf6b8_op_call(void*);

void std_Func_impl_Do_call_9(Object* apArg1)
{
    lambda_79fdf6b8_op_call(&apArg1->m8);
}
}   // namespace f4m_141311190

// @f4 0x141311190
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_1413111a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_837b3483_op_call(void*);

void std_Func_impl_Do_call_10(Object* apArg1)
{
    lambda_837b3483_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111a0

// @f4 0x1413111a0
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_1413111b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c7271046_op_call(void*);

void std_Func_impl_Do_call_11(Object* apArg1)
{
    lambda_c7271046_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111b0

// @f4 0x1413111b0
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413111c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_eaa26a7c_op_call(void*);

void std_Func_impl_Do_call_12(Object* apArg1)
{
    lambda_eaa26a7c_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111c0

// @f4 0x141311200
// std::_Callable_base<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>::_Get   xrefwrap:326
namespace f4m_141311210 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_141311210

// @f4 0x141311210
// std::_Callable_base<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>::_Get   xrefwrap:321
namespace f4m_141311220 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141311220

// @f4 0x141311220
// std::_Callable_base<<lambda_10a9a02b0a42abae558918086ec73866>,0>::_Get   xrefwrap:326
namespace f4m_141311230 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_141311230

// @f4 0x141311230
// std::_Callable_base<<lambda_10a9a02b0a42abae558918086ec73866>,0>::_Get   xrefwrap:321
namespace f4m_141311240 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_141311240

// @f4 0x141311240
// std::_Callable_base<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>::_Get   xrefwrap:326
namespace f4m_141311250 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_141311250

// @f4 0x141311250
// std::_Callable_base<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>::_Get   xrefwrap:321
namespace f4m_141311260 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_141311260

// @f4 0x141311260
// std::_Callable_base<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>::_Get   xrefwrap:326
namespace f4m_141311270 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_141311270

// @f4 0x141311270
// std::_Callable_base<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>::_Get   xrefwrap:321
namespace f4m_141311280 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_141311280

// @f4 0x141311280
// std::_Callable_base<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>::_Get   xrefwrap:326
namespace f4m_141311290 {
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_141311290

// @f4 0x141311290
// std::_Callable_base<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>::_Get   xrefwrap:321
namespace f4m_1413112a0 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_1413112a0

// @f4 0x1413112a0
// std::_Callable_base<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>::_Get   xrefwrap:326
namespace f4m_1413112b0 {
void* std_Callable_base_Get_11(void* value)
{
    return value;
}
}   // namespace f4m_1413112b0

// @f4 0x1413112b0
// std::_Callable_base<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>::_Get   xrefwrap:321
namespace f4m_1413112c0 {
void* std_Callable_base_Get_12(void* value)
{
    return value;
}
}   // namespace f4m_1413112c0

// @f4 0x1413112c0
// std::_Callable_base<<lambda_672a9e28d3924c6c989b92853963f20f>,0>::_Get   xrefwrap:326
namespace f4m_1413112d0 {
void* std_Callable_base_Get_13(void* value)
{
    return value;
}
}   // namespace f4m_1413112d0

// @f4 0x1413112d0
// std::_Callable_base<<lambda_672a9e28d3924c6c989b92853963f20f>,0>::_Get   xrefwrap:321
namespace f4m_1413112e0 {
void* std_Callable_base_Get_14(void* value)
{
    return value;
}
}   // namespace f4m_1413112e0

// @f4 0x1413112e0
// std::_Callable_base<<lambda_74a5677d8445429941d293114f04ff81>,0>::_Get   xrefwrap:326
namespace f4m_1413112f0 {
void* std_Callable_base_Get_15(void* value)
{
    return value;
}
}   // namespace f4m_1413112f0

// @f4 0x1413112f0
// std::_Callable_base<<lambda_74a5677d8445429941d293114f04ff81>,0>::_Get   xrefwrap:321
namespace f4m_141311300 {
void* std_Callable_base_Get_16(void* value)
{
    return value;
}
}   // namespace f4m_141311300

// @f4 0x141311300
// std::_Callable_base<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>::_Get   xrefwrap:326
namespace f4m_141311310 {
void* std_Callable_base_Get_17(void* value)
{
    return value;
}
}   // namespace f4m_141311310

// @f4 0x141311310
// std::_Callable_base<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>::_Get   xrefwrap:321
namespace f4m_141311320 {
void* std_Callable_base_Get_18(void* value)
{
    return value;
}
}   // namespace f4m_141311320

// @f4 0x141311320
// std::_Callable_base<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>::_Get   xrefwrap:326
namespace f4m_141311330 {
void* std_Callable_base_Get_19(void* value)
{
    return value;
}
}   // namespace f4m_141311330

// @f4 0x141311330
// std::_Callable_base<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>::_Get   xrefwrap:321
namespace f4m_141311340 {
void* std_Callable_base_Get_20(void* value)
{
    return value;
}
}   // namespace f4m_141311340

// @f4 0x141311340
// std::_Callable_base<<lambda_c72710460c20a20e886a07d860aed384>,0>::_Get   xrefwrap:326
namespace f4m_141311350 {
void* std_Callable_base_Get_21(void* value)
{
    return value;
}
}   // namespace f4m_141311350

// @f4 0x141311350
// std::_Callable_base<<lambda_c72710460c20a20e886a07d860aed384>,0>::_Get   xrefwrap:321
namespace f4m_141311360 {
void* std_Callable_base_Get_22(void* value)
{
    return value;
}
}   // namespace f4m_141311360

// @f4 0x141311360
// std::_Callable_base<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>::_Get   xrefwrap:326
namespace f4m_141311370 {
void* std_Callable_base_Get_23(void* value)
{
    return value;
}
}   // namespace f4m_141311370

// @f4 0x141311370
// std::_Callable_base<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>::_Get   xrefwrap:321
namespace f4m_141311380 {
void* std_Callable_base_Get_24(void* value)
{
    return value;
}
}   // namespace f4m_141311380

// @f4 0x141311400
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311410 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311410

// @f4 0x141311410
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_141311420 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311420

// @f4 0x141311420
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311430 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311430

// @f4 0x141311430
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311440 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311440

// @f4 0x141311440
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311450 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311450

// @f4 0x141311450
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_141311460 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311460

// @f4 0x141311460
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311470 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311470

// @f4 0x141311470
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311480 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311480

// @f4 0x141311480
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311490 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311490

// @f4 0x141311490
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_1413114a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114a0

// @f4 0x1413114a0
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_1413114b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114b0

// @f4 0x1413114b0
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413114c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114c0

// @f4 0x141311510
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311520 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f158;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f158;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311520

// @f4 0x141311590
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_1413115a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f418;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f418;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413115a0

// @f4 0x141311610
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311620 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f258;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f258;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311620

// @f4 0x141311690
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413116a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f118;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413116a0

// @f4 0x141311710
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311720 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f2d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311720

// @f4 0x141311790
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_1413117a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f398;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5b7ab3e59f7cb440b252086626e4a60d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_5b7ab3e5_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f398;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413117a0

// @f4 0x141311810
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311820 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f318;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f318;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311820

// @f4 0x141311890
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413118a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f218;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d293114f04ff81>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f218;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413118a0

// @f4 0x141311910
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311920 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f1d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f1d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311920

// @f4 0x141311990
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_1413119a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f4d8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f4d8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413119a0

// @f4 0x141311a10
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_141311a20 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f358;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f358;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141311a20

// @f4 0x141311a90
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311aa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f298;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f298;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311aa0

// @f4 0x141311da0
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311db0 {
// src: reasoned name

extern unsigned char DAT_14380c6b0[];

void* std_Func_impl_Target_type_3()
{
    return DAT_14380c6b0;
}
}   // namespace f4m_141311db0

// @f4 0x141311db0
// std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311dc0 {
// src: reasoned name

extern unsigned char DAT_14380c570[];

void* std_Func_impl_Target_type_4()
{
    return DAT_14380c570;
}
}   // namespace f4m_141311dc0

// @f4 0x141311dc0
// std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311dd0 {
// src: reasoned name

extern unsigned char DAT_14380c730[];

void* std_Func_impl_Target_type_5()
{
    return DAT_14380c730;
}
}   // namespace f4m_141311dd0

// @f4 0x141311dd0
// std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_141311de0 {
// src: reasoned name

extern unsigned char DAT_14380c7f0[];

void* std_Func_impl_Target_type_6()
{
    return DAT_14380c7f0;
}
}   // namespace f4m_141311de0

// @f4 0x141311de0
// std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311df0 {
// src: reasoned name

extern unsigned char DAT_14380c770[];

void* std_Func_impl_Target_type_7()
{
    return DAT_14380c770;
}
}   // namespace f4m_141311df0

// @f4 0x141311df0
// std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311e00 {
// src: reasoned name

extern unsigned char DAT_14380c670[];

void* std_Func_impl_Target_type_8()
{
    return DAT_14380c670;
}
}   // namespace f4m_141311e00

// @f4 0x141311e00
// std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311e10 {
// src: reasoned name

extern unsigned char DAT_14380c630[];

void* std_Func_impl_Target_type_9()
{
    return DAT_14380c630;
}
}   // namespace f4m_141311e10

// @f4 0x141311e10
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_141311e20 {
// src: reasoned name

extern unsigned char DAT_14380c930[];

void* std_Func_impl_Target_type_10()
{
    return DAT_14380c930;
}
}   // namespace f4m_141311e20

// @f4 0x141311e20
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_141311e30 {
// src: reasoned name

extern unsigned char DAT_14380c7b0[];

void* std_Func_impl_Target_type_11()
{
    return DAT_14380c7b0;
}
}   // namespace f4m_141311e30

// @f4 0x141311e30
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311e40 {
// src: reasoned name

extern unsigned char DAT_14380c6f0[];

void* std_Func_impl_Target_type_12()
{
    return DAT_14380c6f0;
}
}   // namespace f4m_141311e40

// @f4 0x141311eb0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141311ec0 {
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
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141311ec0

// @f4 0x141311f00
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_141311f10 {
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
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141311f10

// @f4 0x141311f50
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141311f60 {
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
}   // namespace f4m_141311f60

// @f4 0x141311fa0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141311fb0 {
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
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141311fb0

// @f4 0x141311ff0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141312000 {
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
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312000

// @f4 0x141312040
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_141312050 {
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
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312050

// @f4 0x141312090
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413120a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_7(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413120a0

// @f4 0x1413120e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413120f0 {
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
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413120f0

// @f4 0x141312130
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141312140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312140

// @f4 0x141312180
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_141312190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312190

// @f4 0x1413121d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_1413121e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413121e0

// @f4 0x141312220
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141312230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_12(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312230

// @f4 0x1413123b0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413123c0 {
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
}   // namespace f4m_1413123c0

// @f4 0x141312400
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_141312410 {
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
}   // namespace f4m_141312410

// @f4 0x141312450
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141312460 {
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
}   // namespace f4m_141312460

// @f4 0x1413124a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_44d85ecd6175de7e9a3f9e6d25689f33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413124b0 {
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
}   // namespace f4m_1413124b0

// @f4 0x1413124f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141312500 {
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
}   // namespace f4m_141312500

// @f4 0x141312540
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_141312550 {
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
}   // namespace f4m_141312550

// @f4 0x141312590
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_672a9e28d3924c6c989b92853963f20f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413125a0 {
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
}   // namespace f4m_1413125a0

// @f4 0x1413125e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_74a5677d8445429941d293114f04ff81>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413125f0 {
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
}   // namespace f4m_1413125f0

// @f4 0x141312630
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141312640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_9(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312640

// @f4 0x141312680
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_141312690 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_10(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312690

// @f4 0x1413126d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_1413126e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_11(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413126e0

// @f4 0x141312720
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141312730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_12(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312730

// @f4 0x142ad2ea0
// `anonymous namespace'::`dynamic initializer for 'OnActionEventC''   bgsgamescriptfragmenteventhandler.cpp:32
namespace f4m_142ad2eb0 {
class BSFixedString;

extern BSFixedString OnActionEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnActionEventC();
extern int atexit_f(void (*cleanup)());

void init_OnActionEventC()
{
    BSFixedString_ctor(&OnActionEventC_f, "OnAction");
    atexit_f(destroy_OnActionEventC);
}
}   // namespace f4m_142ad2eb0

// @f4 0x142ad2ed0
// `anonymous namespace'::`dynamic initializer for 'OnBeginEventC''   bgsgamescriptfragmenteventhandler.cpp:33
namespace f4m_142ad2ee0 {
class BSFixedString;

extern BSFixedString OnBeginEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnBeginEventC();
extern int atexit_f(void (*cleanup)());

void init_OnBeginEventC()
{
    BSFixedString_ctor(&OnBeginEventC_f, "OnBegin");
    atexit_f(destroy_OnBeginEventC);
}
}   // namespace f4m_142ad2ee0

// @f4 0x142ad2f00
// `anonymous namespace'::`dynamic initializer for 'OnChangeEventC''   bgsgamescriptfragmenteventhandler.cpp:34
namespace f4m_142ad2f10 {
class BSFixedString;

extern BSFixedString OnChangeEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnChangeEventC();
extern int atexit_f(void (*cleanup)());

void init_OnChangeEventC()
{
    BSFixedString_ctor(&OnChangeEventC_f, "OnChange");
    atexit_f(destroy_OnChangeEventC);
}
}   // namespace f4m_142ad2f10

// @f4 0x142ad2f30
// `anonymous namespace'::`dynamic initializer for 'OnEndEventC''   bgsgamescriptfragmenteventhandler.cpp:35
namespace f4m_142ad2f40 {
class BSFixedString;

extern BSFixedString OnEndEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnEndEventC();
extern int atexit_f(void (*cleanup)());

void init_OnEndEventC()
{
    BSFixedString_ctor(&OnEndEventC_f, "OnEnd");
    atexit_f(destroy_OnEndEventC);
}
}   // namespace f4m_142ad2f40

// @f4 0x142ad2f60
// `anonymous namespace'::`dynamic initializer for 'OnEntryRunEventC''   bgsgamescriptfragmenteventhandler.cpp:36
namespace f4m_142ad2f70 {
class BSFixedString;

extern BSFixedString OnEntryRunEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnEntryRunEventC();
extern int atexit_f(void (*cleanup)());

void init_OnEntryRunEventC()
{
    BSFixedString_ctor(&OnEntryRunEventC_f, "OnEntryRun");
    atexit_f(destroy_OnEntryRunEventC);
}
}   // namespace f4m_142ad2f70

// @f4 0x142ad2f90
// `anonymous namespace'::`dynamic initializer for 'OnMenuItemRunEventC''   bgsgamescriptfragmenteventhandler.cpp:37
namespace f4m_142ad2fa0 {
class BSFixedString;

extern BSFixedString OnMenuItemRunEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnMenuItemRunEventC();
extern int atexit_f(void (*cleanup)());

void init_OnMenuItemRunEventC()
{
    BSFixedString_ctor(&OnMenuItemRunEventC_f, "OnMenuItemRun");
    atexit_f(destroy_OnMenuItemRunEventC);
}
}   // namespace f4m_142ad2fa0

// @f4 0x142ad2fc0
// `anonymous namespace'::`dynamic initializer for 'OnPhaseBeginEventC''   bgsgamescriptfragmenteventhandler.cpp:38
namespace f4m_142ad2fd0 {
class BSFixedString;

extern BSFixedString OnPhaseBeginEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnPhaseBeginEventC();
extern int atexit_f(void (*cleanup)());

void init_OnPhaseBeginEventC()
{
    BSFixedString_ctor(&OnPhaseBeginEventC_f, "OnPhaseBegin");
    atexit_f(destroy_OnPhaseBeginEventC);
}
}   // namespace f4m_142ad2fd0

// @f4 0x142ad2ff0
// `anonymous namespace'::`dynamic initializer for 'OnPhaseEndEventC''   bgsgamescriptfragmenteventhandler.cpp:39
namespace f4m_142ad3000 {
class BSFixedString;

extern BSFixedString OnPhaseEndEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnPhaseEndEventC();
extern int atexit_f(void (*cleanup)());

void init_OnPhaseEndEventC()
{
    BSFixedString_ctor(&OnPhaseEndEventC_f, "OnPhaseEnd");
    atexit_f(destroy_OnPhaseEndEventC);
}
}   // namespace f4m_142ad3000

// @f4 0x142ad3020
// `anonymous namespace'::`dynamic initializer for 'OnStageSetEventC''   bgsgamescriptfragmenteventhandler.cpp:40
namespace f4m_142ad3030 {
class BSFixedString;

extern BSFixedString OnStageSetEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnStageSetEventC();
extern int atexit_f(void (*cleanup)());

void init_OnStageSetEventC()
{
    BSFixedString_ctor(&OnStageSetEventC_f, "OnStageSet");
    atexit_f(destroy_OnStageSetEventC);
}
}   // namespace f4m_142ad3030

// @f4 0x142ad3050
// `anonymous namespace'::`dynamic initializer for 'OnStartEventC''   bgsgamescriptfragmenteventhandler.cpp:41
namespace f4m_142ad3060 {
class BSFixedString;

extern BSFixedString OnStartEventC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_OnStartEventC();
extern int atexit_f(void (*cleanup)());

void init_OnStartEventC()
{
    BSFixedString_ctor(&OnStartEventC_f, "OnStart");
    atexit_f(destroy_OnStartEventC);
}
}   // namespace f4m_142ad3060

// @f4 0x142bf72d0
// `anonymous namespace'::`dynamic atexit destructor for 'OnActionEventC''
namespace f4m_142bf72e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnActionEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnActionEventC() { BSFixedString_dtor(&OnActionEventC_f); }
}   // namespace f4m_142bf72e0

// @f4 0x142bf72e0
// `anonymous namespace'::`dynamic atexit destructor for 'OnBeginEventC''
namespace f4m_142bf72f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnBeginEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnBeginEventC() { BSFixedString_dtor(&OnBeginEventC_f); }
}   // namespace f4m_142bf72f0

// @f4 0x142bf72f0
// `anonymous namespace'::`dynamic atexit destructor for 'OnChangeEventC''
namespace f4m_142bf7300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnChangeEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnChangeEventC() { BSFixedString_dtor(&OnChangeEventC_f); }
}   // namespace f4m_142bf7300

// @f4 0x142bf7300
// `anonymous namespace'::`dynamic atexit destructor for 'OnEndEventC''
namespace f4m_142bf7310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnEndEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnEndEventC() { BSFixedString_dtor(&OnEndEventC_f); }
}   // namespace f4m_142bf7310

// @f4 0x142bf7310
// `anonymous namespace'::`dynamic atexit destructor for 'OnEntryRunEventC''
namespace f4m_142bf7320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnEntryRunEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnEntryRunEventC() { BSFixedString_dtor(&OnEntryRunEventC_f); }
}   // namespace f4m_142bf7320

// @f4 0x142bf7320
// `anonymous namespace'::`dynamic atexit destructor for 'OnMenuItemRunEventC''
namespace f4m_142bf7330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnMenuItemRunEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnMenuItemRunEventC() { BSFixedString_dtor(&OnMenuItemRunEventC_f); }
}   // namespace f4m_142bf7330

// @f4 0x142bf7330
// `anonymous namespace'::`dynamic atexit destructor for 'OnPhaseBeginEventC''
namespace f4m_142bf7340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPhaseBeginEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnPhaseBeginEventC() { BSFixedString_dtor(&OnPhaseBeginEventC_f); }
}   // namespace f4m_142bf7340

// @f4 0x142bf7340
// `anonymous namespace'::`dynamic atexit destructor for 'OnPhaseEndEventC''
namespace f4m_142bf7350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPhaseEndEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnPhaseEndEventC() { BSFixedString_dtor(&OnPhaseEndEventC_f); }
}   // namespace f4m_142bf7350

// @f4 0x142bf7350
// `anonymous namespace'::`dynamic atexit destructor for 'OnStageSetEventC''
namespace f4m_142bf7360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnStageSetEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnStageSetEventC() { BSFixedString_dtor(&OnStageSetEventC_f); }
}   // namespace f4m_142bf7360

// @f4 0x142bf7360
// `anonymous namespace'::`dynamic atexit destructor for 'OnStartEventC''
namespace f4m_142bf7370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnStartEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnStartEventC() { BSFixedString_dtor(&OnStartEventC_f); }
}   // namespace f4m_142bf7370
