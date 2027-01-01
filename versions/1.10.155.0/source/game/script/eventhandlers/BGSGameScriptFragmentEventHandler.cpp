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

// @f4 0x141307550
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141307560 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141307560

// @f4 0x1413075a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413075b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413075b0

// @f4 0x1413075f0
// <lambda_f0f422864391732f0849df95a70c754e>::operator()   bgsbasealias.h:166
namespace f4m_141307600 {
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
int lambda_f0f42286_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141307600

// @f4 0x141307620
// <lambda_f0f422864391732f0849df95a70c754e>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141307630 {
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
int lambda_f0f42286(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141307630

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

// @f4 0x141309b90
// <lambda_0dad5ffc7b1fb17a43c0b055517e1c6a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141309ba0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0dad5ffc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141309ba0

// @f4 0x141309c10
// <lambda_05bb950db2c34e88402387635b0e651a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141309c20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_05bb950d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141309c20

// @f4 0x141309c80
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_141309c90 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141309c90

// @f4 0x14130a310
// BSScript::Internal::CreateVarFromValue<BGSRefAlias>   bsscripttypetraitsobject.inl:44
namespace f4m_14130a320 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_2(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa1: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_2(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0xa1, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0xa1, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_2(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14130a320

// @f4 0x14130a560
// <lambda_44da882cc1041880cf2dbfe837ada869>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14130a570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_44da882c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14130a570

// @f4 0x14130a5b0
// <lambda_44da882cc1041880cf2dbfe837ada869>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14130a5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_44da882c(ManagedObject* const& object)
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
}   // namespace f4m_14130a5c0

// @f4 0x14130a630
// <lambda_f6f2254674ee5234f8a1c6c23e0754de>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14130a640 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f6f22546_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14130a640

// @f4 0x14130a650
// <lambda_f6f2254674ee5234f8a1c6c23e0754de>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14130a660 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_f6f22546(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14130a660

// @f4 0x14130a680
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_14130a690 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_14130a690

// @f4 0x14130a750
// BSScript::Internal::BindCObject<TESPackage>   bsscripttypetraitsobject.inl:21
namespace f4m_14130a760 {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
    uint32_t pad0C;
    uint64_t key10;
};

struct RefHolder
{
    uint64_t unk00;
    RefCounted* object;
};

struct Owner
{
    RefHolder* holder;
};

class Source
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class Context
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Resolve(uint64_t* key, uint32_t* id);
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void* GetTarget();
};

void BSScript_ObjectBindPolicy_BindObject(void* target, Owner* owner, void* entry);

void BSScript_Internal_BindCObject_3(Owner* owner, void* key, Source* source, Context* context)
{
    uint32_t id = 0;
    RefCounted* object = 0;
    if (owner->holder->object)
    {
        object = owner->holder->object;
        _InterlockedIncrement(&object->refCount);
    }

    if (context->Resolve(&object->key10, &id))
    {
        void* entry = source->Lookup(0x52, key);
        if (source->IsValid(id, entry) || entry == source->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(context->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_14130a760

// @f4 0x14130a820
// BSScript::Internal::BindCObject<Actor>   bsscripttypetraitsobject.inl:21
namespace f4m_14130a830 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_4(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_14130a830

// @f4 0x14130a8f0
// BSScript::Internal::BindCObject<BGSRefAlias>   bsscripttypetraitsobject.inl:21
namespace f4m_14130a900 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_2(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0xa1, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_14130a900

// @f4 0x14130ab80
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14130ab90 {
extern void* DAT_142d8f198[];
void GameScript_SingleActorArgument_ctor(void* apThis);

void** std_Func_impl_ctor(void** apThis)
{
	*apThis = DAT_142d8f198;
	GameScript_SingleActorArgument_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130ab90

// @f4 0x14130abb0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_14130abc0 {
extern void* DAT_142d8f458[];
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void** std_Func_impl_ctor_2(void** apThis)
{
	*apThis = DAT_142d8f458;
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130abc0

// @f4 0x14130b0f0
// std::_Callable_base<GameScript::SingleActorArgument,0>::_Callable_base<GameScript::SingleActorArgument,0><GameScript::SingleActorArgument &>   xrefwrap:317
namespace f4m_14130b100 {
void GameScript_SingleActorArgument_ctor(void* apThis);

void* std_Callable_base_ctor(void* apThis)
{
	GameScript_SingleActorArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130b100

// @f4 0x14130b110
// std::_Callable_obj<GameScript::SingleActorArgument,0>::_Callable_obj<GameScript::SingleActorArgument,0><GameScript::SingleActorArgument &>   xrefwrap:415
namespace f4m_14130b120 {
void GameScript_SingleActorArgument_ctor(void* apThis);

void* std_Callable_obj_ctor(void* apThis)
{
	GameScript_SingleActorArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130b120

// @f4 0x14130b130
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14130b140 {
extern void* DAT_142d8f198[];
void GameScript_SingleActorArgument_ctor(void* apThis);

void** std_Func_impl_ctor_3(void** apThis)
{
	*apThis = DAT_142d8f198;
	GameScript_SingleActorArgument_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b140

// @f4 0x14130b160
// std::_Callable_base<GameScript::SingleObjectRefrHandleArgument,0>::_Callable_base<GameScript::SingleObjectRefrHandleArgument,0><GameScript::SingleObjectRefrHandleArgument &>   xrefwrap:317
namespace f4m_14130b170 {
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void* std_Callable_base_ctor_2(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130b170

// @f4 0x14130b180
// std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0><GameScript::SingleObjectRefrHandleArgument &>   xrefwrap:415
namespace f4m_14130b190 {
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void* std_Callable_obj_ctor_2(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130b190

// @f4 0x14130b1a0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_14130b1b0 {
extern void* DAT_142d8f458[];
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void** std_Func_impl_ctor_4(void** apThis)
{
	*apThis = DAT_142d8f458;
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b1b0

// @f4 0x14130b5c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14130b5d0 {
extern void* DAT_142d8f198[];
void GameScript_SingleActorArgument_ctor(void* apThis);

void** std_Func_impl_ctor_5(void** apThis)
{
	*apThis = DAT_142d8f198;
	GameScript_SingleActorArgument_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b5d0

// @f4 0x14130b5f0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_14130b600 {
extern void* DAT_142d8f458[];
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void** std_Func_impl_ctor_6(void** apThis)
{
	*apThis = DAT_142d8f458;
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_14130b600

// @f4 0x14130c080
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleSimpleArgument<unsigned int> >   bstscrapfunction.h:74
namespace f4m_14130c090 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_14130c090 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_14130c090(const SingleSimpleArgumentCallable_14130c090& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_14130c090 {
    const void* vtable;
    SingleSimpleArgumentCallable_14130c090 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_14130c090(const SingleSimpleArgumentCallable_14130c090& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_14130c090(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_14130c090& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_14130c090 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_14130c090));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_14130c090(callable) : 0;
    return function;
}
}   // namespace f4m_14130c090

// @f4 0x14130c1e0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleActorArgument>   bstscrapfunction.h:74
namespace f4m_14130c1f0 {
void BSCore_CreateThreadScrapFunction(void* apThis);

void* BSTThreadScrapFunction_ctor(void* apThis)
{
	BSCore_CreateThreadScrapFunction(apThis);
	return apThis;
}
}   // namespace f4m_14130c1f0

// @f4 0x14130c200
// std::_Callable_base<GameScript::SingleActorArgument,0>::_Callable_base<GameScript::SingleActorArgument,0><GameScript::SingleActorArgument>   xrefwrap:317
namespace f4m_14130c210 {
void GameScript_SingleActorArgument_ctor(void* apThis);

void* std_Callable_base_ctor_3(void* apThis)
{
	GameScript_SingleActorArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130c210

// @f4 0x14130c220
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleActorArgument,BSTThreadScrapSTLAllocator<void> >   functional:618
namespace f4m_14130c230 {
class ScrapHeap;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*) throw();
void* ScrapHeap_Allocate(ScrapHeap*, uint32_t, uint32_t) throw();
void GameScript_SingleActorArgument_ctor(void*, const void*) throw();

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
        return (T*)ScrapHeap_Allocate(heap, (uint32_t)(n * sizeof(T)), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleActorArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleActorArgument(const SingleActorArgument& other) throw() {
            GameScript_SingleActorArgument_ctor(this, &other);
        }
        ~SingleActorArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

typedef std::_Func_impl<
    std::_Callable_obj<GameScript::SingleActorArgument, false>,
    BSTThreadScrapSTLAllocator<void>,
    bool,
    BSScrapArray<BSScript::Variable>&,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil
> ImplType;

FuncLayout* std_function_ctor(FuncLayout* dst, std::allocator_arg_t, const BSTThreadScrapSTLAllocator<void>& alloc, GameScript::SingleActorArgument arg)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<ImplType> al(alloc);
    ImplType* mem = al.allocate(1);
    dst->impl = new ((void*)mem) ImplType(arg, alloc);
    return dst;
}
}   // namespace f4m_14130c230

// @f4 0x14130c2e0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleObjectRefrHandleArgument>   bstscrapfunction.h:74
namespace f4m_14130c2f0 {
void BSCore_CreateThreadScrapFunction_2(void* apThis);

void* BSTThreadScrapFunction_ctor_2(void* apThis)
{
	BSCore_CreateThreadScrapFunction_2(apThis);
	return apThis;
}
}   // namespace f4m_14130c2f0

// @f4 0x14130c300
// std::_Callable_base<GameScript::SingleObjectRefrHandleArgument,0>::_Callable_base<GameScript::SingleObjectRefrHandleArgument,0><GameScript::SingleObjectRefrHandleArgument>   xrefwrap:317
namespace f4m_14130c310 {
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void* std_Callable_base_ctor_4(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130c310

// @f4 0x14130c320
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleObjectRefrHandleArgument,BSTThreadScrapSTLAllocator<void>    functional:618
namespace f4m_14130c330 {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void MemoryManager_UpdateInitState(void*, void*) throw();
extern MemoryManager DAT_1438cc980;
// The vtable of the callable block this constructor allocates.  src: reasoned (.rdata)
extern void* DAT_142d8f458[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleObjectRefrHandleArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        ~SingleObjectRefrHandleArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

// The callable block a std::function allocates for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl_14130c330 {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl_14130c330(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(DAT_142d8f458), arg(a) {}
};

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130c330
FuncLayout* std_function_ctor_2(FuncLayout* dst, void* apArgTag, const BSTThreadScrapSTLAllocator<void>& alloc, GameScript::SingleObjectRefrHandleArgument arg)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl_14130c330> al(alloc);
    FuncImpl_14130c330* mem = al.allocate(1);
    dst->impl = new ((void*)mem) FuncImpl_14130c330(arg);
    return dst;
}
}   // namespace f4m_14130c330

// @f4 0x14130c3e0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><`anonymous namespace'::TopicInfoEventArguments>   bstscrapfunction.h:74
namespace f4m_14130c3f0 {
void BSCore_CreateThreadScrapFunction_3(void* apThis);

void* BSTThreadScrapFunction_ctor_3(void* apThis)
{
	BSCore_CreateThreadScrapFunction_3(apThis);
	return apThis;
}
}   // namespace f4m_14130c3f0

// @f4 0x14130c430
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><`anonymous namespace'::TopicInfoEventArguments,BSTThreadScrapSTLAllocator<vo   functional:618
namespace f4m_14130c440 {
// Allocates the callable stored in a std::function.  // src: PDB 1.10.155 — std::_Func_class::_Do_alloc
extern "C" void std_Func_class_Do_alloc(void* self, void* functor, char* scratch);

// Reference-counted handle base embedded in script objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Script speaker reference with its handle base at offset 0x20.  // src: PDB 1.10.155
struct SpeakerObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// Functor passed to the std::function constructor.  // src: PDB 1.10.155 — TopicInfoEventArguments
struct TopicInfoEventArguments
{
    SpeakerObject* spSpeaker;
};

struct FunctionBase
{
};

// std::function constructor for topic-info event arguments.  // src: PDB 1.10.155
FunctionBase* std_function_ctor_3(FunctionBase* self, int allocatorTag, void* allocator, TopicInfoEventArguments* args)
{
    char scratch;
    std_Func_class_Do_alloc(self, args, &scratch);
    SpeakerObject* speaker = args->spSpeaker;
    if (speaker != nullptr)
        speaker->handleRef.DecRefHandle();
    return self;
}
}   // namespace f4m_14130c440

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

// @f4 0x14130d040
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::SingleSimpleArgument<unsigned int> >   bstscrapfunction.h:51
namespace f4m_14130d050 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_14130d050 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_14130d050(const SingleSimpleArgumentCallable_14130d050& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_14130d050 {
    const void* vtable;
    SingleSimpleArgumentCallable_14130d050 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_14130d050(const SingleSimpleArgumentCallable_14130d050& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_14130d050(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_14130d050& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_14130d050 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_14130d050));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_14130d050(callable) : 0;
    return function;
}
}   // namespace f4m_14130d050

// @f4 0x14130d0f0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::SingleActorArgument>   bstscrapfunction.h:51
namespace f4m_14130d100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8f198[];

__int64 GameScript_SingleActorArgument_ctor(__int64, __int64);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction BSCore_CreateThreadScrapFunction(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = GameScript_SingleActorArgument_ctor((__int64)&tmp, (__int64)&arFunctor);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)ScrapHeap_Allocate(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)DAT_142d8f198;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        GameScript_SingleActorArgument_ctor(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace f4m_14130d100

// @f4 0x14130d200
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::SingleObjectRefrHandleArgument>   bstscrapfunction.h:51
namespace f4m_14130d210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8f458[];

__int64 GameScript_SingleObjectRefrHandleArgument_ctor(__int64, __int64);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction BSCore_CreateThreadScrapFunction_2(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = GameScript_SingleObjectRefrHandleArgument_ctor((__int64)&tmp, (__int64)&arFunctor);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)ScrapHeap_Allocate(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)DAT_142d8f458;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        GameScript_SingleObjectRefrHandleArgument_ctor(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace f4m_14130d210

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

// @f4 0x14130db90
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,B   functional:515
namespace f4m_14130dba0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d8f198;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
struct BSTThreadScrapSTLAllocator {
    BSTThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
void std_Func_class_Do_alloc_3(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &DAT_142d8f198;
        GameScript_SingleActorArgument_ctor(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace f4m_14130dba0

// @f4 0x14130dcd0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEven   functional:515
namespace f4m_14130dce0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f498[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_30dce0 {
    ThreadScrapSTLAllocator_30dce0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_30dce0 {
};

struct RefCountedObject {
    uint8_t pad00[0x28];
    volatile long refCount;
};

struct EventArgumentPointer {
    RefCountedObject* object;
    EventArgumentPointer(const EventArgumentPointer& rhs)
    {
        object = rhs.object;
        RefCountedObject* ref = rhs.object;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
        }
        object = ref;
    }
};

struct TopicInfoEventArguments {
    EventArgumentPointer argument;
    uint8_t flag08;
    uint8_t pad09[7];
    void* field10;
    TopicInfoEventArguments(const TopicInfoEventArguments& other)
        : argument(other.argument), flag08(other.flag08), field10(other.field10) {}
};

struct TopicInfoEventArgumentsFunctionImpl {
    const void* vtable;
    TopicInfoEventArguments callable;
    ThreadScrapAllocatorCopy_30dce0 allocator;
    explicit TopicInfoEventArgumentsFunctionImpl(const TopicInfoEventArguments& source)
        : vtable(DAT_142d8f498), callable(source) {}
};

struct ScriptArrayCallbackFunction_30dce0 {
    void* storage[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dce0
void std_Func_class_Do_alloc(ScriptArrayCallbackFunction_30dce0* function, const TopicInfoEventArguments& source)
{
    ThreadScrapSTLAllocator_30dce0 allocator;
    void* block = allocator.allocate(sizeof(TopicInfoEventArgumentsFunctionImpl));
    function->impl = block ? new (block) TopicInfoEventArgumentsFunctionImpl(source) : 0;
}
}   // namespace f4m_14130dce0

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

// @f4 0x14130e3d0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<GameScript::SingleActorArgument &,BSTThreadScrapSTLAllocator<void> >   functional:515
namespace f4m_14130e3e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d8f198;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
struct BSTThreadScrapSTLAllocator {
    BSTThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<GameScript::SingleAc in the 2019 PC symbols; placeholder name kept (template: std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::)
void std_Func_class_Reset_alloc(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &DAT_142d8f198;
        GameScript_SingleActorArgument_ctor(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace f4m_14130e3e0

// @f4 0x14130e470
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<GameScript::SingleObjectRefrHandleArgument &,BSTThreadScrapSTLAlloca   functional:515
namespace f4m_14130e480 {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void MemoryManager_UpdateInitState(void*, void*) throw();
// The vtable of the callable block this reset allocates.  src: reasoned (.rdata)
extern void* DAT_142d8f458[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    class SingleObjectRefrHandleArgument {
    public:
        void* pArg;
        void* rVM;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        bool operator()(BSScrapArray<BSScript::Variable>&) {
            return false;
        }
    };
}

// The callable block a std::function stores for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl_14130e480 {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl_14130e480(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(DAT_142d8f458), arg(a) {}
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130e480
void std_Func_class_Reset_alloc_2(void* self, GameScript::SingleObjectRefrHandleArgument& val, BSTThreadScrapSTLAllocator<void> alloc)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl_14130e480> al(alloc);
    FuncImpl_14130e480* mem = al.allocate(1);
    FuncImpl_14130e480** pSlot = reinterpret_cast<FuncImpl_14130e480**>(static_cast<char*>(self) + 0x18);
    if (mem) {
        new (reinterpret_cast<void*>(mem)) FuncImpl_14130e480(val);
        *pSlot = mem;
    } else {
        *pSlot = 0;
    }
}
}   // namespace f4m_14130e480

// @f4 0x14130ea50
// BSScrapArray<BSScript::Variable>::BSScrapArray<BSScript::Variable>   bsscraparray.inl:23
namespace f4m_14130ea60 {
struct InitializedOwner14130ea60 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner14130ea60* BSScrapArray_ctor(InitializedOwner14130ea60* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_14130ea60

// @f4 0x14130ea80
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::BSTArray<BSScript::Variable,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14130ea90 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14130ea90

// @f4 0x14130f060
// std::_Callable_obj<GameScript::SingleActorArgument,0>::_Callable_obj<GameScript::SingleActorArgument,0>   xrefwrap:409
namespace f4m_14130f070 {
void GameScript_SingleActorArgument_ctor(void* apThis);

void* std_Callable_obj_ctor_3(void* apThis)
{
	GameScript_SingleActorArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130f070

// @f4 0x14130f080
// std::_Callable_obj<GameScript::SingleActorArgument,0>::_Callable_obj<GameScript::SingleActorArgument,0>   xrefwrap:404
namespace f4m_14130f090 {
void GameScript_SingleActorArgument_ctor(void* apThis);

void* std_Callable_obj_ctor_4(void* apThis)
{
	GameScript_SingleActorArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130f090

// @f4 0x14130f0a0
// std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>   xrefwrap:409
namespace f4m_14130f0b0 {
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void* std_Callable_obj_ctor_5(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130f0b0

// @f4 0x14130f0c0
// std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>   xrefwrap:404
namespace f4m_14130f0d0 {
void GameScript_SingleObjectRefrHandleArgument_ctor(void* apThis);

void* std_Callable_obj_ctor_6(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14130f0d0

// @f4 0x14130f1f0
// BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)>::~BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerI   bstscrapfunction.h:95
namespace f4m_14130f200 {
void BSTThreadScrapFunction_dtor(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace f4m_14130f200

// @f4 0x14130f460
// std::_Func_class<bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,BSTSmartPointer<BSScrip   functional:515
namespace f4m_14130f470 {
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
}   // namespace f4m_14130f470

// @f4 0x14130f560
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14130f570 {
extern const unsigned char DAT_142ca2068[];
extern const unsigned char DAT_142d8f198[];

// Reference-counted handle base embedded in script argument objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Object carrying the handle base at offset 0x20.  // src: PDB 1.10.155 — TESObjectREFR layout
struct ActorObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// std::function implementation holding a single actor argument; the callable
// stores the actor pointer at offset 8.  // src: PDB 1.10.155
struct FuncImplActor
{
    const void* vftable;
    ActorObject* pObject;
};

// Destructor of the std::function wrapper for GameScript::SingleActorArgument.  // src: PDB 1.10.155
void std_Func_impl_dtor(FuncImplActor* self)
{
    self->vftable = DAT_142d8f198;
    ActorObject* object = self->pObject;
    if (object != nullptr)
        object->handleRef.DecRefHandle();
    self->vftable = DAT_142ca2068;
}
}   // namespace f4m_14130f570

// @f4 0x14130f5b0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_14130f5c0 {
extern "C" void* DAT_142d8f458;
extern "C" void* DAT_142ca2068;

struct RefCounted_14130f5c0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_14130f5c0 {
    void* vtable;
    uint8_t* ptr;
};

extern "C" void std_Func_impl_dtor_2(Cls_14130f5c0* self)
{
    self->vtable = &DAT_142d8f458;
    uint8_t* p = self->ptr;
    if (p != nullptr) {
        RefCounted_14130f5c0* rc = reinterpret_cast<RefCounted_14130f5c0*>(p + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(RefCounted_14130f5c0*)>(vt[1])(rc);
        }
    }
    self->vtable = &DAT_142ca2068;
}
}   // namespace f4m_14130f5c0

// @f4 0x14130f600
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_14130f610 {
extern void* DAT_142d8f498[];
extern void* DAT_142ca2068[];

// Shared control block that the holder points into; the reference count sits at offset 8.
struct ControlBlock {
    void* vtable;
    long refCount;
};

// Holds a pointer to a shared control block; the vtable slot is switched to the base table on exit.
struct FunctorHandle {
    void* vtable;
    char* block;
};

// Drops one reference on the control block embedded at block + 0x20. When the new count has its low 10 bits clear,
// the block's slot 1 (destroy) is called.
void std_Func_impl_dtor_3(FunctorHandle* self) {
    self->vtable = DAT_142d8f498;
    char* block = self->block;
    if (block != nullptr) {
        ControlBlock* control = (ControlBlock*)(block + 0x20);
        if ((_InterlockedDecrement(&control->refCount) & 0x3ff) == 0) {
            ((void (*)(void*))((void**)control->vtable)[1])(control);
        }
    }
    self->vtable = DAT_142ca2068;
}
}   // namespace f4m_14130f610

// @f4 0x14130f650
// std::function<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)>::~function<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const   functional:637
namespace f4m_14130f660 {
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
}   // namespace f4m_14130f660

// @f4 0x14130f730
// GameScript::SingleSimpleArgument<unsigned int>::operator()   bgsgamescriptargumenthelpers.h:51
namespace f4m_14130f740 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx_14130f740 {
    uint32_t saved;
    MemCtx_14130f740(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_14130f740() { etMemContextS = saved; }
};

struct TypeInfo_14130f740 {
    uint64_t raw;
    TypeInfo_14130f740() {}
    TypeInfo_14130f740(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14130f740 {
    TypeInfo_14130f740 type;
    uint64_t value;
    Variable_14130f740() {}
    Variable_14130f740(TypeInfo_14130f740 ty) : type(ty), value(0) {}
    ~Variable_14130f740() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_14130f740& other) {
        TypeInfo_14130f740 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14130f740 {
    uint64_t pad;
    Variable_14130f740* data;
};

struct Src_14130f740 {
    uint32_t f0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x14130f740
bool PackStruct_14130f740(const Src_14130f740& src, VarArray_14130f740& outArr) {
    MemCtx_14130f740 ctx(0x12);
    BSTArray_SetSize(&outArr, 1);
    {
        uint32_t v0 = src.f0;
        Variable_14130f740 tmp(TypeInfo_14130f740(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace f4m_14130f740

// @f4 0x14130f850
// BSTEventSink<TESPackageEvent>::`scalar deleting destructor'
namespace f4m_14130f860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPackageEvent;

// src: RTTI (BSTEventSink<TESPackageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESPackageEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f860

// @f4 0x14130f8a0
// BSTEventSink<TESPerkEntryRunEvent>::`scalar deleting destructor'
namespace f4m_14130f8b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPerkEntryRunEvent;

// src: RTTI (BSTEventSink<TESPerkEntryRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TESPerkEntryRunEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f8b0

// @f4 0x14130f8f0
// BSTEventSink<TESQuestStageEvent>::`scalar deleting destructor'
namespace f4m_14130f900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStageEvent;

// src: RTTI (BSTEventSink<TESQuestStageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStageEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f900

// @f4 0x14130f940
// BSTEventSink<TESSceneActionEvent>::`scalar deleting destructor'
namespace f4m_14130f950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSceneActionEvent;

// src: RTTI (BSTEventSink<TESSceneActionEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESSceneActionEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f950

// @f4 0x14130f990
// BSTEventSink<TESSceneEvent>::`scalar deleting destructor'
namespace f4m_14130f9a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, int);
struct TESSceneEvent;
template <class T> struct BSTEventSink { virtual ~BSTEventSink(); };
extern void* DAT_142d8ef10[];
struct SceneSink { void* vtable; };
SceneSink* BSTEventSink_scalar_deleting_destructor_5(SceneSink* sink, unsigned char flags) {
    sink->vtable = DAT_142d8ef10;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_14130f9a0

// @f4 0x14130f9e0
// BSTEventSink<TESScenePhaseEvent>::`scalar deleting destructor'
namespace f4m_14130f9f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESScenePhaseEvent;

// src: RTTI (BSTEventSink<TESScenePhaseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<TESScenePhaseEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130f9f0

// @f4 0x14130fa30
// BSTEventSink<TESTopicInfoEvent>::`scalar deleting destructor'
namespace f4m_14130fa40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTopicInfoEvent;

// src: RTTI (BSTEventSink<TESTopicInfoEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<TESTopicInfoEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130fa40

// @f4 0x14130fa80
// BSTEventSink<TerminalMenuItemRunEvent>::`scalar deleting destructor'
namespace f4m_14130fa90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TerminalMenuItemRunEvent;

// src: RTTI (BSTEventSink<TerminalMenuItemRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_8(unsigned int flags);
};

template <>
void* BSTEventSink<TerminalMenuItemRunEvent>::BSTEventSink_scalar_deleting_destructor_8(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14130fa90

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

// @f4 0x14130fe90
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st
namespace f4m_14130fea0 {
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

void* std_Func_impl_scalar_deleting_destructor_13(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fea0

// @f4 0x14130fee0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14130fef0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8f198[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_destructor_14(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f198;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142ca2068;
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
}   // namespace f4m_14130fef0

// @f4 0x14130ff70
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_
namespace f4m_14130ff80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8f458[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_destructor_15(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f458;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142ca2068;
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
}   // namespace f4m_14130ff80

// @f4 0x141310000
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st
namespace f4m_141310010 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8f498[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_destructor_16(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8f498;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142ca2068;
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
}   // namespace f4m_141310010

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

// @f4 0x1413100f0
// BSScript::TypeTraits<unsigned int>::CreateVarFromValue   bsscripttypetraitsint.inl:211
namespace f4m_141310100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int BSScript_TypeInfo_GetRawType(void*, int);

void* BSScript_TypeTraits_CreateVarFromValue(Object* apArg1, int apArg2)
{
    void* tmp;
    tmp = 0;
    (*(int*)&tmp) = 3;
    apArg1->m0 = tmp;
    (&apArg1->m8)[0] = 0;
    if (BSScript_TypeInfo_GetRawType(apArg1, apArg2) == 3)
    {
        apArg1->m8 = (void*)(unsigned __int64)(unsigned int)apArg2;
    }
    return apArg1;
}
}   // namespace f4m_141310100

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

// @f4 0x1413101c0
// BSScript::TypeTraits<BGSRefAlias const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_1413101d0 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 161, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413101d0

// @f4 0x141310240
// BSScript::TypeTraits<TESPackage const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_141310250 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 82, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141310250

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

// @f4 0x1413108c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413108d0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8f3d8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8f3d8), kCallable(a) {}
};

void* std_Func_impl_Copy_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_1413108d0

// @f4 0x141310940
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310950 {
// The function-object implementation being copied: a vtable followed by the
// captured argument.  src: RTTI
struct FuncImpl {
    void* vtable;     // 0x00
    uint8_t pad08[0x18];
};

// The vtable of the copied implementation.  src: RTTI
extern "C" char DAT_142d8f198[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// The engine memory manager singleton.  src: reasoned name
extern "C" char DAT_1438cc980[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Returns the per-thread scrap heap of the memory manager.  src: traced callee
extern "C" void* MemoryManager_GetThreadScrapHeap(void* manager);

// Allocates a block from the scrap heap.  src: traced callee
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

// Copies the captured argument into the destination.  src: traced callee
extern "C" void GameScript_SingleActorArgument_ctor(void* dest, void* source);

// A marker slot reserved on the stack for the copy.  src: reasoned name
struct ScrapMarker {
    volatile long value;  // 0x00
};

// Copies the function object into the given storage, allocating it first when
// no storage is supplied.  src: RTTI
FuncImpl* std_Func_impl_Copy_3(FuncImpl* source, FuncImpl* where)
{
    ScrapMarker marker;
    marker.value = 0;
    FuncImpl* dest = where;
    if (dest == NULL) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
        dest = (FuncImpl*)ScrapHeap_Allocate(heap, 0x20, 8);
    }

    if (dest != NULL) {
        dest->vtable = DAT_142d8f198;
        GameScript_SingleActorArgument_ctor(&dest->pad08, &source->pad08);
    }

    return dest;
}
}   // namespace f4m_141310950

// @f4 0x1413109d0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_1413109e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d8f458[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);
void GameScript_SingleObjectRefrHandleArgument_ctor(void*, void*);

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_4(void* src, void* mem)
{
    Scratch scratch;
    scratch.value = 0;
    if (mem == nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
        mem = ScrapHeap_Allocate(heap, 0x20, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = (void*)DAT_142d8f458;
        GameScript_SingleObjectRefrHandleArgument_ctor((uint8_t*)mem + 8, (uint8_t*)src + 8);
    }
    return mem;
}
}   // namespace f4m_1413109e0

// @f4 0x141310a60
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141310a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d8f498[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct Ref {
    uint8_t pad0[0x28];
    uint32_t count;
};

struct Entry {
    void* vtable;
    Ref* ref;
    uint8_t flag;
    uint8_t pad11[0x7];
    uint64_t extra;
};

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_5(Entry* src, void* mem)
{
    Scratch scratch;
    scratch.value = 0;
    if (mem == nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
        mem = ScrapHeap_Allocate(heap, 0x28, 8);
    }
    Entry* dst = (Entry*)mem;
    if (dst != nullptr)
    {
        dst->vtable = (void*)DAT_142d8f498;
        dst->ref = src->ref;
        Ref* r = src->ref;
        if (r != nullptr)
        {
            _InterlockedIncrement((long*)&r->count);
        }
        dst->ref = r;
        dst->flag = src->flag;
        dst->extra = src->extra;
    }
    return dst;
}
}   // namespace f4m_141310a70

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

// @f4 0x141310f80
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141310f90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct SingleSimpleArgumentFuncImpl
{
    virtual SingleSimpleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentFuncImpl() {}

    unsigned int argument;   // the wrapped SingleSimpleArgument<unsigned int>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310f90

// @f4 0x141310fe0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310ff0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleActorArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleActorArgumentFuncImpl
{
    virtual SingleActorArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleActorArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleActorArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleActorArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310ff0

// @f4 0x141311040
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_141311050 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleObjectRefrHandleArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleObjectRefrHandleArgumentFuncImpl
{
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleObjectRefrHandleArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleObjectRefrHandleArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141311050

// @f4 0x1413110a0
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413110b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct TopicInfoEventArgumentsFuncImpl
{
    virtual TopicInfoEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual TopicInfoEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~TopicInfoEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void TopicInfoEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413110b0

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

// @f4 0x1413111c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413111d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleSimpleArgument_op_call(void*);

void std_Func_impl_Do_call_13(Object* apArg1)
{
    GameScript_SingleSimpleArgument_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111d0

// @f4 0x1413111d0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413111e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleActorArgument_op_call(void*);

void std_Func_impl_Do_call_14(Object* apArg1)
{
    GameScript_SingleActorArgument_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111e0

// @f4 0x1413111e0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_1413111f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleObjectRefrHandleArgument_op_call(void*);

void std_Func_impl_Do_call_15(Object* apArg1)
{
    GameScript_SingleObjectRefrHandleArgument_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111f0

// @f4 0x1413111f0
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141311200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TopicInfoEventArguments_op_call(void*);

void std_Func_impl_Do_call_16(Object* apArg1)
{
    TopicInfoEventArguments_op_call(&apArg1->m8);
}
}   // namespace f4m_141311200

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

// @f4 0x141311380
// std::_Callable_base<GameScript::SingleSimpleArgument<unsigned int>,0>::_Get   xrefwrap:326
namespace f4m_141311390 {
void* std_Callable_base_Get_25(void* value)
{
    return value;
}
}   // namespace f4m_141311390

// @f4 0x141311390
// std::_Callable_base<GameScript::SingleSimpleArgument<unsigned int>,0>::_Get   xrefwrap:321
namespace f4m_1413113a0 {
void* std_Callable_base_Get_26(void* value)
{
    return value;
}
}   // namespace f4m_1413113a0

// @f4 0x1413113a0
// std::_Callable_base<GameScript::SingleActorArgument,0>::_Get   xrefwrap:326
namespace f4m_1413113b0 {
void* std_Callable_base_Get_27(void* value)
{
    return value;
}
}   // namespace f4m_1413113b0

// @f4 0x1413113b0
// std::_Callable_base<GameScript::SingleActorArgument,0>::_Get   xrefwrap:321
namespace f4m_1413113c0 {
void* std_Callable_base_Get_28(void* value)
{
    return value;
}
}   // namespace f4m_1413113c0

// @f4 0x1413113c0
// std::_Callable_base<GameScript::SingleObjectRefrHandleArgument,0>::_Get   xrefwrap:326
namespace f4m_1413113d0 {
void* std_Callable_base_Get_29(void* value)
{
    return value;
}
}   // namespace f4m_1413113d0

// @f4 0x1413113d0
// std::_Callable_base<GameScript::SingleObjectRefrHandleArgument,0>::_Get   xrefwrap:321
namespace f4m_1413113e0 {
void* std_Callable_base_Get_30(void* value)
{
    return value;
}
}   // namespace f4m_1413113e0

// @f4 0x1413113e0
// std::_Callable_base<`anonymous namespace'::TopicInfoEventArguments,0>::_Get   xrefwrap:326
namespace f4m_1413113f0 {
void* std_Callable_base_Get_31(void* value)
{
    return value;
}
}   // namespace f4m_1413113f0

// @f4 0x1413113f0
// std::_Callable_base<`anonymous namespace'::TopicInfoEventArguments,0>::_Get   xrefwrap:321
namespace f4m_141311400 {
void* std_Callable_base_Get_32(void* value)
{
    return value;
}
}   // namespace f4m_141311400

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

// @f4 0x1413114c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413114d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114d0

// @f4 0x1413114d0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413114e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114e0

// @f4 0x1413114e0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_1413114f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114f0

// @f4 0x1413114f0
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141311500 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311500

// @f4 0x141311500
// std::_Func_class<bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_141311510 {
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
}   // namespace f4m_141311510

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

// @f4 0x141311b90
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311ba0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d8f198;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor(void* destination, const void* source);

struct ThreadScrapSTLAllocator_311ba0 {
    ThreadScrapSTLAllocator_311ba0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct SingleActorArgument {
    uint64_t actorHandle;
};

struct SingleActorArgumentFuncImpl {
    const void* vtable;
    SingleActorArgument callable;
    ThreadScrapSTLAllocator_311ba0 allocator;
    uint64_t pad28;
};

// src: PC_PDB_2019 0x141311ba0
SingleActorArgumentFuncImpl* std_Func_impl_Move(SingleActorArgumentFuncImpl* self, void* _Where)
{
    ThreadScrapSTLAllocator_311ba0 allocator;
    SingleActorArgumentFuncImpl* result = static_cast<SingleActorArgumentFuncImpl*>(_Where);
    if (!result) {
        result = static_cast<SingleActorArgumentFuncImpl*>(allocator.allocate(sizeof(SingleActorArgumentFuncImpl)));
    }
    if (result) {
        result->vtable = &DAT_142d8f198;
        GameScript_SingleActorArgument_ctor(&result->callable, &self->callable);
    }
    return result;
}
}   // namespace f4m_141311ba0

// @f4 0x141311cb0
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141311cc0 {
extern const void* const DAT_142d8f498;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_311cc0 {
    ThreadScrapSTLAllocator_311cc0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct TopicInfoEventArguments {
    uint8_t pad00[0x28];
    volatile long refCount;
};

struct TopicInfoEventArgumentsFuncImpl {
    const void* vtable;
    TopicInfoEventArguments* capture0;
    uint8_t capture1;
    uint8_t pad11[7];
    void* capture2;
    ThreadScrapSTLAllocator_311cc0 allocator;
};

namespace std {

struct _Nil {};

template <class _Callable, int _Nx>
struct _Callable_obj {
    _Callable _Obj;
};

template <class _Callable, class _Alloc, class _Rx, class _Arg0, class _Arg1, class _Arg2, class _Arg3, class _Arg4, class _Arg5, class _Arg6>
class _Func_impl {
public:
    // src: PC_PDB_2019 0x141311cc0
    _Func_impl* _Move(void* _Where);
};

}

// src: PC_PDB_2019 0x141311cc0
std::_Func_impl<std::_Callable_obj<int, 0>, ThreadScrapSTLAllocator_311cc0, bool, void*, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>*
std::_Func_impl<std::_Callable_obj<int, 0>, ThreadScrapSTLAllocator_311cc0, bool, void*, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Move(void* _Where)
{
    ThreadScrapSTLAllocator_311cc0 allocator;
    TopicInfoEventArgumentsFuncImpl* copy = static_cast<TopicInfoEventArgumentsFuncImpl*>(_Where);
    if (!copy) {
        copy = static_cast<TopicInfoEventArgumentsFuncImpl*>(allocator.allocate(sizeof(TopicInfoEventArgumentsFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f498;
        TopicInfoEventArguments* capture0 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture0;
        copy->capture0 = capture0;
        capture0 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture0;
        if (capture0) {
            _InterlockedIncrement(&capture0->refCount);
        }
        copy->capture0 = capture0;
        copy->capture1 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture1;
        copy->capture2 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture2;
    }
    return (std::_Func_impl<std::_Callable_obj<int, 0>, ThreadScrapSTLAllocator_311cc0, bool, void*, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>*)copy;
}
}   // namespace f4m_141311cc0

// @f4 0x141311d80
// std::_Func_impl<std::_Callable_obj<<lambda_099db76688b3e7d9a1ba0689b7c86b3f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311d90 {
// src: reasoned name

extern unsigned char DAT_14380c5b0[];

void* std_Func_impl_Target_type()
{
    return DAT_14380c5b0;
}
}   // namespace f4m_141311d90

// @f4 0x141311d90
// std::_Func_impl<std::_Callable_obj<<lambda_10a9a02b0a42abae558918086ec73866>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_141311da0 {
// src: reasoned name

extern unsigned char DAT_14380c870[];

void* std_Func_impl_Target_type_2()
{
    return DAT_14380c870;
}
}   // namespace f4m_141311da0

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

// @f4 0x141311e40
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141311e50 {
// src: reasoned name

extern unsigned char DAT_14380c830[];

void* std_Func_impl_Target_type_13()
{
    return DAT_14380c830;
}
}   // namespace f4m_141311e50

// @f4 0x141311e50
// std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311e60 {
// src: reasoned name

extern unsigned char DAT_14380c5f0[];

void* std_Func_impl_Target_type_14()
{
    return DAT_14380c5f0;
}
}   // namespace f4m_141311e60

// @f4 0x141311e60
// std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_141311e70 {
// src: reasoned name

extern unsigned char DAT_14380c8b0[];

void* std_Func_impl_Target_type_15()
{
    return DAT_14380c8b0;
}
}   // namespace f4m_141311e70

// @f4 0x141311e70
// std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141311e80 {
// src: reasoned name

extern unsigned char DAT_14380c8f0[];

void* std_Func_impl_Target_type_16()
{
    return DAT_14380c8f0;
}
}   // namespace f4m_141311e80

// @f4 0x141311e80
// std::_Func_class<bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_141311e90 {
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
}   // namespace f4m_141311e90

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

// @f4 0x141312270
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::   bstscrapstlallocator.h:105
namespace f4m_141312280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_13(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312280

// @f4 0x1413122c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413122d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_14(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413122d0

// @f4 0x141312310
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_141312320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_15(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312320

// @f4 0x141312360
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::   bstscrapstlallocator.h:105
namespace f4m_141312370 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_16(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141312370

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

// @f4 0x141312770
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::   bstscrapstlallocator.h:114
namespace f4m_141312780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_13(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312780

// @f4 0x1413127c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleActorArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413127d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_14(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413127d0

// @f4 0x141312810
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_141312820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_15(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312820

// @f4 0x141312860
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<`anonymous namespace'::TopicInfoEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::   bstscrapstlallocator.h:114
namespace f4m_141312870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_16(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312870

// @f4 0x142ad2de0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad2df0 {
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
}   // namespace f4m_142ad2df0

// @f4 0x142ad2e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad2e20 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad2e20

// @f4 0x142ad2e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad2e30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad2e30

// @f4 0x142ad2e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad2e40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad2e40

// @f4 0x142ad2e40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad2e50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ad2e50

// @f4 0x142ad2e50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad2e60 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad2e60

// @f4 0x142ad2e70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad2e80 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad2e80

// @f4 0x142ad2e90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad2ea0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad2ea0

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

// @f4 0x142ad3080
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad3090 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad3090

// @f4 0x142ad30a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad30b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad30b0

// @f4 0x142ad30c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad30d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad30d0

// @f4 0x142ad30e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad30f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad30f0

// @f4 0x142ad3100
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad3110 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad3110

// @f4 0x142ad3130
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad3140 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad3140

// @f4 0x142ad3160
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad3170 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad3170

// @f4 0x142ad3190
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad31a0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad31a0

// @f4 0x142ad31c0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad31d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad31d0

// @f4 0x142ad31f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad3200 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcc74;
extern float DAT_145adcc78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adcc74 = fBS2HkScaleSC_f;
	DAT_145adcc78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad3200

// @f4 0x142ad3220
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad3230 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcc64;
extern float DAT_145adcc68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcc64 = fHk2BSScaleSC;
	DAT_145adcc68 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad3230

// @f4 0x142bf7240
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf7250 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bf7250() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf7250

// @f4 0x142bf72a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf72b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf72b0

// @f4 0x142bf72b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf72c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf72c0

// @f4 0x142bf72c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf72d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf72d0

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

// @f4 0x142bf7370
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf7380

// @f4 0x142bf7380
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf7390

// @f4 0x142bf7390
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf73a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf73a0

// @f4 0x142bf73a0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf73b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf73b0

// @f4 0x142bf73b0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf73c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf73c0
