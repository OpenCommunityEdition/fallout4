#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <functional>

// @f4 0x141326970
// GameScript::InventoryEventHandler::InventoryEventHandler   bgsgamescriptinventoryeventhandler.cpp:300
namespace f4m_141326980 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;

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
    class HandlePolicy;
    class InventoryEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[1];                      // 0x1e0
};
extern GameVM* DAT_1458d3308;       // GameVM* pinstanceS
extern GameScript::InventoryEventHandler* DAT_145adcde0;    // InventoryEventHandler* pinstanceS
extern char DAT_14380e628;          // 0xdeadbeef marker

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145adcde0 = static_cast<T*>(this); }
    char pad;
};

struct InventoryFilterLock_141326980 : BSSpinLock
{
    InventoryFilterLock_141326980() throw() { owningThread = 0; lockCount = 0; }
};

struct InventoryFilters_141326980
{
    InventoryFilters_141326980() throw() : f54(0), f58(0), f5c(0), marker(&DAT_14380e628), pTable(0) {}
    char pad48[0x0c];
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    void* marker;       // 0x60
    char pad68[8];
    void* pTable;       // 0x70
};

namespace GameScript
{
    class InventoryEventHandler
        : public BSTEventSink<HolotapeChatterEvent>,
          public BSTEventSink<HolotapePlayEvent>,
          public BSTEventSink<TESContainerChangedEvent>,
          public BSTEventSink<TESEquipEvent>,
          public BSTSingletonSDM<InventoryEventHandler>
    {
    public:
        InventoryEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const HolotapeChatterEvent* event, void* source);
        virtual void ProcessEvent(const HolotapePlayEvent* event, void* source);
        virtual void ProcessEvent(const TESContainerChangedEvent* event, void* source);
        virtual void ProcessEvent(const TESEquipEvent* event, void* source);

        GameVM& rGameVM;                            // 0x28
        HandlePolicy& rHandlePolicy;                // 0x30
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;   // 0x38
        InventoryFilterLock_141326980 InventoryFilterLock;   // 0x40
        InventoryFilters_141326980 InventoryFilters;     // 0x48
    };

    // src: PC_PDB_2019 0x141326980
    InventoryEventHandler::InventoryEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        pVM = DAT_1458d3308->pImpl;
    }
}
}   // namespace f4m_141326980

// @f4 0x141326a40
// GameScript::InventoryEventHandler::~InventoryEventHandler   bgsgamescriptinventoryeventhandler.cpp:306
namespace f4m_141326a50 {
uint64_t BSTScatterTableBase_dtor(uint64_t);
class DispatchInterface141326a50_55 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d8ffb0[];
extern unsigned char DAT_142d8ffc8[];
extern unsigned char DAT_142d8ffe0[];
extern unsigned char DAT_142d8fff8[];
extern unsigned char DAT_142d8ff98[];
extern unsigned char DAT_142d189e0[];
extern unsigned char DAT_142d8ff80[];
extern unsigned char DAT_142d8ff68[];
extern uint64_t DAT_145adcde0;

uint64_t GameScript_InventoryEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(DAT_142d8ffb0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x48) = reinterpret_cast<uintptr_t>(DAT_142d8ffc8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x40) = reinterpret_cast<uintptr_t>(DAT_142d8ffe0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x38) = reinterpret_cast<uintptr_t>(DAT_142d8fff8);
    BSTScatterTableBase_dtor((arg1 + 0x50));
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d8ff98);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d189e0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8ff80);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8ff68);
        DAT_145adcde0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8ff68);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d8ff98);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d189e0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8ff80);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8ff68);
        DAT_145adcde0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8ff68);
    }
    reinterpret_cast<DispatchInterface141326a50_55*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d8ff98);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d189e0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8ff80);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8ff68);
    DAT_145adcde0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d8ff68);
}
}   // namespace f4m_141326a50

// @f4 0x141326ae0
// GameScript::InventoryEventHandler::RegisterForAllGameEvents   bgsgamescriptinventoryeventhandler.cpp:312
namespace f4m_141326af0 {
void TESObjectREFR_Events_RegisterForContainerChanged(void*);
void TESObjectREFR_Events_RegisterForEquip(void*);
void TESObjectREFR_Events_RegisterForHolotapeChatter(void*);
void TESObjectREFR_Events_RegisterForHolotapePlay(void*);

void GameScript_InventoryEventHandler_RegisterForAllGameEvents(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    TESObjectREFR_Events_RegisterForContainerChanged(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    TESObjectREFR_Events_RegisterForEquip(v2);
    TESObjectREFR_Events_RegisterForHolotapeChatter(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    TESObjectREFR_Events_RegisterForHolotapePlay(v3);
}
}   // namespace f4m_141326af0

// @f4 0x141326b40
// GameScript::InventoryEventHandler::UnregisterForAllGameEvents   bgsgamescriptinventoryeventhandler.cpp:321
namespace f4m_141326b50 {
void TESObjectREFR_Events_UnregisterForContainerChanged(void*);
void TESObjectREFR_Events_UnregisterForEquip(void*);
void TESObjectREFR_Events_UnregisterForHolotapeChatter(void*);
void TESObjectREFR_Events_UnregisterForHolotapePlay(void*);

void GameScript_InventoryEventHandler_UnregisterForAllGameEvents(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    TESObjectREFR_Events_UnregisterForContainerChanged(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    TESObjectREFR_Events_UnregisterForEquip(v2);
    TESObjectREFR_Events_UnregisterForHolotapeChatter(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    TESObjectREFR_Events_UnregisterForHolotapePlay(v3);
}
}   // namespace f4m_141326b50

// @f4 0x1413275f0
// GameScript::InventoryEventHandler::ValidInventoryFilter   bgsgamescriptinventoryeventhandler.cpp:471
namespace f4m_141327600 {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

extern "C" bool TESContainer_ContainerCanHoldType(uint32_t type);

class GameScript
{
public:
    class InventoryEventHandler
    {
    public:
        bool ValidInventoryFilter(TESForm const* apFilter);
    };
};

// src: PC_PDB_2019 0x141327600
bool GameScript::InventoryEventHandler::ValidInventoryFilter(TESForm const* apFilter)
{
    bool result = (apFilter == nullptr);
    if (!result)
    {
        uint32_t type = apFilter->cFormType;
        result = (type == 0x5e || type == 4 || type == 8 || TESContainer_ContainerCanHoldType(type) != false);
    }
    return result;
}
}   // namespace f4m_141327600

// @f4 0x141328a40
// GameScript::InventoryEventHandler::DumpEventInformationToLog   bgsgamescriptinventoryeventhandler.cpp:718
namespace f4m_141328a50 {
// src: PC_PDB_2019 0x140a18c60
class FixedLengthMemoryManagementPol {};

template <class Char, unsigned int Capacity, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : heapBuffer(0), length(0), capacity(0) {}
    int SPrintF(const char* format, ...);

private:
    Char localBuffer[Capacity]; // src: reasoned name for the inline string buffer
    Char* heapBuffer;
    unsigned short length;
    unsigned short capacity;
};

typedef BSStringT<char, 64, FixedLengthMemoryManagementPol> IndentedPrefix;

extern "C" const char DAT_142d8e0e0[];

// src: PC_PDB_2019, string lifetime operations
extern "C" void BSFixedString_ctor(BSFixedString* string);
extern "C" void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString& source);
extern "C" void BSFixedString_dtor(BSFixedString* string);

namespace BSScript {
class Object;
class IVirtualMachine;

// src: PC_PDB_2019, cached error message interface
struct CachedErrorMessageDispatch;
extern "C" const CachedErrorMessageDispatch DAT_142d901b8;

// src: PC_PDB_2019, cached error message lifetime operations
class ICachedErrorMessage {
public:
    const CachedErrorMessageDispatch* dispatch;
};
}

extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

namespace BSScript {
namespace Internal {
// src: reasoned name for the cached message that captures the line prefix
struct CachedPrefixMessage : ICachedErrorMessage {
    const char* const* capturedPrefix;
    BSFixedString cachedMessage;
};
}

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger;
}

extern "C" void BSScript_ErrorLogger_PostCachedError(BSScript::ErrorLogger* logger, const BSScript::ICachedErrorMessage& message,
                    unsigned int severity);

class GameVM;
class HolotapeChatterEvent;
class HolotapePlayEvent;
class TESContainerChangedEvent;
class TESEquipEvent;

// src: PC_PDB_2019, inventory event sink bases
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

namespace GameScript {
class HandlePolicy;
namespace Internal { class InventoryFilter; }

// src: reasoned names for the inventory-filter map fields
struct InventoryFilterEntry {
    BSScript::Object* object;
    Internal::InventoryFilter* filter;
    InventoryFilterEntry* next;
};

struct InventoryFilterMap {
    uint64_t tableState;
    unsigned int sizeMask;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const InventoryFilterEntry* sentinel;
    void* allocator;
    InventoryFilterEntry* table;
};

// src: reasoned names for the visitor's captures and return values
enum VisitResult { Stop, Continue };

struct LogInventoryFilter {
    unsigned __int64 object;
    BSFixedString script;
    BSScript::ErrorLogger* logger;
    const IndentedPrefix* indentedPrefix;
};

// src: PC_PDB_2019 0x141328a50
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
public:
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject,
                                   const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

private:
    void* singletonState; // src: PC_PDB_2019, singleton base
    GameVM& rGameVM;
    HandlePolicy& rHandlePolicy;
    BSScript::IVirtualMachine* pVM;
    BSSpinLock InventoryFilterLock;
    InventoryFilterMap InventoryFilters;
};
}

extern "C" GameScript::VisitResult lambda_cfa19c96_op_call(const GameScript::LogInventoryFilter* visitor,
                                     BSScript::Object* const& object,
                                     GameScript::Internal::InventoryFilter* const& filter);

// src: PC_PDB_2019 0x141328a50
void GameScript::InventoryEventHandler::DumpEventInformationToLog(
    const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
    BSScript::ErrorLogger& arLogger) const {
    IndentedPrefix indentedPrefix;
    indentedPrefix.SPrintF(DAT_142d8e0e0, apLinePrefix);

    const char* const linePrefix = apLinePrefix;
    BSScript::Internal::CachedPrefixMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.dispatch = &BSScript::DAT_142d901b8;
    message.capturedPrefix = &linePrefix;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(&arLogger, message, 0);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);

    BSSpinLock* lock = const_cast<BSSpinLock*>(&InventoryFilterLock);
    struct LockGuardState {
        BSSpinLock* lock;
    } guard = { lock };
    guard.lock->Lock();

    LogInventoryFilter logFilter;
    logFilter.object = aObject;
    BSFixedString_ctor_2(&logFilter.script, aScriptName);
    logFilter.logger = &arLogger;
    logFilter.indentedPrefix = &indentedPrefix;

    const InventoryFilterEntry* current = 0;
    const InventoryFilterEntry* scanEnd = 0;
    if (InventoryFilters.table) {
        current = InventoryFilters.table;
        scanEnd = InventoryFilters.table + InventoryFilters.capacity;
        // Q14: Keep the scan state separate from advancing the entry.
        bool advance = true;
        while (advance) {
            advance = current < scanEnd && !current->next;
            if (advance) {
                ++current;
            }
        }
    }

    const InventoryFilterEntry* const end =
        InventoryFilters.table ? InventoryFilters.table + InventoryFilters.capacity : 0;
    VisitResult result = Continue;
    while (current != end && result == Continue) {
        result = lambda_cfa19c96_op_call(&logFilter, current->object, current->filter);
        do {
            ++current;
        } while (current < scanEnd && !current->next);
    }

    BSFixedString_dtor(&logFilter.script);
    if (guard.lock) {
        guard.lock->Unlock();
    }
}
}   // namespace f4m_141328a50

// @f4 0x141328bf0
// `anonymous namespace'::SimpleFormPassesFilter   bgsgamescriptinventoryeventhandler.cpp:41
namespace f4m_141328c00 {
class TESForm;
class BGSKeyword;
class TBO_InstanceData;
template <class T1, class T2> struct BSTTuple;
template <class T, class Allocator> class BSTArray;

namespace BGSTypedFormValuePair
{
union SharedVal;
unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray, const TESForm* apForm);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

enum ENUM_FORM_ID
{
    kKeywordType = 4,
    kComponentType = 8,
    kMiscObjectType = 0x23
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
};

class BGSKeyword : public TESForm
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);
};

class TESObjectREFR : public TESForm
{
public:
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    IKeywordFormBase keywordBase;
};

class TESObjectMISC : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150;
    FormValueArray* pFormValues;
};

// src: PC_PDB_2019 0x141328c00
bool SimpleFormPassesFilter(const TESForm& aBaseObjectToCheck, const TESObjectREFR* apRefrToCheck, const TESForm* apFormToCheckAgainst)
{
    bool bPasses = apFormToCheckAgainst != 0;
    if (bPasses)
    {
        if (aBaseObjectToCheck.iFormID == apFormToCheckAgainst->iFormID
            || (apRefrToCheck && apRefrToCheck->iFormID == apFormToCheckAgainst->iFormID))
        {
            bPasses = true;
        }
        else
        {
            bPasses = false;
            switch (apFormToCheckAgainst->GetFormType())
            {
            case kKeywordType:
                if (apRefrToCheck)
                {
                    bPasses = apRefrToCheck->keywordBase.HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                }
                if (!bPasses)
                {
                    const BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(&aBaseObjectToCheck);
                    if (pKeywords)
                    {
                        bPasses = pKeywords->HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                    }
                }
                break;
            case kComponentType:
                if (aBaseObjectToCheck.GetFormType() == kMiscObjectType)
                {
                    bPasses = BGSTypedFormValuePair::GetFormValue(static_cast<const TESObjectMISC&>(aBaseObjectToCheck).pFormValues, apFormToCheckAgainst) != 0;
                }
                break;
            default:
                break;
            }
        }
    }
    return bPasses;
}
}   // namespace f4m_141328c00

// @f4 0x141328ce0
// `anonymous namespace'::FormPassesFilter   bgsgamescriptinventoryeventhandler.cpp:105
namespace f4m_141328cf0 {
struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t cFormType;
};

struct TESObjectREFR;

bool SimpleFormPassesFilter_f(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst);
void BGSListForm_ForEachIDAndItemInList(TESForm const* form, void** args);

namespace {
// src: PC_PDB_2019 0x141328cf0
bool FormPassesFilter(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst)
{
    bool bretVal = apFormToCheckAgainst == 0;
    if (bretVal || !apBaseObjectToCheck)
        return bretVal;
    if (apFormToCheckAgainst->cFormType == 0x5e)
    {
        void* args[3] = { &bretVal, &apBaseObjectToCheck, &apRefrToCheck };
        BGSListForm_ForEachIDAndItemInList(apFormToCheckAgainst, args);
    }
    else
    {
        return SimpleFormPassesFilter_f(apBaseObjectToCheck, apRefrToCheck, apFormToCheckAgainst);
    }
    return bretVal;
}
}
}   // namespace f4m_141328cf0

// @f4 0x141328d70
// <lambda_e8f792d53b438b2717e87955c23e54e6>::operator()   bgsgamescriptinventoryeventhandler.cpp:117
namespace f4m_141328d80 {
struct CompareContext_141328d80
{
    uint8_t* result;
    struct Left_141328d80
    {
        uint8_t* value;
    }* left;
    struct Right_141328d80
    {
        uint8_t* value;
    }* right;
};

uint8_t SimpleFormPassesFilter_f(void* left, void* right);

bool lambda_e8f792d5_op_call(CompareContext_141328d80* context)
{
    uint8_t compared = SimpleFormPassesFilter_f(context->left->value, context->right->value);
    *context->result = compared;
    return *context->result == 0;
}
}   // namespace f4m_141328d80

// @f4 0x141328db0
// GameScript::Internal::InventoryFilter::AddFilter   bgsgamescriptinventoryeventhandler.cpp:164
namespace f4m_141328dc0 {
// GameScript::Internal::InventoryFilter::AddFilter (0x141328dc0): adds a form's id (0 for none) to the filter set.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &static_cast<T*>(data)[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void BSTScatterTableBase_Rehash();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                entry_type* pFree = 0;
                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};


class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter : public BSIntrusiveRefCounted
        {
        public:
            void AddFilter(const TESForm* apFilterForm);

            BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> Filters;    // 08
        };
    }
}

// src: PC_PDB_2019 0x141328dc0
void GameScript::Internal::InventoryFilter::AddFilter(const TESForm* apFilterForm)
{
    if (apFilterForm)
    {
        const unsigned int uiFormID = apFilterForm->iFormID;
        Filters.Insert(uiFormID);
    }
    else
        Filters.Insert(0);
}
}   // namespace f4m_141328dc0

// @f4 0x141329070
// GameScript::Internal::InventoryFilter::RemoveFilter   bgsgamescriptinventoryeventhandler.cpp:174
namespace f4m_141329080 {
struct FilterEntry_141329080
{
    uint32_t key;                          
    uint32_t unk04;                        
    FilterEntry_141329080* next;           
};

struct FormRecord_141329080
{
    uint8_t unk00[0x14];                   
    uint32_t formId;                       
};

struct InventoryFilter_141329080
{
    uint8_t unk00[0x14];                   
    uint32_t bucketCount;                  
    uint32_t count;                        
    uint8_t unk1c[4];                      
    FilterEntry_141329080* sentinel;       
    uint8_t unk28[8];                      
    FilterEntry_141329080* table;          
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);

void Internal_InventoryFilter_RemoveFilter(InventoryFilter_141329080* filter, FormRecord_141329080* form)
{
    uint32_t crc;
    if (form != 0) {
        uint32_t formId = form->formId;
        BSCRC32_GenerateCRC(crc, formId, 0);

        FilterEntry_141329080* table = filter->table;
        if (table == 0)
            return;

        uint32_t index = (filter->bucketCount - 1) & crc;
        FilterEntry_141329080* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry_141329080* empty = 0;
        FilterEntry_141329080* previous = empty;
        for (;;) {
            if (entry->key == formId)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&filter->sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&filter->sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&filter->sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry_141329080* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry_141329080), nextEntry, sizeof(FilterEntry_141329080));
            (&nextEntry->next)[0] = empty;
        }
        (&filter->count)[0]++;
    } else {
        BSCRC32_GenerateCRC(crc, 0, 0);

        FilterEntry_141329080* table = filter->table;
        if (table == 0)
            return;

        uint32_t index = (filter->bucketCount - 1) & crc;
        FilterEntry_141329080* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry_141329080* empty = 0;
        uint32_t key = (uint32_t)(uintptr_t)empty;
        FilterEntry_141329080* previous = empty;
        for (;;) {
            if (entry->key == key)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&filter->sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&filter->sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&filter->sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry_141329080* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry_141329080), nextEntry, sizeof(FilterEntry_141329080));
            (&nextEntry->next)[0] = empty;
        }
        (&filter->count)[0]++;
    }
}
}   // namespace f4m_141329080

// @f4 0x1413291b0
// GameScript::Internal::InventoryFilter::PassesFilter   bgsgamescriptinventoryeventhandler.cpp:186
namespace f4m_1413291c0 {
class TESForm;
class TESObjectREFR;

// BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct FilterEntry
{
    unsigned int uiFormID;
    FilterEntry* pNext;
};

// BSTScatterTable<unsigned int, unsigned int, ...> holding the filter's form IDs  // src: PDB 1.10.155
struct FilterSet
{
    char pad00[0x0C];
    unsigned int uiSize;     // +0x0C
    char pad10[0x18];
    FilterEntry* pTable;     // +0x28
};

// Arguments the visitor lambda works on.
struct FilterMatcher
{
    bool* pbfound;
    const TESForm** ppBaseObject;
    const TESObjectREFR** ppRefr;
};

extern int lambda_eef4d553_op_call(FilterMatcher* matcher, unsigned int uiFormID);

namespace GameScript
{
namespace Internal
{
class InventoryFilter
{
public:
    bool PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const;

private:
    char pad00[0x08];        // BSIntrusiveRefCounted base  // src: PDB 1.10.155
    FilterSet Filters;       // +0x08  // src: PDB 1.10.155
};
}
}

// src: PC_PDB_2019 0x1413291c0
bool GameScript::Internal::InventoryFilter::PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const
{
    bool bfound = false;
    if (apBaseObject == nullptr && apRefr == nullptr)
        return false;

    FilterMatcher matcher;
    matcher.pbfound = &bfound;
    matcher.ppBaseObject = &apBaseObject;
    matcher.ppRefr = &apRefr;

    FilterEntry* pTable = Filters.pTable;
    FilterEntry* pEnd = nullptr;
    FilterEntry* pCurr = nullptr;
    FilterEntry* pLast = nullptr;

    if (pTable != nullptr)
    {
        pCurr = Filters.pTable;
        pLast = &pTable[Filters.uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false)
            ++pCurr;
    }

    if (Filters.pTable != nullptr)
        pEnd = &pTable[Filters.uiSize];

    int iResult = 1;
    if (pCurr != pEnd)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = lambda_eef4d553_op_call(&matcher, pCurr->uiFormID);
            do
                ++pCurr;
            while (pCurr < pLast && pCurr->pNext == nullptr);
        } while (pCurr != pEnd);
        return bfound;
    }

    return false;
}
}   // namespace f4m_1413291c0

// @f4 0x1413292b0
// GameScript::Internal::InventoryFilter::Save   bgsgamescriptinventoryeventhandler.cpp:204
namespace f4m_1413292c0 {
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

namespace BSStorageDefs
{
    struct StreamBuffer
    {
        uint64_t Capacity;
        void* Buffer;
        uint8_t* pHead;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage() {}
    virtual uint64_t GetSize() = 0;
    virtual uint64_t GetPosition() = 0;
    virtual uint32_t Seek(int64_t offset, uint32_t mode) = 0;
    virtual uint32_t Read(uint64_t size, uint8_t* data) = 0;
    virtual uint32_t Write(uint64_t size, const uint8_t* data) = 0;

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, uint64_t size);

struct ScatterEntry;

struct FilterSet
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    ScatterEntry* pTable;
};

namespace GameScript
{
namespace Internal
{

class InventoryFilter : public BSIntrusiveRefCounted
{
public:
    uint8_t pad08[8];
    FilterSet Filters;

    bool Save(BSStorage& arStorage) const;
};

}
}

struct WriteFunctor
{
    bool* bretVal;
    BSStorage* arStorage;
};

union WriteSlot
{
    uint32_t count;
    WriteFunctor* functor;
};

void BSTScatterTableBase_ForEachImpl(const FilterSet* filters, WriteSlot* slot);

// src: PC_PDB_2019 0x1413292c0
bool GameScript::Internal::InventoryFilter::Save(BSStorage& arStorage) const
{
    const FilterSet* filters = &Filters;
    WriteSlot slot;
    slot.count = filters->uiSize - filters->uiFree;

    uint32_t errorCode;
    if (arStorage.UseStreamBuffer && arStorage.upStreamBuffer)
    {
        errorCode = BSStorage_PrepareStreamBuffer(&arStorage, 4);
        if (errorCode == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = arStorage.upStreamBuffer;
            *reinterpret_cast<uint32_t*>(buffer->pHead) = slot.count;
            buffer->pHead += 4;
        }
    }
    else
    {
        errorCode = arStorage.Write(4, reinterpret_cast<const uint8_t*>(&slot.count));
    }

    bool bretVal = (errorCode == 0);
    if (bretVal)
    {
        WriteFunctor writeFunctor;
        writeFunctor.bretVal = &bretVal;
        writeFunctor.arStorage = &arStorage;
        slot.functor = &writeFunctor;
        BSTScatterTableBase_ForEachImpl(filters, &slot);
    }
    return bretVal;
}
}   // namespace f4m_1413292c0

// @f4 0x141329360
// GameScript::Internal::InventoryFilter::SaveEmpty   bgsgamescriptinventoryeventhandler.cpp:236
namespace f4m_141329370 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool Internal_InventoryFilter_SaveEmpty(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_141329370

// @f4 0x1413293e0
// GameScript::Internal::InventoryFilter::Load   bgsgamescriptinventoryeventhandler.cpp:246
namespace f4m_1413293f0 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void _01();
    virtual void _02();
    virtual void _03();
    virtual int Read(uint64_t aSize, void* apBuffer) const;
};

namespace GameScript {
    bool ReadFormIDFromSave(const BSStorage& arStorage, uint32_t& arFormID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aValue, uint32_t aSeed);
}

struct BSTSetKeyValuePolicy {};
template <typename K> struct BSTScatterTableDefaultHashPolicy {};
template <typename K, typename V, typename Policy>
struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* next;
};
template <typename Entry> struct BSTScatterTableHeapAllocator {};
template <typename K, typename V, typename Policy, typename Hash, typename Alloc, uint32_t N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy> SetEntry;

template <typename Traits>
class BSTScatterTableBase {
public:
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    SetEntry* sentinel;
    uint64_t pad18;
    SetEntry* entries;

    static __forceinline uint32_t Hash(const uint32_t& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

    static __forceinline void Construct(SetEntry* e, const uint32_t& k, SetEntry* n) {
        e->key = k;
        e->next = n;
    }

    __forceinline SetEntry* GetFreeEntry(SetEntry* table) {
        SetEntry* result = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (capacity - 1);
                SetEntry* cand = &table[lastFree];
                if (!cand->next) {
                    result = cand;
                }
            } while (!result);
            --freeCount;
        }
        return result;
    }

    __forceinline bool SetAt(SetEntry* table, uint32_t hash, const uint32_t& key) {
        if (!table) {
            return false;
        }
        uint32_t mask = capacity - 1;
        SetEntry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, sentinel);
            --freeCount;
            return true;
        }
        SetEntry* cur = entry;
        do {
            if (cur->key == key) {
                return true;
            }
            cur = cur->next;
        } while (cur != sentinel);

        SetEntry* freeEntry = GetFreeEntry(table);
        if (!freeEntry) {
            return false;
        }

        SetEntry* home = &table[Hash(entry->key) & (capacity - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            SetEntry* prev = home;
            while (prev->next != entry) {
                prev = prev->next;
            }
            memcpy_s(freeEntry, sizeof(SetEntry), entry, sizeof(SetEntry));
            prev->next = freeEntry;
            Construct(entry, key, sentinel);
        }
        return true;
    }

    __forceinline void Insert(const uint32_t& key) {
        uint32_t hash = Hash(key);
        while (!SetAt(entries, hash, key)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    uint32_t,
    uint32_t,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<uint32_t>,
    BSTScatterTableHeapAllocator<SetEntry>,
    8> FormSetTraits;

struct FormIDSetOwner {
    uint8_t pad00[0x10];
    BSTScatterTableBase<FormSetTraits> set;
};

static __forceinline bool ReadCount(const BSStorage& storage, uint32_t& count) {
    __declspec(align(8)) uint32_t raw;
    int err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    return err == 0;
}

bool Internal_InventoryFilter_Load(FormIDSetOwner* self, const BSStorage& storage, uint16_t version) {
    uint32_t count2 = 0;
    uint32_t count1 = 0;
    bool ok = ReadCount(storage, count1);
    if (ok && version < 2) {
        ok = ReadCount(storage, count2);
    }
    uint32_t formID = 0;
    for (uint32_t i = 0; ok && i < count1; ++i) {
        ok = GameScript::ReadFormIDFromSave(storage, formID);
        if (ok) {
            self->set.Insert(formID);
        }
    }
    if (ok && version < 2) {
        for (uint32_t i = 0; ok && i < count2; ++i) {
            ok = GameScript::ReadFormIDFromSave(storage, formID);
            if (ok) {
                self->set.Insert(formID);
            }
        }
    }
    return ok;
}
}   // namespace f4m_1413293f0

// @f4 0x141329790
// GameScript::Internal::InventoryFilter::DumpEventInformationToLog   bgsgamescriptinventoryeventhandler.cpp:280
namespace f4m_1413297a0 {
struct Context
{
    uint8_t m_auGap00[0x10];
};

struct Capture
{
    void*  m_pA3;
    void** m_ppA2;
};

extern "C" void BSTScatterTableBase_ForEachImpl_2(void* ctx, Capture** ppCapture);

void Internal_InventoryFilter_DumpEventInformationToLog(Context* self, void* a2, void* a3)
{
    Capture cap;
    cap.m_pA3 = a3;
    cap.m_ppA2 = &a2;

    Capture* pCap = &cap;
    BSTScatterTableBase_ForEachImpl_2((char*)self + 0x10, &pCap);
}
}   // namespace f4m_1413297a0

// @f4 0x1413297f0
// <lambda_eef4d553706026d9756a0a1f770bde84>::operator()   bgsgamescriptinventoryeventhandler.cpp:191
namespace f4m_141329800 {
struct EvalNode_141329800
{
    uint8_t unk00[0x1a];      
    uint8_t unk1a;            
};

struct EvalContext_141329800
{
    bool* status;             
    void** left;              
    void** right;             
};

EvalNode_141329800* TESForm_GetFormByNumericID(int type);
void BGSListForm_ForEachIDAndItemInList(EvalNode_141329800* node, void** args);
bool SimpleFormPassesFilter_f(void* left, void* right);

bool lambda_eef4d553_op_call(EvalContext_141329800* context, int type)
{
    EvalNode_141329800* node = TESForm_GetFormByNumericID(type);
    void* rightValue = *context->right;
    void* leftValue = *context->left;
    bool failed = node == 0;

    if (!failed && leftValue != 0)
    {
        if (node->unk1a == 0x5e)
        {
            void* args[3];
            args[0] = &failed;
            args[1] = &leftValue;
            args[2] = &rightValue;
            BGSListForm_ForEachIDAndItemInList(node, args);
        }
        else
        {
            failed = SimpleFormPassesFilter_f(leftValue, rightValue);
        }
    }

    *context->status = failed;
    return *context->status == 0;
}
}   // namespace f4m_141329800

// @f4 0x1413298b0
// <lambda_1db04ca2823299075effd8511c5ece2a>::operator()   bgsgamescriptinventoryeventhandler.cpp:210
namespace f4m_1413298c0 {
bool GameScript_WriteFormIDToSave(void* arg);

struct PendingState {
    char* active;
    void* owner;
};

int lambda_1db04ca2_op_call(PendingState* self)
{
    int value = (*self->active != 0) && GameScript_WriteFormIDToSave(self->owner);
    *self->active = (char)value;
    return *self->active != 0;
}
}   // namespace f4m_1413298c0

// @f4 0x1413299d0
// <lambda_5eb4f15bb48aab1d07b8b05690c59e55>::operator()   bgsgamescriptinventoryeventhandler.cpp:285
namespace f4m_1413299e0 {
int BSStringT_SPrintF(uint8_t *, char *, uint64_t, char *, uint32_t, ...);
uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void lambda_5eb4f15b_op_call(uint64_t *a1,uint8_t *a2)
{
    int64_t *v1;
    char *v2;
    uint32_t v3;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s418;

    v1 = (int64_t *)a1[1];
    m_s418.f1 = (char *)0x0;
    v3 = 0;
    m_s418.f2 = 0;
    if (v1 != (int64_t *)0x0) {
        v3 = *(uint32_t *)((int64_t)v1 + 0x14);
        v2 = (char *)(*(uint64_t (**)(int64_t *))(*v1 + 0x1d0))(v1);
    }
    else {
        v2 = "<null form>";
    }
    BSStringT_SPrintF(m_s418.f0,"%s%s (%08X)",*a1,v2,v3);
    v2 = "";
    if (m_s418.f1 != (char *)0x0) {
        v2 = m_s418.f1;
    }
    BSFixedString_op_shift_left(a2,v2);
    return;
}
}   // namespace f4m_1413299e0

// @f4 0x141329a90
// <lambda_131d4fd078bb4d82eb8320ba562fe43d>::operator()   bgsgamescriptinventoryeventhandler.cpp:348
namespace f4m_141329aa0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer {
        uint64_t unk00;
        uint64_t unk08;
        uint8_t* pCurrent;

        template <typename T>
        void Write(const T& arVal)
        {
            *reinterpret_cast<T*>(pCurrent) = arVal;
            pCurrent += sizeof(T);
        }
    };
}

class BSStorage {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual BSStorageDefs::ErrorCode Write(uint32_t auiSize, const void* apData) = 0;

    template <typename T>
    BSStorageDefs::ErrorCode WriteValue(const T& arVal)
    {
        if (bUseStreamBuffer && pStreamBuffer) {
            BSStorageDefs::ErrorCode eErr = PrepareStreamBuffer(sizeof(T));
            if (eErr != BSStorageDefs::kNone)
                return eErr;
            pStreamBuffer->Write(arVal);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), &arVal);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiSize);

public:
    uint64_t unk08_data;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool bUseStreamBuffer;
};

namespace GameScript {
namespace Internal {
    class InventoryFilter {
    public:
        bool Save(BSStorage& arStorage) const;
        static bool SaveEmpty(BSStorage& arStorage);
    };
}
}

class IObjectHandlePolicy {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual uint64_t GetHandle(const void* apObject) const = 0;
};

struct lambda_131d4fd078bb4d82eb8320ba562fe43d {
    bool& rbSuccess;
    BSStorage& rStorage;
    const IObjectHandlePolicy* pHandlePolicy;

    BSContainer::ForEachResult operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const;
};

// src: PC_PDB_2019 0x141329aa0
BSContainer::ForEachResult lambda_131d4fd078bb4d82eb8320ba562fe43d::operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const
{
    rbSuccess = rbSuccess && (rStorage.WriteValue(pHandlePolicy->GetHandle(apObject)) == BSStorageDefs::kNone);
    if (apFilter) {
        rbSuccess = rbSuccess && apFilter->Save(rStorage);
    } else {
        rbSuccess = rbSuccess && GameScript::Internal::InventoryFilter::SaveEmpty(rStorage);
    }
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141329aa0

// @f4 0x141329ba0
// <lambda_ded7290a27f6f5ce1eadeb656461dcb9>::operator()   bgsgamescriptinventoryeventhandler.cpp:414
namespace f4m_141329bb0 {
extern "C" {
    extern const char DAT_142d900b0[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_141329bb0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141329bb0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141329bb0(void*** a, void* dst) {
    _FmtBuf_141329bb0 b;
    BSStringT_SPrintF(&b, DAT_142d900b0, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_141329bb0

// @f4 0x141329c20
// <lambda_3786e9703307cff26b8fe5f52b4734d0>::operator()   bgsgamescriptinventoryeventhandler.cpp:523
namespace f4m_141329c30 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141329c30
{
    explicit ScopedMemoryContext_141329c30(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141329c30() throw() { etMemContextS = saved; }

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

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR* apRef, void* apVM) throw();

struct Holder_141329c30 { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct Lambda_141329c30
{
    TESObjectREFR*& rpFirst;
    Holder_141329c30& rHolder;
    TESObjectREFR*& rpSecond;

    bool lambda_3786e970_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool Lambda_141329c30::lambda_3786e970_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext_141329c30 scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace f4m_141329c30

// @f4 0x14132a080
// <lambda_0bc23d5b7c7de87ef94325d843ed86e3>::operator()   bgsgamescriptinventoryeventhandler.cpp:600
namespace f4m_14132a090 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141329c30
{
    explicit ScopedMemoryContext_141329c30(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141329c30() throw() { etMemContextS = saved; }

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

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR* apRef, void* apVM) throw();
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(TESObjectREFR* apRef, void* apVM) throw();

struct Holder_141329c30 { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct Lambda_141329c30
{
    TESObjectREFR*& rpFirst;
    Holder_141329c30& rHolder;
    TESObjectREFR*& rpSecond;

    bool lambda_3786e970_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool Lambda_141329c30::lambda_3786e970_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext_141329c30 scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_2(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace f4m_14132a090

// @f4 0x14132a1b0
// <lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>::operator()   bgsgamescriptinventoryeventhandler.cpp:643
namespace f4m_14132a1c0 {
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kString = 2, kFloat = 4 };
    TypeInfo(RawType t) { data.bits = 0; data.raw = t; }
    RawType GetRawType() const;
    union {
        RawType raw;
        uint64_t bits;
    } data;
};

class Variable {
public:
    Variable(const TypeInfo& t) : type(t), data(0) {}
    void ReplaceWith(Variable& other) {
        std::swap(other.type, type);
        std::swap(other.data, data);
        other.Cleanup();
    }
    void FromString(const BSFixedString& value);
    void FromFloat(float f) {
        if (type.GetRawType() == TypeInfo::kFloat)
            data = *(uint32_t*)&f;
    }
private:
    void Cleanup();
    TypeInfo type;
    uint64_t data;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->QBuffer())[index];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct HolotapeChatterEvent {
    void* source;
    BSFixedString chatter;
    float time;
};

class ThreadMemoryContext {
public:
    explicit ThreadMemoryContext(uint32_t context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const {
        etMemContextS = previousContext;
    }
private:
    uint32_t previousContext;
};

struct HolotapeChatterCallback {
    bool lambda_ce7b2ef8_op_call(BSScrapArray<BSScript::Variable>& arArgs) const;
    const HolotapeChatterEvent* event;
};

// src: PC_PDB_2019 0x14132a1c0 (lambda operator() in BGSGameScriptInventoryEventHandler.cpp)
bool HolotapeChatterCallback::lambda_ce7b2ef8_op_call(BSScrapArray<BSScript::Variable>& arArgs) const {
    ThreadMemoryContext ctx(18);
    arArgs.SetSize(2);
    {
        BSScript::Variable argument(BSScript::TypeInfo::kString);
        argument.FromString(event->chatter);
        arArgs[0].ReplaceWith(argument);
    }
    {
        const float time = event->time;
        BSScript::Variable argument(BSScript::TypeInfo::kFloat);
        argument.FromFloat(time);
        arArgs[1].ReplaceWith(argument);
    }
    ctx.Restore();
    return true;
}
}   // namespace f4m_14132a1c0

// @f4 0x14132a310
// <lambda_4e0beadb02b6780b9eeeff8011270e3c>::operator()   bgsgamescriptinventoryeventhandler.cpp:724
namespace f4m_14132a320 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_4e0beadb_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF(&buffer, "%sInventory Filters:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14132a320

// @f4 0x14132a370
// <lambda_cfa19c96500b466a7c679b8b487a537f>::<lambda_cfa19c96500b466a7c679b8b487a537f>   bgsgamescriptinventoryeventhandler.cpp:751
namespace f4m_14132a380 {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t lambda_cfa19c96_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = value1;
    BSFixedString_ctor_2((arg1 + 8), arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    return arg1;
}
}   // namespace f4m_14132a380

// @f4 0x14132a3c0
// <lambda_cfa19c96500b466a7c679b8b487a537f>::operator()   bgsgamescriptinventoryeventhandler.cpp:732
namespace f4m_14132a3d0 {
struct Target_14132a3d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
};

struct Output_14132a3d0 {
    Target_14132a3d0* target;          
};

struct Info_14132a3d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    void* unk40;                       
};

struct Context_14132a3d0 {
    void* unk00;                       
    uint64_t unk08;                    
    void* unk10;                       
    Info_14132a3d0* unk18;             
};

struct Message_14132a3d0 {
    void* function;                    
};

struct FixedString_14132a3d0 {
    void* data;                        
    uint32_t length;                   
};

struct Slots_14132a3d0 {
    void* first;                       
    void* second;                      
};

struct CachedError_14132a3d0 {
    void* vtable;                      
    Slots_14132a3d0* args;             
};

struct MessageData_14132a3d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    FixedString_14132a3d0 name;        
};

extern "C" {
extern uint8_t DAT_142d901d0;
extern uint8_t DAT_142c4bb83;
extern uint8_t DAT_142d8e0e0;

void* BSScript_Object_GetHandle(void* function);
int BSFixedString_QLength(uint64_t* guard);
bool BSScript_IsTypeOrParentType(uint64_t* guard, void* function);
void BSScript_ICachedErrorMessage_ctor(CachedError_14132a3d0* error);
void BSFixedString_ctor(FixedString_14132a3d0* string);
void BSScript_ErrorLogger_PostCachedError(void* object, CachedError_14132a3d0* error, int flags);
void BSFixedString_dtor(FixedString_14132a3d0* string);
void BSScript_ICachedErrorMessage_dtor(CachedError_14132a3d0* error);
void BSStringT_SPrintF_2(MessageData_14132a3d0* data, void* format, void* name);
void BSTScatterTableBase_ForEachImpl_2(void* target, Slots_14132a3d0** indirect);
}

int lambda_cfa19c96_op_call(Context_14132a3d0* context, Message_14132a3d0* message, Output_14132a3d0* output)
{
    if (message->function != 0 && BSScript_Object_GetHandle(message->function) == context->unk00 &&
        (!BSFixedString_QLength(&context->unk08) || BSScript_IsTypeOrParentType(&context->unk08, message->function)))
    {

    Slots_14132a3d0 slots;
    slots.first = context->unk18;
    slots.second = message;
    void* object = context->unk10;

    CachedError_14132a3d0 error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = &DAT_142d901d0;
    error.args = &slots;

    FixedString_14132a3d0 formatted;
    BSFixedString_ctor(&formatted);
    BSScript_ErrorLogger_PostCachedError(object, &error, 0);
    BSFixedString_dtor(&formatted);
    BSScript_ICachedErrorMessage_dtor(&error);

    void* fallback = &DAT_142c4bb83;
    MessageData_14132a3d0 data;
    data.name.data = 0;
    data.name.length = 0;

    void* name = fallback;
    if (context->unk18->unk40 != 0)
        name = context->unk18->unk40;
    BSStringT_SPrintF_2(&data, &DAT_142d8e0e0, name);

    if (data.name.data != 0)
        fallback = data.name.data;

    slots.first = context->unk10;
    void* finalName = fallback;
    slots.second = &finalName;
    Slots_14132a3d0* indirect = &slots;
    BSTScatterTableBase_ForEachImpl_2(&output->target->unk10, &indirect);

    }
    return 1;
}
}   // namespace f4m_14132a3d0

// @f4 0x14132a560
// <lambda_93e4c1ed6052968f3e710a5d4f1266f5>::operator()   bgsgamescriptinventoryeventhandler.cpp:736
namespace f4m_14132a570 {
// The game's interned string type; its assignment operator is out of line.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* rhs);
};

extern const char DAT_142c4bb83; // empty fallback string

extern void BSScript_Object_CastToString(void* source, char* buffer, uint32_t length, int flags);
extern void BSStringT_SPrintF(void* self, const char* format, ...);

struct NameHolder
{
    uint8_t pad00[0x40];
    const char* name; // +0x40
};

struct DataHolder
{
    void* value; // +0x00
};

class InventoryRef
{
public:
    NameHolder* nameHolder; // +0x00
    DataHolder* dataHolder; // +0x08
};

// Fixed-capacity text builder the engine's formatting helper writes through.
struct TextBuffer
{
    char buffer[0x400];   // +0x000
    const char* data;     // +0x400
    uint32_t length;      // +0x408

    TextBuffer() : data(0), length(0) {}

    const char* c_str() const { return data ? data : &DAT_142c4bb83; }
};

BSFixedString& lambda_93e4c1ed_op_call(InventoryRef* self, BSFixedString& out)
{
    char name[0x400];

    BSScript_Object_CastToString(self->dataHolder->value, name, 0x400, 0);

    TextBuffer text;
    BSStringT_SPrintF(&text, "%s%s contains inventory filters:",
                  self->nameHolder->name ? self->nameHolder->name : &DAT_142c4bb83,
                  name);

    return out = text.c_str();
}
}   // namespace f4m_14132a570

// @f4 0x14132a620
// <lambda_0697169572d20ad66d515a1217aacf92>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14132a630 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_06971695_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14132a630

// @f4 0x14132a6a0
// <lambda_d1a4e33151dcc47e7216932ab042aed0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14132a6b0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d1a4e331_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14132a6b0

// @f4 0x14132a710
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_14132a720 {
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

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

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
            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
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
}   // namespace f4m_14132a720

// @f4 0x14132ab90
// <lambda_9d351c540ef1e6eaeec13f31f5498eb8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14132aba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d351c54_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14132aba0

// @f4 0x14132abe0
// <lambda_9d351c540ef1e6eaeec13f31f5498eb8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14132abf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d351c54(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14132abf0

// @f4 0x14132ac60
// <lambda_36e9de4b995d6f9ebc733e231290b999>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14132ac70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_36e9de4b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14132ac70

// @f4 0x14132ac80
// <lambda_36e9de4b995d6f9ebc733e231290b999>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14132ac90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_36e9de4b(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_14132ac90

// @f4 0x14132acb0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_14132acc0 {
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
}   // namespace f4m_14132acc0

// @f4 0x14132ad80
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_14132ad90 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData_14132ad90 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_14132ad90* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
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
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx_14132ad90 : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_2(Owner* owner, void* key, Container* container, RegistryEx_14132ad90* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_14132ad90

// @f4 0x14132b880
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebf   bstscrapfunction.h:74
namespace f4m_14132b890 {
struct Params {
    uint64_t v0, v1, v2, v3, v4;
    Params() {}
    Params(const Params& o) : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4) {}
};
extern "C" void std_Func_class_Do_alloc(void* self, Params params, bool* result);
void* BSTThreadScrapFunction_ctor(void* self, Params params)
{
    bool result;
    std_Func_class_Do_alloc(self, params, &result);
    return self;
}
}   // namespace f4m_14132b890

// @f4 0x14132b900
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,   functional:618
namespace f4m_14132b910 {
void std_Func_class_Do_alloc(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    std_Func_class_Do_alloc(arg0, arg3, &out1);
    return arg0;
}
}   // namespace f4m_14132b910

// @f4 0x14132b990
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:606
namespace f4m_14132b9a0 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey14132b9a0 {
    bool operator==(const ScatterTableKey14132b9a0& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor(ScatterTableKey14132b9a0* key);

struct ScatterTableEntry14132b9a0
{
    ScatterTableKey14132b9a0 key;
    uint64_t value;
    ScatterTableEntry14132b9a0* next;
};

struct ScatterTable14132b9a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14132b9a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14132b9a0(ScatterTable14132b9a0* table, ScatterTableEntry14132b9a0* entries, uint32_t hash, const ScatterTableKey14132b9a0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14132b9a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14132b9a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14132b9a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14132b9a0

// @f4 0x14132bc60
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_N   bstscrapfunction.h:51
namespace f4m_14132bc70 {
// src: reasoned name. Copies a five-word descriptor then registers it.
void std_Func_class_Do_alloc(void* self, const void* descriptor, void** resultOut);

struct Descriptor
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

void* BSCore_CreateThreadScrapFunction(void* self, const Descriptor* src)
{
    Descriptor copy = *src;
    void* result;
    std_Func_class_Do_alloc(self, &copy, &result);
    return self;
}
}   // namespace f4m_14132bc70

// @f4 0x14132bd60
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_1db04ca2823299075effd8511c5ece2a> >   bstset.h:95
namespace f4m_14132bd70 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14132bd70

// @f4 0x14132bd80
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_8d8b4e2798abf87307a0f1a2cd8e39d1> >   bstset.h:102
namespace f4m_14132bd90 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14132bd90

// @f4 0x14132bdb0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_eef4d553706026d9756a0a1f770bde84> >   bstset.h:102
namespace f4m_14132bdc0 {
extern "C" uint32_t lambda_eef4d553_op_call(void* visitor, uint32_t key);

struct _14132bdc0_Entry {
    uint32_t key;
    uint32_t padKey;
    _14132bdc0_Entry* next;
};

struct _14132bdc0_Iter {
    _14132bdc0_Entry* cur;
    _14132bdc0_Entry* end;

    _14132bdc0_Iter(_14132bdc0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _14132bdc0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _14132bdc0_Entry* entries;

    _14132bdc0_Iter Begin() const {
        return _14132bdc0_Iter(entries, cap);
    }

    _14132bdc0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _14132bdc0_TraverseEntries(_14132bdc0_Table* table, void* visitor) {
    _14132bdc0_Iter it = table->Begin();
    _14132bdc0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_eef4d553_op_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14132bdc0

// @f4 0x14132be50
// BGSListForm::ForEachIDAndItemInList<<lambda_e8f792d53b438b2717e87955c23e54e6> >   bgslistform.h:130
namespace f4m_14132be60 {
struct IndexBuffer_14132be60 {
    uint32_t* values;                 
    uint64_t unk08;                   
    uint32_t count;                   
};

struct Source_14132be60 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    void** items;                     
    uint64_t unk28;                   
    uint32_t count;                   
    IndexBuffer_14132be60* indices;   
};

struct State_14132be60 {
    uint8_t* result;                  
    void** first;                     
    void** second;                    
};

uint8_t SimpleFormPassesFilter_f(void* a, void* b);
void* TESForm_GetFormByNumericID(uint32_t index);

void BGSListForm_ForEachIDAndItemInList(Source_14132be60* source, State_14132be60* state)
{
    int ok = 1;
    uint32_t i = 0;

    for (; i < source->count && ok == 1; ++i) {
        void* item = source->items[i];
        void** second = state->second;
        void** first = state->first;
        *state->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(SimpleFormPassesFilter_f)(*first, *second, item);
        ok = (*state->result == 0);
    }

    if (source->indices && ok == 1) {
        for (i = 0; i < source->indices->count && ok == 1; ++i) {
            void* item = TESForm_GetFormByNumericID(source->indices->values[i]);
            void** second = state->second;
            void** first = state->first;
            *state->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(SimpleFormPassesFilter_f)(*first, *second, item);
            ok = (*state->result == 0);
        }
    }
}
}   // namespace f4m_14132be60

// @f4 0x14132bf10
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1520
namespace f4m_14132bf20 {
int lambda_131d4fd0_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_3(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_131d4fd0_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_14132bf20

// @f4 0x14132bfb0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1505
namespace f4m_14132bfc0 {
// BSTScatterTableEntry  // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    void* key;
    void* value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableBase  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char pad0[4];
    unsigned int uiSize;
    char pad8[24];
    BSTScatterTableEntry* pTable;
};

// <lambda_cfa19c96500b466a7c679b8b487a537f>::operator()  // src: PDB 1.10.155
int lambda_cfa19c96_op_call(const void* aFunctor, const void* apKey, void* apValue);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_4(BSTScatterTableBase* apThis, const void* aFunctor)
{
    BSTScatterTableEntry* pTable = apThis->pTable;
    BSTScatterTableEntry* pEnd = nullptr;
    BSTScatterTableEntry* pCurr = nullptr;
    BSTScatterTableEntry* pLast = nullptr;

    if (pTable != nullptr) {
        pCurr = apThis->pTable;
        pLast = &pTable[apThis->uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false) {
            ++pCurr;
        }
    }

    if (apThis->pTable != nullptr) {
        pEnd = &pTable[apThis->uiSize];
    }

    int result = 1;
    while (pCurr != pEnd) {
        if (result != 1) {
            break;
        }
        result = lambda_cfa19c96_op_call(aFunctor, pCurr, &pCurr->value);
        do {
            ++pCurr;
        } while (pCurr < pLast && pCurr->pNext == nullptr);
    }
}
}   // namespace f4m_14132bfc0

// @f4 0x14132c050
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_14132c060 {
// src: PC_PDB_2019 0x14132c060
//
// Iteration over the set of form IDs whose inventory event could not be handled. The table is a
// scatter table of 16-byte entries; empty slots are marked by a null link field. For every live
// entry the form is resolved and a cached error message naming that form is posted.

extern "C" char DAT_142d90188[];                  // cached-error-message vftable
extern "C" void BSScript_ICachedErrorMessage_ctor(void* apMessage);   // BSScript::ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* apMessage);   // BSScript::ICachedErrorMessage dtor
extern "C" void BSFixedString_ctor(void* apString);    // BSFixedString ctor
extern "C" void BSFixedString_dtor(void* apString);    // BSFixedString dtor
extern "C" void BSScript_ErrorLogger_PostCachedError(void* apLogger, void const* apMessage, bool abError);

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct InventoryTableEntry {
    unsigned int key;
    unsigned int value;
    void* next;
};

class InventoryFormSetTable {
public:
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    InventoryTableEntry* pTable;
};

static_assert(sizeof(InventoryTableEntry) == 16, "entry stride");
static_assert(sizeof(InventoryFormSetTable) == 40, "table layout");

// State the shim functor closes over.
struct InventoryErrorSource {
    void* m_logger;
    BSFixedString* m_text;
};

// The functor's captured values: the message text and the offending form.
struct InventoryErrorValues {
    void* m_text;
    TESForm* m_form;
};

// A cached error message: vtable, the values it formats with, and the output string.
struct CachedInventoryErrorMessage {
    void const* m_vtable;
    InventoryErrorValues const* m_values;
    BSFixedString m_msg;
};

struct InventoryEventForEachFunctor {
    InventoryErrorSource* m_source;
};

void BSTScatterTableBase_ForEachImpl_2(InventoryFormSetTable const* self, InventoryEventForEachFunctor const* aFunctor)
{
    InventoryTableEntry* p = 0;
    InventoryTableEntry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    InventoryTableEntry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    if (p == end2)
        return;

    do {
        void* pSrcLog = aFunctor->m_source;
        TESForm* pForm = TESForm::GetFormByNumericID(p->key);
        void* pText = ((void**)pSrcLog)[1];
        void* pTextData = *(void**)pText;
        pSrcLog = *(void**)pSrcLog;

        InventoryErrorValues kValues;
        kValues.m_text = pTextData;
        kValues.m_form = pForm;

        CachedInventoryErrorMessage kCached;
        BSScript_ICachedErrorMessage_ctor(&kCached);
        kCached.m_values = &kValues;
        kCached.m_vtable = DAT_142d90188;
        BSFixedString_ctor(&kCached.m_msg);
        BSScript_ErrorLogger_PostCachedError((void*)pSrcLog, &kCached, false);
        BSFixedString_dtor(&kCached.m_msg);
        BSScript_ICachedErrorMessage_dtor(&kCached);

        do { p += 1; } while (p < end1 && p->next == 0);
    } while (p != end2);
}
}   // namespace f4m_14132c060

// @f4 0x14132c160
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_14132c170 {
extern "C" uint32_t lambda_eef4d553_op_call(void* visitor, uint32_t key);

struct _14132c170_Entry {
    uint32_t key;
    uint32_t padKey;
    _14132c170_Entry* next;
};

struct _14132c170_Iter {
    _14132c170_Entry* cur;
    _14132c170_Entry* end;

    _14132c170_Iter(_14132c170_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _14132c170_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _14132c170_Entry* entries;

    _14132c170_Iter Begin() const {
        return _14132c170_Iter(entries, cap);
    }

    _14132c170_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _14132c170_TraverseEntries(_14132c170_Table* table, void** visitorPtr) {
    _14132c170_Iter it = table->Begin();
    _14132c170_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_eef4d553_op_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14132c170

// @f4 0x14132c200
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1520
namespace f4m_14132c210 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
// GameScript::WriteFormIDToSave  // src: modding community (Buffout 4 PDB)
bool GameScript_WriteFormIDToSave(BSStorage& storage, uint32_t formID);
}

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1db04ca2823299075effd8511c5ece2a_: writes each form id until one fails (its type has no name in C++).
struct WriteFormIDs {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        ok = ok && GameScript::GameScript_WriteFormIDToSave(storage, formID);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
};

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(uint32_t& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::BSTScatterTableBase_ForEachImpl<SetForEachShimFunctor<WriteFormIDs>>(SetForEachShimFunctor<WriteFormIDs>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14132c210

// @f4 0x14132c2d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:342
namespace f4m_14132c2e0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14132c2e0

// @f4 0x14132c340
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:962
namespace f4m_14132c350 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableDefaultKVStorage_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSTScatterTableDefaultKVStorage_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14132c350

// @f4 0x14132c400
// BSScript::ErrorLogger::PostError<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >   bsscripterrorlogger.h:236
namespace f4m_14132c410 {
extern char DAT_142d901b8;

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
    message.vtable = &DAT_142d901b8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14132c410

// @f4 0x14132c480
// BSScript::ErrorLogger::PostError<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >   bsscripterrorlogger.h:236
namespace f4m_14132c490 {
extern char DAT_142d90188;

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

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90188;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14132c490

// @f4 0x14132c500
// BSScript::ErrorLogger::PostError<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >   bsscripterrorlogger.h:236
namespace f4m_14132c510 {
extern char DAT_142d901d0;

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
    message.vtable = &DAT_142d901d0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14132c510

// @f4 0x14132c580
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >   bsscriptivirtualmachine.h:537
namespace f4m_14132c590 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d901a0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d901a0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14132c590

// @f4 0x14132c600
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:438
namespace f4m_14132c610 {
// BSScript::Object: only its reference-count increment is used here.
struct ScriptObject_14132c610 {
    void BSScript_Object_IncRef() throw();   // BSScript::Object::IncRef
};

// The key: BSTSmartPointer<BSScript::Object>.
struct FixedStr_14132c610 {
    ScriptObject_14132c610* pData;
    __forceinline FixedStr_14132c610(const FixedStr_14132c610& o) : pData(o.pData) {
        if (o.pData) { o.pData->BSScript_Object_IncRef(); }
    }
};

// GameScript::Internal::InventoryFilter: an intrusive count, then a set at +0x10 that its destructor tears down.
struct RefObj_14132c610 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
void BSTScatterTableBase_dtor_2(uint64_t* m);   // the filter set's BSTScatterTableBase destructor
}

struct SmartPtr_14132c610 {
    RefObj_14132c610* ptr;

    __forceinline SmartPtr_14132c610& operator=(const SmartPtr_14132c610& other) {
        RefObj_14132c610* old = ptr;
        RefObj_14132c610* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_2(&old->member10);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_14132c610(const SmartPtr_14132c610& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_14132c610;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14132c610* dst, ScatterEntry_14132c610* next, const FixedStr_14132c610* key, const SmartPtr_14132c610* value);

struct ScatterEntry_14132c610 {
    FixedStr_14132c610 key;
    SmartPtr_14132c610 value;
    ScatterEntry_14132c610* next;

    __forceinline ScatterEntry_14132c610(ScatterEntry_14132c610* nextEntry, const FixedStr_14132c610& newKey, const SmartPtr_14132c610& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14132c610;
extern ScatterEntry_14132c610* BSTScatterTableKernel_GetNewEntry(ScatterTable_14132c610* table, ScatterEntry_14132c610* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14132c610 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14132c610* sentinel;
    bool SetAt(ScatterEntry_14132c610* entries, uint32_t hash, const FixedStr_14132c610* key, const SmartPtr_14132c610* value);
};

// src: PC_PDB_2019 0x14132c610 (sibling 0x14016e920 is the BSFixedString-keyed table)
bool ScatterTable_14132c610::SetAt(ScatterEntry_14132c610* entries, uint32_t hash, const FixedStr_14132c610* key, const SmartPtr_14132c610* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14132c610* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14132c610(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14132c610* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14132c610* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14132c610* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14132c610), entry, sizeof(ScatterEntry_14132c610));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14132c610

// @f4 0x14132c7d0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1058
namespace f4m_14132c7e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14132c7e0

// @f4 0x14132c8b0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed   functional:515
namespace f4m_14132c8c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d902a8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc_14132c8c0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*lambda);
}
}   // namespace f4m_14132c8c0

// @f4 0x14132c950
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b47   functional:515
namespace f4m_14132c960 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d901e8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc_14132c960(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*lambda);
}
}   // namespace f4m_14132c960

// @f4 0x14132c9f0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2   functional:515
namespace f4m_14132ca00 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902e8;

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
struct ScriptArrayCallbackImpl_ce7b2ef8 {
    explicit ScriptArrayCallbackImpl_ce7b2ef8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d902e8), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_ce7b2ef8_ResetAlloc_14132ca00(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_ce7b2ef8));
    function->impl = new (block) ScriptArrayCallbackImpl_ce7b2ef8(*lambda);
}
}   // namespace f4m_14132ca00

// @f4 0x14132ca90
// std::_Func_class<bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_   functional:515
namespace f4m_14132caa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90268), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc_14132caa0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*lambda);
}
}   // namespace f4m_14132caa0

// @f4 0x14132cb30
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f   functional:515
namespace f4m_14132cb40 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d90228[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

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

struct InventoryEventBinding {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
};

struct InventoryEventImpl {
    const void* vtable;
    InventoryEventBinding binding;
    uint8_t pad30[0x10];
};

struct InventoryEventFunction {
    void* storage[3];
    InventoryEventImpl* impl;
};

// src: PC_PDB_2019 0x14132cb40
void std_Func_class_Do_alloc(InventoryEventFunction* self, const InventoryEventBinding& _Val, BSTThreadScrapSTLAllocator _Ax)
{
    BSTThreadScrapSTLAllocator allocator;
    InventoryEventImpl* result = 0;
    void* block = allocator.allocate(sizeof(InventoryEventImpl));
    if (block) {
        result = new (block) InventoryEventImpl;
        result->vtable = DAT_142d90228;
        result->binding = _Val;
    }
    self->impl = result;
}
}   // namespace f4m_14132cb40

// @f4 0x14132cc00
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_0bc23d5b7c7de87ef94325d843ed86e3> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14132cc10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d902a8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc_14132cc10(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*lambda);
}
}   // namespace f4m_14132cc10

// @f4 0x14132cca0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_3786e9703307cff26b8fe5f52b4734d0> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14132ccb0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d901e8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc_14132ccb0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*lambda);
}
}   // namespace f4m_14132ccb0

// @f4 0x14132cde0
// std::_Func_class<bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_fde5815b1f49c19cc09e   functional:515
namespace f4m_14132cdf0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90268), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc_14132cdf0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*lambda);
}
}   // namespace f4m_14132cdf0

// @f4 0x14132d210
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount> >::BSTScatter   bstscattertable.h:1611
namespace f4m_14132d220 {
extern "C" long _InterlockedIncrement(volatile long* addend);

namespace BSScript { struct Object; }

namespace GameScript { namespace Internal {
// InventoryFilter ref-count word at offset zero. // src: PDB 1.10.155
struct InventoryFilter
{
    long refCount;
};
}}

// BSScript::Object::IncRef // src: PDB 1.10.155
void BSScript_Object_IncRef(BSScript::Object* aObject);

// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object>,
// BSTSmartPointer<GameScript::Internal::InventoryFilter> > // src: PDB 1.10.155
struct ScatterTableKVStorage
{
    BSScript::Object* key;
    GameScript::Internal::InventoryFilter* value;
};

// BSTScatterTableDefaultKVStorage<...>::BSTScatterTableDefaultKVStorage // src: PDB 1.10.155
ScatterTableKVStorage* BSTScatterTableDefaultKVStorage_ctor(ScatterTableKVStorage* thisPtr,
                                     BSScript::Object* const* aKey,
                                     GameScript::Internal::InventoryFilter* const* aValue)
{
    thisPtr->key = *aKey;
    if (*aKey != nullptr)
        BSScript_Object_IncRef(*aKey);
    thisPtr->value = *aValue;
    if (*aValue != nullptr)
        _InterlockedIncrement(&(*aValue)->refCount);
    return thisPtr;
}
}   // namespace f4m_14132d220

// @f4 0x14132d260
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_14132d270 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg3);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_14132d270

// @f4 0x14132d440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >::CachedErrorMessageImpl<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >   bsscripterrorlogger.h:159
namespace f4m_14132d450 {
extern char DAT_142d901b8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901b8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d450

// @f4 0x14132d480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >::CachedErrorMessageImpl<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >   bsscripterrorlogger.h:159
namespace f4m_14132d490 {
extern char DAT_142d90188;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90188;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d490

// @f4 0x14132d4c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >   bsscripterrorlogger.h:159
namespace f4m_14132d4d0 {
extern char DAT_142d901d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901d0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d4d0

// @f4 0x14132d500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >::CachedErrorMessageImpl<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >   bsscripterrorlogger.h:159
namespace f4m_14132d510 {
extern char DAT_142d901a0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901a0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d510

// @f4 0x14132d870
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1024
namespace f4m_14132d880 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                BSTScatterTableDefaultKVStorage_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14132d880

// @f4 0x14132d940
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount> >::~BSTScatte
namespace f4m_14132d950 {
// Releases the two references held by a small holder: a shared block at +08, then an object at +00.

// A reference-counted object; the class is not identified yet.
class Unknown14132d950Object;

int BSScript_Object_DecRef(Unknown14132d950Object* object);
void BSScript_Object_dtor(Unknown14132d950Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// The payload of the shared block; the class is not identified yet.
struct Unknown14132d950Payload;
void BSTScatterTableBase_dtor_2(Unknown14132d950Payload* payload);

// A shared block: a reference count followed by its payload at +10.
struct Unknown14132d950Shared
{
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

struct Unknown14132d950Holder
{
    Unknown14132d950Object* object;
    Unknown14132d950Shared* shared;
};

void BSTScatterTableDefaultKVStorage_dtor(Unknown14132d950Holder* holder)
{
    Unknown14132d950Shared* shared = holder->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        BSTScatterTableBase_dtor_2(reinterpret_cast<Unknown14132d950Payload*>(shared + 1));
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(shared, false);
    }

    Unknown14132d950Object* object = holder->object;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_14132d950

// @f4 0x14132da50
// BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14132da60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_2(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor_2((value1 + 0x10));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14132da60

// @f4 0x14132db00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >::~CachedErrorMessageImpl<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >
namespace f4m_14132db10 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14132db10

// @f4 0x14132db20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >::~CachedErrorMessageImpl<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >
namespace f4m_14132db30 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_2(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14132db30

// @f4 0x14132db40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >::~CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >
namespace f4m_14132db50 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_3(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14132db50

// @f4 0x14132db60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >::~CachedErrorMessageImpl<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >
namespace f4m_14132db70 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_4(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14132db70

// @f4 0x14132dc20
// BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14132dc30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SharedPayload {
    void BSTScatterTableBase_dtor_2();
};

struct SharedData {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    SharedPayload payload;
};

struct SharedPointer {
    SharedPointer& BSTSmartPointer_op_assign(const SharedPointer& other);

    SharedData* data;
};

// Assigns other, releasing the old data.
SharedPointer& SharedPointer::BSTSmartPointer_op_assign(const SharedPointer& other) {
    SharedData* incoming = other.data;
    SharedData* old = data;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        data = incoming;
        if (old && !_InterlockedDecrement(&old->refCount)) {
            old->payload.BSTScatterTableBase_dtor_2();
            GetMemoryManager()->Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace f4m_14132dc30

// @f4 0x14132dd60
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<<lambda_1db04ca2823299075effd8511c5ece2a> >::operator()   bstset.h:136
namespace f4m_14132dd70 {
class BSStorage;

namespace GameScript {
    bool WriteFormIDToSave(BSStorage& storage, uint32_t formId);
}

struct SaveContext {
    bool* ok;
    BSStorage* storage;
};

struct SaveFunctor {
    SaveContext* ctx;
};

extern "C" uint32_t BSTSetBase_SetForEachShimFunctor_op_call(SaveFunctor* self, const uint32_t* formId) {
    SaveContext* ctx = self->ctx;
    *ctx->ok = *ctx->ok && GameScript::WriteFormIDToSave(*ctx->storage, *formId);
    return *ctx->ok ? 1 : 0;
}
}   // namespace f4m_14132dd70

// @f4 0x14132dde0
// BSTEventSink<HolotapeChatterEvent>::`scalar deleting destructor'
namespace f4m_14132ddf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HolotapeChatterEvent;

// src: RTTI (BSTEventSink<HolotapeChatterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapeChatterEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14132ddf0

// @f4 0x14132de30
// BSTEventSink<HolotapePlayEvent>::`scalar deleting destructor'
namespace f4m_14132de40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HolotapePlayEvent;

// src: RTTI (BSTEventSink<HolotapePlayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapePlayEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14132de40

// @f4 0x14132de80
// BSTEventSink<TESEquipEvent>::`scalar deleting destructor'
namespace f4m_14132de90 {
struct TESEquipEvent;
struct MemoryManager;

template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event*, void*);
};

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

typedef BSTEventSink<TESEquipEvent> EquipEventSink;

EquipEventSink* BSTEventSink_scalar_deleting_destructor_3(EquipEventSink* sink, unsigned flags)
{
    sink->EquipEventSink::~EquipEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_14132de90

// @f4 0x14132ded0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKV
namespace f4m_14132dee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor(apArg1, apArg2);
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
}   // namespace f4m_14132dee0

// @f4 0x14132df30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >::`scalar deleting destructor'
namespace f4m_14132df40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132df40 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132df40* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl14132df40* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132df40* CachedErrorMessageImpl14132df40::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14132df40

// @f4 0x14132dfa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >::`scalar deleting destructor'
namespace f4m_14132dfb0 {
struct MemoryManager;
struct CachedErrorMessage;

struct InternedString
{
    const char* text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(InternedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* formatterContext;
    InternedString cachedText;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t destructionFlags);
};

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t destructionFlags)
{
    BSFixedString_dtor(&cachedText);
    BSScript_ICachedErrorMessage_dtor(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14132dfb0

// @f4 0x14132e010
// BSScript::Internal::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >::`scalar deleting destructor'
namespace f4m_14132e020 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132e020 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132e020* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl14132e020* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132e020* CachedErrorMessageImpl14132e020::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14132e020

// @f4 0x14132e080
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >::`scalar deleting destructor'
namespace f4m_14132e090 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132e090 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132e090* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl14132e090* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132e090* CachedErrorMessageImpl14132e090::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14132e090

// @f4 0x14132e0f0
// std::_Func_base<bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_14132e100 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d90148[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14132e100 {
    const void* const* vftable;

    EventSink14132e100* std_Func_base_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14132e100* EventSink14132e100::std_Func_base_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d90148;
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
}   // namespace f4m_14132e100

// @f4 0x14132e140
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14132e150 {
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
struct EventSink14132e150 {
    const void* const* vftable;

    EventSink14132e150* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14132e150* EventSink14132e150::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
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
}   // namespace f4m_14132e150

// @f4 0x14132e190
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14132e1a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSScript
{
    class Variable;
}

// src: RTTI
template <class T>
class BSScrapArray;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> CallbackBase_14132e1a0;

// A stored callback taking the script's argument array.
struct Callback_14132e1a0 : CallbackBase_14132e1a0
{
    Callback_14132e1a0* std_Func_impl_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: runs the base destructor and frees the callback when bit 0 is set.
Callback_14132e1a0* Callback_14132e1a0::std_Func_impl_scalar_deleting_destructor_2(uint32_t flags)
{
    this->CallbackBase_14132e1a0::~CallbackBase_14132e1a0();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_14132e1a0

// @f4 0x14132e1e0
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14132e1f0 {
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
struct EventSink14132e1f0 {
    const void* const* vftable;

    EventSink14132e1f0* std_Func_impl_scalar_deleting_destructor_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14132e1f0* EventSink14132e1f0::std_Func_impl_scalar_deleting_destructor_3(uint32_t flags)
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
}   // namespace f4m_14132e1f0

// @f4 0x14132e230
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N
namespace f4m_14132e240 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d90148[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14132e240 {
    const void* const* vftable;

    EventSink14132e240* std_Func_impl_scalar_deleting_destructor_4(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14132e240* EventSink14132e240::std_Func_impl_scalar_deleting_destructor_4(uint32_t flags)
{
    vftable = DAT_142d90148;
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
}   // namespace f4m_14132e240

// @f4 0x14132e280
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc
namespace f4m_14132e290 {
struct ScriptCallableBase
{
    const void* dispatch;

    ScriptCallableBase* std_Func_impl_scalar_deleting_destructor_5(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ca2068[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ScriptCallableBase* ScriptCallableBase::std_Func_impl_scalar_deleting_destructor_5(uint32_t flags)
{
    dispatch = DAT_142ca2068;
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
}   // namespace f4m_14132e290

// @f4 0x14132e2d0
// GameScript::InventoryEventHandler::`scalar deleting destructor'
namespace f4m_14132e2e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_InventoryEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_InventoryEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_InventoryEventHandler_dtor(apArg1, apArg2);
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
}   // namespace f4m_14132e2e0

// @f4 0x14132e330
// GameScript::Internal::InventoryFilter::`scalar deleting destructor'
namespace f4m_14132e340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_2(void*);

void* Internal_InventoryFilter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_2((char*)apArg1 + 0x10);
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
}   // namespace f4m_14132e340

// @f4 0x14132e3a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCo   bstscattertable.h:1665
namespace f4m_14132e3b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14132e3b0

// @f4 0x14132e460
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:209
namespace f4m_14132e470 {
struct TargetObject
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

void BSScript_Object_IncRef(void* ptr);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void** source, void** refCount)
{
    if (object == NULL)
        return;
    object->unknown000 = *source;
    if (*source != NULL)
        BSScript_Object_IncRef(*source);
    object->unknown008 = *refCount;
    if (*refCount != NULL)
        _InterlockedIncrement((long*)*refCount);
    object->unknown010 = value;
}
}   // namespace f4m_14132e470

// @f4 0x14132e4c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCo   bstscattertable.h:1666
namespace f4m_14132e4d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14132e4d0

// @f4 0x14132e550
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:301
namespace f4m_14132e560 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14132e560

// @f4 0x14132e5b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1133
namespace f4m_14132e5c0 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_14132e5c0

// @f4 0x14132e650
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4e0beadb02b6780b9eeeff8011270e3c> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14132e660 {
// src: PC_PDB_2019 0x14132e660
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the inventory filters message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];        // 000
    char* pString;             // 400
    unsigned int uiLength;     // 408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct InventoryFiltersMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sInventory Filters:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedInventoryFiltersMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    InventoryFiltersMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t DAT_1458d4178;          // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // empty BSFixedString
void QEmptyString_2_destroy_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedInventoryFiltersMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    if (sCachedMessage == DAT_1458d4170) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace f4m_14132e660

// @f4 0x14132e720
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5eb4f15bb48aab1d07b8b05690c59e55> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14132e730 {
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
void lambda_5eb4f15b_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_5eb4f15b_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14132e730

// @f4 0x14132e7a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14132e7b0 {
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
void lambda_93e4c1ed_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_93e4c1ed_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14132e7b0

// @f4 0x14132e820
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ded7290a27f6f5ce1eadeb656461dcb9> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14132e830 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142d900b0[];

void BSFixedString_ctor_3(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
void* BSStringT_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_3(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF(&buffer, DAT_142d900b0, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_14132e830

// @f4 0x14132e8f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:236
namespace f4m_14132e900 {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14132e900

// @f4 0x14132e9e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:148
namespace f4m_14132e9f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14132e9f0

// @f4 0x14132e9f0
// GameScript::Internal::InventoryFilter::QHasFilters   bgsgamescriptinventoryeventhandler.cpp:144
namespace f4m_14132ea00 {
struct Record_14132ea00
{
    unsigned __int64 field00, field08;
    unsigned int field10;
    unsigned int first;
    unsigned int second;
};

// src: reasoned - tests whether the record's two integer values differ.
bool RecordValuesDiffer(const Record_14132ea00* record)
{
    return (record->first - record->second) != 0;
}
}   // namespace f4m_14132ea00

// @f4 0x14132ea00
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14132ea10 {
extern char DAT_145adcde0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145adcde0;
}
}   // namespace f4m_14132ea10

// @f4 0x14132ea10
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_14132ea20 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_14132ea20

// @f4 0x14132ea20
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKV   bstscattertable.h:77
namespace f4m_14132ea30 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_14132ea30

// @f4 0x14132ea30
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BSTDefaultSca   bsthashmap.h:309
namespace f4m_14132ea40 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14132ea40

// @f4 0x14132ea40
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1243
namespace f4m_14132ea50 {
struct Record_14132ea50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14132ea50* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14132ea50

// @f4 0x14132ea50
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:163
namespace f4m_14132ea60 {
extern char DAT_14380e628;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14380e628;
}
}   // namespace f4m_14132ea60

// @f4 0x14132ea60
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_14132ea70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132ea70

// @f4 0x14132ea70
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKV   bstscattertable.h:78
namespace f4m_14132ea80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132ea80

// @f4 0x14132ea80
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:916
namespace f4m_14132ea90 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14132ea90

// @f4 0x14132eb90
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::InventoryFilter>::Release   bstsmartpointer.h:428
namespace f4m_14132eba0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_2(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            BSTScatterTableBase_dtor_2((arg0 + 0x10));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_14132eba0

// @f4 0x14132ebe0
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BSTDefaultSca   bsthashmap.h:238
namespace f4m_14132ebf0 {
struct UnkTable_14132ebf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14132ebf0
{
    uint64_t unk00;
    UnkTable_14132ebf0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14132ebf0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14132ebf0* owner, uint64_t* key)
{
    UnkTable_14132ebf0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14132ebf0

// @f4 0x14132ec30
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:691
namespace f4m_14132ec40 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_14132ec40

// @f4 0x14132ec50
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1159
namespace f4m_14132ec60 {
struct HashMap_14132ec60
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_14132ec60* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14132ec60* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14132ec60

// @f4 0x14132ecb0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1030
namespace f4m_14132ecc0 {
// Lock-ceremony globals (claim 115 family).
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void* MemoryManager_Allocate(void*, int64_t, int, int);

// 0x18-byte element with a zeroed qword at +0x10.
struct Elem185 {
    char pad1[0x10];        // Q4 debt
    uint64_t f10;           // +0x10
};

// Holder: buffer at +0x20, counts at +0x04/+0x08/+0x0c.
struct H185 {
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04
    uint32_t f08;           // +0x08
    uint32_t fc;            // +0x0c
    char pad2[0x10];        // Q4 debt (0x10-0x1f)
    void* f20;              // +0x20
};

void BSTScatterTableBase_ReserveImpl(H185* h, uint32_t count)
{
    if (count == 0) {
        return;
    }
    if (h->f20 != 0 || h->f04 != 0) {
        return;
    }
    uint32_t n = 1;
    uint32_t k = n + 30;
    while (n < count && k--) {
        n += n;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, (int64_t)n * 24, 0, 0);
    h->f20 = mem;
    if (mem) {
        h->f04 = n;
        h->f08 = n;
        h->fc = n;
        if (n) {
            Elem185* e = (Elem185*)mem;
            do {
                e->f10 = 0;
                ++e;
            } while (--n);
        }
    }
}
}   // namespace f4m_14132ecc0

// @f4 0x14132edb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:370
namespace f4m_14132edc0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14132edc0

// @f4 0x14132ef00
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,BST   bstscattertable.h:1077
namespace f4m_14132ef10 {
struct HashMap_14132ef10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14132ef10* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14132ef10* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14132ef10* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14132ef10

// @f4 0x14132efc0
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132efd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902a8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132efd0

// @f4 0x14132f050
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f060 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d901e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f060

// @f4 0x14132f0e0
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f0f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14132f0f0

// @f4 0x14132f160
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N   functional:239
namespace f4m_14132f170 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90268;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f170

// @f4 0x14132f1f0
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc   functional:239
namespace f4m_14132f200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d90228[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy(void* src, void* mem)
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
        mem = ScrapHeap_Allocate(heap, 0x40, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = (void*)DAT_142d90228;
        ((void**)mem)[1] = ((void**)src)[1];
        ((void**)mem)[2] = ((void**)src)[2];
        ((void**)mem)[3] = ((void**)src)[3];
        ((void**)mem)[4] = ((void**)src)[4];
        ((void**)mem)[5] = ((void**)src)[5];
    }
    return mem;
}
}   // namespace f4m_14132f200

// @f4 0x14132f290
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f2a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bc23d5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda0bc23d5bFuncImpl
{
    virtual Lambda0bc23d5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bc23d5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bc23d5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0bc23d5bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f2a0

// @f4 0x14132f2f0
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f300 {
// std_Func_impl_Delete_this: std::function implementation slot 4 (delete this) for a callable stored with the
// thread scrap allocator: destroys the callable, then frees its block to the scrap heap when
// a_deallocate is set.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

struct ScrapHeap;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(InstancePool* a_pool);
void ScrapHeap_Deallocate(ScrapHeap* a_heap, void* a_block);

class ScrapFunctionImpl
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void std_Func_impl_Delete_this(bool a_deallocate);
    virtual void Destroy(bool a_deallocate);
};

void ScrapFunctionImpl::std_Func_impl_Delete_this(bool a_deallocate)
{
    Destroy(false);
    if (a_deallocate) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), this);
    }
}
}   // namespace f4m_14132f300

// @f4 0x14132f350
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f360 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ce7b2ef8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdace7b2ef8FuncImpl
{
    virtual Lambdace7b2ef8FuncImpl* _Copy(void* where) = 0;
    virtual Lambdace7b2ef8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdace7b2ef8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdace7b2ef8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f360

// @f4 0x14132f3b0
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N   functional:239
namespace f4m_14132f3c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fde5815b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdafde5815bFuncImpl
{
    virtual Lambdafde5815bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafde5815bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafde5815bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafde5815bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f3c0

// @f4 0x14132f410
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc   functional:239
namespace f4m_14132f420 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ffd3f523...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaffd3f523FuncImpl
{
    virtual Lambdaffd3f523FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaffd3f523FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaffd3f523FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaffd3f523FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f420

// @f4 0x14132f470
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f480 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_0bc23d5b_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_0bc23d5b_op_call(&apArg1->m8);
}
}   // namespace f4m_14132f480

// @f4 0x14132f480
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f490 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_3786e970_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_3786e970_op_call(&apArg1->m8);
}
}   // namespace f4m_14132f490

// @f4 0x14132f490
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ce7b2ef8_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_ce7b2ef8_op_call(&apArg1->m8);
}
}   // namespace f4m_14132f4a0

// @f4 0x14132f4a0
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N   functional:239
namespace f4m_14132f4b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_fde5815b_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_fde5815b_op_call(&apArg1->m8);
}
}   // namespace f4m_14132f4b0

// @f4 0x14132f4b0
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc   functional:239
namespace f4m_14132f4c0 {
void lambda_ffd3f523_op_call(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void std_Func_impl_Do_call_5(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x28));
    lambda_ffd3f523_op_call((p0 + 0x8), p1, v1);
}
}   // namespace f4m_14132f4c0

// @f4 0x14132f4c0
// std::_Callable_base<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>::_Get   xrefwrap:326
namespace f4m_14132f4d0 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_14132f4d0

// @f4 0x14132f4d0
// std::_Callable_base<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>::_Get   xrefwrap:321
namespace f4m_14132f4e0 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_14132f4e0

// @f4 0x14132f4e0
// std::_Callable_base<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>::_Get   xrefwrap:326
namespace f4m_14132f4f0 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_14132f4f0

// @f4 0x14132f4f0
// std::_Callable_base<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>::_Get   xrefwrap:321
namespace f4m_14132f500 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_14132f500

// @f4 0x14132f500
// std::_Callable_base<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>::_Get   xrefwrap:326
namespace f4m_14132f510 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_14132f510

// @f4 0x14132f510
// std::_Callable_base<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>::_Get   xrefwrap:321
namespace f4m_14132f520 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_14132f520

// @f4 0x14132f520
// std::_Callable_base<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>::_Get   xrefwrap:326
namespace f4m_14132f530 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_14132f530

// @f4 0x14132f530
// std::_Callable_base<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>::_Get   xrefwrap:321
namespace f4m_14132f540 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_14132f540

// @f4 0x14132f540
// std::_Callable_base<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>::_Get   xrefwrap:326
namespace f4m_14132f550 {
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_14132f550

// @f4 0x14132f550
// std::_Callable_base<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>::_Get   xrefwrap:321
namespace f4m_14132f560 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_14132f560

// @f4 0x14132f560
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f570 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f570

// @f4 0x14132f570
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f580 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f580

// @f4 0x14132f580
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f590 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f590

// @f4 0x14132f590
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N   functional:239
namespace f4m_14132f5a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f5a0

// @f4 0x14132f5a0
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc   functional:239
namespace f4m_14132f5b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f5b0

// @f4 0x14132f5b0
// std::tuple<TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_14132f5c0 {
void* std_tuple_Get_rest(void* value)
{
    return value;
}
}   // namespace f4m_14132f5c0

// @f4 0x14132f5c0
// std::tuple<TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_14132f5d0 {
void* std_tuple_Get_rest_2(void* value)
{
    return value;
}
}   // namespace f4m_14132f5d0

// @f4 0x14132f5d0
// std::tuple<std::_Ph<1>,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_14132f5e0 {
void* std_tuple_Get_rest_3(void* value)
{
    return value;
}
}   // namespace f4m_14132f5e0

// @f4 0x14132f5e0
// std::tuple<std::_Ph<1>,TESObjectREFR *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_14132f5f0 {
void* std_tuple_Get_rest_4(void* value)
{
    return value;
}
}   // namespace f4m_14132f5f0

// @f4 0x14132f5f0
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f600 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902a8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f600

// @f4 0x14132f680
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f690 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d901e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f690

// @f4 0x14132f710
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f720 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14132f720

// @f4 0x14132f790
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N   functional:239
namespace f4m_14132f7a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90268;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f7a0

// @f4 0x14132f820
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc   functional:239
namespace f4m_14132f830 {
extern const void* const DAT_142d90228;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_32f830 {
    ThreadScrapSTLAllocator_32f830() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventCallbackImpl {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator_32f830 allocator;
    uint8_t pad50[8];
};

// src: PC_PDB_2019 0x14132f830
InventoryEventCallbackImpl* std_Func_impl_Move(InventoryEventCallbackImpl* impl, void* _Where)
{
    ThreadScrapSTLAllocator_32f830 allocator;
    InventoryEventCallbackImpl* copy = static_cast<InventoryEventCallbackImpl*>(_Where);
    if (!copy) {
        copy = static_cast<InventoryEventCallbackImpl*>(allocator.allocate(sizeof(InventoryEventCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90228;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_14132f830

// @f4 0x14132f8c0
// std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f8d0 {
// src: reasoned name

extern unsigned char DAT_14380e750[];

void* std_Func_impl_Target_type()
{
    return DAT_14380e750;
}
}   // namespace f4m_14132f8d0

// @f4 0x14132f8d0
// std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f8e0 {
// src: reasoned name

extern unsigned char DAT_14380e630[];

void* std_Func_impl_Target_type_2()
{
    return DAT_14380e630;
}
}   // namespace f4m_14132f8e0

// @f4 0x14132f8e0
// std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14132f8f0 {
// src: reasoned name

extern unsigned char DAT_14380e790[];

void* std_Func_impl_Target_type_3()
{
    return DAT_14380e790;
}
}   // namespace f4m_14132f8f0

// @f4 0x14132f8f0
// std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,std::_N   functional:239
namespace f4m_14132f900 {
// src: reasoned name

extern unsigned char DAT_14380e710[];

void* std_Func_impl_Target_type_4()
{
    return DAT_14380e710;
}
}   // namespace f4m_14132f900

// @f4 0x14132f900
// std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>,0>,BSTThreadSc   functional:239
namespace f4m_14132f910 {
// src: reasoned name

extern unsigned char DAT_14380e670[];

void* std_Func_impl_Target_type_5()
{
    return DAT_14380e670;
}
}   // namespace f4m_14132f910

// @f4 0x14132f910
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14132f920 {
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
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14132f920

// @f4 0x14132f960
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14132f970 {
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
}   // namespace f4m_14132f970

// @f4 0x14132f9b0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14132f9c0 {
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
}   // namespace f4m_14132f9c0

// @f4 0x14132fa00
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusi   bstscrapstlallocator.h:105
namespace f4m_14132fa10 {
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
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14132fa10

// @f4 0x14132fa50
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Ni   bstscrapstlallocator.h:105
namespace f4m_14132fa60 {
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
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14132fa60

// @f4 0x14132faa0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_0bc23d5b7c7de87ef94325d843ed86e3>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14132fab0 {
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
}   // namespace f4m_14132fab0

// @f4 0x14132faf0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_3786e9703307cff26b8fe5f52b4734d0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14132fb00 {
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
}   // namespace f4m_14132fb00

// @f4 0x14132fb40
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14132fb50 {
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
}   // namespace f4m_14132fb50

// @f4 0x14132fb90
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_fde5815b1f49c19cc09e8cd360ecf410>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusi   bstscrapstlallocator.h:114
namespace f4m_14132fba0 {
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
}   // namespace f4m_14132fba0

// @f4 0x14132fbe0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<std::_Bind<0,void,<lambda_ffd3f5230f1f91b6b2078decebfc8bd4> &,std::_Ph<1> &,TESObjectREFR * const &,std::_Nil,std::_Nil,std::_Nil,std::_Ni   bstscrapstlallocator.h:114
namespace f4m_14132fbf0 {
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
}   // namespace f4m_14132fbf0

// @f4 0x142ad35c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad35d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad35d0

// @f4 0x142ad35d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad35e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad35e0

// @f4 0x142ad35e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad35f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad35f0

// @f4 0x142ad35f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad3600 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad3600

// @f4 0x142ad3610
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad3620 {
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
}   // namespace f4m_142ad3620

// @f4 0x142ad3640
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad3650 {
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
}   // namespace f4m_142ad3650

// @f4 0x142ad3670
// `anonymous namespace'::`dynamic initializer for 'sOnContainerChangedEventC''   bgsgamescriptinventoryeventhandler.cpp:23
namespace f4m_142ad3680 {
struct BSFixedString;
extern BSFixedString sOnContainerChangedEventC_f;

void BSFixedString_ctor_3(BSFixedString* value, const char* text);
void destroy_sOnContainerChangedEventC();
int atexit_f(void (*cleanup)());

int init_sOnContainerChangedEventC()
{
    BSFixedString_ctor_3(&sOnContainerChangedEventC_f, "OnContainerChanged");
    return atexit_f(destroy_sOnContainerChangedEventC);
}
}   // namespace f4m_142ad3680

// @f4 0x142ad36a0
// `anonymous namespace'::`dynamic initializer for 'sOnEquippedEventC''   bgsgamescriptinventoryeventhandler.cpp:24
namespace f4m_142ad36b0 {
class BSFixedString;

extern BSFixedString sOnEquippedEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnEquippedEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnEquippedEventC()
{
    BSFixedString_ctor_3(&sOnEquippedEventC_f, "OnEquipped");
    atexit_f(destroy_sOnEquippedEventC);
}
}   // namespace f4m_142ad36b0

// @f4 0x142ad36d0
// `anonymous namespace'::`dynamic initializer for 'sOnHolotapeChatterEventC''   bgsgamescriptinventoryeventhandler.cpp:25
namespace f4m_142ad36e0 {
class BSFixedString;

extern BSFixedString sOnHolotapeChatterEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnHolotapeChatterEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnHolotapeChatterEventC()
{
    BSFixedString_ctor_3(&sOnHolotapeChatterEventC_f, "OnHolotapeChatter");
    atexit_f(destroy_sOnHolotapeChatterEventC);
}
}   // namespace f4m_142ad36e0

// @f4 0x142ad3700
// `anonymous namespace'::`dynamic initializer for 'sOnHolotapePlayEventC''   bgsgamescriptinventoryeventhandler.cpp:26
namespace f4m_142ad3710 {
class BSFixedString;

extern BSFixedString sOnHolotapePlayEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnHolotapePlayEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnHolotapePlayEventC()
{
    BSFixedString_ctor_3(&sOnHolotapePlayEventC_f, "OnHolotapePlay");
    atexit_f(destroy_sOnHolotapePlayEventC);
}
}   // namespace f4m_142ad3710

// @f4 0x142ad3730
// `anonymous namespace'::`dynamic initializer for 'sOnItemAddedEventC''   bgsgamescriptinventoryeventhandler.cpp:27
namespace f4m_142ad3740 {
class BSFixedString;

extern BSFixedString sOnItemAddedEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnItemAddedEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnItemAddedEventC()
{
    BSFixedString_ctor_3(&sOnItemAddedEventC_f, "OnItemAdded");
    atexit_f(destroy_sOnItemAddedEventC);
}
}   // namespace f4m_142ad3740

// @f4 0x142ad3760
// `anonymous namespace'::`dynamic initializer for 'sOnItemEquippedEventC''   bgsgamescriptinventoryeventhandler.cpp:29
namespace f4m_142ad3770 {
class BSFixedString;

extern BSFixedString sOnItemEquippedEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnItemEquippedEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnItemEquippedEventC()
{
    BSFixedString_ctor_3(&sOnItemEquippedEventC_f, "OnItemEquipped");
    atexit_f(destroy_sOnItemEquippedEventC);
}
}   // namespace f4m_142ad3770

// @f4 0x142ad3790
// `anonymous namespace'::`dynamic initializer for 'sOnItemRemovedEventC''   bgsgamescriptinventoryeventhandler.cpp:28
namespace f4m_142ad37a0 {
class BSFixedString;

extern BSFixedString sOnItemRemovedEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnItemRemovedEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnItemRemovedEventC()
{
    BSFixedString_ctor_3(&sOnItemRemovedEventC_f, "OnItemRemoved");
    atexit_f(destroy_sOnItemRemovedEventC);
}
}   // namespace f4m_142ad37a0

// @f4 0x142ad37c0
// `anonymous namespace'::`dynamic initializer for 'sOnItemUnequippedEventC''   bgsgamescriptinventoryeventhandler.cpp:30
namespace f4m_142ad37d0 {
class BSFixedString;

extern BSFixedString sOnItemUnequippedEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnItemUnequippedEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnItemUnequippedEventC()
{
    BSFixedString_ctor_3(&sOnItemUnequippedEventC_f, "OnItemUnequipped");
    atexit_f(destroy_sOnItemUnequippedEventC);
}
}   // namespace f4m_142ad37d0

// @f4 0x142ad37f0
// `anonymous namespace'::`dynamic initializer for 'sOnUnequippedEventC''   bgsgamescriptinventoryeventhandler.cpp:31
namespace f4m_142ad3800 {
class BSFixedString;

extern BSFixedString sOnUnequippedEventC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void destroy_sOnUnequippedEventC();
extern int atexit_f(void (*cleanup)());

void init_sOnUnequippedEventC()
{
    BSFixedString_ctor_3(&sOnUnequippedEventC_f, "OnUnequipped");
    atexit_f(destroy_sOnUnequippedEventC);
}
}   // namespace f4m_142ad3800

// @f4 0x142ad3820
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad3830 {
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
}   // namespace f4m_142ad3830

// @f4 0x142ad3850
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad3860 {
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
}   // namespace f4m_142ad3860

// @f4 0x142ad3880
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad3890 {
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
}   // namespace f4m_142ad3890

// @f4 0x142ad38b0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad38c0 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_3(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad38c0

// @f4 0x142ad38e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad38f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcdd4;
extern float DAT_145adcdd8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adcdd4 = fBS2HkScaleSC_f;
	DAT_145adcdd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad38f0

// @f4 0x142ad3910
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad3920 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcdc4;
extern float DAT_145adcdc8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcdc4 = fHk2BSScaleSC;
	DAT_145adcdc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad3920

// @f4 0x142bf7540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf7550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf7550

// @f4 0x142bf7550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf7560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf7560

// @f4 0x142bf7560
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf7570

// @f4 0x142bf7570
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf7580

// @f4 0x142bf7580
// `anonymous namespace'::`dynamic atexit destructor for 'sOnContainerChangedEventC''
namespace f4m_142bf7590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnContainerChangedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnContainerChangedEventC() { BSFixedString_dtor(&sOnContainerChangedEventC_f); }
}   // namespace f4m_142bf7590

// @f4 0x142bf7590
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEquippedEventC''
namespace f4m_142bf75a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEquippedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEquippedEventC() { BSFixedString_dtor(&sOnEquippedEventC_f); }
}   // namespace f4m_142bf75a0

// @f4 0x142bf75a0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnHolotapeChatterEventC''
namespace f4m_142bf75b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHolotapeChatterEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnHolotapeChatterEventC() { BSFixedString_dtor(&sOnHolotapeChatterEventC_f); }
}   // namespace f4m_142bf75b0

// @f4 0x142bf75b0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnHolotapePlayEventC''
namespace f4m_142bf75c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHolotapePlayEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnHolotapePlayEventC() { BSFixedString_dtor(&sOnHolotapePlayEventC_f); }
}   // namespace f4m_142bf75c0

// @f4 0x142bf75c0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnItemAddedEventC''
namespace f4m_142bf75d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemAddedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnItemAddedEventC() { BSFixedString_dtor(&sOnItemAddedEventC_f); }
}   // namespace f4m_142bf75d0

// @f4 0x142bf75d0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnItemEquippedEventC''
namespace f4m_142bf75e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemEquippedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnItemEquippedEventC() { BSFixedString_dtor(&sOnItemEquippedEventC_f); }
}   // namespace f4m_142bf75e0

// @f4 0x142bf75e0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnItemRemovedEventC''
namespace f4m_142bf75f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemRemovedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnItemRemovedEventC() { BSFixedString_dtor(&sOnItemRemovedEventC_f); }
}   // namespace f4m_142bf75f0

// @f4 0x142bf75f0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnItemUnequippedEventC''
namespace f4m_142bf7600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemUnequippedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnItemUnequippedEventC() { BSFixedString_dtor(&sOnItemUnequippedEventC_f); }
}   // namespace f4m_142bf7600

// @f4 0x142bf7600
// `anonymous namespace'::`dynamic atexit destructor for 'sOnUnequippedEventC''
namespace f4m_142bf7610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnUnequippedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnUnequippedEventC() { BSFixedString_dtor(&sOnUnequippedEventC_f); }
}   // namespace f4m_142bf7610

// @f4 0x142bf7610
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf7620

// @f4 0x142bf7620
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf7630

// @f4 0x142bf7630
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf7640

// @f4 0x142bf7640
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf7650
