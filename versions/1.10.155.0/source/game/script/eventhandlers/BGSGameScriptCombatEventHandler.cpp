#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include <new>
#include <memory>
#include <utility>
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x1412ea360
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412ea370 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ea370

// @f4 0x1412ea3b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412ea3c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412ea3c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412ea3c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412ea3c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412ea3c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412ea3c0** item)
{
    EntryManager1412ea3c0* manager = DAT_1458cd0a0;
    Entry1412ea3c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412ea3c0

// @f4 0x1412ea400
// <lambda_17cbab7f626bf0bc547204dbd8b66053>::operator()   bgsbasealias.h:166
namespace f4m_1412ea410 {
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
int lambda_17cbab7f_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412ea410

// @f4 0x1412ea430
// <lambda_17cbab7f626bf0bc547204dbd8b66053>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412ea440 {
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
int lambda_17cbab7f(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412ea440

// @f4 0x1412ea460
// GameScript::CombatEventHandler::CombatEventHandler   bgsgamescriptcombateventhandler.cpp:1472
namespace f4m_1412ea470 {
extern "C"
{
    extern void* DAT_145adcbb0;
    extern void* DAT_1458d3308;
    extern char DAT_14380b510[];
    extern char DAT_14380b514[];
    extern char DAT_14380b518[];
}

class TESHitEvent;
struct TESMagicEffectApplyEvent;
struct BGSRadiationDamageEvent;

template <class T>
struct BSTEventSink
{
    BSTEventSink() {}
    virtual void HandleEvent(T* event) = 0;
};

struct HitRegistrationList;
struct MagicEffectApplyRegistrationList;
struct RadiationDamageRegistrationList;

template <class T>
struct BSTSmartPointer
{
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
};

union SpinLockValue
{
    volatile unsigned long long whole;
    struct
    {
        unsigned int owningThread;
        volatile unsigned int lockCount;
    } fields;
};

#pragma pack(push, 1)
struct EventGroup
{
    SpinLockValue lock;
    char padding0[0xc];
    unsigned long long zeroC;
    unsigned int zero14;
    void* table;
    char padding1[8];
    unsigned long long zero28;

    EventGroup(void* sentinel)
    {
        lock.fields.owningThread = 0;
        lock.fields.lockCount = 0;
        (void)lock.whole;
        zeroC = 0;
        zero14 = 0;
        zero28 = 0;
        table = sentinel;
    }
};
#pragma pack(pop)

struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSingletonSDM
{
    char buffer[8];
    BSTSingletonSDM()
    {
        void* base = this;
        if (base)
        {
            DAT_145adcbb0 = static_cast<T*>(this);
        }
        else
        {
            DAT_145adcbb0 = 0;
        }
    }
};

namespace GameScript
{

class CombatEventHandler : public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>,
                           public BSTEventSink<TESHitEvent>,
                           public BSTEventSink<TESMagicEffectApplyEvent>,
                           public BSTEventSink<BGSRadiationDamageEvent>
{
public:
    CombatEventHandler();
    void HandleEvent(TESHitEvent*) override {}
    void HandleEvent(TESMagicEffectApplyEvent*) override {}
    void HandleEvent(BGSRadiationDamageEvent*) override {}

    BSTSmartPointer<void> pVM;
    EventGroup hit;
    EventGroup magic;
    EventGroup radiation;
};

CombatEventHandler::CombatEventHandler()
    : hit(DAT_14380b510), magic(DAT_14380b514), radiation(DAT_14380b518)
// src: PC_PDB_2019 0x1412ea470
{
    void* oldVm = pVM.ptr;
    void* vm = DAT_1458d3308;
    void* newVm = *reinterpret_cast<void**>(static_cast<char*>(vm) + 0xb0);
    if (newVm != oldVm)
    {
        if (newVm)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(static_cast<char*>(newVm) + 8));
        }
        pVM.ptr = static_cast<void*>(newVm);
        if (oldVm)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(static_cast<char*>(oldVm) + 8)) == 0)
            {
                void* vtable = *reinterpret_cast<void**>(oldVm);
                reinterpret_cast<void(__fastcall*)(void*, int)>(*reinterpret_cast<void**>(vtable))(oldVm, 1);
            }
        }
    }
}

}
}   // namespace f4m_1412ea470

// @f4 0x1412ea570
// GameScript::CombatEventHandler::~CombatEventHandler   bgsgamescriptcombateventhandler.cpp:1478
namespace f4m_1412ea580 {
uint64_t BSTScatterTableBase_KillTable(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_2(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_3(uint64_t, uint64_t, uint8_t);
class DispatchInterface1412ea580_82 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d8e880[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor[];
extern unsigned char DAT_142d8e898[];
extern unsigned char DAT_142d8e8b0[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_2[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern unsigned char DAT_142d8e868[];
extern unsigned char DAT_142d8e850[];
extern unsigned char DAT_142d11070[];
extern uint64_t DAT_145adcbb0;

uint64_t GameScript_CombatEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8e880);
    *reinterpret_cast<uint64_t*>((arg1 + 0xa8) - 0xa0) = reinterpret_cast<uintptr_t>(DAT_142d8e898);
    *reinterpret_cast<uint64_t*>((arg1 + 0xa8) - 0x98) = reinterpret_cast<uintptr_t>(DAT_142d8e8b0);
    BSTScatterTableBase_KillTable((arg1 + 0xa8), reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor), 1);
    BSTScatterTableBase_KillTable_2(arg1 + 0x70, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_2), 1);
    BSTScatterTableBase_KillTable_3(arg1 + 0x38, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_3), 1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value7 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d8e868);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8e850);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d11070);
        DAT_145adcbb0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d11070);
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d8e868);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8e850);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d11070);
        DAT_145adcbb0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d11070);
    }
    reinterpret_cast<DispatchInterface1412ea580_82*>(value7)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d8e868);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8e850);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d11070);
    DAT_145adcbb0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d11070);
}
}   // namespace f4m_1412ea580

// @f4 0x1412ea630
// GameScript::CombatEventHandler::RegisterForAllGameEvents   bgsgamescriptcombateventhandler.cpp:1484
namespace f4m_1412ea640 {
extern "C" void TESObjectREFR_Events_RegisterForHit(void* self);
extern "C" void TESObjectREFR_Events_RegisterForMagicEffectApply(void* self);
extern "C" void TESObjectREFR_Events_RegisterForRadiationDamage(void* self);

extern "C" void GameScript_CombatEventHandler_RegisterForAllGameEvents(void* self)
{
    TESObjectREFR_Events_RegisterForHit(self);
    void* arg = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 8 : nullptr;
    TESObjectREFR_Events_RegisterForMagicEffectApply(arg);
    void* result = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 0x10 : nullptr;
    TESObjectREFR_Events_RegisterForRadiationDamage(result);
}
}   // namespace f4m_1412ea640

// @f4 0x1412ea680
// GameScript::CombatEventHandler::UnregisterForAllGameEvents   bgsgamescriptcombateventhandler.cpp:1492
namespace f4m_1412ea690 {
extern "C" void TESObjectREFR_Events_UnregisterForHit(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForMagicEffectApply(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForRadiationDamage(void* self);

extern "C" void GameScript_CombatEventHandler_UnregisterForAllGameEvents(void* self)
{
    TESObjectREFR_Events_UnregisterForHit(self);
    void* arg = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 8 : nullptr;
    TESObjectREFR_Events_UnregisterForMagicEffectApply(arg);
    void* result = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 0x10 : nullptr;
    TESObjectREFR_Events_UnregisterForRadiationDamage(result);
}
}   // namespace f4m_1412ea690

// @f4 0x1412eae60
// GameScript::CombatEventHandler::ValidHitTarget   bgsgamescriptcombateventhandler.cpp:1654
namespace f4m_1412eae70 {
class HandleChecker
{
public:
    virtual void V0();
    virtual bool Check(uint32_t aType, uint64_t ahHandle);
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual uint64_t GetHandle();
};

class IVirtualMachine
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual HandleChecker* GetHandlePolicy();
};

class CombatEventHandler
{
public:
    bool ValidHitTarget(uint64_t ahTarget);

    void* pad[4];
    IVirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1412eae70
bool CombatEventHandler::ValidHitTarget(uint64_t ahTarget)
{
    HandleChecker* policy = pVM->GetHandlePolicy();
    bool bValid = ahTarget != policy->GetHandle();
    if (bValid)
        bValid = policy->Check(0x40, ahTarget) || policy->Check(0xa1, ahTarget) || policy->Check(0xa5, ahTarget);
    return bValid;
}
}   // namespace f4m_1412eae70

// @f4 0x1412eaef0
// GameScript::CombatEventHandler::ValidHitCauseFilter   bgsgamescriptcombateventhandler.cpp:1671
namespace f4m_1412eaf00 {
// src: PC_PDB_2019 0x1412eaf00
// GameScript::CombatEventHandler::ValidHitCauseFilter (Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp):
// whether a hit-event filter handle names something that can cause a hit (no filter, a bound object, a reference,
// a keyword, faction or form list, or a script of one of the two accepted handle types).

class TESObjectREFR;

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy; slot names from GameScript::HandlePolicy's vtable)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();                                                         // 00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const;        // 01
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& arType) const;       // 02
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const;                           // 03
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const;                  // 04
        virtual bool Unk_05(unsigned __int64 ahHandle);                                          // 05
        virtual unsigned __int64 EmptyHandle() const;                                            // 06
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 07
        virtual void Unk_08();                                                                   // 08
        virtual unsigned __int64 GetParentHandle(unsigned __int64 ahHandle) const;              // 09
        virtual void Unk_0A();                                                                   // 0a
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 ahHandle) const;        // 0b
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahHandle) const; // 0c
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced)
    class IVirtualMachine
    {
    public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy();   // 33
    };
}

// src: PC_PDB_2019 (TESForm, reduced; slots 46-51 = IsBoundObject, IsObject, IsMagicItem, IsWater, IsReference x2)
class TESForm
{
public:
    enum FormType
    {
        kKYWD = 0x04,
        kFACT = 0x0e,
        kFLST = 0x5e
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual bool IsBoundObject() const;   // 2e
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual TESObjectREFR* IsReference();   // 32

    char pad08[0x1a - 0x8];
    unsigned char formType;   // 1a
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::CombatEventHandler, reduced)
    class CombatEventHandler
    {
    public:
        bool ValidHitCauseFilter(unsigned __int64 ahFilter);

        void* sinks[3];                                         // 00 (three BSTEventSink bases)
        char singleton[0x8];                                    // 18 (BSTSingletonSDM base)
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;         // 20
    };
}

bool GameScript::CombatEventHandler::ValidHitCauseFilter(unsigned __int64 ahFilter)
{
    BSScript::IObjectHandlePolicy& handlePolicy = pVM->GetObjectHandlePolicy();
    bool bValid = ahFilter == handlePolicy.EmptyHandle();
    if (!bValid) {
        TESForm* pForm = (TESForm*)handlePolicy.GetObjectForHandle(0, ahFilter);
        if (pForm) {
            int type = pForm->formType;
            bValid = type == TESForm::kFLST || type == TESForm::kKYWD || type == TESForm::kFACT || pForm->IsBoundObject() ||
                pForm->IsReference() != 0;
        } else {
            unsigned int ehandleType = 0;
            if (handlePolicy.GetHandleType(ahFilter, ehandleType))
                bValid = ehandleType == 0xa1 || ehandleType == 0xa5;
        }
    }
    return bValid;
}
}   // namespace f4m_1412eaf00

// @f4 0x1412eaff0
// GameScript::CombatEventHandler::ValidHitSourceFilter   bgsgamescriptcombateventhandler.cpp:1698
namespace f4m_1412eb000 {
class TESFile;
template <class T> class BSSimpleList;
enum ENUM_FORM_ID {
    kKYWD = 4, kENCH = 24, kSPEL = 25, kINGR = 33,
    kWEAP = 43, kALCH = 48, kEXPL = 90, kFLST = 94
};
namespace GameScript
{
class CombatEventHandler
{
public:
    bool ValidHitSourceFilter(const TESForm* source);
};

// src: PC_PDB_2019 0x1412eb000
bool CombatEventHandler::ValidHitSourceFilter(const TESForm* source)
{
    bool valid = source == 0;
    if (!valid) {
        const unsigned int type = source->cFormType;
        valid = type == kFLST || type == kKYWD || type == kENCH || type == kSPEL ||
                type == kINGR || type == kWEAP || type == kALCH || type == kEXPL;
    }
    return valid;
}
}
}   // namespace f4m_1412eb000

// @f4 0x1412eb030
// GameScript::CombatEventHandler::ValidHitProjectileFilter   bgsgamescriptcombateventhandler.cpp:1716
namespace f4m_1412eb040 {
// A form: form type at +0x1A.
struct Form_1412eb040
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A
};

// The owner, unused here.
struct Owner_1412eb040
{
	bool GameScript_CombatEventHandler_ValidHitProjectileFilter(const Form_1412eb040* a_form) const;
};
// True for no form, or a form of type 0x5E, 4 or 0x33.

bool Owner_1412eb040::GameScript_CombatEventHandler_ValidHitProjectileFilter(const Form_1412eb040* a_form) const
{
	bool result = !a_form;
	if (!result)
	{
		int type = a_form->m_formType;
		result = type == 0x5E || type == 4 || type == 0x33;
	}
	return result;
}
}   // namespace f4m_1412eb040

// @f4 0x1412eb140
// GameScript::CombatEventHandler::UnregisterForMagicEffectApplyEvent   bgsgamescriptcombateventhandler.cpp:1755
namespace f4m_1412eb150 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412eb150
{
    explicit ScopedMemoryContext_1412eb150(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1412eb150() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock_1412eb150
{
    explicit BSAutoLock_1412eb150(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1412eb150() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Key_1412eb150
{
    void* first;
};

struct Closure_1412eb150
{
    Key_1412eb150* key;
    uint64_t* b;
    uint64_t* c;
    uint64_t* d;
};

struct Table_1412eb150
{
    void GameScript_GetFromMapCallAndClear(uint64_t* a, Closure_1412eb150* closure) throw();
};

struct Owner_1412eb150
{
    char pad00[0x60];
    BSSpinLock lock;            // 0x60
    Table_1412eb150 table;      // 0x68

    void GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(Key_1412eb150* key, uint64_t a, uint64_t b, uint64_t c, uint64_t d);
};

void Owner_1412eb150::GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(Key_1412eb150* key, uint64_t a, uint64_t b, uint64_t c, uint64_t d)
{
    if (key->first) {
        ScopedMemoryContext_1412eb150 memoryContext(0x12);
        BSAutoLock_1412eb150 guard(&lock);
        Closure_1412eb150 closure = { key, &b, &c, &d };
        table.GameScript_GetFromMapCallAndClear(&a, &closure);
    }
}
}   // namespace f4m_1412eb150

// @f4 0x1412eb2e0
// GameScript::CombatEventHandler::ValidMagicEffectApplyTarget   bgsgamescriptcombateventhandler.cpp:1784
namespace f4m_1412eb2f0 {
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
    virtual bool VirtualSlot05(unsigned __int64 ahHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class IVirtualMachine {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
};
}  // namespace BSScript

namespace GameScript {
class CombatEventHandler {
public:
    bool ValidMagicEffectApplyTarget(unsigned __int64 ahTarget);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

// src: PC_PDB_2019 0x1412eb2f0
bool CombatEventHandler::ValidMagicEffectApplyTarget(unsigned __int64 ahTarget) {
    BSScript::IObjectHandlePolicy& kPolicy = pVM->GetObjectHandlePolicy();
    bool bValid = ahTarget != kPolicy.EmptyHandle();
    if (bValid) {
        bValid = kPolicy.HandleIsType(0x40, ahTarget) || kPolicy.HandleIsType(0xA1, ahTarget) ||
                 kPolicy.HandleIsType(0xA5, ahTarget);
    }
    return bValid;
}
}  // namespace GameScript
}   // namespace f4m_1412eb2f0

// @f4 0x1412eb370
// GameScript::CombatEventHandler::ValidMagicEffectApplyCasterFilter   bgsgamescriptcombateventhandler.cpp:1801
namespace f4m_1412eb380 {
class TESForm
{
public:
    virtual ~TESForm();

    // slots 1-45 are not used here
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void* Slot50();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t type, uint64_t handle);
        virtual bool GetHandleType(uint64_t handle, uint32_t& type);
        virtual bool Slot03();
        virtual bool Slot04();
        virtual bool Slot05();
        virtual uint64_t EmptyHandle();
        virtual void Slot07();
        virtual void Slot08();
        virtual void Slot09();
        virtual void Slot10();
        virtual void Slot11();
        virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle);
    };
}

class VirtualMachine
{
public:
    virtual ~VirtualMachine();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual BSScript::IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct ScriptOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VirtualMachine* vm;

    bool GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(uint64_t handle);
};

// True when the handle is empty, refers to a form of type 0x5e, 4 or 0xe or one
// the form's own checks accept, or (with no loaded object) to handle type 0xa1 or 0xa5.
bool ScriptOwner::GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(uint64_t handle)
{
    BSScript::IObjectHandlePolicy* policy = vm->GetObjectHandlePolicy();
    bool result = handle == policy->EmptyHandle();
    if (!result)
    {
        TESForm* form = policy->GetObjectForHandle(0, handle);
        if (form)
        {
            uint32_t type = form->formType;
            result = type == 0x5e || type == 4 || type == 0xe || form->Slot46() || form->Slot50() != 0;
        }
        else
        {
            uint32_t handleType = 0;
            if (policy->GetHandleType(handle, handleType))
                result = handleType == 0xa1 || handleType == 0xa5;
        }
    }
    return result;
}
}   // namespace f4m_1412eb380

// @f4 0x1412eb470
// GameScript::CombatEventHandler::ValidMagicEffectApplyEffectFilter   bgsgamescriptcombateventhandler.cpp:1828
namespace f4m_1412eb480 {
// A form: form type at +0x1A.
struct Form_1412eb480
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A
};

// The owner, unused here.
struct Owner_1412eb480
{
	bool GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(const Form_1412eb480* a_form) const;
};
// True for no form, or a form of type 0x5E, 4 or 0x15.

bool Owner_1412eb480::GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(const Form_1412eb480* a_form) const
{
	bool result = !a_form;
	if (!result)
	{
		int type = a_form->m_formType;
		result = type == 0x5E || type == 4 || type == 0x15;
	}
	return result;
}
}   // namespace f4m_1412eb480

// @f4 0x1412eb4a0
// GameScript::CombatEventHandler::RegisterForRadiationDamageEvent   bgsgamescriptcombateventhandler.cpp:1843
namespace f4m_1412eb4b0 {
// A recursive spin lock; the release is inlined.  src: reasoned name
struct RecursiveLock {
    uint32_t owningThread;  // +0x00
    uint32_t lockCount;     // +0x04

    void Unlock();
};

// Drops one reference; the last one clears the owner and the count atomically.
// src: reasoned name
inline void RecursiveLock::Unlock()
{
    uint32_t count = lockCount;
    uint32_t next = count - 1;
    if (next == 0) {
        owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lockCount, next, count);
    } else {
        _InterlockedDecrement((long*)&lockCount);
    }
}

extern "C" void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spin);

// Holds the lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    explicit LockGuard(RecursiveLock& lock) : m_lock(&lock) { BSSpinLock_Lock(m_lock, 0); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            m_lock->Unlock();
    }

private:
    RecursiveLock* m_lock;
};

// The object whose sub-object is updated under the lock.  src: reasoned name
struct UpdateTarget {
    char pad000[0x98];
    RecursiveLock lock;  // +0x98
    char field0a0[1];    // +0xa0
};

// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

extern "C" void GameScript_AddToMapAndCall(void* field, void* out, void* argument);

// Restores the per-thread flag when it goes out of scope.  src: reasoned name
class ThreadFlagGuard {
public:
    explicit ThreadFlagGuard(uint32_t value) : m_saved(etMemContextS) { etMemContextS = value; }
    ~ThreadFlagGuard() { etMemContextS = m_saved; }

private:
    uint32_t m_saved;
};

// Updates the target's sub-object under its lock, marking the thread busy.
// src: reasoned name
void UpdateUnderLock(UpdateTarget* self, void** item, void** result)
{
    if (*item == NULL)
        return;

    ThreadFlagGuard flag(0x12);

    {
        LockGuard guard(self->lock);
        void** value = item;
        GameScript_AddToMapAndCall(self->field0a0, &result, &value);
    }
}
}   // namespace f4m_1412eb4b0

// @f4 0x1412eb560
// GameScript::CombatEventHandler::UnregisterForRadiationDamageEvent   bgsgamescriptcombateventhandler.cpp:1859
namespace f4m_1412eb570 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412eb570
{
    explicit ScopedMemoryContext_1412eb570(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1412eb570() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock_1412eb570
{
    explicit BSAutoLock_1412eb570(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1412eb570() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Entry_1412eb570
{
    void* object;
};

struct Table_1412eb570
{
    void GameScript_GetFromMapCallAndClear_2(void* const& key, const Entry_1412eb570* const& value) throw();
};

struct Owner_1412eb570
{
    void GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(const Entry_1412eb570& entry, void* key);

    char pad00[0x98];
    BSSpinLock lock;                // 0x98
    Table_1412eb570 table;          // 0xa0
};

// Under the lock and memory context 0x12, records the entry in the table under its key.
void Owner_1412eb570::GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(const Entry_1412eb570& entry, void* key)
{
    if (entry.object == 0)
        return;
    ScopedMemoryContext_1412eb570 memoryContext(0x12);
    BSAutoLock_1412eb570 guard(&lock);
    const Entry_1412eb570* value = &entry;
    table.GameScript_GetFromMapCallAndClear_2(key, value);
}
}   // namespace f4m_1412eb570

// @f4 0x1412eb700
// GameScript::CombatEventHandler::ValidRadiationDamageTarget   bgsgamescriptcombateventhandler.cpp:1888
namespace f4m_1412eb710 {
class TESHitEvent;
struct TESMagicEffectApplyEvent;
struct BGSRadiationDamageEvent;
enum class BSEventNotifyControl : int;
template <class Event> class BSTEventSource;
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Policy = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > > {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int typeID, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, unsigned int& typeID) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
};

class IVirtualMachine
{
public:
    IObjectHandlePolicy& GetObjectHandlePolicy() { return vtable->getObjectHandlePolicy(this); }
private:
    struct VTable {
        // The getter follows 51 virtual methods on the primary VM interface.
        void (*precedingMethods[51])();
        IObjectHandlePolicy& (*getObjectHandlePolicy)(IVirtualMachine*);
    };
    const VTable* vtable;
};
}

namespace GameScript
{
class CombatEventHandler :
    public BSTSingletonSDM<CombatEventHandler>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<TESMagicEffectApplyEvent>,
    public BSTEventSink<BGSRadiationDamageEvent>
{
public:
    bool ValidRadiationDamageTarget(uint64_t handle);
private:
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

// src: PC_PDB_2019 0x1412eb710
bool CombatEventHandler::ValidRadiationDamageTarget(uint64_t handle)
{
    enum { kActor = 0x41, kReferenceAlias = 0xA1, kRefCollectionAlias = 0xA5 };
    BSScript::IObjectHandlePolicy& policy = pVM->GetObjectHandlePolicy();
    bool valid = handle != policy.EmptyHandle();
    if (valid) {
        valid = policy.HandleIsType(kActor, handle) ||
                policy.HandleIsType(kReferenceAlias, handle) ||
                policy.HandleIsType(kRefCollectionAlias, handle);
    }
    return valid;
}
}
}   // namespace f4m_1412eb710

// @f4 0x1412ec200
// GameScript::CombatEventHandler::DumpEventInformationToLog   bgsgamescriptcombateventhandler.cpp:2098
namespace f4m_1412ec210 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_142d8e0e0[];
extern unsigned char DAT_142d8ebd8[];
void BSSpinLock_Lock(__int64, int);
void BSStringT_SPrintF(__int64, __int64, __int64);
void BSTScatterTableBase_ForEachImpl(__int64, __int64);
void BSTScatterTableBase_ForEachImpl_2(__int64, __int64);
void BSTScatterTableBase_ForEachImpl_3(__int64, __int64);
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError(__int64, __int64, int);

void GameScript_CombatEventHandler_DumpEventInformationToLog(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        int item26;
        int item27;
    } locals;
    __int64 value4;
    __int64 ptr;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr2;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    unsigned int value14;
    __int64 ptr3;
    __int64 value15;
    __int64 value16;
    __int64 value17;
    unsigned int value18;
    __int64 ptr4;
    __int64 value19;
    __int64 value20;
    __int64 value21;
    unsigned int value22;
    value4 = (__int64)&locals.item17;
    locals.item25 = 0;
    locals.item26 = (unsigned int)0;
    BSStringT_SPrintF(value4, (__int64)DAT_142d8e0e0, value);
    ptr = *(__int64*)obj2;
    value5 = value;
    value6 = ((Callback)*(__int64*)((char*)ptr + 0x190))(obj2);
    value7 = (__int64)&locals;
    value8 = value6;
    BSScript_ICachedErrorMessage_ctor(value7);
    locals.first = (__int64)DAT_142d8ebd8;
    value9 = (__int64)&value5;
    value10 = (__int64)&locals.third;
    locals.second = value9;
    BSFixedString_ctor(value10);
    BSScript_ErrorLogger_PostCachedError(value8, (__int64)&locals, 0);
    BSFixedString_dtor((__int64)&locals.third);
    BSScript_ICachedErrorMessage_dtor((__int64)&locals);
    ptr2 = obj + 40;
    BSSpinLock_Lock(ptr2, 0);
    value11 = (__int64)&locals.item17;
    value12 = obj + 56;
    value13 = (__int64)&locals.twelfth;
    locals.twelfth = value11;
    locals.item13 = value2;
    locals.item14 = value3;
    locals.item15 = obj2;
    BSTScatterTableBase_ForEachImpl(value12, value13);
    if (ptr2 != 0) {
        value14 = *(int*)((char*)ptr2 + 4);
        if (value14 + -1 == 0) {
            *(int*)ptr2 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr2 + 4), (long)0, (long)(int)value14);
            goto done;
        }
        _InterlockedDecrement((long*)((char*)ptr2 + 4));
    }
    done:
    ptr3 = obj + 96;
    BSSpinLock_Lock(ptr3, 0);
    value15 = (__int64)&locals.item17;
    value16 = obj + 112;
    value17 = (__int64)&locals.fourth;
    locals.fourth = value15;
    locals.fifth = value2;
    locals.sixth = value3;
    locals.seventh = obj2;
    BSTScatterTableBase_ForEachImpl_3(value16, value17);
    if (ptr3 != 0) {
        value18 = *(int*)((char*)ptr3 + 4);
        if (value18 + -1 == 0) {
            *(int*)ptr3 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr3 + 4), (long)0, (long)(int)value18);
            goto done2;
        }
        _InterlockedDecrement((long*)((char*)ptr3 + 4));
    }
    done2:
    ptr4 = obj + 152;
    BSSpinLock_Lock(ptr4, 0);
    value19 = (__int64)&locals.item17;
    value20 = obj + 168;
    value21 = (__int64)&locals.eighth;
    locals.eighth = value19;
    locals.ninth = value2;
    locals.tenth = value3;
    locals.eleventh = obj2;
    BSTScatterTableBase_ForEachImpl_2(value20, value21);
    if (ptr4 != 0) {
        value22 = *(int*)((char*)ptr4 + 4);
        if (value22 + -1 == 0) {
            *(int*)ptr4 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr4 + 4), (long)0, (long)(int)value22);
            goto done3;
        }
        _InterlockedDecrement((long*)((char*)ptr4 + 4));
    }
    done3:
    return;
}
}   // namespace f4m_1412ec210

// @f4 0x1412ec3d0
// GameScript::`anonymous namespace'::SimpleFormPassesFilter   bgsgamescriptcombateventhandler.cpp:44
namespace f4m_1412ec3e0 {
struct Form1412ec3e0;

// An interface whose second slot tests whether a form belongs to it.
struct Matcher1412ec3e0;
struct Matcher1412ec3e0Vtbl {
    void* unk00;
    bool (*Matches)(Matcher1412ec3e0* self, Form1412ec3e0* form, void* context);
};
struct Matcher1412ec3e0 {
    Matcher1412ec3e0Vtbl* vtbl;
};

struct MatcherOwner1412ec3e0 {
    uint8_t unk00[0x50];
    Matcher1412ec3e0 matcher;
};

struct ListOwner1412ec3e0 {
    uint8_t unk00[0x8];
    Matcher1412ec3e0 matcher;
};

struct Entry1412ec3e0 {
    uint8_t unk00[0x14];
    uint32_t formID;
};

struct Process1412ec3e0 {
    uint8_t unk000[0xe0];
    Entry1412ec3e0* current;
    uint8_t unk0e8[0x18];
    void* lookup;
};

struct Form1412ec3e0Vtbl {
    void* unk000[0x190 / 8];
    void* (*GetData190)(Form1412ec3e0* self);
    void* unk198[(0x850 - 0x198) / 8];
    bool (*Contains850)(Form1412ec3e0* self, Form1412ec3e0* form);
};

struct Form1412ec3e0 {
    Form1412ec3e0Vtbl* vtbl;
    uint8_t unk08[0xc];
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
};

Entry1412ec3e0* ExtraDataList_GetLevCreaOriginalBase(void* lookup);
ListOwner1412ec3e0* BGSKeywordForm_GetFormAsKeywordFormConst(Form1412ec3e0* form);

// Tells whether the form is the given one or, depending on the given form's type, holds or uses it.
bool GameScript_SimpleFormPassesFilter(Form1412ec3e0* form, Form1412ec3e0* other)
{
    bool result = other != 0;
    if (result) {
        uint32_t id = other->formID;
        result = form->formID == id;
        if (!result) {
            int type = other->formType;
            switch (type) {
            case 4: {
                MatcherOwner1412ec3e0* owner = (MatcherOwner1412ec3e0*)form->vtbl->GetData190(form);
                if (owner) {
                    result = owner->matcher.vtbl->Matches(&owner->matcher, other, 0);
                    if (result)
                        break;
                }
                ListOwner1412ec3e0* list = BGSKeywordForm_GetFormAsKeywordFormConst(form);
                if (list)
                    result = list->matcher.vtbl->Matches(&list->matcher, other, 0);
                break;
            }
            case 0xe: {
                Form1412ec3e0* typed = form->formType == 0x41 ? form : 0;
                if (typed)
                    result = typed->vtbl->Contains850(typed, other);
                break;
            }
            default: {
                Process1412ec3e0* process = (Process1412ec3e0*)form->vtbl->GetData190(form);
                if (process) {
                    Entry1412ec3e0* found = ExtraDataList_GetLevCreaOriginalBase(process->lookup);
                    if ((found && found->formID == id) || (process->current && process->current->formID == id))
                        result = true;
                    else
                        result = false;
                }
                break;
            }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ec3e0

// @f4 0x1412ec4e0
// GameScript::`anonymous namespace'::FormPassesFilter   bgsgamescriptcombateventhandler.cpp:117
namespace f4m_1412ec4f0 {
// The form fields the check reads: the form id and the form type.  src: reasoned name
struct Form {
    char pad14[0x14];
    uint32_t formID;  // +0x14
    char pad18[2];
    uint8_t type;     // +0x1A
};

// The visitor state the list walk fills in.  src: reasoned name
struct VisitContext {
    bool* flag;     // +0x00
    Form** source;  // +0x08

    VisitContext(bool* result, Form** form) : flag(result), source(form) {}
    VisitContext(const VisitContext& other) : flag(other.flag), source(other.source) {}
};

// Compares a form against one list entry.  src: reasoned name
extern "C" bool GameScript_SimpleFormPassesFilter(Form* source, Form* entry);

// Walks a form list with the visitor.  src: reasoned name
extern "C" void BGSListForm_ForEachIDAndItemInList(Form* list, VisitContext context);

// Reports whether the source form matches the target form, following target
// lists when there are any.  src: reasoned name
bool GameScript_FormPassesFilter(Form* source, Form* target)
{
    bool ok = (target == NULL);

    if (!ok && source != NULL)
    {
        if (target->type == 0x5E)
            BGSListForm_ForEachIDAndItemInList(target, VisitContext(&ok, &source));
        else
            return GameScript_SimpleFormPassesFilter(source, target);
    }

    return ok;
}
}   // namespace f4m_1412ec4f0

// @f4 0x1412ec560
// <lambda_cbdd186a33c753bba8bcf8a7354e6a34>::operator()   bgsgamescriptcombateventhandler.cpp:129
namespace f4m_1412ec570 {
// Applies the update and reports whether it took.  src: reasoned name
extern "C" unsigned char GameScript_SimpleFormPassesFilter(void* a1, void* a2);

// The object being updated.  src: reasoned name
struct Self
{
    unsigned char* m_pOut;  // 0x00
    void* m_p8;             // 0x08
};

// Applies the update, stores the result and reports whether it was cleared.
// src: reasoned name
int lambda_cbdd186a_op_call(Self* self, void* a2, void* a3)
{
    self->m_pOut[0] = GameScript_SimpleFormPassesFilter(*(void**)self->m_p8, a3);
    return self->m_pOut[0] == 0;
}
}   // namespace f4m_1412ec570

// @f4 0x1412ec750
// GameScript::`anonymous namespace'::HitFilter::HitFilter   bgsgamescriptcombateventhandler.cpp:305
namespace f4m_1412ec760 {
class FUN_1412ec760_Thing {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void* Get();
};

class FUN_1412ec760_Object {
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual FUN_1412ec760_Thing* GetThing();
};

struct FUN_1412ec760_Global {
    uint8_t base[0xb0];
    FUN_1412ec760_Object* object;
};

struct FUN_1412ec760_Result {
    void* value;
    void* second;
    void* third;
    void* fourth;
    uint8_t flag;
};

extern FUN_1412ec760_Global* DAT_1458d3308;

// Constructor: clears the result and fills it from the global object's thing while holding a reference to the object.
FUN_1412ec760_Result* GameScript_HitFilter_ctor(FUN_1412ec760_Result* result)
{
    result->flag = 1;
    result->second = 0;
    result->third = 0;
    result->fourth = 0;
    FUN_1412ec760_Object* object = 0;
    FUN_1412ec760_Object* source = DAT_1458d3308->object;
    if (source) {
        object = source;
        _InterlockedIncrement(&object->refCount);
    }
    result->value = object->GetThing()->Get();
    if (_InterlockedDecrement(&object->refCount) == 0) {
        object->Destroy(1);
    }
    return result;
}
}   // namespace f4m_1412ec760

// @f4 0x1412ec820
// GameScript::`anonymous namespace'::HitFilter::PassesFilter   bgsgamescriptcombateventhandler.cpp:347
namespace f4m_1412ec830 {
struct Filter_1412ec830
{
    void* source;
    uint32_t primaryId;
    uint32_t secondaryId;
    uint32_t firstMode;
    uint32_t secondMode;
    uint32_t thirdMode;
    uint32_t fourthMode;
    uint8_t invertResult;
};

struct FormObject_1412ec830
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FilterLambda_1412ec830
{
    bool* matched;
    void** target;
};

bool GameScript_FormPassesFilter_2(void* context, void* source, void* extra);
FormObject_1412ec830* TESForm_GetFormByNumericID(uint32_t formId);
bool GameScript_SimpleFormPassesFilter(void* target, void* form);
void BGSListForm_ForEachIDAndItemInList(void* form, const FilterLambda_1412ec830& lambda);

static __forceinline bool ModeMatches_1412ec830(uint32_t mode, bool flag)
{
    if (mode == 0)
        return true;
    if (flag)
    {
        if (mode == 1)
            return true;
        return false;
    }
    if (mode == 2)
        return true;
    return false;
}

static __forceinline bool TargetMatches_1412ec830(uint32_t formId, void* target)
{
    FormObject_1412ec830* form = TESForm_GetFormByNumericID(formId);
    void* targetSlot = target;
    bool matched = (form == 0);
    if (matched)
        return true;
    if (target == 0)
        return false;
    if (form->formType == 0x5e)
    {
        FilterLambda_1412ec830 lambda;
        lambda.matched = &matched;
        lambda.target = &targetSlot;
        BGSListForm_ForEachIDAndItemInList(form, lambda);
        return matched;
    }
    return GameScript_SimpleFormPassesFilter(target, form);
}

bool GameScript_HitFilter_PassesFilter(Filter_1412ec830* filter, void* context, void* firstTarget, void* secondTarget,
                   bool firstFlag, bool secondFlag, bool thirdFlag, bool fourthFlag, void* extra)
{
    bool matched = ModeMatches_1412ec830(filter->firstMode, firstFlag)
        && ModeMatches_1412ec830(filter->secondMode, secondFlag)
        && ModeMatches_1412ec830(filter->thirdMode, thirdFlag)
        && ModeMatches_1412ec830(filter->fourthMode, fourthFlag)
        && GameScript_FormPassesFilter_2(context, filter->source, extra)
        && TargetMatches_1412ec830(filter->primaryId, firstTarget)
        && TargetMatches_1412ec830(filter->secondaryId, secondTarget);
    return filter->invertResult ? matched : !matched;
}
}   // namespace f4m_1412ec830

// @f4 0x1412ec9d0
// GameScript::`anonymous namespace'::HitFilter::Save   bgsgamescriptcombateventhandler.cpp:368
namespace f4m_1412ec9e0 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int BSStorage_PrepareStreamBuffer(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct SaveContext {
    void (*reserved[2])();
    bool (*writeReference)(void*, BinaryOutput*, const void*);
};
struct SavedAction {
    void *reference;
    unsigned firstID, secondID;
    unsigned mode, direction, kind, state;
    bool enabled;
};
extern bool GameScript_WriteFormIDToSave(BinaryOutput*, unsigned);
bool GameScript_HitFilter_Save(const SavedAction* action, SaveContext** context, BinaryOutput* stream) {
    if (!(*context)->writeReference(context, stream, action->reference) ||
        !GameScript_WriteFormIDToSave(stream, action->firstID) || !GameScript_WriteFormIDToSave(stream, action->secondID))
        return false;
    unsigned char value = static_cast<unsigned char>(action->mode);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->direction);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->kind);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->state);
    if (stream->put(value)) return false;
    value = action->enabled != 0;
    if (stream->put(value)) return false;
    return true;
}
}   // namespace f4m_1412ec9e0

// @f4 0x1412ecc10
// GameScript::`anonymous namespace'::HitFilter::Load   bgsgamescriptcombateventhandler.cpp:385
namespace f4m_1412ecc20 {

namespace BSStorageDefs
{
enum ErrorCode : int;
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, uint8_t* const apBuffer) const;
};

namespace BSScript
{
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual void UnknownVirtual08();
    virtual bool WriteHandle(BSStorage& aStorage, uint64_t aHandle) const;
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aHandle) const;
};
}

namespace GameScript
{
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& aFormID);

namespace
{
class HitFilter
{
public:
    bool Load(const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage);

private:
    uint64_t targetHandle;
    uint32_t firstFormID;
    uint32_t secondFormID;
    uint32_t firstFilter;
    uint32_t secondFilter;
    uint32_t thirdFilter;
    uint32_t fourthFilter;
    bool flag;
};
}
}


// src: PC_PDB_2019 0x1412ecc20
bool GameScript::HitFilter::Load(const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage)
{
    bool bSuccess = aHandleReaderWriter.ReadHandle(aStorage, targetHandle)
        && ReadFormIDFromSave(aStorage, firstFormID)
        && ReadFormIDFromSave(aStorage, secondFormID);
    uint8_t ucRaw;
    uint8_t ucOK = bSuccess;
    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        firstFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        secondFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        thirdFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        fourthFilter = uiValue;
    }

    uint8_t ucFlag = 0;
    const bool bLoaded = ucOK && aStorage.Read(1, &ucRaw) == 0;
    if (bLoaded)
        ucFlag = ucRaw;
    flag = ucFlag != 0;
    return bLoaded;
}
}   // namespace f4m_1412ecc20

// @f4 0x1412ecdd0
// <lambda_88ddc075ce0365e91033694599a4c0cd>::operator()   bgsgamescriptcombateventhandler.cpp:391
namespace f4m_1412ecde0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual int Unk_04(int, __int64);
};

int lambda_88ddc075_op_call(__int64 obj)
{
    __int64 ptr;
    unsigned int value;
    __int64 value2;
    unsigned int value3;
    unsigned char flag;
    unsigned char flag2;
    if (*(unsigned char*)*(__int64*)obj != 0) {
        ptr = *(__int64*)((char*)obj + 8);
        value = 1;
        *(__int64*)ptr;
        value2 = (__int64)&flag2;
        value3 = value;
        flag = 0;
        if ((unsigned int)((VObject*)ptr)->Unk_04((int)value3, value2) == 0) {
            flag = (unsigned int)flag2;
            if (flag < 3) goto done;
        }
        value = 0;
        done:
        *(unsigned char*)*(__int64*)obj = (unsigned char)value;
        if (*(unsigned char*)*(__int64*)obj != 0) {
            return (unsigned char)(unsigned int)flag;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1412ecde0

// @f4 0x1412ece60
// GameScript::`anonymous namespace'::HitFilterSet::AddFilter   bgsgamescriptcombateventhandler.cpp:465
namespace f4m_1412ece70 {
class TESForm
{
public:
    uint8_t formData[0x14];
    uint32_t formID;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }

    uint32_t Find(const T& val) const
    {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == val)
                found = i;
        }
        return found;
    }

    uint32_t Add(const T& val)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
            new (&(*this)[idx]) T(val);
        return idx;
    }
};

namespace GameScript
{
    namespace CombatEventHandler
    {
        enum BoolFilter
        {
            kFalse,
            kTrue,
            kAny
        };
    }

    // One registered hit filter: the cause handle, the source and projectile form IDs and the hit-kind filters.
    struct HitFilter
    {
        HitFilter(uint64_t ahCause, const TESForm* apSource, const TESForm* apProjectile,
                  CombatEventHandler::BoolFilter aePowerHit, CombatEventHandler::BoolFilter aeSneakHit,
                  CombatEventHandler::BoolFilter aeBashHit, CombatEventHandler::BoolFilter aeBlockHit,
                  bool abMatch)
        {
            hCause = ahCause;
            const uint32_t sourceID = apSource ? apSource->formID : 0;
            uiSourceID = sourceID;
            const uint32_t projectileID = apProjectile ? apProjectile->formID : 0;
            uiProjectileID = projectileID;
            ePowerHit = aePowerHit;
            eSneakHit = aeSneakHit;
            eBashHit = aeBashHit;
            eBlockHit = aeBlockHit;
            bMatch = abMatch;
        }

        bool operator==(const HitFilter& other) const
        {
            return hCause == other.hCause && uiSourceID == other.uiSourceID &&
                   uiProjectileID == other.uiProjectileID && ePowerHit == other.ePowerHit &&
                   eSneakHit == other.eSneakHit && eBashHit == other.eBashHit && eBlockHit == other.eBlockHit &&
                   bMatch == other.bMatch;
        }

        uint64_t hCause;
        uint32_t uiSourceID;
        uint32_t uiProjectileID;
        CombatEventHandler::BoolFilter ePowerHit;
        CombatEventHandler::BoolFilter eSneakHit;
        CombatEventHandler::BoolFilter eBashHit;
        CombatEventHandler::BoolFilter eBlockHit;
        bool bMatch;
    };

    class HitFilterSet
    {
    public:
        void AddFilter(uint64_t ahCauseFilter, const TESForm* apSourceFilter, const TESForm* apProjectileFilter,
                       CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                       CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                       bool abMatchFilter);

        void* vtable;
        BSTArray<HitFilter> filters;
    };

    // src: PC_PDB_2019 0x1412ece70
    // Registers a hit filter unless an identical one is already registered.
    void HitFilterSet::AddFilter(uint64_t ahCauseFilter, const TESForm* apSourceFilter,
                                 const TESForm* apProjectileFilter, CombatEventHandler::BoolFilter aePowerHitFilter,
                                 CombatEventHandler::BoolFilter aeSneakHitFilter,
                                 CombatEventHandler::BoolFilter aeBashHitFilter,
                                 CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter)
    {
        HitFilter newFilter(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter,
                            aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
        if (filters.Find(newFilter) == 0xFFFFFFFFu)
            filters.Add(newFilter);
    }
}
}   // namespace f4m_1412ece70

// @f4 0x1412ecfe0
// GameScript::`anonymous namespace'::HitFilterSet::RemoveFilter   bgsgamescriptcombateventhandler.cpp:483
namespace f4m_1412ecff0 {
// Builds an event from its arguments (the two forms become their form IDs, 0 when absent) and hands a pointer to
// it to the dispatcher at +8 (BSTArray_ConditionalRemove, flag true). Real names unknown.

struct Form1412ecff0
{
    char unk00[0x14];
    uint32_t formID;   // 14
};

// A form remembered by its form ID (0 for none).
struct FormID1412ecff0
{
    FormID1412ecff0() {}
    FormID1412ecff0(const Form1412ecff0* form) : id(form ? form->formID : 0) {}

    uint32_t id;
};

struct Event1412ecff0
{
    void* source;              // 00
    FormID1412ecff0 firstID;   // 08
    FormID1412ecff0 secondID;  // 0c
    int32_t value1;     // 10
    int32_t value2;     // 14
    int32_t value3;     // 18
    int32_t value4;     // 1c
    bool flag;          // 20
};

struct Dispatcher1412ecff0
{
    void BSTArray_ConditionalRemove(const Event1412ecff0** event, bool immediate);
};

struct Sender1412ecff0
{
    void Send(void* source, Form1412ecff0* first, Form1412ecff0* second, int32_t value1, int32_t value2,
              int32_t value3, int32_t value4, bool flag);

    void* vtable;                    // 00
    Dispatcher1412ecff0 dispatcher;  // 08
};

void Sender1412ecff0::Send(void* source, Form1412ecff0* first, Form1412ecff0* second, int32_t value1,
                           int32_t value2, int32_t value3, int32_t value4, bool flag)
{
    Event1412ecff0 event;
    event.source = source;
    event.firstID = first;
    event.secondID = second;
    event.value1 = value1;
    event.value2 = value2;
    event.value3 = value3;
    event.value4 = value4;
    event.flag = flag;
    const Event1412ecff0* eventPtr = &event;
    dispatcher.BSTArray_ConditionalRemove(&eventPtr, true);
}
}   // namespace f4m_1412ecff0

// @f4 0x1412ed070
// GameScript::`anonymous namespace'::HitFilterSet::CheckFilterAndRemove   bgsgamescriptcombateventhandler.cpp:505
namespace f4m_1412ed080 {
struct NativeThunk_1412ed080
{
    void* unk00;                     
    void* target;                    
};

void BSTArray_ConditionalRemove_2(void* target, void** args, bool flag);

bool GameScript_HitFilterSet_CheckFilterAndRemove(NativeThunk_1412ed080* thunk, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void* a8, void* a9)
{
    bool result = false;
    void* args[9];
    args[0] = &result;
    args[1] = &a2;
    args[2] = &a3;
    args[3] = &a4;
    args[4] = &a5;
    args[5] = &a6;
    args[6] = &a7;
    args[7] = &a8;
    args[8] = a9;
    BSTArray_ConditionalRemove_2(&thunk->target, args, true);
    return result;
}
}   // namespace f4m_1412ed080

// @f4 0x1412ed100
// GameScript::`anonymous namespace'::HitFilterSet::Save   bgsgamescriptcombateventhandler.cpp:522
namespace f4m_1412ed110 {
namespace BSScript
{
    struct IVMSaveLoadInterface { virtual void Slot00(); };
    struct IHandleReaderWriter { virtual void Slot00(); };
}

struct StreamBuffer_1412ed110
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* writePtr;
};

struct BSStorage_1412ed110
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual int WriteBytes(uint64_t size, void* data);
    uint64_t unk08;
    StreamBuffer_1412ed110* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSStorage_1412ed110;
struct HitFilter_1412ed110
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

int BSStorage_PrepareStreamBuffer(BSStorage_1412ed110* st, uint64_t size);
bool GameScript_HitFilter_Save(const HitFilter_1412ed110* f, const BSScript::IHandleReaderWriter& rw, BSStorage_1412ed110& st);

struct HitFilterSet_1412ed110
{
    uint64_t unk00;
    HitFilter_1412ed110* filters;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1C;

    HitFilter_1412ed110* begin() const { HitFilter_1412ed110* r = 0; if (count) r = filters; return r; }
    HitFilter_1412ed110* end() const { HitFilter_1412ed110* r = 0; if (count) r = filters + count; return r; }
    bool GameScript_HitFilterSet_Save(const BSScript::IVMSaveLoadInterface& f, const BSScript::IHandleReaderWriter& rw, BSStorage_1412ed110& st) const;
};

bool HitFilterSet_1412ed110::GameScript_HitFilterSet_Save(const BSScript::IVMSaveLoadInterface& f, const BSScript::IHandleReaderWriter& rw, BSStorage_1412ed110& st) const
{
    uint32_t n = count;
    int err;
    if (st.UseStreamBuffer && st.upStreamBuffer) {
        err = BSStorage_PrepareStreamBuffer(&st, 4);
        if (err == 0) {
            StreamBuffer_1412ed110* b = st.upStreamBuffer;
            *b->writePtr = n;
            ++b->writePtr;
        }
    } else {
        err = st.WriteBytes(4, &n);
    }
    bool ok = (err == 0);
    if (ok) {
        HitFilter_1412ed110* it = begin();
        HitFilter_1412ed110* last = end();
        for (; it != last; ++it) {
            ok = GameScript_HitFilter_Save(it, rw, st);
            if (!ok) break;
        }
    }
    return ok;
}
}   // namespace f4m_1412ed110

// @f4 0x1412ed1e0
// GameScript::`anonymous namespace'::HitFilterSet::SaveEmpty   bgsgamescriptcombateventhandler.cpp:541
namespace f4m_1412ed1f0 {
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

bool GameScript_HitFilterSet_SaveEmpty(Object* object)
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
}   // namespace f4m_1412ed1f0

// @f4 0x1412ed640
// <lambda_d99059b8d7b95f210ec23b9f00e664e5>::operator()   bgsgamescriptcombateventhandler.cpp:508
namespace f4m_1412ed650 {
struct Item_1412ed650;

bool GameScript_HitFilter_PassesFilter(Item_1412ed650* item, void* first, void* second, void* third, bool flagA, bool flagB, bool flagC,
                   bool flagD, void* context);

// Tests each visited item with the captured settings; stops at the first one that passes.
struct ItemTest_1412ed650
{
    int lambda_d99059b8_op_call(Item_1412ed650* item, bool& passed);

    bool& anyPassed;
    void*& first;           // 0x08
    void*& second;          // 0x10
    void*& third;           // 0x18
    bool& flagA;            // 0x20
    bool& flagB;            // 0x28
    bool& flagC;            // 0x30
    bool& flagD;            // 0x38
    void* context;          // 0x40
};

// Returns 1 to keep visiting, 0 once an item passes.
int ItemTest_1412ed650::lambda_d99059b8_op_call(Item_1412ed650* item, bool& passed)
{
    bool result = GameScript_HitFilter_PassesFilter(item, first, second, third, flagA, flagB, flagC, flagD, context);
    anyPassed = result;
    passed = result;
    return !result;
}
}   // namespace f4m_1412ed650

// @f4 0x1412ed710
// <lambda_0d057ddcfd2c955cab9aff485c44650b>::operator()   bgsgamescriptcombateventhandler.cpp:529
namespace f4m_1412ed720 {
extern "C" bool GameScript_HitFilter_Save(void* self, void* a, void* b);

struct FUN_1412ed720_Struct {
    uint8_t* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool lambda_0d057ddc_op_call(FUN_1412ed720_Struct* self, void* param)
{
    uint8_t result = (uint8_t)GameScript_HitFilter_Save(param, self->unk08, self->unk10);
    *self->unk00 = result;
    return *self->unk00 != 0;
}
}   // namespace f4m_1412ed720

// @f4 0x1412ed7c0
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::MagicEffectApplyFilter   bgsgamescriptcombateventhandler.cpp:643
namespace f4m_1412ed7d0 {
class Resource
{
public:
    virtual ~Resource();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void* GetHandle();
};

class Source
{
public:
    virtual void* Destroy(uint32_t flags);

    long unk08;
};

class SourceObject : public Source
{
public:
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual Resource* GetResource();
};

struct SourcePointer
{
    SourceObject* object;

    void Release()
    {
        if (_InterlockedDecrement(&object->unk08) == 0)
            object->Destroy(1);
    }
};

struct Manager
{
    uint8_t unk00;
};

extern Manager* DAT_1458d3308;

inline SourceObject* GetSource(Manager* manager)
{
    return *reinterpret_cast<SourceObject**>(reinterpret_cast<char*>(manager) + 0xb0);
}

struct HandleHolder
{
    void* handle;
    uint32_t unk08;
    bool unk0C;

    HandleHolder* GameScript_MagicEffectApplyFilter_ctor();
};

HandleHolder* HandleHolder::GameScript_MagicEffectApplyFilter_ctor()
{
    unk0C = true;
    unk08 = 0;
    SourcePointer source;
    source.object = 0;
    SourceObject* current = GetSource(DAT_1458d3308);
    if (current)
    {
        source.object = current;
        _InterlockedIncrement(&current->unk08);
    }
    handle = source.object->GetResource()->GetHandle();
    source.Release();
    return this;
}
}   // namespace f4m_1412ed7d0

// @f4 0x1412ed860
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::PassesFilter   bgsgamescriptcombateventhandler.cpp:667
namespace f4m_1412ed870 {
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::PassesFilter
// src: PC_PDB_2019 0x1412ed870
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad[0x1a];
    unsigned char cFormType; // +0x1a
};

class TESObjectREFR;
class EffectSetting;
namespace BSScript { struct IObjectHandlePolicy { virtual ~IObjectHandlePolicy(); }; }

struct ListLambda_1412ed870
{
    bool* pbFound;
    const EffectSetting** ppEffect;
};

bool GameScript_FormPassesFilter_2(const TESObjectREFR& aCaster, unsigned __int64 auiHandle, const BSScript::IObjectHandlePolicy& aHandlePolicy); // FormPassesFilter
bool GameScript_SimpleFormPassesFilter(const EffectSetting* apEffect, TESForm* apForm);                                                                  // SimpleFormPassesFilter
void BGSListForm_ForEachIDAndItemInList(TESForm* apList, ListLambda_1412ed870& arFunctor);                                                                // BGSListForm::ForEachIDAndItemInList<...>

namespace GameScript { namespace {

class MagicEffectApplyFilter
{
public:
    unsigned __int64 uiHandle;  // +0x00
    unsigned int uiFormID;      // +0x08
    bool bMatch;                // +0x0c
    bool PassesFilter(const TESObjectREFR& aCaster, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
};

static inline bool CheckList_1412ed870(TESForm* apForm, bool& arbFound, const EffectSetting*& arpEffect)
{
    ListLambda_1412ed870 f = { &arbFound, &arpEffect };
    BGSListForm_ForEachIDAndItemInList(apForm, f);
    return arbFound;
}

bool MagicEffectApplyFilter::PassesFilter(const TESObjectREFR& aCaster, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& aHandlePolicy) const
{
    bool bPasses;
    if (GameScript_FormPassesFilter_2(aCaster, uiHandle, aHandlePolicy))
    {
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        const EffectSetting* pEffect = apEffect;
        bool bFound = pForm == NULL;
        if (bFound || (pEffect && (pForm->cFormType == 0x5e ? CheckList_1412ed870(pForm, bFound, pEffect) : GameScript_SimpleFormPassesFilter(pEffect, pForm))))
            bPasses = true;
        else
            bPasses = false;
    }
    else
        bPasses = false;
    return bMatch ? bPasses : !bPasses;
}

}}
}   // namespace f4m_1412ed870

// @f4 0x1412ed920
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::Save   bgsgamescriptcombateventhandler.cpp:682
namespace f4m_1412ed930 {
namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone
};
}

// The buffer a storage writes through when it is buffered.
struct BSStorageStreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    char* pCursor;
};

// Something data can be read from and written to.
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned __int64 auiSize, const void* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (m_bBuffered && m_pBuffer) {
            const BSStorageDefs::ErrorCode eError = PrepareStreamBuffer(sizeof(T));
            if (eError != BSStorageDefs::kErrorNone) {
                return eError;
            }
            BSStorageStreamBuffer* pBuffer = m_pBuffer;
            *reinterpret_cast<T*>(pBuffer->pCursor) = arValue;
            pBuffer->pCursor += sizeof(T);
            return BSStorageDefs::kErrorNone;
        }
        return WriteImpl(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    uint64_t unk08;
    BSStorageStreamBuffer* m_pBuffer;
    bool m_bBuffered;
};

namespace BSScript {
class IHandleReaderWriter {
public:
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual bool WriteHandle(BSStorage& arStorage, unsigned __int64 aHandle) const;
};
}

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

namespace {

// Chooses which magic effect applications a script hears about.
class MagicEffectApplyFilter {
public:
    bool Save(const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;

    unsigned __int64 m_hCaster;
    unsigned int m_uiEffectID;
    unsigned char m_ucMatch;
};

// src: PC_PDB_2019 0x1412ed930
bool MagicEffectApplyFilter::Save(const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const
{
    if (aHandleReaderWriter.WriteHandle(arStorage, m_hCaster) && WriteFormIDToSave(arStorage, m_uiEffectID)) {
        const bool bMatch = m_ucMatch != 0;
        if (arStorage.Write(bMatch) == BSStorageDefs::kErrorNone) {
            return true;
        }
    }
    return false;
}

}
}
}   // namespace f4m_1412ed930

// @f4 0x1412ed9e0
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::Load   bgsgamescriptcombateventhandler.cpp:694
namespace f4m_1412ed9f0 {
struct SavedBinding;
struct BindingReader;
struct BindingFormat;

struct ReaderDispatch
{
    const void* bufferMethods[4];
    int32_t (*read)(BindingReader* reader, uint32_t size, void* destination);
};

struct FormatDispatch
{
    const void* formatMethods[3];
    bool (*readHeader)(BindingFormat* format, BindingReader* reader, SavedBinding* binding);
};

struct BindingReader
{
    const ReaderDispatch* dispatch;
};

struct BindingFormat
{
    const FormatDispatch* dispatch;
};

struct SavedBinding
{
    const void* dispatch;
    uint32_t formId;
    bool active;

    bool GameScript_MagicEffectApplyFilter_Load(BindingFormat* format, BindingReader* reader);
};

bool GameScript_ReadFormIDFromSave(BindingReader* reader, uint32_t* formId);

bool SavedBinding::GameScript_MagicEffectApplyFilter_Load(BindingFormat* format, BindingReader* reader)
{
    const bool headerRead = format->dispatch->readHeader(format, reader, this) &&
                            GameScript_ReadFormIDFromSave(reader, &formId);
    uint8_t activeByte = 0;
    uint8_t storedByte;
    bool success;
    if (headerRead && reader->dispatch->read(reader, sizeof(storedByte), &storedByte) == 0)
    {
        activeByte = storedByte;
        success = true;
    }
    else
    {
        success = false;
    }
    active = activeByte != 0;
    return success;
}
}   // namespace f4m_1412ed9f0

// @f4 0x1412eda70
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::AddFilter   bgsgamescriptcombateventhandler.cpp:741
namespace f4m_1412eda80 {
struct Source_1412eda80
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Info_1412eda80
{
    uint32_t id;
    uint8_t flag;
};

struct Entry_1412eda80
{
    void* key;
    Info_1412eda80 info;

    bool Matches(const Entry_1412eda80& other) const
    {
        return key == other.key && info.id == other.info.id && info.flag == other.info.flag;
    }
};

struct EntryArray_1412eda80
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry_1412eda80* Items() { return static_cast<Entry_1412eda80*>(allocator.data); }

    uint32_t Find(const Entry_1412eda80& value)
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (Items()[index].Matches(value))
                found = index;
        }
        return found;
    }

    uint32_t Push(const Entry_1412eda80& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Entry_1412eda80));
        if (index != UINT32_MAX)
        {
            Entry_1412eda80* slot = Items() + index;
            if (slot)
                *slot = value;
        }
        return index;
    }
};

struct Registry_1412eda80
{
    uint8_t unk00[8];
    EntryArray_1412eda80 entries;
};

void GameScript_MagicEffectApplyFilterSet_AddFilter(Registry_1412eda80* registry, void* key, Source_1412eda80* source, bool flag)
{
    uint32_t id = source ? source->unk14 : 0;
    Entry_1412eda80 value;
    value.key = key;
    value.info.id = id;
    value.info.flag = flag;
    if (registry->entries.Find(value) == UINT32_MAX)
        registry->entries.Push(value);
}
}   // namespace f4m_1412eda80

// @f4 0x1412edda0
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::Save   bgsgamescriptcombateventhandler.cpp:785
namespace f4m_1412eddb0 {
namespace BSScript
{
	class IVMSaveLoadInterface;
	class IHandleReaderWriter;
}

namespace MemoryManager
{
	// A block handed out by the memory manager.  src: PDB 1.10.155
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
}

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kOK = 0
	};

	enum SeekMode
	{
		kAbsolute = 0, // src: reasoned
		kCurrent,
		kEnd
	};

	// A scratch stream the game writes through directly.  src: PDB 1.10.155
	struct StreamBuffer
	{
		uint64_t Capacity;
		MemoryManager::AutoScrapBuffer Buffer;
		unsigned char* pHead;
	};
}

// The engine's intrusively refcounted base.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

// A VM byte stream; save data is written through it.  src: PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage() {}
	virtual uint64_t GetSize() = 0;
	virtual uint64_t GetPosition() = 0;
	virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode eMode) = 0;
	virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, unsigned char* apData) = 0;
	virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const unsigned char* apData) = 0;

	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* apStorage, unsigned int auiSize);

namespace GameScript
{
	// One pending "magic effect applied" script event filter.  src: PDB 1.10.155
	struct MagicEffectApplyFilter
	{
		uint64_t hCasterHandle;
		unsigned int uiEffectFormID;
		bool bMatchFilter;
	};

	bool GameScript_MagicEffectApplyFilter_Save(MagicEffectApplyFilter* apFilter, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage);

	// Refcounted set of those filters, held by the VM's registration map.  src: PDB 1.10.155
	class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
	{
	public:
		// BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator> Filters;  src: PDB 1.10.155
		struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			GameScript::MagicEffectApplyFilter* begin() const {
				GameScript::MagicEffectApplyFilter* p = nullptr;
				if (size != 0) {
					p = static_cast<GameScript::MagicEffectApplyFilter*>(data);
				}
				return p;
			}

			GameScript::MagicEffectApplyFilter* end() const {
				GameScript::MagicEffectApplyFilter* p = nullptr;
				if (size != 0) {
					p = static_cast<GameScript::MagicEffectApplyFilter*>(data) + size;
				}
				return p;
			}
		} Filters;

		bool GameScript_MagicEffectApplyFilterSet_Save(const BSScript::IVMSaveLoadInterface* __formal, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage);
	};
}

bool GameScript::MagicEffectApplyFilterSet::GameScript_MagicEffectApplyFilterSet_Save(const BSScript::IVMSaveLoadInterface* __formal, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage)
{
	BSStorageDefs::ErrorCode errorCode;
	unsigned int uiSize = Filters.size;

	if (!arStorage->UseStreamBuffer || arStorage->upStreamBuffer.get() == nullptr) {
		errorCode = arStorage->Write(4, reinterpret_cast<const unsigned char*>(&uiSize));
	} else {
		errorCode = BSStorage_PrepareStreamBuffer(arStorage, 4);
		if (errorCode == BSStorageDefs::kOK) {
			BSStorageDefs::StreamBuffer* pStreamBuffer = arStorage->upStreamBuffer.get();
			*reinterpret_cast<uint32_t*>(pStreamBuffer->pHead) = uiSize;
			pStreamBuffer->pHead += 4;
		}
	}

	bool bResult = errorCode == BSStorageDefs::kOK;
	if (bResult) {
		for (GameScript::MagicEffectApplyFilter* pFilter = Filters.begin(), *pFilterEnd = Filters.end(); pFilter != pFilterEnd; ++pFilter) {
			bResult = GameScript_MagicEffectApplyFilter_Save(pFilter, aHandleReaderWriter, arStorage);
			if (!bResult) {
				break;
			}
		}
	}

	return bResult;
}
}   // namespace f4m_1412eddb0

// @f4 0x1412ede70
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::SaveEmpty   bgsgamescriptcombateventhandler.cpp:804
namespace f4m_1412ede80 {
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

bool GameScript_MagicEffectApplyFilterSet_SaveEmpty(Object* object)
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
}   // namespace f4m_1412ede80

// @f4 0x1412ee0b0
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::ForceReleaseObject   bgsgamescriptcombateventhandler.cpp:834
namespace f4m_1412ee0c0 {
void BSTArrayBase_MoveItems(void* arr, void* data, int at, int from, int n, int elemSize);

struct Entry { __int64 key; __int64 value; };
struct EntryArray {
    char pad0[8];
    Entry* data;                // +0x08
    char pad10[8];
    unsigned int count;         // +0x18
};
struct Kept_int { volatile int v; };

int GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(EntryArray* self, __int64 key)
{
    unsigned int count = self->count;
    unsigned int flags = 0;
    Kept_int keep;
    keep.v = 0;
    Entry* it = 0;
    if (count)
        it = self->data;
    for (;;) {
        flags |= 1;
        Entry* end;
        if (count == 0)
            end = 0;
        else
            end = self->data + count;
        bool more = it != end;
        if (flags & 1)
            flags &= ~1u;
        if (!more)
            return count;
        if (it->key == key) {
            Entry* data = self->data;
            __int64 index = it - data;
            if (count == 1) {
                if (data) {
                    self->count = 0;
                    count = 0;
                    it = 0;
                    continue;
                }
            } else {
                BSTArrayBase_MoveItems(&self->count, data, (int)index, (int)index + 1, count - (int)index - 1, 16);
                --self->count;
            }
            count = self->count;
            if (count == 0) {
                it = 0;
                continue;
            }
            it = self->data + (unsigned int)index;
            continue;
        }
        ++it;
    }
}
}   // namespace f4m_1412ee0c0

// @f4 0x1412ee250
// <lambda_1fd12bb69bda509b40646946fbad9497>::operator()   bgsgamescriptcombateventhandler.cpp:771
namespace f4m_1412ee260 {
struct Object;
struct Type1_10;
struct Type2_0;
struct Arg2;

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Type1_10
{
	unsigned __int64 u0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Arg2
{
	unsigned char u0;
};

unsigned char GameScript_MagicEffectApplyFilter_PassesFilter(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_1fd12bb6_op_call(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = GameScript_MagicEffectApplyFilter_PassesFilter(auiArg1, apThis->u8, apThis->p10->u0, apThis->u18);
	apThis->p0->u0 = (unsigned char)r0;
	unsigned int v0 = (unsigned char)r0;
	apArg2->u0 = (unsigned char)r0;
	return !(unsigned char)v0;
}
}   // namespace f4m_1412ee260

// @f4 0x1412ee2c0
// <lambda_816a1772eb9b61b3e4c29628fca1ee11>::operator()   bgsgamescriptcombateventhandler.cpp:792
namespace f4m_1412ee2d0 {
extern "C" bool GameScript_MagicEffectApplyFilter_Save(void* self, void* a, void* b);

struct FUN_1412ed720_Struct {
    uint8_t* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool lambda_816a1772_op_call(FUN_1412ed720_Struct* self, void* param)
{
    uint8_t result = (uint8_t)GameScript_MagicEffectApplyFilter_Save(param, self->unk08, self->unk10);
    *self->unk00 = result;
    return *self->unk00 != 0;
}
}   // namespace f4m_1412ee2d0

// @f4 0x1412ee370
// GameScript::`anonymous namespace'::OutputEventRegistrationToLog   bgsgamescriptcombateventhandler.cpp:867
namespace f4m_1412ee380 {
struct CachedErrorMessage1412ee380 {
    const void* const* vtable;
    const void* capture;
    void* message;
};

struct RegistrationLogContext1412ee380 {
    const char* linePrefix;
    const char* eventType;
    unsigned __int64 eventTarget;
    const void* registeredObj;
    const void* vm;
};

struct BSScriptIVirtualMachine1412ee380 {
    void** vtable;
};

struct BSScriptErrorLogger1412ee380;
typedef BSScriptErrorLogger1412ee380* (*GetErrorLoggerFn1412ee380)(const BSScriptIVirtualMachine1412ee380* vm);

extern const void* const DAT_142d8eb78[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage1412ee380* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage1412ee380* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);
void BSScript_ErrorLogger_PostCachedError(BSScriptErrorLogger1412ee380* logger, CachedErrorMessage1412ee380* error, uint32_t severity);

namespace BSScript {
class Object;
class IVirtualMachine;
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1412ee380
void OutputEventRegistrationToLog(char const* apLinePrefix, char const* apEventType, unsigned __int64 aEventTarget,
                                  BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const& aspRegisteredObj,
                                  BSScript::IVirtualMachine const& aVM)
{
    RegistrationLogContext1412ee380 context;
    context.linePrefix = apLinePrefix;
    context.eventType = apEventType;
    context.eventTarget = aEventTarget;
    context.registeredObj = &aspRegisteredObj;
    context.vm = &aVM;

    const BSScriptIVirtualMachine1412ee380* vm = reinterpret_cast<const BSScriptIVirtualMachine1412ee380*>(&aVM);
    BSScriptErrorLogger1412ee380* logger = reinterpret_cast<GetErrorLoggerFn1412ee380>(vm->vtable[0x190 / 8])(vm);

    CachedErrorMessage1412ee380 error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = DAT_142d8eb78;
    error.capture = &context;
    BSFixedString_ctor(&error.message);
    BSScript_ErrorLogger_PostCachedError(logger, &error, 0);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}

}
}
}   // namespace f4m_1412ee380

// @f4 0x1412ee530
// GameScript::Internal::HitRegistrationList::AddRegistration   bgsgamescriptcombateventhandler.cpp:946
namespace f4m_1412ee540 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    void* unknown038;
};

void GameScript_AddToMapAndCall_2(void* object, void* context, ArgList* args);

void Internal_HitRegistrationList_AddRegistration(Object* object, void* context, void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    args.unknown018 = &fourth;
    args.unknown020 = &fifth;
    args.unknown028 = &sixth;
    args.unknown030 = &seventh;
    args.unknown038 = &eighth;
    GameScript_AddToMapAndCall_2(&object->unknown008, context, &args);
}
}   // namespace f4m_1412ee540

// @f4 0x1412ee5a0
// GameScript::Internal::HitRegistrationList::RemoveRegistration   bgsgamescriptcombateventhandler.cpp:967
namespace f4m_1412ee5b0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    void* unknown038;
};

void GameScript_GetFromMapCallAndClear_3(void* object, void* context, ArgList* args);

void Internal_HitRegistrationList_RemoveRegistration(Object* object, void* context, void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    args.unknown018 = &fourth;
    args.unknown020 = &fifth;
    args.unknown028 = &sixth;
    args.unknown030 = &seventh;
    args.unknown038 = &eighth;
    GameScript_GetFromMapCallAndClear_3(&object->unknown008, context, &args);
}
}   // namespace f4m_1412ee5b0

// @f4 0x1412ee610
// GameScript::Internal::HitRegistrationList::HandleEvent   bgsgamescriptcombateventhandler.cpp:987
namespace f4m_1412ee620 {
// src: PC_PDB_2019 0x1412ee620
// void GameScript::Internal::HitRegistrationList::HandleEvent(...) (Game/Script/EventHandlers/
// BGSGameScriptCombatEventHandler.cpp): under the script memory context (0x12), walks the registration map and
// removes the registrations whose hit filters the event satisfies (they get the event sent to them).

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class TESForm;
class TESObjectREFR;
class BGSProjectile;
class BSFixedString;

namespace BSScript
{
    class IVirtualMachine;
}

// src: symbol map (HitFilterVisitor, the ConditionalRemoveImpl functor): every hit detail, by reference.
struct HitFilterVisitor
{
    HitFilterVisitor(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR* const& apCause,
                     const TESForm* const& apSource, const BGSProjectile* const& apProjectile, const bool& abPowerHit,
                     const bool& abSneakHit, const bool& abBashHit, const bool& abBlockHit, const BSFixedString& arMaterial) :
        rCause(apCause),
        rSource(apSource),
        rProjectile(apProjectile),
        rPowerHit(abPowerHit),
        rSneakHit(abSneakHit),
        rBashHit(abBashHit),
        rBlockHit(abBlockHit),
        rVM(aVM),
        rTarget(aTarget),
        rMaterial(arMaterial)
    {
    }

    const TESObjectREFR* const& rCause;         // 00
    const TESForm* const& rSource;              // 08
    const BGSProjectile* const& rProjectile;    // 10
    const bool& rPowerHit;                      // 18
    const bool& rSneakHit;                      // 20
    const bool& rBashHit;                       // 28
    const bool& rBlockHit;                      // 30
    BSScript::IVirtualMachine& rVM;             // 38
    const TESObjectREFR& rTarget;               // 40
    const BSFixedString& rMaterial;             // 48

private:
    HitFilterVisitor& operator=(const HitFilterVisitor&);
};

// src: PC_PDB_2019 (BSTScatterTableBase<...HitFilterSet...>::ConditionalRemoveImpl<HitFilterVisitor>)
struct HitRegistrationTable;
void BSTScatterTableBase_ConditionalRemoveImpl(HitRegistrationTable* apTable, const HitFilterVisitor& arVisitor) throw();

// src: PC_PDB_2019 (BSTScatterTableBase<...>, reduced)
struct HitRegistrationTable
{
    uint32_t uiPad00;           // 00
    uint32_t uiSize;            // 04
};

// src: PC_PDB_2019 (BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>, reduced: its
// scatter table base sits at +8)
struct HitRegistrationMap
{
    void* pUnk00;               // 00
    HitRegistrationTable kTable;    // 08
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::HitRegistrationList)
        class HitRegistrationList
        {
        public:
            void HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR* apCause,
                             const TESForm* apSource, const BGSProjectile* apProjectile, bool abPowerHit, bool abSneakHit,
                             bool abBashHit, bool abBlockHit, const BSFixedString& arMaterial);

            uint32_t uiRefCount;            // 00 (BSIntrusiveRefCounted)
            HitRegistrationMap RegistrationMap;     // 08
        };

        void HitRegistrationList::HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget,
                                              const TESObjectREFR* apCause, const TESForm* apSource,
                                              const BGSProjectile* apProjectile, bool abPowerHit, bool abSneakHit,
                                              bool abBashHit, bool abBlockHit, const BSFixedString& arMaterial)
        {
            MemoryContextScope scope(0x12);
            BSTScatterTableBase_ConditionalRemoveImpl(&RegistrationMap.kTable, HitFilterVisitor(aVM, aTarget, apCause, apSource, apProjectile, abPowerHit,
                                                                abSneakHit, abBashHit, abBlockHit, arMaterial));
        }
    }
}
}   // namespace f4m_1412ee620

// @f4 0x1412ee6c0
// GameScript::Internal::HitRegistrationList::Save   bgsgamescriptcombateventhandler.cpp:1035
namespace f4m_1412ee6d0 {
void GameScript_SaveMap(char*, uint64_t*, void*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Internal_HitRegistrationList_Save(char* arg0, char* arg1, char* arg2, char* arg3)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint64_t out2;
    out1.f0 = arg3;
    out1.f8 = arg1;
    GameScript_SaveMap((arg0 + 0x8), &out2, &out1, arg1, arg2, arg3);
}
}   // namespace f4m_1412ee6d0

// @f4 0x1412ee710
// GameScript::Internal::HitRegistrationList::Load   bgsgamescriptcombateventhandler.cpp:1058
namespace f4m_1412ee720 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412ee720
{
    explicit ScopedMemoryContext_1412ee720(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1412ee720() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Pair_1412ee720
{
    void* second;
    void* first;
};

struct Inner_1412ee720
{
    char data[8];
};

void GameScript_LoadMap(Inner_1412ee720* self, Pair_1412ee720* pair, void* a, void* b, void* c, void* d) throw();

struct Object_1412ee720
{
    char pad[8];
    Inner_1412ee720 inner;      // 0x08

    void Internal_HitRegistrationList_Load(void* a, void* b, void* c, void* d);
};

void Object_1412ee720::Internal_HitRegistrationList_Load(void* a, void* b, void* c, void* d)
{
    ScopedMemoryContext_1412ee720 memoryContext(0x12);
    Pair_1412ee720 pair;
    pair.second = c;
    pair.first = a;
    GameScript_LoadMap(&inner, &pair, a, b, c, d);
}
}   // namespace f4m_1412ee720

// @f4 0x1412ee780
// GameScript::Internal::HitRegistrationList::ForceReleaseObject   bgsgamescriptcombateventhandler.cpp:1086
namespace f4m_1412ee790 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void Internal_HitRegistrationList_ForceReleaseObject(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_2(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::Internal_HitRegistrationList_ForceReleaseObject(Arg* arg)
{
    Arg* copy = arg;
    BSTScatterTableBase_ConditionalRemoveImpl_2(&member, &copy);
}
}   // namespace f4m_1412ee790

// @f4 0x1412ee7b0
// GameScript::Internal::HitRegistrationList::HandleChanged   bgsgamescriptcombateventhandler.cpp:1094
namespace f4m_1412ee7c0 {
void BSTScatterTableBase_ForEachImpl_4(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Internal_HitRegistrationList_HandleChanged(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    BSTScatterTableBase_ForEachImpl_4((arg0 + 0x10), &out1);
}
}   // namespace f4m_1412ee7c0

// @f4 0x1412ee7e0
// GameScript::Internal::HitRegistrationList::DumpEventInformationToLog   bgsgamescriptcombateventhandler.cpp:1106
namespace f4m_1412ee7f0 {
// The captures handed to the per-entry visit: five pointer-sized values.
struct EntryVisitor {
    const void* unk00;
    const void* unk08;
    const void* unk10;
    const void* unk18;
    const void* unk20;
};

// The table walked at +0x10 of the owner.
struct EntryTable {
    void BSTScatterTableBase_ForEachImpl_5(const EntryVisitor& visitor);
};

struct EntryOwner {
    void* unk00;
    void* unk08;
    EntryTable table;

    void Internal_HitRegistrationList_DumpEventInformationToLog(const void* a, const void* b, const void* c, const void* d, const void* e);
};

// Visits every entry of the table with the given captures.
void EntryOwner::Internal_HitRegistrationList_DumpEventInformationToLog(const void* a, const void* b, const void* c, const void* d, const void* e)
{
    EntryVisitor visitor = { a, b, c, d, e };
    table.BSTScatterTableBase_ForEachImpl_5(visitor);
}
}   // namespace f4m_1412ee7f0

// @f4 0x1412ee880
// <lambda_e99a2455fdb8053017536b319413afa6>::operator()   bgsgamescriptcombateventhandler.cpp:948
namespace f4m_1412ee890 {
struct ScriptObject;
struct HandleTarget;

void* GameScript_HitFilterSet_AddFilter(HandleTarget* target, void* handle, ScriptObject* first, ScriptObject* second, uint32_t a,
                    uint32_t b, uint32_t c, uint32_t d, uint8_t flag);

// Lambda-style forwarder: every capture is held by reference and dereferenced into the call.
struct ForwardCapture {
    void** handle;
    ScriptObject** first;
    ScriptObject** second;
    uint32_t* a;
    uint32_t* b;
    uint32_t* c;
    uint32_t* d;
    uint8_t* flag;

    void* lambda_e99a2455_op_call(HandleTarget** target);
};

void* ForwardCapture::lambda_e99a2455_op_call(HandleTarget** target)
{
    return GameScript_HitFilterSet_AddFilter(*target, *handle, *first, *second, *a, *b, *c, *d, *flag);
}
}   // namespace f4m_1412ee890

// @f4 0x1412ee950
// <lambda_cdd873e430e4582d344b27e94d45440f>::operator()   bgsgamescriptcombateventhandler.cpp:969
namespace f4m_1412ee960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct Object
{
    Object10* m0; // +0x0
    Object9* m8; // +0x8
    Object8* m10; // +0x10
    Object7* m18; // +0x18
    Object6* m20; // +0x20
    Object5* m28; // +0x28
    Object4* m30; // +0x30
    Object3* m38; // +0x38
};

struct Object2
{
    Object13* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    int m0; // +0x0
};

struct Object8
{
    Object12* m0; // +0x0
};

struct Object9
{
    Object11* m0; // +0x0
};

struct Object10
{
    void* m0; // +0x0
};

struct Object11
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object12
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object13
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

void BSTArray_ConditionalRemove(void*, void*, unsigned char, void*);

void lambda_cdd873e4_op_call(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    Object13* value = apArg2->m0;
    int value2 = apArg1->m38->m0;
    int value3 = apArg1->m30->m0;
    int value4 = apArg1->m28->m0;
    int value5 = apArg1->m20->m0;
    int value6 = apArg1->m18->m0;
    Object12* value7 = apArg1->m10->m0;
    Object11* value8 = apArg1->m8->m0;
    tmp.m0 = apArg1->m0->m0;
    int value9;
    if (value8 != 0)
    {
        value9 = value8->m14;
    }
    else
    {
        value9 = 0;
    }
    tmp.m8 = value9;
    int value10 = 0;
    if (value7 != 0)
    {
        value10 = value7->m14;
    }
    tmp.mc = value10;
    tmp.m10 = value6;
    tmp2 = &tmp;
    tmp.m14 = value5;
    tmp.m18 = value4;
    tmp.m1c = value3;
    tmp.m20 = value2;
    BSTArray_ConditionalRemove(&value->m8, &tmp2, 1, value);
}
}   // namespace f4m_1412ee960

// @f4 0x1412eed50
// <lambda_5d8681848633998c5ca861884ca1c57f>::operator()   bgsgamescriptcombateventhandler.cpp:997
namespace f4m_1412eed60 {
extern __declspec(thread) unsigned etMemContextS;

struct ScriptType {
  union {
    uintptr_t bits;
    unsigned raw;
  };
  ScriptType(unsigned kind) {
    bits = 0;
    raw = kind;
  }
};
struct Variable {
  ScriptType type;
  uintptr_t value;
  Variable(const ScriptType &kind) : type(kind), value(0) {}
  void swap(Variable &other) {
    std::swap(type, other.type);
    std::swap(value, other.value);
  }
};
struct Arguments {
  void *heap;
  Variable *data;
};
struct Object;
struct VM;
struct FixedString {
  const char *entry;
};
extern void BSTArray_SetSize(Arguments *, unsigned);
extern Variable BSScript_Internal_CreateVarFromValue(Object *, VM *);
extern Variable BSScript_Internal_CreateVarFromValue_2(Object *, VM *);
extern Variable BSScript_Internal_CreateVarFromValue_3(Object *, VM *);
extern void BSScript_Variable_Cleanup(Variable *);
extern void BSScript_Variable_FromString(Variable *, FixedString *);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
struct EventArguments {
  Object *sender;
  VM *vm;
  Object **source;
  Object **target;
  Object **extra;
  bool *firstFlag, *secondFlag, *thirdFlag, *fourthFlag;
  FixedString *name;
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  void restore() const { etMemContextS = previous; }
};
bool lambda_5d868184_op_call(const EventArguments &event, Arguments &arguments) {
  MemoryContext context;
  BSTArray_SetSize(&arguments, 9);
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue(event.sender, event.vm);
    temporary.swap(arguments.data[0]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue(*event.source, event.vm);
    temporary.swap(arguments.data[1]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue_2(*event.target, event.vm);
    temporary.swap(arguments.data[2]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue_3(*event.extra, event.vm);
    temporary.swap(arguments.data[3]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.firstFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[4]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.secondFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[5]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.thirdFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[6]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.fourthFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[7]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable name(2);
    BSScript_Variable_FromString(&name, event.name);
    name.swap(arguments.data[8]);
    BSScript_Variable_Cleanup(&name);
  }
  context.restore();
  return true;
}
}   // namespace f4m_1412eed60

// @f4 0x1412ef0e0
// <lambda_d3ac920323600563096ad98bae52a445>::operator()   bgsgamescriptcombateventhandler.cpp:1037
namespace f4m_1412ef0f0 {
// A block of storage that appends 8-byte values at a moving cursor.
struct WriteBlock {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t* writePtr;   // +0x10
};

// The buffer an item is appended to; it has a direct path when a block is
// available and a virtual slow path otherwise.
struct Buffer {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int AppendSlow(uint32_t itemSize, const void* item);   // +0x28
    virtual void v06();
    virtual void v07();
    virtual uint64_t Lookup(uint64_t key);                         // +0x40

    uint64_t state;       // +0x08
    WriteBlock* block;    // +0x10
    bool direct;          // +0x18
};

struct Owner {
    Buffer* buffer;       // +0x00
    Buffer* source;       // +0x08
};

int BSStorage_PrepareStreamBuffer(Buffer* buffer, uint32_t itemSize);

bool lambda_d3ac9203_op_call(Owner* owner, uint64_t* value)
{
    uint64_t item = owner->source->Lookup(*value);
    Buffer* buffer = owner->buffer;
    int status;
    if (buffer->direct && buffer->block) {
        status = BSStorage_PrepareStreamBuffer(buffer, 8);
        if (status == 0) {
            WriteBlock* block = buffer->block;
            *block->writePtr = item;
            block->writePtr++;
        }
    } else {
        status = buffer->AppendSlow(8, &item);
    }
    return status == 0;
}
}   // namespace f4m_1412ef0f0

// @f4 0x1412ef190
// <lambda_83f71752c0811403acdf5c51a8803a42>::operator()   bgsgamescriptcombateventhandler.cpp:1061
namespace f4m_1412ef1a0 {
struct Provider1412ef1a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator1412ef1a0 {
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
    virtual bool check(void* captured, void* arg);
};

struct Context1412ef1a0 {
    Provider1412ef1a0* provider;
    Validator1412ef1a0* validator;
};

struct ErrorCapture1412ef1a0 {
    void* vtable;
    void** capturedPtr;
};

struct Message1412ef1a0 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString1412ef1a0 {
    void* data;
};

struct ErrorHandler1412ef1a0 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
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
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture1412ef1a0* capture, uint32_t flags);
    long refCount;
};

struct Global1412ef1a0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler1412ef1a0* handler;
};

extern Global1412ef1a0* DAT_1458d3308;
extern "C" char DAT_142d8eb90[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture1412ef1a0* capture);
void BSFixedString_ctor(ErrorString1412ef1a0* message);
void BSFixedString_dtor(ErrorString1412ef1a0* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture1412ef1a0* capture);

bool lambda_83f71752_op_call(Context1412ef1a0* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler1412ef1a0* handler = 0;
        ErrorHandler1412ef1a0* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message1412ef1a0 msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture1412ef1a0*)&msg.m_vtable);
        msg.m_vtable = DAT_142d8eb90;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString1412ef1a0*)&msg.m_msg);

        handler->report((ErrorCapture1412ef1a0*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString1412ef1a0*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture1412ef1a0*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_1412ef1a0

// @f4 0x1412ef2c0
// <lambda_12ff1bd31f77080f55398b412c956589>::operator()   bgsgamescriptcombateventhandler.cpp:1072
namespace f4m_1412ef2d0 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString_1412ef2d0
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString_1412ef2d0() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

void BSStringT_SPrintF_2(LocalString_1412ef2d0* string, const char* format, ...);

void lambda_12ff1bd3_op_call(uint64_t** id, BSFixedString* result)
{
    LocalString_1412ef2d0 text;
    BSStringT_SPrintF_2(&text, "Object with save ID 0x%016I64X is missing, discarding hit registrations", **id);
    *result = text.c_str();
}
}   // namespace f4m_1412ef2d0

// @f4 0x1412ef350
// <lambda_e7abf5698e2ae816209258a00ba017f6>::operator()   bgsgamescriptcombateventhandler.cpp:1108
namespace f4m_1412ef360 {
extern "C" uint64_t BSScript_Object_GetHandle(uint64_t handle);
extern "C" int BSFixedString_QLength(void* obj);
extern "C" bool BSScript_IsTypeOrParentType(void* obj, uint64_t handle);
extern "C" void GameScript_OutputEventRegistrationToLog(void* self, const char* name, void* r8, void* r9, uint64_t stackArg);
extern "C" const char DAT_142d8e968[];

struct FUN_1412ef360_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
};

extern "C" int lambda_e7abf569_op_call(FUN_1412ef360_Struct* self, uint64_t* handlePtr)
{
    uint64_t handle = *handlePtr;
    if (handle != 0) {
        if (BSScript_Object_GetHandle(handle) == self->unk10) {
            if (BSFixedString_QLength(self->unk18) == 0 || BSScript_IsTypeOrParentType(self->unk18, *handlePtr)) {
                GameScript_OutputEventRegistrationToLog(self->unk00, DAT_142d8e968, self->unk08, handlePtr, self->unk20);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1412ef360

// @f4 0x1412ef3d0
// GameScript::Internal::MagicEffectApplyRegistrationList::AddRegistration   bgsgamescriptcombateventhandler.cpp:1166
namespace f4m_1412ef3e0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void GameScript_AddToMapAndCall_3(void* object, void* context, ArgList* args);

void Internal_MagicEffectApplyRegistrationList_AddRegistration(Object* object, void* context, void* first, void* second, void* third)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    GameScript_AddToMapAndCall_3(&object->unknown008, context, &args);
}
}   // namespace f4m_1412ef3e0

// @f4 0x1412ef410
// GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration   bgsgamescriptcombateventhandler.cpp:1180
namespace f4m_1412ef420 {
struct EventRegistry;
struct EventListener;
struct EventContext;
struct FixedString
{
    const char* text;
};

struct EventOwner
{
    const void* dispatch;

    EventRegistry* Registry()
    {
        return reinterpret_cast<EventRegistry*>(this + 1);
    }
};

struct ListenerRemoval
{
    EventListener* const* listener;
    EventContext* const* context;
    const bool* removeAll;
};

void GameScript_GetFromMapCallAndClear_4(EventRegistry* registry, const FixedString& name, const ListenerRemoval& removal);

void Internal_MagicEffectApplyRegistrationList_RemoveRegistration(EventOwner* owner, const FixedString& name, EventListener* listener,
                    EventContext* context, bool removeAll)
{
    const ListenerRemoval removal = {&listener, &context, &removeAll};
    GameScript_GetFromMapCallAndClear_4(owner->Registry(), name, removal);
}
}   // namespace f4m_1412ef420

// @f4 0x1412ef450
// GameScript::Internal::MagicEffectApplyRegistrationList::HandleEvent   bgsgamescriptcombateventhandler.cpp:1193
namespace f4m_1412ef460 {
struct FUN_1412ef460_Arguments {
    void* fourth;
    void** fifth;
    void* second;
    void* third;
};

struct FUN_1412ef460_Owner {
    char unknown0[0x10];
    char member[8];

    void Internal_MagicEffectApplyRegistrationList_HandleEvent(void* second, void* third, void* fourth, void* fifth);
};

void BSTScatterTableBase_ConditionalRemoveImpl_3(void* member, FUN_1412ef460_Arguments* arguments);

extern __declspec(thread) int etMemContextS;

// Runs the member action with the per-thread mode set to 0x12 and the arguments bundled for it.
void FUN_1412ef460_Owner::Internal_MagicEffectApplyRegistrationList_HandleEvent(void* second, void* third, void* fourth, void* fifth)
{
    int saved = etMemContextS;
    etMemContextS = 0x12;
    FUN_1412ef460_Arguments arguments = { fourth, &fifth, second, third };
    BSTScatterTableBase_ConditionalRemoveImpl_3(member, &arguments);
    etMemContextS = saved;
}
}   // namespace f4m_1412ef460

// @f4 0x1412ef4c0
// GameScript::Internal::MagicEffectApplyRegistrationList::Save   bgsgamescriptcombateventhandler.cpp:1230
namespace f4m_1412ef4d0 {
struct EntryTable;

// Value stored under a key.
struct TableEntry
{
    uint64_t value;
    uint64_t key;
};

// Position returned by an insertion.
struct TablePosition
{
    void* node;
};

void GameScript_SaveMap_2(EntryTable* table, TablePosition* position, const TableEntry* entry, uint64_t key, uint64_t hint, uint64_t value);

// Owner of a table that sits after its header.
struct TableOwner
{
    uint64_t header;
    uint8_t table[8];  // 0x08

    void Internal_MagicEffectApplyRegistrationList_Save(uint64_t key, uint64_t hint, uint64_t value);
};

// Inserts the value under the key, ignoring where it landed.
void TableOwner::Internal_MagicEffectApplyRegistrationList_Save(uint64_t key, uint64_t hint, uint64_t value)
{
    TableEntry entry = { value, key };
    TablePosition position;
    GameScript_SaveMap_2((EntryTable*)table, &position, &entry, key, hint, value);
}
}   // namespace f4m_1412ef4d0

// @f4 0x1412ef510
// GameScript::Internal::MagicEffectApplyRegistrationList::Load   bgsgamescriptcombateventhandler.cpp:1253
namespace f4m_1412ef520 {
struct Localm18;
struct Object;

struct Localm18
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

extern __declspec(thread) unsigned int etMemContextS;
void GameScript_LoadMap_2(void*, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void Internal_MagicEffectApplyRegistrationList_Load(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = auiArg3;
	unsigned int v0 = etMemContextS;
	kLocalm18.u8 = auiArg1;
	etMemContextS = 0x12;
	GameScript_LoadMap_2(&apThis->k8, &kLocalm18, auiArg1, auiArg2, auiArg3, auiArg4);
	etMemContextS = v0;
}
}   // namespace f4m_1412ef520

// @f4 0x1412ef580
// GameScript::Internal::MagicEffectApplyRegistrationList::ForceReleaseObject   bgsgamescriptcombateventhandler.cpp:1281
namespace f4m_1412ef590 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void Internal_MagicEffectApplyRegistrationList_ForceReleaseObject(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_4(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::Internal_MagicEffectApplyRegistrationList_ForceReleaseObject(Arg* arg)
{
    Arg* copy = arg;
    BSTScatterTableBase_ConditionalRemoveImpl_4(&member, &copy);
}
}   // namespace f4m_1412ef590

// @f4 0x1412ef5b0
// GameScript::Internal::MagicEffectApplyRegistrationList::HandleChanged   bgsgamescriptcombateventhandler.cpp:1289
namespace f4m_1412ef5c0 {
void BSTScatterTableBase_ForEachImpl_6(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Internal_MagicEffectApplyRegistrationList_HandleChanged(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    BSTScatterTableBase_ForEachImpl_6((arg0 + 0x10), &out1);
}
}   // namespace f4m_1412ef5c0

// @f4 0x1412ef5e0
// GameScript::Internal::MagicEffectApplyRegistrationList::DumpEventInformationToLog   bgsgamescriptcombateventhandler.cpp:1301
namespace f4m_1412ef5f0 {
void BSTScatterTableBase_ForEachImpl_7(void* table, const void* args);

struct UnkOwner {
    uint64_t unk00;
    uint64_t unk08;
    void** table;
};

void Internal_MagicEffectApplyRegistrationList_DumpEventInformationToLog(UnkOwner* owner, void* arg0, void* arg1, void* arg2, void* arg3, void* arg4)
{
    void* args[5] = { arg0, arg1, arg2, arg3, arg4 };
    BSTScatterTableBase_ForEachImpl_7(&owner->table, args);
}
}   // namespace f4m_1412ef5f0

// @f4 0x1412ef8a0
// <lambda_6b2cf2e771362b4cc24788c5c0674dbe>::operator()   bgsgamescriptcombateventhandler.cpp:1204
namespace f4m_1412ef8b0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue(void* var, const void* a1, const void* a2);
void __fastcall BSScript_Internal_CreateVarFromValue_4(void* var, const void* a1, const void* a2);
}

struct MemCtx_1412ef8b0 {
    uint32_t saved;
    MemCtx_1412ef8b0(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_1412ef8b0() { etMemContextS = saved; }
};

struct TypeInfo_1412ef8b0 {
    uint64_t raw;
    TypeInfo_1412ef8b0() {}
    TypeInfo_1412ef8b0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1412ef8b0 {
    TypeInfo_1412ef8b0 type;
    uint64_t value;
    Variable_1412ef8b0() {}
    Variable_1412ef8b0(TypeInfo_1412ef8b0 ty) : type(ty), value(0) {}
    ~Variable_1412ef8b0() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_1412ef8b0& other) {
        TypeInfo_1412ef8b0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1412ef8b0 {
    uint64_t pad;
    Variable_1412ef8b0* data;
};

struct Src_1412ef8b0 {
    const void* p0;
    const void* p8;
    const void* p10;
    const void* const* p18;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1412ef8b0
bool PackStruct_1412ef8b0(const Src_1412ef8b0& src, VarArray_1412ef8b0& outArr) {
    MemCtx_1412ef8b0 ctx(0x12);
    BSTArray_SetSize(&outArr, 3);
    {
        Variable_1412ef8b0 tmp;
        BSScript_Internal_CreateVarFromValue(&tmp, src.p0, src.p8);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_1412ef8b0 tmp;
        BSScript_Internal_CreateVarFromValue(&tmp, src.p10, src.p8);
        tmp.Swap(outArr.data[1]);
    }
    {
        Variable_1412ef8b0 tmp;
        BSScript_Internal_CreateVarFromValue_4(&tmp, *src.p18, src.p8);
        tmp.Swap(outArr.data[2]);
    }
    return true;
}
}   // namespace f4m_1412ef8b0

// @f4 0x1412efa00
// <lambda_a93e9d24ccf3292806f50092f1fb0717>::operator()   bgsgamescriptcombateventhandler.cpp:1232
namespace f4m_1412efa10 {
// A block of storage that appends 8-byte values at a moving cursor.
struct WriteBlock {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t* writePtr;   // +0x10
};

// The buffer an item is appended to; it has a direct path when a block is
// available and a virtual slow path otherwise.
struct Buffer {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int AppendSlow(uint32_t itemSize, const void* item);   // +0x28
    virtual void v06();
    virtual void v07();
    virtual uint64_t Lookup(uint64_t key);                         // +0x40

    uint64_t state;       // +0x08
    WriteBlock* block;    // +0x10
    bool direct;          // +0x18
};

struct Owner {
    Buffer* buffer;       // +0x00
    Buffer* source;       // +0x08
};

int BSStorage_PrepareStreamBuffer(Buffer* buffer, uint32_t itemSize);

bool lambda_a93e9d24_op_call(Owner* owner, uint64_t* value)
{
    uint64_t item = owner->source->Lookup(*value);
    Buffer* buffer = owner->buffer;
    int status;
    if (buffer->direct && buffer->block) {
        status = BSStorage_PrepareStreamBuffer(buffer, 8);
        if (status == 0) {
            WriteBlock* block = buffer->block;
            *block->writePtr = item;
            block->writePtr++;
        }
    } else {
        status = buffer->AppendSlow(8, &item);
    }
    return status == 0;
}
}   // namespace f4m_1412efa10

// @f4 0x1412efab0
// <lambda_f271e37b70535d58a10d408853bd63cc>::operator()   bgsgamescriptcombateventhandler.cpp:1256
namespace f4m_1412efac0 {
struct Provider1412efac0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator1412efac0 {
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
    virtual bool check(void* captured, void* arg);
};

struct Context1412efac0 {
    Provider1412efac0* provider;
    Validator1412efac0* validator;
};

struct ErrorCapture1412efac0 {
    void* vtable;
    void** capturedPtr;
};

struct Message1412efac0 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString1412efac0 {
    void* data;
};

struct ErrorHandler1412efac0 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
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
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture1412efac0* capture, uint32_t flags);
    long refCount;
};

struct Global1412efac0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler1412efac0* handler;
};

extern Global1412efac0* DAT_1458d3308;
extern "C" char DAT_142d8eba8[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture1412efac0* capture);
void BSFixedString_ctor(ErrorString1412efac0* message);
void BSFixedString_dtor(ErrorString1412efac0* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture1412efac0* capture);

bool lambda_f271e37b_op_call(Context1412efac0* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler1412efac0* handler = 0;
        ErrorHandler1412efac0* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message1412efac0 msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture1412efac0*)&msg.m_vtable);
        msg.m_vtable = DAT_142d8eba8;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString1412efac0*)&msg.m_msg);

        handler->report((ErrorCapture1412efac0*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString1412efac0*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture1412efac0*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_1412efac0

// @f4 0x1412efbe0
// <lambda_06ae58094c6c7679c62733e817acbeee>::operator()   bgsgamescriptcombateventhandler.cpp:1267
namespace f4m_1412efbf0 {
struct RefObject {
    void* vtable;
    void* field_08;
};

struct RefHandle {
    RefObject* object;
};

// A formatted-name scratch buffer: 0x400 bytes of text, then the result pointer and its length.
struct NameBuffer {
    char text[0x400];
    const char* name;
    int length;
};

void BSStringT_SPrintF_2(void* out, const char* name, void* arg);
BSFixedString& BSFixedString_op_shift_left(BSFixedString* self, const char* rhs);
extern char DAT_142d8e970;
extern char DAT_142c4bb83;

BSFixedString& lambda_06ae5809_op_call(RefHandle* handle, BSFixedString* result)
{
    NameBuffer buffer;
    buffer.name = nullptr;
    buffer.length = 0;

    RefObject* object = handle->object;
    void* inner = object->vtable;
    BSStringT_SPrintF_2(&buffer, &DAT_142d8e970, inner);

    const char* str = &DAT_142c4bb83;
    if (buffer.name != 0)
        str = buffer.name;
    return BSFixedString_op_shift_left(result, str);
}
}   // namespace f4m_1412efbf0

// @f4 0x1412efc70
// <lambda_0468405cdaace148fc3a85fac9b3d0c5>::operator()   bgsgamescriptcombateventhandler.cpp:1303
namespace f4m_1412efc80 {
extern "C" void* BSScript_Object_GetHandle(void* self);
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool BSScript_IsTypeOrParentType(void* self, void* arg);
extern "C" void GameScript_OutputEventRegistrationToLog(void* a, const char* name, void* c, void* d, void* e);
extern "C" char DAT_142d8e9c8[];

struct Cls_1412efc80 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern "C" int lambda_0468405c_op_call(Cls_1412efc80* self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = BSScript_Object_GetHandle(p);
        if (r == self->unk10) {
            if (!BSFixedString_QLength(self->unk18) || BSScript_IsTypeOrParentType(self->unk18, *arg)) {
                GameScript_OutputEventRegistrationToLog(self->unk00, DAT_142d8e9c8, self->unk08, arg, self->unk20);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1412efc80

// @f4 0x1412efd10
// GameScript::Internal::RadiationDamageRegistrationList::RemoveRegistration   bgsgamescriptcombateventhandler.cpp:1360
namespace f4m_1412efd20 {
struct TableEntry_1412efd20;

// A hash table keyed by 64-bit values.
struct Table_1412efd20
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_1412efd20* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_1412efd20
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_1412efd20 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt(Table_1412efd20* table, TableEntry_1412efd20* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool Internal_RadiationDamageRegistrationList_RemoveRegistration(TableOwner_1412efd20* owner, const uint64_t* key)
{
    Table_1412efd20* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1412efd20

// @f4 0x1412efd60
// GameScript::Internal::RadiationDamageRegistrationList::HandleEvent   bgsgamescriptcombateventhandler.cpp:1369
namespace f4m_1412efd70 {
// src: PC_PDB_2019 0x1412efd70

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// Thread-local allocation tag at .tls + 0x9c0.
extern __declspec(thread) int etMemContextS;

int lambda_3667a701_op_call(void* aClosure, void* aEntry);
void BSTScatterTableKernel_NoOpFunctor_4(void* aFirst, void* aSecond);
void MemoryManager_Deallocate(void* aPool, void* aObject, int aClear);
void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
void BSScript_Object_dtor(void* aObject);
int BSScript_Object_DecRef(void* aObject);

struct BSScriptObject;
struct TESObjectREFR;

struct RegistrationEntry
{
    BSScriptObject* pObject;
    RegistrationEntry* pNext;
};

struct RegistrationCallback
{
    BSScriptObject* apRegisteredObj;
    const TESObjectREFR* aTarget;
    bool* pAbIngested;
};

struct TagScope
{
    int saved;
    TagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

static inline bool IsEmptySlot(const RegistrationEntry* cur, const RegistrationEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

struct RadiationDamageRegistrationList
{
    uint8_t pad_00[0x14];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    uint8_t pad_20[0x10];
    RegistrationEntry* pTable;
};

// GameScript::Internal::RadiationDamageRegistrationList::HandleEvent  // src: PDB 1.10.155
void Internal_RadiationDamageRegistrationList_HandleEvent(RadiationDamageRegistrationList* aList, BSScriptObject* aVM,
                   const TESObjectREFR* aTarget, bool abIngested)
{
    TagScope tagScope(18);

    RegistrationCallback callback;
    callback.pAbIngested = &abIngested;
    callback.apRegisteredObj = aVM;
    callback.aTarget = aTarget;

    RegistrationEntry* cursor = nullptr;

    RegistrationEntry* pTable = aList->pTable;
    RegistrationEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        cursor = pTable;
        scanEnd = pTable + aList->uiSize;
        while (IsEmptySlot(cursor, scanEnd))
            ++cursor;
    }

    RegistrationEntry* cursorEnd = nullptr;
    if (aList->pTable != nullptr)
        cursorEnd = aList->pTable + aList->uiSize;
    else
        cursorEnd = nullptr;

    int visitResult = 1;
    while (cursor != cursorEnd)
    {
        if (visitResult != 1)
            break;
        visitResult = lambda_3667a701_op_call(&callback, cursor);
        do
        {
            ++cursor;
        } while (cursor < scanEnd && cursor->pNext == nullptr);
    }

    RegistrationEntry* entry = aList->pTable;
    if (entry != nullptr)
    {
        for (unsigned int i = aList->uiSize; i != 0; ++entry)
        {
            --i;
            if (entry->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_4(&entry->pObject, &entry->pObject);
                BSScriptObject* pObject = entry->pObject;
                entry->pNext = nullptr;
                if (pObject != nullptr && BSScript_Object_DecRef(pObject) == 0)
                {
                    BSScript_Object_dtor(pObject);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, pObject, 0);
                }
            }
        }
    }
    else
    {
        aList->uiSize = 0;
    }

    unsigned int uiSize = aList->uiSize;
    aList->uiFree = uiSize;
    aList->uiLastFree = uiSize;
    etMemContextS = tagScope.saved;
}
}   // namespace f4m_1412efd70

// @f4 0x1412efee0
// GameScript::Internal::RadiationDamageRegistrationList::Save   bgsgamescriptcombateventhandler.cpp:1399
namespace f4m_1412efef0 {
extern "C" int BSStorage_PrepareStreamBuffer(void* self, int a);
extern "C" void BSTScatterTableBase_ForEachImpl_8(void* self, void** a);

struct Cls_1412efef0 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Arg_1412efef0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18;
};

struct Local_1412efef0 {
    void* unk00;
    void* unk08;
};

extern "C" bool Internal_RadiationDamageRegistrationList_Save(Cls_1412efef0* self, void* a2, void* a3, Arg_1412efef0* a4)
{
    uint32_t* pbase = &self->unk10;
    uint32_t diff = self->unk14 - pbase[2];
    Local_1412efef0 local;
    local.unk00 = a4;
    local.unk08 = a2;
    int result;
    if (a4->unk18 != 0 && a4->unk10 != nullptr) {
        result = BSStorage_PrepareStreamBuffer(a4, 4);
        if (result == 0) {
            void* p = a4->unk10;
            *reinterpret_cast<uint32_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10)) = diff;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10) =
                reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10)) + 4;
        }
    } else {
        void** vtbl = *reinterpret_cast<void***>(a4);
        result = reinterpret_cast<int(*)(Arg_1412efef0*, int, uint32_t*)>(vtbl[5])(a4, 4, &diff);
    }
    bool ok = (result == 0);
    if (ok) {
        void* p = &local;
        BSTScatterTableBase_ForEachImpl_8(pbase, &p);
    }
    return ok;
}
}   // namespace f4m_1412efef0

// @f4 0x1412eff90
// GameScript::Internal::RadiationDamageRegistrationList::Load   bgsgamescriptcombateventhandler.cpp:1422
namespace f4m_1412effa0 {
namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

class BSStorage;
class BSTSmartPointerIntrusiveRefCount;
class BSTScatterTableDefaultHashPolicy;
template <class T, class Counter> class BSTSmartPointer;
template <class Element, class HashPolicy> class BSTSet {};

class __declspec(align(8)) BSIntrusiveRefCounted {
public:
    int32_t refCount;
};

namespace GameScript {
namespace Internal {

class RadiationDamageRegistrationList {
public:
    BSIntrusiveRefCounted refCounted;
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy>
        RegistrationSet;

    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&,
              const BSStorage& aStorage, bool& arDataValid);
};

}  // namespace Internal
}  // namespace GameScript

struct RegistrationLoadClosure {
    RegistrationLoadClosure(const BSStorage* aStorage, const BSScript::IVMSaveLoadInterface* aSaveLoadInterface)
        : storage(aStorage), saveLoadInterface(aSaveLoadInterface) {}

    const BSStorage* storage;
    const BSScript::IVMSaveLoadInterface* saveLoadInterface;
};

extern __declspec(thread) int etMemContextS;

bool GameScript_LoadSet(BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                          BSTScatterTableDefaultHashPolicy>* set,
                   const RegistrationLoadClosure& closure, const BSStorage& storage, bool& dataValid);

// src: PC_PDB_2019 0x1412effa0
bool GameScript::Internal::RadiationDamageRegistrationList::Load(
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&,
    const BSStorage& aStorage, bool& arDataValid) {
    int previousState = etMemContextS;
    etMemContextS = 0x12;
    bool loaded = GameScript_LoadSet(&RegistrationSet, RegistrationLoadClosure(&aStorage, &aSaveLoadInterface), aStorage,
                                arDataValid);
    etMemContextS = previousState;
    return loaded;
}
}   // namespace f4m_1412effa0

// @f4 0x1412f0000
// GameScript::Internal::RadiationDamageRegistrationList::DumpEventInformationToLog   bgsgamescriptcombateventhandler.cpp:1455
namespace f4m_1412f0010 {
// Applies the arguments.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_9(void* a1, void* a2);

// The argument block.  src: reasoned name
struct Args
{
    void* m_p0;
    void* m_p1;
    void* m_p2;
    void* m_p3;
    void* m_p4;
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x10];
};

// Applies the six arguments.
// src: reasoned name
void Internal_RadiationDamageRegistrationList_DumpEventInformationToLog(Self* self, void* a2, void* a3, void* a4, void* a5, void* a6)
{
    Args args;
    args.m_p0 = a2;
    args.m_p1 = a3;
    args.m_p2 = a4;
    args.m_p3 = a5;
    args.m_p4 = a6;

    Args* p = &args;
    BSTScatterTableBase_ForEachImpl_9((char*)self + 0x10, &p);
}
}   // namespace f4m_1412f0010

// @f4 0x1412f01b0
// <lambda_39ffcfa6da85b565c1035d777af94bf4>::operator()   bgsgamescriptcombateventhandler.cpp:1377
namespace f4m_1412f01c0 {
// src: PC_PDB_2019 0x1412f01c0
// <lambda_39ffcfa6da85b565c1035d777af94bf4>::operator()
// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

class TESObjectREFR;
class BSScrapArrayAllocator;

namespace BSScript {
class Variable;
class TypeInfo;
}

struct LambdaContext {
    TESObjectREFR* ref;
    void* type;
    bool* flag;
};

template <class T, class A>
struct BSTArray {
    uint64_t reserved;
    T* data;
    bool SetSize(unsigned int count);
    T& operator[](unsigned int i) { return data[i]; }
};

bool lambda_39ffcfa6_op_call(LambdaContext* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs);

extern "C" void BSScript_Internal_CreateVarFromValue(BSScript::Variable* result, TESObjectREFR* ref, void* type);
extern "C" __declspec(thread) int etMemContextS;

namespace BSScript {

class TypeInfo {
public:
    enum RawType { Bool = 5 };
    RawType GetRawType() const;
    union {
        uint64_t bits;
        struct { uint32_t rawType; uint32_t padding; };
    };
};

class Variable {
public:
    void Swap(Variable& other) {
        TypeInfo t = type;
        type = other.type;
        other.type = t;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
private:
    void Cleanup();
    friend bool f4m_1412f01c0::lambda_39ffcfa6_op_call(LambdaContext*, BSTArray<Variable, BSScrapArrayAllocator>*);
    TypeInfo type;
    uint64_t value;
};

} // namespace BSScript

// src: PC_PDB_2019 0x1412f01c0
bool lambda_39ffcfa6_op_call(LambdaContext* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    struct SavedValue { int value; };
    SavedValue saved = { etMemContextS };
    etMemContextS = 18;
    struct ArgsHolder { BSTArray<BSScript::Variable, BSScrapArrayAllocator>* ptr; };
    ArgsHolder args = { arArgs };
    args.ptr->SetSize(2);

    BSScript::Variable v;
    BSScript_Internal_CreateVarFromValue(&v, self->ref, self->type);
    v.Swap((*args.ptr)[0]);
    v.Cleanup();
    const bool flag = *self->flag;

    const uint64_t zero = 0;
    BSScript::TypeInfo boolType;
    boolType.bits = zero;
    boolType.rawType = BSScript::TypeInfo::Bool;
    v.value = zero;
    v.type = boolType;
    if (v.type.GetRawType() == BSScript::TypeInfo::Bool)
        v.value = flag ? 1 : 0;
    v.Swap((*args.ptr)[1]);
    v.Cleanup();

    etMemContextS = saved.value;
    return true;
}
}   // namespace f4m_1412f01c0

// @f4 0x1412f02f0
// <lambda_60f920ac204a715cf4ab02b5f252b4df>::operator()   bgsgamescriptcombateventhandler.cpp:1401
namespace f4m_1412f0300 {
struct StreamBuffer_1412f0300
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint64_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual int Write(uint64_t size, const void* data);     // slot 5
    uint32_t BSStorage_PrepareStreamBuffer(uint64_t size);

    bool Put(uint64_t& value)
    {
        int error;
        if (buffered && buffer)
        {
            error = BSStorage_PrepareStreamBuffer(8);
            if (!error)
            {
                StreamBuffer_1412f0300* b = buffer;
                *b->cursor = value;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(8, &value);
        }
        return error == 0;
    }

    uint64_t pad08;
    StreamBuffer_1412f0300* buffer;     // 0x10
    bool buffered;                      // 0x18
};

class Source_1412f0300
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual uint64_t Convert(void* object);     // slot 8
};

struct Writer_1412f0300
{
    BSStorage* stream;          // 0x00
    Source_1412f0300* source;   // 0x08

    int lambda_60f920ac_op_call(void** object);
};

int Writer_1412f0300::lambda_60f920ac_op_call(void** object)
{
    uint64_t value = source->Convert(*object);
    return stream->Put(value);
}
}   // namespace f4m_1412f0300

// @f4 0x1412f03a0
// <lambda_85f690120bcf412594acfc61ca4dd640>::operator()   bgsgamescriptcombateventhandler.cpp:1425
namespace f4m_1412f03b0 {
// src: PC_PDB_2019 0x1412f03b0

struct Provider1412f03b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator1412f03b0 {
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
    virtual bool check(void* captured, void* arg);
};

struct Context1412f03b0 {
    Provider1412f03b0* provider;
    Validator1412f03b0* validator;
};

struct ErrorCapture1412f03b0 {
    void* vtable;
    void** capturedPtr;
};

struct Message1412f03b0 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString1412f03b0 {
    void* data;
};

struct ErrorHandler1412f03b0 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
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
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture1412f03b0* capture, uint32_t flags);
    long refCount;
};

struct Global1412f03b0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler1412f03b0* handler;
};

extern Global1412f03b0* DAT_1458d3308;
extern "C" char DAT_142d8ebc0[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture1412f03b0* capture);
void BSFixedString_ctor(ErrorString1412f03b0* message);
void BSFixedString_dtor(ErrorString1412f03b0* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture1412f03b0* capture);

bool lambda_85f69012_op_call(Context1412f03b0* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler1412f03b0* handler = 0;
        ErrorHandler1412f03b0* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message1412f03b0 msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture1412f03b0*)&msg.m_vtable);
        msg.m_vtable = DAT_142d8ebc0;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString1412f03b0*)&msg.m_msg);

        handler->report((ErrorCapture1412f03b0*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString1412f03b0*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture1412f03b0*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_1412f03b0

// @f4 0x1412f04d0
// <lambda_5f801f6d325daef8830fe3a0b0f34d4f>::operator()   bgsgamescriptcombateventhandler.cpp:1436
namespace f4m_1412f04e0 {
extern "C" {
    extern const char DAT_142d8e9e0[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF_2(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_1412f04e0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_1412f04e0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_1412f04e0(void*** a, void* dst) {
    _FmtBuf_1412f04e0 b;
    BSStringT_SPrintF_2(&b, DAT_142d8e9e0, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_1412f04e0

// @f4 0x1412f0560
// <lambda_469a907070bb5de8baa1df19d2bc752d>::operator()   bgsgamescriptcombateventhandler.cpp:1457
namespace f4m_1412f0570 {
uint64_t BSScript_Object_GetHandle(uint64_t);
uint64_t BSFixedString_QLength(uint64_t);
uint64_t GameScript_OutputEventRegistrationToLog(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSScript_IsTypeOrParentType(uint64_t, uint64_t);

extern unsigned char DAT_142d8ea38[];

uint32_t lambda_469a9070_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t callResult1 = BSScript_Object_GetHandle(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (callResult1 != value3) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult2 = BSFixedString_QLength(value4);
    if (static_cast<uint32_t>(callResult2) == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult3 = GameScript_OutputEventRegistrationToLog(value8, reinterpret_cast<uintptr_t>(DAT_142d8ea38), value7, arg2, value6);
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult3 = BSScript_IsTypeOrParentType(value7, value6);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return 1;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    GameScript_OutputEventRegistrationToLog(value11, reinterpret_cast<uintptr_t>(DAT_142d8ea38), value10, arg2, value9);
    return 1;
}
}   // namespace f4m_1412f0570

// @f4 0x1412f06e0
// <lambda_83aafc939ae9e893c9e93de736a9c81d>::operator()   bgsgamescriptcombateventhandler.cpp:1605
namespace f4m_1412f06f0 {
struct Args {
    void* fn;
    uint64_t* a1;
    uint64_t* a2;
    uint64_t* a3;
    uint32_t* a4;
    uint32_t* a5;
    uint32_t* a6;
    uint32_t* a7;
    uint8_t* a8;
};

struct Target {
};

extern "C" void GameScript_AddToMapAndCall_2(void* target, void* fn, void** args);

static inline void Dispatch(void* target, void* fn, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint8_t a8)
{
    void* ptrs[8];
    ptrs[0] = &a1;
    ptrs[1] = &a2;
    ptrs[2] = &a3;
    ptrs[3] = &a4;
    ptrs[4] = &a5;
    ptrs[5] = &a6;
    ptrs[6] = &a7;
    ptrs[7] = &a8;
    GameScript_AddToMapAndCall_2(target, fn, ptrs);
}

void lambda_83aafc93_op_call(Args* args, void** obj)
{
    Dispatch((uint8_t*)(*obj) + 8, args->fn, *args->a1, *args->a2, *args->a3, *args->a4, *args->a5, *args->a6, *args->a7, *args->a8);
}
}   // namespace f4m_1412f06f0

// @f4 0x1412f0800
// <lambda_4bdb1f7dcab3694cd5af1006044ddcb0>::operator()   bgsgamescriptcombateventhandler.cpp:1631
namespace f4m_1412f0810 {
struct Target_1412f0810 {
    char pad[8];
    void* object;
};

struct Closure_1412f0810 {
    void* target;                     // 0x00
    uint64_t* a0;                   // 0x08
    uint64_t* a1;                   // 0x10
    uint64_t* a2;                   // 0x18
    uint32_t* a3;                   // 0x20
    uint32_t* a4;                   // 0x28
    uint32_t* a5;                   // 0x30
    uint32_t* a6;                   // 0x38
    uint8_t* a7;                    // 0x40
};

void GameScript_GetFromMapCallAndClear_3(void* object, void* context, void** args) throw();

void lambda_4bdb1f7d_op_call(Closure_1412f0810* closure, Target_1412f0810** self)
{
    uint8_t v7 = *closure->a7;
    uint32_t v6 = *closure->a6;
    uint32_t v5 = *closure->a5;
    uint32_t v4 = *closure->a4;
    uint32_t v3 = *closure->a3;
    uint64_t v2 = *closure->a2;
    uint64_t v1 = *closure->a1;
    uint64_t v0 = *closure->a0;
    void* args[8] = { &v0, &v1, &v2, &v3, &v4, &v5, &v6, &v7 };
    GameScript_GetFromMapCallAndClear_3(&(*self)->object, closure->target, args);
}
}   // namespace f4m_1412f0810

// @f4 0x1412f08f0
// <lambda_ea9a780731ebd0924d7e9548f5f4b250>::operator()   bgsgamescriptcombateventhandler.cpp:1741
namespace f4m_1412f0900 {
struct Object
{
    void* unknown000;
    void** unknown008;
    void** unknown010;
    uint8_t* unknown018;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void GameScript_AddToMapAndCall_3(uint64_t value, void* objectValue, ArgList* args);

void lambda_ea9a7807_op_call(Object* object, const uint64_t& context)
{
    uint8_t flag = *object->unknown018;
    void* value8;
    void* value10;
    value10 = *object->unknown010;
    value8 = *object->unknown008;
    uint64_t target = context + 8;
    void* base = object->unknown000;
    ArgList args;
    args.unknown000 = &value8;
    args.unknown008 = &value10;
    args.unknown010 = &flag;
    GameScript_AddToMapAndCall_3(target, base, &args);
}
}   // namespace f4m_1412f0900

// @f4 0x1412f0980
// <lambda_72d6bda3dacde3747d0abf0b647580ac>::operator()   bgsgamescriptcombateventhandler.cpp:1761
namespace f4m_1412f0990 {
struct Object
{
    void* unknown000;
    void** unknown008;
    void** unknown010;
    uint8_t* unknown018;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void GameScript_GetFromMapCallAndClear_4(uint64_t value, void* objectValue, ArgList* args);

void lambda_72d6bda3_op_call(Object* object, const uint64_t& context)
{
    uint8_t flag = *object->unknown018;
    void* value8;
    void* value10;
    value10 = *object->unknown010;
    value8 = *object->unknown008;
    uint64_t target = context + 8;
    void* base = object->unknown000;
    ArgList args;
    args.unknown000 = &value8;
    args.unknown008 = &value10;
    args.unknown010 = &flag;
    GameScript_GetFromMapCallAndClear_4(target, base, &args);
}
}   // namespace f4m_1412f0990

// @f4 0x1412f0a30
// <lambda_dea6f23cfcc3712a30805b83caa93cdf>::operator()   bgsgamescriptcombateventhandler.cpp:1865
namespace f4m_1412f0a40 {
// The hash source referenced by the first argument.  src: reasoned name
struct HashSource {
    void* data;  // +0x00
};

// The object holding the hash table.  src: reasoned name
struct HashTableOwner {
    void* table;  // +0x00
};

// The table object itself.  src: reasoned name
struct HashTable {
    char pad00[0x10];
    char base;        // +0x10
    char pad11[0x1F];
    void* buckets;    // +0x30
};

// Computes the hash of the source value.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, void* value, uint32_t seed);

// Looks the hash up in the table.  src: reasoned name
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* buckets, uint32_t hash,
                              void* source, bool* result);

// Looks up the first argument's value in the second argument's table.
// src: reasoned name
void lambda_dea6f23c_op_call(void** sourceRef, void** tableRef)
{
    HashSource* source = static_cast<HashSource*>(*sourceRef);
    HashTable* table = static_cast<HashTable*>(*tableRef);

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, source->data, 0);

    bool result;
    BSTScatterTableKernel_ConditionalRemoveAt(&table->base, table->buckets, hash, source, &result);
}
}   // namespace f4m_1412f0a40

// @f4 0x1412f0ae0
// <lambda_7afa60fa4da988fe1a0e7577cf1a647a>::operator()   bgsgamescriptcombateventhandler.cpp:1945
namespace f4m_1412f0af0 {
extern __declspec(thread) uint32_t etMemContextS;

struct Context1412f0af0 {
    uint8_t unk00[0x20];
    void* owner;  // 20
};

void* TESHitEvent_GetMaterial(void* source) throw();

struct Target1412f0af0 {
    uint8_t unk00[0x10];
    struct Queue {
        void BSTScatterTableBase_ConditionalRemoveImpl(const void* job) throw();

        // Queues a job given as a callable.
        template <class Fn> void Push(const Fn& job) { BSTScatterTableBase_ConditionalRemoveImpl(&job); }
    } queue;  // 10
};

// The values this callback was given: the context, a pointer passed on as is, then values by address.
struct Callback1412f0af0 {
    Context1412f0af0* context;   // 00
    void* extra;                 // 08
    uint64_t* first;             // 10
    uint64_t* second;            // 18
    uint64_t* third;             // 20
    uint8_t* flagA;              // 28
    uint8_t* flagB;              // 30
    uint8_t* flagC;              // 38
    uint8_t* flagD;              // 40
    void* source;                // 48

    void lambda_7afa60fa_op_call(Target1412f0af0*& target);
};

// Copies the captured values and queues a job holding them (copies by address, the rest by value) on the target,
// with the thread's allocation context set to 0x12 meanwhile.
void Callback1412f0af0::lambda_7afa60fa_op_call(Target1412f0af0*& target)
{
    void* owner = context->owner;
    Target1412f0af0* destination = target;
    void* result = TESHitEvent_GetMaterial(source);
    uint8_t d = *flagD;
    uint8_t c = *flagC;
    uint8_t b = *flagB;
    uint8_t a = *flagA;
    uint64_t t = *third;
    uint64_t s = *second;
    uint64_t f = *first;
    void* forwarded = extra;
    uint32_t previous = etMemContextS;
    etMemContextS = 0x12;
    destination->queue.Push([&f, &s, &t, &a, &b, &c, &d, owner, forwarded, result]() {
        // The job's work runs in its own function; this body only names the captures.
        (void)f, (void)s, (void)t, (void)a, (void)b, (void)c, (void)d, (void)owner, (void)forwarded, (void)result;
    });
    etMemContextS = previous;
}
}   // namespace f4m_1412f0af0

// @f4 0x1412f0c10
// <lambda_6ceeec5bb504410218d413efc75d68ec>::operator()   bgsgamescriptcombateventhandler.cpp:1986
namespace f4m_1412f0c20 {
struct CombatOwner { void* head[4]; void* field20; };
struct EffectList { void* header[2]; char items[1]; };

struct EffectClosure {
    void* first;
    void** third;
    void* ownerField;
    void* second;
    EffectClosure(void* a, void** b, void* c, void* d) : first(a), third(b), ownerField(c), second(d) {}
};

void BSTScatterTableBase_ConditionalRemoveImpl_3(void* items, const EffectClosure& fn);

// src: PC_PDB_2019 0x1412f0c20
struct CombatLambda {
    CombatOwner* owner;
    void* second;
    void* first;
    void** third;
    void operator()(EffectList** apEffectList) const;
};

void CombatLambda::operator()(EffectList** apEffectList) const
{
    EffectList* list = *apEffectList;
    void* ownerField = owner->field20;
    void* thirdValue = *third;
    void* secondCopy = second;
    void* firstCopy = first;
    const uint32_t previousContext = etMemContextS;
    etMemContextS = 0x12;
    const EffectClosure inner(firstCopy, &thirdValue, ownerField, secondCopy);
    BSTScatterTableBase_ConditionalRemoveImpl_3(list->items, inner);
    etMemContextS = previousContext;
}
}   // namespace f4m_1412f0c20

// @f4 0x1412f0d30
// <lambda_5894798851f4b1104f739189ff021882>::operator()   bgsgamescriptcombateventhandler.cpp:2104
namespace f4m_1412f0d40 {
// A string backed by a fixed 0x400-byte buffer.  src: reasoned name
struct FixedString
{
    char m_buffer[0x400];   // +0x000
    const char* m_pData;    // +0x400
    uint16_t m_uiSize;      // +0x408
    uint16_t m_uiCapacity;  // +0x40a
};

// The object whose name is formatted into the text.  src: reasoned name
struct NamedObject
{
    const char* m_pName;  // +0x00
};

extern "C" void BSStringT_SPrintF_2(FixedString* apString, const char* apFormat, ...);
extern "C" BSFixedString* BSFixedString_op_shift_left(BSFixedString* apDest, const char* apString);
extern "C" char DAT_142c4bb83[];

// Formats "<name>Combat Events:" into the fixed buffer and assigns it to the
// destination string.  src: reasoned name
BSFixedString* GetCombatEvents(NamedObject* self, BSFixedString* apDest)
{
    FixedString text;
    text.m_pData = 0;
    text.m_uiSize = 0;
    text.m_uiCapacity = 0;

    BSStringT_SPrintF_2(&text, "%sCombat Events:", self->m_pName);

    const char* pText = text.m_pData;
    if (!pText)
        pText = DAT_142c4bb83;

    return BSFixedString_op_shift_left(apDest, pText);
}
}   // namespace f4m_1412f0d40

// @f4 0x1412f0dc0
// <lambda_3647a27c96d01c7c9c252f014831fc75>::operator()   bgsgamescriptcombateventhandler.cpp:2113
namespace f4m_1412f0dd0 {
void BSTScatterTableBase_ForEachImpl_5(char*, void*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_3647a27c_op_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
        char* f20;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f8 = arg1;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : DAT_142c4bb83;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f10 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f18 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f20 = value7;
        BSTScatterTableBase_ForEachImpl_5((value1 + 0x10), &out1, value3, value1);
    }
    return 1;
}
}   // namespace f4m_1412f0dd0

// @f4 0x1412f0e60
// <lambda_4c76fae22115760291ee46d7a9f0fe67>::operator()   bgsgamescriptcombateventhandler.cpp:2125
namespace f4m_1412f0e70 {
void BSTScatterTableBase_ForEachImpl_7(char*, void*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_4c76fae2_op_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
        char* f20;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f8 = arg1;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : DAT_142c4bb83;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f10 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f18 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f20 = value7;
        BSTScatterTableBase_ForEachImpl_7((value1 + 0x10), &out1, value3, value1);
    }
    return 1;
}
}   // namespace f4m_1412f0e70

// @f4 0x1412f0f00
// <lambda_37f4ed17bf836f85ad8dde0d95285878>::operator()   bgsgamescriptcombateventhandler.cpp:2137
namespace f4m_1412f0f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142c4bb83[];
void BSTScatterTableBase_ForEachImpl_9(void*, void*, void*, void*);

int lambda_37f4ed17_op_call(Object2* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    void* tmp2;
    if (apArg3->m0 != 0)
    {
        Object4* value = apArg3->m0;
        Object3* value2 = apArg1->m0;
        tmp.m8 = apArg2;
        void* value3 = value2->m40;
        tmp.m0 = (value2->m40 != 0 ? (void*)(value2->m40) : (void*)(DAT_142c4bb83));
        tmp.m10 = apArg1->m8;
        tmp.m18 = apArg1->m10;
        tmp.m20 = apArg1->m18;
        tmp2 = &tmp;
        BSTScatterTableBase_ForEachImpl_9(&value->m10, &tmp2, value3, value);
    }
    return 1;
}
}   // namespace f4m_1412f0f10

// @f4 0x1412f0f80
// <lambda_3da14e3626562c3748ec6f7996ad2ebc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412f0f90 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3da14e36_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412f0f90

// @f4 0x1412f1000
// <lambda_8673ede6cff7838b2b7aa00f320930a1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412f1010 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8673ede6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412f1010

// @f4 0x1412f1080
// <lambda_e0c003c76c4407010521a8a560212dd5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412f1090 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e0c003c7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412f1090

// @f4 0x1412f10f0
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_1412f1100 {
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
}   // namespace f4m_1412f1100

// @f4 0x1412f19d0
// <lambda_5778f0f9c5536ad6204047690478e53f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412f19e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5778f0f9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412f19e0

// @f4 0x1412f19f0
// <lambda_5778f0f9c5536ad6204047690478e53f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412f1a00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_5778f0f9(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412f1a00

// @f4 0x1412f1a20
// <lambda_c9fd2939ae2795e9ae2687b1d8128b17>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412f1a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9fd2939_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412f1a30

// @f4 0x1412f1a70
// <lambda_c9fd2939ae2795e9ae2687b1d8128b17>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412f1a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9fd2939(ManagedObject* const& object)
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
}   // namespace f4m_1412f1a80

// @f4 0x1412f1af0
// <lambda_ed4239cebd933b134ec2441e3978291c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412f1b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed4239ce_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412f1b00

// @f4 0x1412f1b40
// <lambda_ed4239cebd933b134ec2441e3978291c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412f1b50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed4239ce(ManagedObject* const& object)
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
}   // namespace f4m_1412f1b50

// @f4 0x1412f1bd0
// <lambda_3cfc46386de389fdf2d3d359919f9a4d>::operator()   bgsgamescriptutils.h:178
namespace f4m_1412f1be0 {
struct Source_1412f1be0;

bool lambda_d3ac9203_op_call(Source_1412f1be0* source, void** value) throw();
bool GameScript_HitFilterSet_Save(void* target, void* a, void* b, void* c) throw();
bool GameScript_HitFilterSet_SaveEmpty(void* c) throw();

// Closure body: captures the success flag and the values it serializes.
struct Closure_1412f1be0
{
    int operator()(void** value, void** target);
    int lambda_3cfc4638_op_call(void** value, void** target);

    char* ok;                    // 0x00
    Source_1412f1be0* source;   // 0x08
    void* capture10;            // 0x10
    void* capture18;            // 0x18
    void* capture20;            // 0x20
};

int Closure_1412f1be0::lambda_3cfc4638_op_call(void** value, void** target)
{
    *ok = (*ok && lambda_d3ac9203_op_call(source, value)) ? 1 : 0;
    void* object = *target;
    if (object)
        *ok = (*ok && GameScript_HitFilterSet_Save(object, capture10, capture18, capture20)) ? 1 : 0;
    else
        *ok = (*ok && GameScript_HitFilterSet_SaveEmpty(capture20)) ? 1 : 0;
    return *ok != 0;
}
}   // namespace f4m_1412f1be0

// @f4 0x1412f1c90
// <lambda_9be39663e6dd887b80267ba0fe2d5499>::operator()   bgsgamescriptutils.h:422
namespace f4m_1412f1ca0 {
void GameScript_HitFilterSet_ForceReleaseObject(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_9be39663_op_call(char* arg0, char* arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<uint8_t*>(arg3) = 0;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        GameScript_HitFilterSet_ForceReleaseObject(value1, value2);
        char* value4 = *reinterpret_cast<char**>(arg2);
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value4 + 0x18));
        bool value6 = value5 == 0;
        *reinterpret_cast<uint8_t*>(arg3) = value6;
    }
    return 1;
}
}   // namespace f4m_1412f1ca0

// @f4 0x1412f1d80
// <lambda_1d3288ab9bc7be5dd4f7c2cdd7828d9f>::operator()   bgsgamescriptutils.h:178
namespace f4m_1412f1d90 {
bool lambda_a93e9d24_op_call(void* a);
bool GameScript_MagicEffectApplyFilterSet_Save(void* a, void* b, void* c, void* d);
bool GameScript_MagicEffectApplyFilterSet_SaveEmpty(void* a);

struct ValidationVisitor
{
    uint8_t* result;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

uint32_t lambda_1d3288ab_op_call(ValidationVisitor* visitor, void* unused, void** item)
{
    *visitor->result = (*visitor->result != 0 && lambda_a93e9d24_op_call(visitor->unk08)) ? 1 : 0;
    if (*item) {
        *visitor->result = (*visitor->result != 0 && GameScript_MagicEffectApplyFilterSet_Save(*item, visitor->unk10, visitor->unk18, visitor->unk20)) ? 1 : 0;
    } else {
        *visitor->result = (*visitor->result != 0 && GameScript_MagicEffectApplyFilterSet_SaveEmpty(visitor->unk20)) ? 1 : 0;
    }
    return *visitor->result != 0;
}
}   // namespace f4m_1412f1d90

// @f4 0x1412f1e40
// <lambda_75e24f644353b2481c75a739312c1699>::operator()   bgsgamescriptutils.h:422
namespace f4m_1412f1e50 {
void GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_75e24f64_op_call(char* arg0, char* arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<uint8_t*>(arg3) = 0;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(value1, value2);
        char* value4 = *reinterpret_cast<char**>(arg2);
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value4 + 0x18));
        bool value6 = value5 == 0;
        *reinterpret_cast<uint8_t*>(arg3) = value6;
    }
    return 1;
}
}   // namespace f4m_1412f1e50

// @f4 0x1412f1f30
// <lambda_afa2e97053b4a3b8869ee8086519c9d1>::operator()   bgsgamescriptutils.h:178
namespace f4m_1412f1f40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0;
    Object4* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    Object5* m0;
    void* m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

unsigned char GameScript_SaveMap(void*, void*, void*, void*, void*, void*);
unsigned char GameScript_SaveEmptyMap(void*);

unsigned int lambda_afa2e970_op_call(Object* apArg1, Object3* apArg2, Object6* apArg3)
{
    StackObj30 tmp;
    __int64 tmp2;
    int value;
    int value6;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    int value7;
    if (apArg1->m0->m0 != 0)
    {
        if ((apArg1->m8->m0->vf2(apArg1->m8->m8, apArg2->m0)) != 0)
        {
            value = 0 + 1;
            goto L_47;
        }
    }
    value = 0;
    L_47: ;
    value2 = apArg1->m0;
    apArg1->m0->m0 = value;
    if (apArg3->m0 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            value3 = &apArg3->m0->m8;
            value4 = apArg1->m10;
            value5 = apArg1->m18;
            tmp.m0 = apArg1->m20;
            tmp.m8 = value4;
            if ((GameScript_SaveMap(value3, &tmp2, &tmp, value4, value5, apArg1->m20)) != 0)
            {
                value6 = 0 + 1;
                goto L_95;
            }
        }
        value6 = 0;
        L_95: ;
        apArg1->m0->m0 = value6;
    }
    else
    {
        value7 = 0 + 1;
        if (apArg1->m0->m0 == 0 || GameScript_SaveEmptyMap(apArg1->m20) == 0)
        {
            value7 = 0;
        }
        apArg1->m0->m0 = value7;
    }
    return (apArg1->m0->m0 != 0);
}
}   // namespace f4m_1412f1f40

// @f4 0x1412f2040
// <lambda_8f48773a360e6f58f280288c18a1620c>::operator()   bgsgamescriptutils.h:178
namespace f4m_1412f2050 {
struct SaveStream;
struct SaveTable { void* storage; };
struct Form;
struct SaveContext;
struct SavePolicy;

struct SaveCallback
{
    virtual void Start();
    virtual void Finish();
    virtual bool Visit(void* context, Form* form);
};

struct BoundSaveCallback
{
    SaveCallback* callback;
    void* context;
};

struct SaveRecord
{
    void* owner;
    SaveTable table;
};

struct EntryWriter
{
    SaveStream* stream;
    SaveContext* context;

    EntryWriter(SaveStream* output, SaveContext* save)
        : stream(output), context(save) {}
};

struct EntryTag {};

struct SaveVisitor
{
    uint8_t* success;
    BoundSaveCallback* callback;
    SaveContext* context;
    SavePolicy* policy;
    SaveStream* stream;
};

bool GameScript_SaveMap_2(SaveTable* table, const EntryTag& tag, const EntryWriter& writer,
                   SaveContext* context, SavePolicy* policy, SaveStream* stream);
bool GameScript_SaveEmptyMap(SaveStream* stream);

inline bool WriteTable(SaveTable* table, SaveContext* context, SavePolicy* policy, SaveStream* stream)
{
    EntryTag tag;
    return GameScript_SaveMap_2(table, tag, EntryWriter(stream, context), context, policy, stream);
}

uint32_t lambda_8f48773a_op_call(SaveVisitor* visitor, Form* const& form, SaveRecord* const& record)
{
    *visitor->success = *visitor->success && visitor->callback->callback->Visit(visitor->callback->context, form) ? 1 : 0;
    if (record)
    {
        *visitor->success = *visitor->success && WriteTable(&record->table, visitor->context, visitor->policy, visitor->stream) ? 1 : 0;
    }
    else
    {
        *visitor->success = *visitor->success && GameScript_SaveEmptyMap(visitor->stream) ? 1 : 0;
    }
    return *visitor->success ? 1 : 0;
}
}   // namespace f4m_1412f2050

// @f4 0x1412f2150
// <lambda_1de7aca9ae3e0e2e8f9237e6303834ad>::operator()   bgsgamescriptutils.h:178
namespace f4m_1412f2160 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object6
{
    void* m0; // +0x0
};

unsigned char Internal_RadiationDamageRegistrationList_Save(void*, void*, void*, void*);
unsigned char GameScript_SaveEmptySet(void*);

unsigned int lambda_1de7aca9_op_call(Object* apArg1, Object3* apArg2, Object6* apArg3)
{
    int value;
    void* value2;
    int value3;
    int value4;
    if (apArg1->m0->m0 != 0)
    {
        if ((apArg1->m8->m0->vf2(apArg1->m8->m8, apArg2->m0)) != 0)
        {
            value = 0 + 1;
            goto L_47;
        }
    }
    value = 0;
    L_47: ;
    value2 = apArg1->m0;
    apArg1->m0->m0 = value;
    if (apArg3->m0 != 0)
    {
        value3 = 0 + 1;
        if (apArg1->m0->m0 == 0 || (Internal_RadiationDamageRegistrationList_Save(apArg3->m0, apArg1->m10, apArg1->m18, apArg1->m20)) == 0)
        {
            value3 = 0;
        }
        apArg1->m0->m0 = value3;
    }
    else
    {
        value4 = 0 + 1;
        if (apArg1->m0->m0 == 0 || GameScript_SaveEmptySet(apArg1->m20) == 0)
        {
            value4 = 0;
        }
        apArg1->m0->m0 = value4;
    }
    return (apArg1->m0->m0 != 0);
}
}   // namespace f4m_1412f2160

// @f4 0x1412f2220
// <lambda_8c1363612e9b951ff593d6be6e6fb8ad>::operator()   bgsgamescriptcombateventhandler.cpp:233
namespace f4m_1412f2230 {
struct TableKey
{
    uint64_t value;
};

struct TableEntry;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t value, uint32_t seed);

inline uint32_t HashKey(uint64_t value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, value, 0);
    return hash;
}

struct ScatterTable;
bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable* table, TableEntry* entries, uint32_t hash, const TableKey* key, uint8_t* scratch);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;

    bool Remove(const TableKey* key)
    {
        uint8_t scratch;
        return BSTScatterTableKernel_ConditionalRemoveAt_2(this, entries, HashKey(key->value), key, &scratch);
    }

    uint32_t GetCount() const { return capacity - freeCount; }
    bool IsEmpty() const { return GetCount() == 0; }
};

struct TableOwner
{
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

// Removes the key from the owner's table (if there is one) and reports whether the table is now empty.
uint32_t lambda_8c136361_op_call(TableKey** key, void* unused, TableOwner** owner, bool* isEmpty)
{
    *isEmpty = true;
    if (*owner) {
        (*owner)->table.Remove(*key);
        *isEmpty = (*owner)->table.IsEmpty();
    }
    return 1;
}
}   // namespace f4m_1412f2230

// @f4 0x1412f22b0
// <lambda_b609bfa194b4298a9417f1c817355a99>::operator()   bgsgamescriptcombateventhandler.cpp:233
namespace f4m_1412f22c0 {
struct TableKey
{
    uint64_t value;
};

struct TableEntry;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t value, uint32_t seed);

inline uint32_t HashKey(uint64_t value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, value, 0);
    return hash;
}

struct ScatterTable;
bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable* table, TableEntry* entries, uint32_t hash, const TableKey* key, uint8_t* scratch);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;

    bool Remove(const TableKey* key)
    {
        uint8_t scratch;
        return BSTScatterTableKernel_ConditionalRemoveAt_3(this, entries, HashKey(key->value), key, &scratch);
    }

    uint32_t GetCount() const { return capacity - freeCount; }
    bool IsEmpty() const { return GetCount() == 0; }
};

struct TableOwner
{
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

// Removes the key from the owner's table (if there is one) and reports whether the table is now empty.
uint32_t lambda_b609bfa1_op_call(TableKey** key, void* unused, TableOwner** owner, bool* isEmpty)
{
    *isEmpty = true;
    if (*owner) {
        (*owner)->table.Remove(*key);
        *isEmpty = (*owner)->table.IsEmpty();
    }
    return 1;
}
}   // namespace f4m_1412f22c0

// @f4 0x1412f2340
// <lambda_9b64f462a164e8202910a9797363c563>::operator()   bgsgamescriptcombateventhandler.cpp:233
namespace f4m_1412f2350 {
struct RegistryKey
{
    uintptr_t id;
};

struct RegistryEntry
{
    uintptr_t id;
    RegistryEntry* next;
};

struct RegistryTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;
};

struct Registry
{
    void* owner;
    void* lock;
    RegistryTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(RegistryTable* table, RegistryEntry* entries, uint32_t hash,
                  const RegistryKey* key, bool* removed);

uint32_t lambda_9b64f462_op_call(const RegistryKey* const* keyReference, void*, Registry* const* registryReference,
                       bool* empty)
{
    *empty = true;
    Registry* registry = *registryReference;
    if (registry)
    {
        const RegistryKey* key = *keyReference;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->id, 0);
        bool removed;
        BSTScatterTableKernel_ConditionalRemoveAt(&registry->table, registry->table.entries, hash, key, &removed);
        const RegistryTable& table = (*registryReference)->table;
        const uint32_t usedCount = table.capacity - table.freeCount;
        *empty = usedCount == 0;
    }
    return 1;
}
}   // namespace f4m_1412f2350

// @f4 0x1412f23d0
// <lambda_0435c71ec037e846f4af4ce85fdfe8ee>::operator()   bgsgamescriptutils.h:404
namespace f4m_1412f23e0 {
// A set of handles with a count of what is left to find.
struct HandleSet
{
	uint32_t m_unk00;
	uint32_t m_capacity;
	uint32_t m_freeCount;

	void BSTScatterTableBase_ConditionalRemoveImpl_2(void** a_handle);
	uint32_t size() const { return m_capacity - m_freeCount; }
	bool empty() const { return size() == 0; }
};

// The object whose set is worked through.
struct HandleOwner
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	HandleSet m_set;
};

// The search: the handle looked for.
struct HandleSearch
{
	void* m_handle;

	uint32_t lambda_0435c71e_op_call(void* a_handle, HandleOwner** a_owner, bool* a_done);
};

// Marks the search done when the handle is the one looked for; otherwise removes the handle looked for from the
// owner's set and is done when the set's two counts meet. Always goes on (1).
uint32_t HandleSearch::lambda_0435c71e_op_call(void* a_handle, HandleOwner** a_owner, bool* a_done)
{
	*a_done = a_handle == m_handle;
	if (!*a_done && *a_owner)
	{
		void* handle = m_handle;
		(*a_owner)->m_set.BSTScatterTableBase_ConditionalRemoveImpl_2(&handle);
		*a_done = (*a_owner)->m_set.empty();
	}
	return 1;
}
}   // namespace f4m_1412f23e0

// @f4 0x1412f2450
// <lambda_f8aa3e0c49fb8f215861f6e5fdd7fb68>::operator()   bgsgamescriptutils.h:404
namespace f4m_1412f2460 {
// A set of handles with a count of what is left to find.
struct HandleSet
{
	uint32_t m_unk00;
	uint32_t m_capacity;
	uint32_t m_freeCount;

	void BSTScatterTableBase_ConditionalRemoveImpl_2(void** a_handle);
	uint32_t size() const { return m_capacity - m_freeCount; }
	bool empty() const { return size() == 0; }
};

// This search's set: the shared HandleSet with the removal routine it uses here.
struct HandleSet_1412f2460 : HandleSet
{
	void BSTScatterTableBase_ConditionalRemoveImpl_4(void** a_handle);
};

// The object whose set is worked through.
struct HandleOwner_1412f2460
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	HandleSet_1412f2460 m_set;
};

// The search: the handle looked for.
struct HandleSearch_1412f2460
{
	void* m_handle;

	uint32_t lambda_f8aa3e0c_op_call(void* a_handle, HandleOwner_1412f2460** a_owner, bool* a_done);
};

// Marks the search done when the handle is the one looked for; otherwise removes the handle looked for from the
// owner's set and is done when the set's two counts meet. Always goes on (1).
uint32_t HandleSearch_1412f2460::lambda_f8aa3e0c_op_call(void* a_handle, HandleOwner_1412f2460** a_owner, bool* a_done)
{
	*a_done = a_handle == m_handle;
	if (!*a_done && *a_owner)
	{
		void* handle = m_handle;
		(*a_owner)->m_set.BSTScatterTableBase_ConditionalRemoveImpl_4(&handle);
		*a_done = (*a_owner)->m_set.empty();
	}
	return 1;
}
}   // namespace f4m_1412f2460

// @f4 0x1412f24e0
// <lambda_a7731ee06a55f93feffb04055243a4af>::operator()   bgsgamescriptutils.h:441
namespace f4m_1412f24f0 {
extern "C" void BSTScatterTableBase_ForEachImpl_4(void* self, void* key);

extern "C" int lambda_a7731ee0_op_call(void* self, void* unused, void** handle)
{
    void* ptr = *handle;
    if (ptr != nullptr) {
        uint64_t key[2];
        key[0] = *reinterpret_cast<uint64_t*>(self);
        key[1] = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        BSTScatterTableBase_ForEachImpl_4(reinterpret_cast<uint8_t*>(ptr) + 0x10, key);
    }
    return 1;
}
}   // namespace f4m_1412f24f0

// @f4 0x1412f2540
// <lambda_61b0de2b82dc69ace322b5b102a9a3a1>::operator()   bgsgamescriptutils.h:441
namespace f4m_1412f2550 {
extern "C" void BSTScatterTableBase_ForEachImpl_6(void* self, void* key);

extern "C" int lambda_61b0de2b_op_call(void* self, void* unused, void** handle)
{
    void* ptr = *handle;
    if (ptr != nullptr) {
        uint64_t key[2];
        key[0] = *reinterpret_cast<uint64_t*>(self);
        key[1] = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        BSTScatterTableBase_ForEachImpl_6(reinterpret_cast<uint8_t*>(ptr) + 0x10, key);
    }
    return 1;
}
}   // namespace f4m_1412f2550

// @f4 0x1412f2580
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_1412f2590 {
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
}   // namespace f4m_1412f2590

// @f4 0x1412f2650
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_1412f2660 {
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

struct OwnerData_1412f2660 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_1412f2660* data;  // 00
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

struct RegistryEx_1412f2660 : Registry {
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

void BSScript_Internal_BindCObject_2(Owner* owner, void* key, Container* container, RegistryEx_1412f2660* registry)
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
}   // namespace f4m_1412f2660

// @f4 0x1412f2720
// BSScript::Internal::BindCObject<BGSProjectile>   bsscripttypetraitsobject.inl:21
namespace f4m_1412f2730 {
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
void BSScript_Internal_BindCObject_3(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x33, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1412f2730

// @f4 0x1412f27f0
// BSScript::Internal::BindCObject<EffectSetting>   bsscripttypetraitsobject.inl:21
namespace f4m_1412f2800 {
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
void BSScript_Internal_BindCObject_4(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x15, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1412f2800

// @f4 0x1412f2f20
// BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScrip   bstscrapfunction.h:74
namespace f4m_1412f2f30 {
void BSCore_CreateThreadScrapFunction(void* apThis);

void* BSTThreadScrapFunction_ctor(void* apThis)
{
	BSCore_CreateThreadScrapFunction(apThis);
	return apThis;
}
}   // namespace f4m_1412f2f30

// @f4 0x1412f4200
// AddUnique<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1412f4210 {
void BSTArray_Add(void*, void*);
uint32_t Find_f();

void AddUnique_f(void* object, void* object2)
{
    if (Find_f() == -1) {
        BSTArray_Add(object, object2);
    }
}
}   // namespace f4m_1412f4210

// @f4 0x1412f4230
// AddUnique<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1412f4240 {
struct MagicEffectApplyFilter {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;

    bool operator==(const MagicEffectApplyFilter& other) const {
        return unk00 == other.unk00 && unk08 == other.unk08 && unk0C == other.unk0C;
    }
};

class MagicEffectApplyFilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const MagicEffectApplyFilter& operator[](uint32_t index) const {
        return static_cast<const MagicEffectApplyFilter*>(data)[index];
    }

    uint32_t BSTArray_Add_2(const MagicEffectApplyFilter& arValue);
};

inline uint32_t FindFilter(const MagicEffectApplyFilterArray& arArray, const MagicEffectApplyFilter& arValue, uint32_t aiStartIndex = 0) {
    uint32_t found = 0xffffffffu;
    uint32_t count = arArray.size;
    for (uint32_t i = aiStartIndex; i < count && found == 0xffffffffu; ++i) {
        if (arArray[i] == arValue) {
            found = i;
        }
    }
    return found;
}

// src: PC_PDB_2019 0x1412f4240
uint32_t AddUnique_2(MagicEffectApplyFilterArray& arArray, const MagicEffectApplyFilter& arValue) {
    uint32_t found = FindFilter(arArray, arValue);
    if (found == 0xffffffffu) {
        found = arArray.BSTArray_Add_2(arValue);
    }
    return found;
}
}   // namespace f4m_1412f4240

// @f4 0x1412f42b0
// BSCRC32::CRC<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:107
namespace f4m_1412f42c0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1412f42c0

// @f4 0x1412f42d0
// BSCRC32::CRC<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:96
namespace f4m_1412f42e0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1412f42e0

// @f4 0x1412f4d70
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:606
namespace f4m_1412f4d80 {
struct ScatterTableEntry1412f4d80
{
    uint64_t key;
    ScatterTableEntry1412f4d80* next;
};

extern void BSTScatterTableEntry_scalar_deleting_destructor(ScatterTableEntry1412f4d80* entry, int flags);   // entry destructor

struct ScatterTable1412f4d80
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f4d80* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f4d80(ScatterTable1412f4d80* table, ScatterTableEntry1412f4d80* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f4d80* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f4d80* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f4d80* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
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
}   // namespace f4m_1412f4d80

// @f4 0x1412f4e60
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:606
namespace f4m_1412f4e70 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1412f4e70 {
    bool operator==(const ScatterTableKey1412f4e70& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor(ScatterTableKey1412f4e70* key);

struct ScatterTableEntry1412f4e70
{
    ScatterTableKey1412f4e70 key;
    uint64_t value;
    ScatterTableEntry1412f4e70* next;
};

struct ScatterTable1412f4e70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f4e70* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f4e70(ScatterTable1412f4e70* table, ScatterTableEntry1412f4e70* entries, uint32_t hash, const ScatterTableKey1412f4e70* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f4e70* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f4e70* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f4e70* next = entry->next;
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
}   // namespace f4m_1412f4e70

// @f4 0x1412f4f60
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:606
namespace f4m_1412f4f70 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1412f4f70 {
    bool operator==(const ScatterTableKey1412f4f70& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_2(ScatterTableKey1412f4f70* key);

struct ScatterTableEntry1412f4f70
{
    ScatterTableKey1412f4f70 key;
    uint64_t value;
    ScatterTableEntry1412f4f70* next;
};

struct ScatterTable1412f4f70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f4f70* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f4f70(ScatterTable1412f4f70* table, ScatterTableEntry1412f4f70* entries, uint32_t hash, const ScatterTableKey1412f4f70* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f4f70* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f4f70* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f4f70* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_2(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_2(&entry->key);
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
}   // namespace f4m_1412f4f70

// @f4 0x1412f5060
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:606
namespace f4m_1412f5070 {
struct ScatterTableEntry1412f5070
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1412f5070* next;
};

extern void BSTScatterTableEntry_dtor(ScatterTableEntry1412f5070* entry);   // entry destructor

struct ScatterTable1412f5070
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f5070* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f5070(ScatterTable1412f5070* table, ScatterTableEntry1412f5070* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f5070* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f5070* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f5070* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor(entry);
                    } else {
                        BSTScatterTableEntry_dtor(entry);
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
}   // namespace f4m_1412f5070

// @f4 0x1412f5150
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:606
namespace f4m_1412f5160 {
struct ScatterTableEntry1412f5160
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1412f5160* next;
};

extern void BSTScatterTableEntry_dtor_2(ScatterTableEntry1412f5160* entry);   // entry destructor

struct ScatterTable1412f5160
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f5160* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f5160(ScatterTable1412f5160* table, ScatterTableEntry1412f5160* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f5160* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f5160* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f5160* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor_2(entry);
                    } else {
                        BSTScatterTableEntry_dtor_2(entry);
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
}   // namespace f4m_1412f5160

// @f4 0x1412f5240
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:606
namespace f4m_1412f5250 {
struct ScatterTableEntry1412f5250
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1412f5250* next;
};

extern void BSTScatterTableEntry_dtor_3(ScatterTableEntry1412f5250* entry);   // entry destructor

struct ScatterTable1412f5250
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f5250* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f5250(ScatterTable1412f5250* table, ScatterTableEntry1412f5250* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f5250* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f5250* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f5250* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor_3(entry);
                    } else {
                        BSTScatterTableEntry_dtor_3(entry);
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
}   // namespace f4m_1412f5250

// @f4 0x1412f5330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1181
namespace f4m_1412f5340 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void BSTScatterTableBase_ConditionalRemoveImpl_2(HitFilterTable* table, const HitFilterFunctor& functor);
void BSTScatterTableKernel_NoOpFunctor_5(HitFilterEntry* entry, HitFilterValue* value);
void BSTScatterTableBase_KillTable_4(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x1412ffea0
        class HitRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    BSTScatterTableBase_KillTable_4(&filters, BSTScatterTableKernel_NoOpFunctor_5, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
    HitRegistrationListPtr;

struct HitRegistrationEntry
{
    uint64_t key;
    HitRegistrationListPtr value;
    HitRegistrationEntry* next;
};

struct HitRegistrationFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const HitRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::HitRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                BSTScatterTableBase_ConditionalRemoveImpl_2(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f5340
struct HitRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    HitRegistrationEntry* sentinel;
    uint8_t minCapacity;
    HitRegistrationEntry* pTable;

    struct Iterator
    {
        HitRegistrationEntry* current;
        HitRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    HitRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f5340
void HitRegistrationTable::ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    HitRegistrationEntry* tableEnd = initial.end;
    HitRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        HitRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            HitRegistrationEntry* entry = curr.current;
            HitRegistrationEntry* next = entry->next;
            if (next)
            {
                HitRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    HitRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace f4m_1412f5340

// @f4 0x1412f5520
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1181
namespace f4m_1412f5990 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct MagicEffectApplyFilterSet {
  long references;
};
} // namespace GameScript
using GameScript::MagicEffectApplyFilterSet;
struct MagicEffectApplyFilterVisitor;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<MagicEffectApplyFilterSet> Entry;
extern unsigned lambda_33523c03_op_call(const MagicEffectApplyFilterVisitor *,
                              BSScript::Object *const &,
                              MagicEffectApplyFilterSet *const &, bool &);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_op_assign(BSScript::Object **, BSScript::Object *const *);
extern void *GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(MagicEffectApplyFilterSet *, unsigned);
extern void BSTScatterTableDefaultKVStorage_dtor_2(Entry *);
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class MagicEffectFilterTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_3(MagicEffectFilterTable *table,
                   const MagicEffectApplyFilterVisitor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  unsigned result = 1;
  while (curr != end && result == 1) {
    bool bshouldDelete = false;
    result = lambda_33523c03_op_call(&aFunctor, curr->key, curr->value, bshouldDelete);
    if (bshouldDelete) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSTSmartPointer_op_assign(&curr->key, &next->key);
            MagicEffectApplyFilterSet *replacement = next->value;
            MagicEffectApplyFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTScatterTableDefaultKVStorage_dtor_2(removed);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5990

// @f4 0x1412f5730
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1181
namespace f4m_1412f5ba0 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct MagicEffectApplyFilterSet {
  long references;
  char pad[0x14];
  unsigned size;
};
} // namespace GameScript
using GameScript::MagicEffectApplyFilterSet;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<MagicEffectApplyFilterSet> Entry;
extern void GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(MagicEffectApplyFilterSet *, unsigned __int64);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_op_assign(BSScript::Object **, BSScript::Object *const *);
extern void *GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(MagicEffectApplyFilterSet *, unsigned);
extern void BSTScatterTableDefaultKVStorage_dtor_2(Entry *);
struct ForceReleaseFilter {
  unsigned __int64 aObject;
  bool operator()(BSScript::Object *const &, MagicEffectApplyFilterSet *const &aspFilterSet) const {
    if (aspFilterSet) {
      GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(aspFilterSet, aObject);
      return aspFilterSet->size == 0;
    }
    return false;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class MagicEffectFilterTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x1412f5ba0
void BSTScatterTableBase_ConditionalRemoveImpl_4(MagicEffectFilterTable *table,
                   const ForceReleaseFilter &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSTSmartPointer_op_assign(&curr->key, &next->key);
            MagicEffectApplyFilterSet *replacement = next->value;
            MagicEffectApplyFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTScatterTableDefaultKVStorage_dtor_2(removed);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5ba0

// @f4 0x1412f5930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1181
namespace f4m_1412f5da0 {
struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class T, class Policy> class BSTSmartPointer;
namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
template <> class BSTSmartPointer<RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> {
public:
  const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs);
  RadiationDamageRegistrationList *pPtr;
};
typedef BSTSmartPointer<RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;
struct Entry {
  unsigned __int64 key;
  ListPtr value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void BSTScatterTableBase_KillTable_5(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_4(void *, void *);
namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList {
public:
  long references;
  long pad[3];
  char table[0x30];
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  unsigned __int64 key;
  bool operator()(const unsigned __int64 &akKey, const ListPtr &) const { return akKey == key; }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct ScatterTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x1412f5da0
void BSTScatterTableBase_ConditionalRemoveImpl_5(ScatterTable *self, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (self->pTable) {
    bound = self->pTable + self->capacity;
    first = Seek(self->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = self->pTable ? self->pTable + self->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == self->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = self->pTable + (hash & (self->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = self->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            curr->value = next->value;
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value.pPtr;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_5(old->table, BSTScatterTableKernel_NoOpFunctor_4, true);
              MemoryManager::Instance().Deallocate(old, false);
            }
          }
          ++self->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5da0

// @f4 0x1412f5ae0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1181
namespace f4m_1412f5530 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_3(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_op_assign_2(void *, void *);
extern void BSTScatterTableBase_KillTable_6(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_6(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_6(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_2(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_6(&old->table, BSTScatterTableKernel_NoOpFunctor_6, true);
              if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
              MemoryManager_Deallocate(DAT_1438cc980, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5530

// @f4 0x1412f5d10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1181
namespace f4m_1412f5760 {
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
struct Entry {
  unsigned __int64 key;
  RadiationDamageRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_op_assign_3(void *, void *);
extern void BSTScatterTableBase_KillTable_5(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_4(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, RadiationDamageRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_7(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_3(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_5(&old->table, BSTScatterTableKernel_NoOpFunctor_4, true);
              if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
              MemoryManager_Deallocate(DAT_1438cc980, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f5760

// @f4 0x1412f6140
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1181
namespace f4m_1412f6150 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct HitFilterSet {
  long references;
};
} // namespace GameScript
using GameScript::HitFilterSet;
struct HitFilterVisitor;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<HitFilterSet> Entry;
extern unsigned lambda_a355b9b4_op_call(const HitFilterVisitor *,
                              BSScript::Object *const &, HitFilterSet *const &,
                              bool &);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_op_assign(BSScript::Object **, BSScript::Object *const *);
extern void *GameScript_HitFilterSet_scalar_deleting_destructor(HitFilterSet *, unsigned);
extern void BSTScatterTableDefaultKVStorage_dtor(Entry *);
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
    ObjectPtr;
typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>
    FilterPtr;
typedef BSTScatterTableEntry<ObjectPtr, FilterPtr,
                             BSTScatterTableDefaultKVStorage>
    FilterTableEntry;
typedef BSTScatterTableTraits<ObjectPtr, FilterPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ObjectPtr>,
                              BSTScatterTableHeapAllocator<FilterTableEntry>, 8>
    FilterTableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x1412f6150
void BSTScatterTableBase<FilterTableTraits>::ConditionalRemoveImpl(
    const HitFilterVisitor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  unsigned result = 1;
  while (curr != end && result == 1) {
    bool bshouldDelete = false;
    result = lambda_a355b9b4_op_call(&aFunctor, curr->key, curr->value, bshouldDelete);
    if (bshouldDelete) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            BSTSmartPointer_op_assign(&curr->key, &next->key);
            HitFilterSet *replacement = next->value;
            HitFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                GameScript_HitFilterSet_scalar_deleting_destructor(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTScatterTableDefaultKVStorage_dtor(removed);
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f6150

// @f4 0x1412f6350
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1181
namespace f4m_1412f6360 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_2(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_op_assign_4(void *, void *);
extern void BSTScatterTableBase_KillTable_4(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_5(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<MagicEffectApplyRegistrationList,
                        BSTSmartPointerIntrusiveRefCount>
    ListPtr;
typedef BSTScatterTableEntry<unsigned __int64, ListPtr,
                             BSTScatterTableDefaultKVStorage>
    ListTableEntry;
typedef BSTScatterTableTraits<unsigned __int64, ListPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<ListTableEntry>, 8>
    ListTableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x1412f6360
void BSTScatterTableBase<ListTableTraits>::ConditionalRemoveImpl(
    const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, curr->key, 0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_4(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_4(&old->table, BSTScatterTableKernel_NoOpFunctor_5, true);
              if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
              MemoryManager_Deallocate(DAT_1438cc980, old, false);
            }
          }
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_1412f6360

// @f4 0x1412f6580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1181
namespace f4m_1412f6590 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void BSTScatterTableBase_ConditionalRemoveImpl_4(HitFilterTable* table, const HitFilterFunctor& functor);
void BSTScatterTableKernel_NoOpFunctor_6(HitFilterEntry* entry, HitFilterValue* value);
void BSTScatterTableBase_KillTable_6(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141300020
        class MagicEffectApplyRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    BSTScatterTableBase_KillTable_6(&filters, BSTScatterTableKernel_NoOpFunctor_6, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
    MagicEffectApplyRegistrationListPtr;

struct EffectRegistrationEntry
{
    uint64_t key;
    MagicEffectApplyRegistrationListPtr value;
    EffectRegistrationEntry* next;
};

struct RemoveTargetFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const MagicEffectApplyRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::MagicEffectApplyRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                BSTScatterTableBase_ConditionalRemoveImpl_4(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f6590
struct EffectRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    EffectRegistrationEntry* sentinel;
    uint8_t minCapacity;
    EffectRegistrationEntry* pTable;

    struct Iterator
    {
        EffectRegistrationEntry* current;
        EffectRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    EffectRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f6590
void EffectRegistrationTable::ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    EffectRegistrationEntry* tableEnd = initial.end;
    EffectRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        EffectRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            EffectRegistrationEntry* entry = curr.current;
            EffectRegistrationEntry* next = entry->next;
            if (next)
            {
                EffectRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    EffectRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace f4m_1412f6590

// @f4 0x1412f67f0
// BSCore::CreateThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &),<lambda_7afa60fa4da988fe1a0e7577cf1a647a> const &>   bstscrapfunction.h:51
namespace f4m_1412f6800 {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char DAT_142d8ecb8[];
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* BSCore_CreateThreadScrapFunction(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    void* impl = ScrapHeap_Allocate(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)DAT_142d8ecb8;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace f4m_1412f6800

// @f4 0x1412f6ab0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),<lambda_5d8681848633998c5ca861884ca1c57f> >   bstscrapfunction.h:51
namespace f4m_1412f6b60 {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char DAT_142d8ebf8[];
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* BSCore_CreateThreadScrapFunction_2(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    void* impl = ScrapHeap_Allocate(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)DAT_142d8ebf8;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace f4m_1412f6b60

// @f4 0x1412f6c30
// Find<GameScript::`anonymous namespace'::HitFilter,ArrayEqualFunctor<GameScript::`anonymous namespace'::HitFilter,GameScript::A0xcb468a3c::HitFilter>,BSTArrayHeapAllocator,GameScript::A0xcb468a3c::HitF   bstarrayalg.h:197
namespace f4m_1412f6c40 {
// An array entry of 0x28 bytes compared field by field.
struct Entry1412f6c40 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;

    bool operator==(const Entry1412f6c40& rhs) const {
        return unk00 == rhs.unk00 && unk08 == rhs.unk08 && unk0c == rhs.unk0c && unk10 == rhs.unk10 &&
               unk14 == rhs.unk14 && unk18 == rhs.unk18 && unk1c == rhs.unk1c && unk20 == rhs.unk20;
    }
};

// A BSTArray-shaped container of entries: heap block {data, capacity}, size at +0x10.
struct Array1412f6c40 {
    Entry1412f6c40* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// src: reasoned name unknown; kept as the placeholder.
// Returns the index of the first entry at or after start that equals key, or -1.
uint32_t Find_2(Array1412f6c40* array, const Entry1412f6c40& key, uint32_t start)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < array->size && result == 0xffffffff; ++i) {
        if (array->data[i] == key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1412f6c40

// @f4 0x1412f6ce0
// Find<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator,GameScript::A0xcb468a3c::HitFilter>   bstarrayalg.h:220
namespace f4m_1412f6cf0 {
// One record of the array; two records are the same when every field is.
struct Record {
    bool operator==(const Record& other) const throw()
    {
        return key == other.key && value0 == other.value0 && value1 == other.value1 && value2 == other.value2
            && value3 == other.value3 && value4 == other.value4 && value5 == other.value5 && flag == other.flag;
    }

    uint64_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
    uint32_t value5;
    uint8_t flag;
};

struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    Record& operator[](uint32_t index) throw() { return static_cast<Record*>(data)[index]; }

    uint32_t Find_f(const Record& record) throw();
};

// Returns the index of the first record equal to the given one, or 0xFFFFFFFF when there is none.
uint32_t RecordArray::Find_f(const Record& record) throw()
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
        if ((*this)[i] == record) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1412f6cf0

// @f4 0x1412f6d80
// Find<GameScript::`anonymous namespace'::MagicEffectApplyFilter,ArrayEqualFunctor<GameScript::`anonymous namespace'::MagicEffectApplyFilter,GameScript::A0xcb468a3c::MagicEffectApplyFilter>,BSTArrayHeap   bstarrayalg.h:197
namespace f4m_1412f6d90 {
struct Entry_1412f6d90
{
    void* unk00;      
    uint32_t unk08;   
    uint8_t unk0c;    
};

struct List_1412f6d90
{
    Entry_1412f6d90* data;   
    uint64_t unk08;          
    uint32_t size;           
};

uint32_t Find_3(List_1412f6d90* list, const Entry_1412f6d90* key, uint32_t start)
{
    uint32_t found = ~0u;
    uint32_t count = list->size;
    for (uint32_t i = start; i < count && found == ~0u; ++i)
    {
        const Entry_1412f6d90& entry = list->data[i];
        if (entry.unk00 == key->unk00 && entry.unk08 == key->unk08 && entry.unk0c == key->unk0c)
            found = i;
    }
    return found;
}
}   // namespace f4m_1412f6d90

// @f4 0x1412f6de0
// Find<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator,GameScript::A0xcb468a3c::MagicEffectApplyFilter>   bstarrayalg.h:220
namespace f4m_1412f6df0 {
// Array element: an object, a count and a flag, compared field by field.
struct KeyedEntry
{
    void* object;
    uint32_t count;  // 0x08
    uint8_t flag;    // 0x0c

    bool operator==(const KeyedEntry& other) const
    {
        return object == other.object && count == other.count && flag == other.flag;
    }
};

// BSTArray<KeyedEntry>.
struct KeyedEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    static const uint32_t NOT_FOUND = 0xffffffff;

    KeyedEntry* items() const { return (KeyedEntry*)data; }

    uint32_t Find_4(const KeyedEntry& entry) const;
};

// Returns the index of the first element equal to entry, or NOT_FOUND.
uint32_t KeyedEntryArray::Find_4(const KeyedEntry& entry) const
{
    uint32_t index = NOT_FOUND;
    for (uint32_t i = 0; i < size && index == NOT_FOUND; ++i)
    {
        if (items()[i] == entry)
            index = i;
    }
    return index;
}
}   // namespace f4m_1412f6df0

// @f4 0x1412f6e50
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::ForEach<<lambda_0d057ddcfd2c955cab9aff485c44650b> >   bstarray.h:712
namespace f4m_1412f6e60 {
struct Elem_1412f6e60 {
    char pad[0x28];
};

struct List_1412f6e60 {
    Elem_1412f6e60* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Elem_1412f6e60* begin() { return size == 0 ? 0 : data; }
    Elem_1412f6e60* end() { return size == 0 ? 0 : data + size; }
};

struct Visitor_1412f6e60 {
    uint8_t* found;
    void* a;
    void* b;
};

uint8_t GameScript_HitFilter_Save(Elem_1412f6e60* e, void* a, void* b);

int BSTArray_ForEach(List_1412f6e60* list, Visitor_1412f6e60* v)
{
    Elem_1412f6e60* it = list->begin();
    Elem_1412f6e60* last = list->end();
    int result = 1;
    for (; it != last; ++it) {
        *v->found = GameScript_HitFilter_Save(it, v->a, v->b);
        result = *v->found != 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412f6e60

// @f4 0x1412f7040
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_469a907070bb5de8baa1df19d2b   bstset.h:102
namespace f4m_1412f7050 {
void BSTScatterTableBase_ForEachImpl_8(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_8((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1412f7050

// @f4 0x1412f71d0
// BGSListForm::ForEachIDAndItemInList<<lambda_cbdd186a33c753bba8bcf8a7354e6a34> >   bgslistform.h:130
namespace f4m_1412f71e0 {
// src: PC_PDB_2019 0x1412f71e0
// BGSListForm::ForEachIDAndItemInList<lambda>(const lambda& arFunc) const
// (Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp): hands every form of the list, then every form id
// a script added at run time, to the combat event filter until it reports a match.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, the parts used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) const { return ((T*)data)[auiIndex]; }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    virtual ~TESForm();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSListForm)
class BGSListForm : public TESForm
{
public:
    template <class Func>
    void ForEachIDAndItemInList(const Func& arFunc) const;

    BSTArray<TESForm*> ArrayOfForms;                  // 20
    BSTArray<unsigned int>* pScriptAddedTempFormA;    // 38
    unsigned int iScriptAddedFormCount;               // 40
};

// GameScript::`anonymous namespace'::SimpleFormPassesFilter: does the form pass the event filter?
bool GameScript_SimpleFormPassesFilter(const TESForm* apFilter, TESForm* apForm);

// The filter lambda of BGSGameScriptCombatEventHandler.cpp: records whether the form passes the filter and stops at the
// first one that does.
struct FormPassesFilterLambda
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        rbPasses = GameScript_SimpleFormPassesFilter(rpFilter, apForm);
        return rbPasses ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbPasses;              // 00
    const TESForm* const& rpFilter;   // 08
};

template <class Func>
void BGSListForm::ForEachIDAndItemInList(const Func& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < ArrayOfForms.GetSize() && eResult == BSContainer::kContinue; ++i)
        eResult = arFunc(ArrayOfForms[i]);

    if (pScriptAddedTempFormA && eResult == BSContainer::kContinue) {
        for (unsigned int i = 0; i < pScriptAddedTempFormA->GetSize() && eResult == BSContainer::kContinue; ++i)
            eResult = arFunc(TESForm::GetFormByNumericID((*pScriptAddedTempFormA)[i]));
    }
}

template void BGSListForm::ForEachIDAndItemInList<FormPassesFilterLambda>(const FormPassesFilterLambda&) const;
}   // namespace f4m_1412f71e0

// @f4 0x1412f7ac0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1520
namespace f4m_1412f7ad0 {
int lambda_afa2e970_op_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_10(Table* table, void* context)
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
        result = lambda_afa2e970_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f7ad0

// @f4 0x1412f7da0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1520
namespace f4m_1412f7db0 {
int lambda_1d3288ab_op_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_11(Table* table, void* context)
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
        result = lambda_1d3288ab_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f7db0

// @f4 0x1412f7e40
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1505
namespace f4m_1412f7e50 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace BSScript { class Object; }
typedef struct {} BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
typedef struct { long refCount; } BSIntrusiveRefCounted;
namespace GameScript { namespace {
struct HitFilterSet : public BSIntrusiveRefCounted { void* filters; };
}}
typedef struct {} BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S>
struct BSTScatterTableEntry { K key; V value; BSTScatterTableEntry* next; };

extern "C" {
    extern char DAT_142d8e968[];
    extern void* const DAT_142d8eb78[];
    uint64_t BSScript_Object_GetHandle(void* obj);
    uint32_t BSFixedString_QLength(void* str);
    bool BSScript_IsTypeOrParentType(void* name, void* obj);
    void BSScript_ICachedErrorMessage_ctor(void* msg);
    void BSScript_ICachedErrorMessage_dtor(void* msg);
    void BSScript_ErrorLogger_PostCachedError(void* reporter, void* msg, uint32_t severity);
    void BSFixedString_ctor(void* str);
    void BSFixedString_dtor(void* str);
}

struct BSFixedStringLocal { void* data; };
struct ErrorLoggerLocal { uint8_t pad[0x190]; void* reporter; };
struct MessageLocal { void* vtable; void* captures; };
struct __declspec(align(16)) CombineLocal {
    void* strData;
    void* f00;
    void* global;
    void* f08;
    void* entry;
    void* logger;
};
typedef void* (FnGetReporter)(void*);

struct FunctorLocal {
    void* f00;
    void* f08;
    uint64_t handle;
    BSFixedStringLocal* name;
    ErrorLoggerLocal* logger;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,S> EntryType; };

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::HitFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> TableTraits;

// src: PC_PDB_2019 0x1412f7e50
struct TableLocal {
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage>* pTable;
};

void BSTScatterTableBase_ForEachImpl_5(TableLocal const* tbl, FunctorLocal const& aFunctor)
{
        typedef BSTScatterTableEntry<
            BSTSmartPointer<BSScript::Object>,
            BSTSmartPointer<GameScript::HitFilterSet>,
            BSTScatterTableDefaultKVStorage> Entry;
        Entry* p = 0;
        Entry* end1 = 0;
        if (tbl->pTable) {
            end1 = tbl->pTable + tbl->uiSize;
            p = tbl->pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = tbl->pTable ? tbl->pTable + tbl->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                if (p->key.ptr != 0 && BSScript_Object_GetHandle(p->key.ptr) == aFunctor.handle) {
                    if (BSFixedString_QLength(aFunctor.name) == 0 || BSScript_IsTypeOrParentType(aFunctor.name, p->key.ptr)) {
                        CombineLocal blk;
                        blk.global = DAT_142d8e968;
                        blk.f00 = aFunctor.f00;
                        blk.entry = p;
                        blk.f08 = aFunctor.f08;
                        void* loggerObj = aFunctor.logger;
                        FnGetReporter** vt = *(FnGetReporter***)loggerObj;
                        void** pLogger = &blk.logger;
                        *pLogger = loggerObj;
                        void* reporter = vt[0x190 / 8](loggerObj);
                        MessageLocal msg;
                        BSScript_ICachedErrorMessage_ctor(&msg);
                        msg.vtable = (void*)DAT_142d8eb78;
                        msg.captures = &blk.f00;
                        BSFixedString_ctor((BSFixedStringLocal*)&blk.strData);
                        BSScript_ErrorLogger_PostCachedError(reporter, &msg, 0);
                        BSFixedString_dtor((BSFixedStringLocal*)&blk.strData);
                        BSScript_ICachedErrorMessage_dtor(&msg);
                    }
                }
                result = BSContainer::kContinue;
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
}
}   // namespace f4m_1412f7e50

// @f4 0x1412f7fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_1412f7fd0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_3667a701_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_12(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_3667a701_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_1412f7fd0

// @f4 0x1412f8060
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_1412f8070 {
namespace BSScript {
    class Object {
    public:
        uint64_t GetHandle() const;
    };

    class ErrorLogger;
}

extern "C" {
    uint32_t BSFixedString_QLength(const BSFixedString* str);
    bool BSScript_IsTypeOrParentType(const BSFixedString* typeName, BSScript::Object* object);
    void BSScript_ICachedErrorMessage_ctor(void* message);
    void BSScript_ICachedErrorMessage_dtor(void* message);
    void BSFixedString_ctor(BSFixedString* str);
    void BSFixedString_dtor(BSFixedString* str);
    void BSScript_ErrorLogger_PostCachedError(BSScript::ErrorLogger* logger, const void* message, uint32_t severity);
}

extern void* DAT_142d8eb78[];
extern const char DAT_142d8ea38[];

namespace BSScript {
    class ErrorLogger {
    public:
        template <class T>
        void LogCachedError(const T& aFunctor)
        {
            struct CachedMessage {
                void** pVtable;
                const T* pFunctor;
                BSFixedString sCachedText;

                CachedMessage(const T* apFunctor)
                {
                    BSScript_ICachedErrorMessage_ctor(this);
                    pVtable = DAT_142d8eb78;
                    pFunctor = apFunctor;
                    BSFixedString_ctor(&sCachedText);
                }

                ~CachedMessage()
                {
                    BSFixedString_dtor(&sCachedText);
                    BSScript_ICachedErrorMessage_dtor(this);
                }
            } message(&aFunctor);

            BSScript_ErrorLogger_PostCachedError(this, &message, 0);
        }
    };
}

struct LoggerHolder {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0; virtual void vf19() = 0; virtual void vf1a() = 0; virtual void vf1b() = 0;
    virtual void vf1c() = 0; virtual void vf1d() = 0; virtual void vf1e() = 0; virtual void vf1f() = 0;
    virtual void vf20() = 0; virtual void vf21() = 0; virtual void vf22() = 0; virtual void vf23() = 0;
    virtual void vf24() = 0; virtual void vf25() = 0; virtual void vf26() = 0; virtual void vf27() = 0;
    virtual void vf28() = 0; virtual void vf29() = 0; virtual void vf2a() = 0; virtual void vf2b() = 0;
    virtual void vf2c() = 0; virtual void vf2d() = 0; virtual void vf2e() = 0; virtual void vf2f() = 0;
    virtual void vf30() = 0; virtual void vf31() = 0;
    virtual BSScript::ErrorLogger* GetErrorLogger() = 0;
};

struct ScatterEntry {
    BSScript::Object* pObject;
    ScatterEntry* pNext;
};

struct LambdaContext {
    void* pArg00;
    void* pArg08;
    uint64_t hHandle;
    const BSFixedString* pTypeName;
    LoggerHolder* pLoggerHolder;
};

struct ConstShimFunctor {
    const LambdaContext* pContext;
};

struct ScatterIterator {
    ScatterEntry* pCur;
    ScatterEntry* pEnd;

    ScatterIterator() : pCur(0), pEnd(0) {}

    void Start(ScatterEntry* first, ScatterEntry* last)
    {
        pCur = first;
        pEnd = last;
        while (pCur < pEnd ? pCur->pNext == 0 : false)
            ++pCur;
    }

    void Advance()
    {
        do {
            ++pCur;
        } while (pCur < pEnd && !pCur->pNext);
    }
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* pTable;

    void BSTScatterTableBase_ForEachImpl_9(const ConstShimFunctor& aFunctor) const;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_9(const ConstShimFunctor& aFunctor) const
{
    ScatterIterator it;
    if (pTable)
        it.Start(pTable, pTable + uiCapacity);

    ScatterEntry* endPtr = pTable ? pTable + uiCapacity : 0;
    for (; it.pCur != endPtr; it.Advance())
    {
        BSScript::Object* pObject = it.pCur->pObject;
        const LambdaContext* pCtx = aFunctor.pContext;
        if (pObject && pObject->GetHandle() == pCtx->hHandle)
        {
            if (BSFixedString_QLength(pCtx->pTypeName) == 0 || BSScript_IsTypeOrParentType(pCtx->pTypeName, it.pCur->pObject))
            {
                void* pArg00 = pCtx->pArg00;
                const char* pEventName = DAT_142d8ea38;
                void* pArg08 = pCtx->pArg08;
                const ScatterEntry* pEntry = it.pCur;
                LoggerHolder* pHolder = pCtx->pLoggerHolder;
                pHolder->GetErrorLogger()->LogCachedError(
                    [pArg00, pEventName, pArg08, pEntry, pHolder]() {});
            }
        }
    }
}
}   // namespace f4m_1412f8070

// @f4 0x1412f81e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_1412f81f0 {
namespace BSScript {
class Object;
class IVMSaveLoadInterface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual uint64_t GetObjectID(const Object*);
};
}

namespace BSStorageDefs {
enum ErrorCode { Success, InsufficientSpace };
}

struct WriteBuffer {
    size_t capacity;
    unsigned char* start;
    unsigned char* cursor;

    size_t Used() const { return cursor - start; }
    size_t Available() const { return capacity - Used(); }
};

class BSStorage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);
    uintptr_t unknown08;
    WriteBuffer* buffer;
    bool buffered;

    BSStorageDefs::ErrorCode Flush() {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Used()) {
            buffered = false;
            error = Write(buffer->Used(), buffer->start);
            buffered = true;
            buffer->cursor = buffer->start;
        }
        return error;
    }

    BSStorageDefs::ErrorCode Reserve(size_t size) {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Available() < size) {
            error = Flush();
            if (error == BSStorageDefs::Success && buffer->Available() < size)
                error = BSStorageDefs::InsufficientSpace;
        }
        return error;
    }

    BSStorageDefs::ErrorCode WriteID(const uint64_t& id) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = Reserve(sizeof(id));
            if (error == BSStorageDefs::Success) {
                WriteBuffer& destination = *buffer;
                memcpy(destination.cursor, &id, sizeof(id));
                destination.cursor += sizeof(id);
            }
        } else {
            error = Write(sizeof(id), reinterpret_cast<const unsigned char*>(&id));
        }
        return error;
    }
};

struct SaveObject {
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& ids;
};

template<class T> class BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> class BSTScatterTableDefaultHashPolicy;
template<class T> class BSTScatterTableHeapAllocator;
template<class K, class V> class BSTSetKeyValuePolicy;
template<class K, class V, template<class,class> class Policy>
struct BSTScatterTableEntry {
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, template<class,class> class Policy, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,Policy> Entry; };

template<class K, template<class> class Hash, template<class> class Alloc> class BSTSetTraits;
template<class Traits> struct BSTSetBase {
    template<class F> struct SetForEachConstShimFunctor { const F& callback; };
};

template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    uintptr_t unknown18;
    Entry* pTable;
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> ObjectEntry;
typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>, BSTScatterTableHeapAllocator<ObjectEntry>, 8> TableTraits;
typedef BSTSetTraits<ObjectPtr, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> SetTraits;
typedef BSTSetBase<SetTraits>::SetForEachConstShimFunctor<SaveObject> SaveFunctor;

// src: PC_PDB_2019 0x1412f81f0
template<> template<>
void BSTScatterTableBase<TableTraits>::ForEachImpl(const SaveFunctor& aFunctor) const
{
    Entry* current = 0;
    Entry* limit = 0;
    if (pTable) {
        current = pTable;
        limit = pTable + capacity;
        while (current < limit ? !current->next : false)
            ++current;
    }
    Entry* end = pTable ? pTable + capacity : 0;
    enum Visit { Stop, Continue };
    Visit visit = Continue;
    while (current != end && visit == Continue) {
        const SaveObject& save = aFunctor.callback;
        BSStorageDefs::ErrorCode error = save.storage.WriteID(save.ids.GetObjectID(current->value.ptr));
        visit = error == BSStorageDefs::Success ? Continue : Stop;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_1412f81f0

// @f4 0x1412f8360
// GameScript::ForceReleaseObjectMap<BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:402
namespace f4m_1412f8370 {
void BSTScatterTableBase_ConditionalRemoveImpl_8(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_ForceReleaseObjectMap(uint64_t p0, char* p1)
{
    uint64_t l30;
    l30 = p0;
    BSTScatterTableBase_ConditionalRemoveImpl_8((p1 + 0x8), &l30);
}
}   // namespace f4m_1412f8370

// @f4 0x1412f8380
// GameScript::ForceReleaseObjectMap<BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:402
namespace f4m_1412f8390 {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_9(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_2(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_9(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f8390

// @f4 0x1412f83a0
// GameScript::ForceReleaseObjectMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:420
namespace f4m_1412f83b0 {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_2(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_3(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_2(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f83b0

// @f4 0x1412f83c0
// GameScript::ForceReleaseObjectMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusi   bgsgamescriptutils.h:420
namespace f4m_1412f83d0 {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_4(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_4(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_4(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f83d0

// @f4 0x1412f83e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:342
namespace f4m_1412f83f0 {
struct RegistryValue
{
    long references;
};

void GameScript_HitFilterSet_scalar_deleting_destructor(RegistryValue* value, uint32_t destroyFlags);

struct RegistryValuePtr
{
    RegistryValue* value;

    void Assign(RegistryValue* replacement)
    {
        RegistryValue* previous = value;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            value = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                GameScript_HitFilterSet_scalar_deleting_destructor(previous, true);
        }
    }
};

struct RegistryEntry
{
    const void* key;
    RegistryValuePtr value;
    RegistryEntry* next;
};

struct Registry
{
    uint32_t freeCount;
    uint32_t capacity;
    RegistryEntry* entries;
    RegistryEntry* chainEnd;

    RegistryEntry* Find(RegistryEntry* buckets, uint32_t hash, const void* const& key)
    {
        RegistryEntry* result = 0;
        if (buckets)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            RegistryEntry* entry = buckets + index;
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }

    bool BSTScatterTableKernel_GetAt(RegistryEntry* buckets, uint32_t hash, const void* const& key, RegistryValuePtr& output);
};

bool Registry::BSTScatterTableKernel_GetAt(RegistryEntry* buckets, uint32_t hash, const void* const& key, RegistryValuePtr& output)
{
    RegistryEntry* entry = Find(buckets, hash, key);
    const bool found = entry != 0;
    if (found)
        output.Assign(entry->value.value);
    return found;
}
}   // namespace f4m_1412f83f0

// @f4 0x1412f8480
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:342
namespace f4m_1412f8490 {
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

void BSTSmartPointer_op_assign_4(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_2(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSTSmartPointer_op_assign_4(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1412f8490

// @f4 0x1412f84f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:342
namespace f4m_1412f8500 {
struct RefCounted
{
    long refCount;
};

void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(RefCounted* object, int flags);

struct HashEntry
{
    uint64_t key;
    RefCounted* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;

    bool BSTScatterTableKernel_GetAt_3(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result);
};

bool HashTable::BSTScatterTableKernel_GetAt_3(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool ok = found != 0;
    if (ok) {
        RefCounted* newValue = found->value;
        RefCounted* oldValue = *result;
        if (newValue != oldValue) {
            if (newValue)
                _InterlockedIncrement(&newValue->refCount);
            *result = newValue;
            if (oldValue && _InterlockedDecrement(&oldValue->refCount) == 0)
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(oldValue, 1);
        }
    }
    return ok;
}
}   // namespace f4m_1412f8500

// @f4 0x1412f8590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:342
namespace f4m_1412f85a0 {
struct MapValue;

// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    uint64_t key;
    MapValue* value;  // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header: bucket count and the end-of-chain sentinel.
struct MapHeader
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad[8];
    MapEntry* sentinel;  // 0x10
};

void BSTSmartPointer_op_assign_2(MapValue** destination, MapValue** source);

// Walks the chain for hash looking for key; returns the entry or null.
inline MapEntry* FindEntry(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key)
{
    MapEntry* result = 0;
    if (entries)
    {
        MapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

// Looks key up and assigns its value to the out pointer when present.
bool BSTScatterTableKernel_GetAt_4(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue** value)
{
    MapEntry* entry = FindEntry(map, entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSTSmartPointer_op_assign_2(value, &entry->value);
    return found;
}
}   // namespace f4m_1412f85a0

// @f4 0x1412f8600
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:342
namespace f4m_1412f8610 {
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

void BSTSmartPointer_op_assign_3(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_5(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSTSmartPointer_op_assign_3(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1412f8610

// @f4 0x1412f99f0
// GameScript::HandleChangedMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:466
namespace f4m_1412f9a00 {
void BSTScatterTableBase_ForEachImpl_4(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_HandleChangedMap(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    BSTScatterTableBase_ForEachImpl_4((arg2 + 0x8), &out1);
}
}   // namespace f4m_1412f9a00

// @f4 0x1412f9a20
// GameScript::HandleChangedMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRef   bgsgamescriptutils.h:466
namespace f4m_1412f9a30 {
void BSTScatterTableBase_ForEachImpl_6(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_HandleChangedMap_2(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    BSTScatterTableBase_ForEachImpl_6((arg2 + 0x8), &out1);
}
}   // namespace f4m_1412f9a30

// @f4 0x1412f9a50
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:962
namespace f4m_1412f9a60 {
// Empties a hash set of object references: hands every used entry to a callback, releases its reference and optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown1412f9a60Object;

int BSScript_Object_DecRef(Unknown1412f9a60Object* object);
void BSScript_Object_dtor(Unknown1412f9a60Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Drops one reference to an object and frees it when it was the last one.
inline void ReleaseObject(Unknown1412f9a60Object* held)
{
    if (held && !BSScript_Object_DecRef(held)) {
        BSScript_Object_dtor(held);
        FreeToEngineHeap(held);
    }
}

struct Unknown1412f9a60Entry
{
    Unknown1412f9a60Object* key;
    Unknown1412f9a60Entry* next;
};

class Unknown1412f9a60Table
{
public:
    typedef void (*EntryCallback)(Unknown1412f9a60Entry* entry, Unknown1412f9a60Object** key);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412f9a60Entry* entries;
};

void Unknown1412f9a60Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown1412f9a60Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->key);
                Unknown1412f9a60Object* held = entry->key;
                entry->next = 0;
                ReleaseObject(held);
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1412f9a60

// @f4 0x1412f9b70
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:962
namespace f4m_1412f9b80 {
// Empties a hash table: hands every used entry to a callback, releases its shared value and its key reference, and
// optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown1412f9b80Object;

int BSScript_Object_DecRef(Unknown1412f9b80Object* object);
void BSScript_Object_dtor(Unknown1412f9b80Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Holds a reference to an Unknown1412f9b80Object.
class Unknown1412f9b80Ref {
public:
    ~Unknown1412f9b80Ref()
    {
        Unknown1412f9b80Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9b80Object* object;
};

// A BSTArray of plain values.
struct Unknown1412f9b80Array
{
    ~Unknown1412f9b80Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A reference-counted block shared between table values.
struct Unknown1412f9b80Shared
{
    long refCount;
    uint32_t unk04;
    Unknown1412f9b80Array array;
};

// Holds one count of an Unknown1412f9b80Shared.
class Unknown1412f9b80SharedPtr {
public:
    ~Unknown1412f9b80SharedPtr()
    {
        Unknown1412f9b80Shared* held = shared;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown1412f9b80Shared();
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9b80Shared* shared;
};

struct Unknown1412f9b80Entry
{
    Unknown1412f9b80Ref key;
    Unknown1412f9b80SharedPtr value;
    Unknown1412f9b80Entry* next;
};

class Unknown1412f9b80Table
{
public:
    typedef void (*EntryCallback)(Unknown1412f9b80Entry* entry, Unknown1412f9b80SharedPtr* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412f9b80Entry* entries;
};

void Unknown1412f9b80Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown1412f9b80Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->value);
                entry->next = 0;
                Unknown1412f9b80Shared* shared = entry->value.shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->~Unknown1412f9b80Shared();
                    FreeToEngineHeap(shared);
                }
                entry->key.~Unknown1412f9b80Ref();
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1412f9b80

// @f4 0x1412f9cf0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:962
namespace f4m_1412f9d00 {
// Empties a hash table: hands every used entry to a callback, releases its shared value and its key reference, and
// optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown1412f9d00Object;

int BSScript_Object_DecRef(Unknown1412f9d00Object* object);
void BSScript_Object_dtor(Unknown1412f9d00Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Holds a reference to an Unknown1412f9d00Object.
class Unknown1412f9d00Ref {
public:
    ~Unknown1412f9d00Ref()
    {
        Unknown1412f9d00Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9d00Object* object;
};

// A BSTArray of plain values.
struct Unknown1412f9d00Array
{
    ~Unknown1412f9d00Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A reference-counted block shared between table values.
struct Unknown1412f9d00Shared
{
    long refCount;
    uint32_t unk04;
    Unknown1412f9d00Array array;
};

// Holds one count of an Unknown1412f9d00Shared.
class Unknown1412f9d00SharedPtr {
public:
    ~Unknown1412f9d00SharedPtr()
    {
        Unknown1412f9d00Shared* held = shared;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown1412f9d00Shared();
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9d00Shared* shared;
};

struct Unknown1412f9d00Entry
{
    Unknown1412f9d00Ref key;
    Unknown1412f9d00SharedPtr value;
    Unknown1412f9d00Entry* next;
};

class Unknown1412f9d00Table
{
public:
    typedef void (*EntryCallback)(Unknown1412f9d00Entry* entry, Unknown1412f9d00SharedPtr* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412f9d00Entry* entries;
};

void Unknown1412f9d00Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown1412f9d00Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->value);
                entry->next = 0;
                Unknown1412f9d00Shared* shared = entry->value.shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->~Unknown1412f9d00Shared();
                    FreeToEngineHeap(shared);
                }
                entry->key.~Unknown1412f9d00Ref();
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1412f9d00

// @f4 0x1412f9e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:962
namespace f4m_1412f9e80 {
extern char BSTScatterTableKernel_NoOpFunctor_5;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_4(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_3(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_4(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_5, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412f9e80

// @f4 0x1412f9f90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:962
namespace f4m_1412f9fa0 {
extern char BSTScatterTableKernel_NoOpFunctor_6;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_6(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_6(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_6, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412f9fa0

// @f4 0x1412fa0b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:962
namespace f4m_1412fa0c0 {
extern char BSTScatterTableKernel_NoOpFunctor_4;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_5(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_5(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_4, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412fa0c0

// @f4 0x1412facb0
// GameScript::LoadMap<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,<lambda_f23f4b21db41f4456935e4761e2e3cbc> >   bgsgamescriptutils.h:221
namespace f4m_1412facc0 {
class BSStorage;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed) throw();
}

struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    // no destructor of its own: the loader drops the reference it took, through the pointer it allocated
    T* pPtr;
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
}  // namespace GameScript

typedef BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) :
        kKey(arKey), kValue(arValue), pNext(apNext)
    {
    }

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b50c;

void BSTScatterTableKernel_NoOpFunctor_4(void* apEntry, void* apValue) throw();
void BSTScatterTableBase_Rehash(void* apTable) throw();
void BSTScatterTableBase_KillTable_5(void* apTable, void (*apFunctor)(void*, void*), bool abFree) throw();
void BSTScatterTableBase_ReserveImpl(void* apTable, uint32_t auiCount) throw();
bool BSTScatterTableKernel_SetAt(void* apTable, void* apEntries, uint32_t auiHash, const unsigned __int64& arKey, const ListPtr& arValue,
    void* apPreviousValueFunctor) throw();

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() :
        uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b50c))
    {
    }

    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(this, pEntries, auiHash, arKey, arValue, &functor))
            BSTScatterTableBase_Rehash(this);
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

    void Clear(void (*apFunctor)(void*, void*), bool abFree) { BSTScatterTableBase_KillTable_5(this, apFunctor, abFree); }

protected:
    void ReserveImpl(uint32_t auiCount) { BSTScatterTableBase_ReserveImpl(this, auiCount); }
};

// Q14: stand-in for BSTHashMap, with only the calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}  // namespace BSScript

extern __declspec(thread) int32_t etMemContextS;   // per-thread marker at .tls + 0x9c0

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// Q14: stand-in for the set the registration list holds: one table behind eight bytes of state
template <class Traits>
class RegistrationSetTable {
public:
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableBase<Traits> table_type;

    RegistrationSetTable() : kTable() {}
    ~RegistrationSetTable() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_4, true); }

    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    table_type kTable;
};

// Q14: stand-in for the key-loading closure the set loader is given
struct SetLoadFunctor {
    SetLoadFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

namespace GameScript {
namespace Internal {

typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage> >, 8>
    set_traits;

typedef RegistrationSetTable<set_traits> RegistrationSet;

// Q14: noalias on this out-of-line callee is shaping: the game's compiler knew it keeps no address of entryValid,
// so the store of that flag stays where the game has it, right before the key reader's call.
__declspec(noalias) bool __declspec(nothrow) GameScript_LoadSet(RegistrationSet& arSet, const SetLoadFunctor& arKeyFunctor,
    const BSStorage& arStorage, bool& arDataValid);

class RadiationDamageRegistrationList {
public:
    RadiationDamageRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
        const BSScript::IHandleReaderWriter& arHandleReaderWriter, const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadSet(RegistrationSet, SetLoadFunctor(arStorage, arSaveLoadInterface), arStorage, arDataValid);
    }

    uint32_t uiRefCount;
    RegistrationSet RegistrationSet;
};
}  // namespace Internal
}  // namespace GameScript

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412facc0
bool GameScript_LoadMap_3(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage, bool& arDataValid)
{
    unsigned __int64 key;
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::RadiationDamageRegistrationList* pnewValue =
                new GameScript::Internal::RadiationDamageRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->RegistrationSet.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
            // the map holds its own reference to the new list; drop the one taken for loading
            if (pnewValue && _InterlockedDecrement(reinterpret_cast<long*>(&pnewValue->uiRefCount)) == 0)
                delete pnewValue;
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412facc0

// @f4 0x1412faf60
// GameScript::LoadSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,<lambda_85f690120bcf412594acfc61ca4dd640> >   bgsgamescriptutils.h:295
namespace f4m_1412faf70 {
// src: PC_PDB_2019 0x1426ed160, 0x1426ed210, and 0x1426ebfa0
namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
};
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, intrusive pointer type used for script objects
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}

    void AcquireFrom(const BSTSmartPointer& other)
    {
        object = other.object;
        if (other.object)
            other.object->IncRef();
    }

    void Release()
    {
        T* released = object;
        if (released && released->DecRef() == 0) {
            released->~T();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(released, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019, set key type
typedef BSTSmartPointer<BSScript::Object> ScriptObjectPtr;

// src: reasoned name, entry links implement coalesced hashing
struct ScriptObjectEntry {
    ScriptObjectPtr key;
    ScriptObjectEntry* next;

    void Construct(const ScriptObjectPtr& object, ScriptObjectEntry* successor)
    {
        key.AcquireFrom(object);
        next = successor;
    }
};

// src: reasoned layout, counts and entry links used by insertion
struct ScriptObjectTable {
    unsigned int sizeLimit;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScriptObjectEntry* chainEnd;
    void* allocator;
    ScriptObjectEntry* entries;

    void Insert(const ScriptObjectPtr& key);
};

void BSTScatterTableBase_Rehash_2(ScriptObjectTable* table);

// Q14: The table insertion is inlined at the load site.
__forceinline void ScriptObjectTable::Insert(const ScriptObjectPtr& key)
{
    unsigned int keyHash;
    BSCRC32::GenerateCRC(keyHash, reinterpret_cast<uint64_t>(key.get()), 0);
    const unsigned int hash = keyHash;
    for (;;) {
        ScriptObjectEntry* tableEntries = entries;
        if (tableEntries) {
            const unsigned int mask = capacity - 1;
            ScriptObjectEntry* bucket = tableEntries + (static_cast<uint64_t>(hash) & mask);
            if (!bucket->next) {
                bucket->Construct(key, chainEnd);
                --freeCount;
                return;
            }

            ScriptObjectEntry* current = bucket;
            do {
                if (current->key.get() == key.get())
                    return;
                current = current->next;
            } while (current != chainEnd);

            const unsigned int available = freeCount;
            ScriptObjectEntry* freeEntry = nullptr;
            if (available != 0) {
                do {
                    freeIndex = (freeIndex - 1) & mask;
                    ScriptObjectEntry* candidate = tableEntries + freeIndex;
                    if (!candidate->next)
                        freeEntry = candidate;
                } while (!freeEntry);
                freeCount = available - 1;

                unsigned int occupantHash;
                BSCRC32::GenerateCRC(occupantHash, reinterpret_cast<uint64_t>(bucket->key.get()), 0);
                ScriptObjectEntry* home = tableEntries + ((capacity - 1) & static_cast<uint64_t>(occupantHash));
                if (bucket == home) {
                    freeEntry->Construct(key, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                    home->next = freeEntry;
                    bucket->Construct(key, chainEnd);
                }
                return;
            }
        }
        BSTScatterTableBase_Rehash_2(this);
    }
}

// src: PC_PDB_2019, BSTSet layout with an embedded table
class ScriptObjectSet {
    virtual ~ScriptObjectSet();

public:
    ScriptObjectTable table;
};

// src: PC_PDB_2019, BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual unsigned int Seek(int64_t offset, unsigned int mode) const;
    virtual unsigned int Read(uint64_t size, unsigned char* buffer) const;

    template <class T>
    T ReadValue(unsigned int& status) const
    {
        T value;
        status = Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
        return status == 0 ? value : T();
    }
};

// src: reasoned name, captured function object for loading one object key
class ScriptObjectKeyLoader {
public:
    bool lambda_85f69012_op_call(ScriptObjectPtr& key, bool& keyValid) const;

    bool ReadKey(ScriptObjectPtr& key, bool& loaded) const
    {
        bool keyValid = true;
        loaded = lambda_85f69012_op_call(key, keyValid);
        return keyValid;
    }
};

// src: PC_PDB_2019 0x1412faf70, GameScript::LoadSet for script object keys
bool GameScript_LoadSet(ScriptObjectSet& aSetToLoad, const ScriptObjectKeyLoader& aLoadKeyFunctor,
                   const BSStorage& aStorage, bool& arDataValid)
{
    unsigned int status;
    const unsigned int count = aStorage.ReadValue<unsigned int>(status);
    ScriptObjectPtr key;
    bool success = status == 0;
    unsigned long index = 0;
    while (success) {
        if (index >= count)
            break;
        const bool keyValid = aLoadKeyFunctor.ReadKey(key, success);
        if (success && keyValid)
            aSetToLoad.table.Insert(key);
        arDataValid = arDataValid && keyValid;
        index++;
    }
    key.Release();
    return success;
}
}   // namespace f4m_1412faf70

// @f4 0x1412fb230
// BSScript::ErrorLogger::PostError<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >   bsscripterrorlogger.h:236
namespace f4m_1412fb240 {
struct ScriptErrorLog;
struct ScriptErrorContext;
struct ErrorText
{
    void* buffer;
};

extern const void* DAT_142d8eb78;
struct CachedErrorMessage;
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(ErrorText* text);
void BSFixedString_dtor(ErrorText* text);
void BSScript_ErrorLogger_PostCachedError(ScriptErrorLog* log, CachedErrorMessage* message, uint32_t severity);

struct CachedErrorMessage
{
    const void* vtable;
    const ScriptErrorContext* context;
    ErrorText text;

    __forceinline CachedErrorMessage(const ScriptErrorContext* source)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        context = source;
        vtable = &DAT_142d8eb78;
        BSFixedString_ctor(&text);
    }

    void Release()
    {
        BSFixedString_dtor(&text);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};

void BSScript_ErrorLogger_PostError(ScriptErrorLog* log, const ScriptErrorContext* context, uint32_t severity)
{
    CachedErrorMessage message(context);
    BSScript_ErrorLogger_PostCachedError(log, &message, severity);
    message.Release();
}
}   // namespace f4m_1412fb240

// @f4 0x1412fb2b0
// BSScript::ErrorLogger::PostError<<lambda_5894798851f4b1104f739189ff021882> >   bsscripterrorlogger.h:236
namespace f4m_1412fb2c0 {
extern char DAT_142d8ebd8;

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
    message.vtable = &DAT_142d8ebd8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412fb2c0

// @f4 0x1412fb330
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_06ae58094c6c7679c62733e817acbeee> >   bsscriptivirtualmachine.h:537
namespace f4m_1412fb340 {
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

extern char DAT_142d8eba8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8eba8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412fb340

// @f4 0x1412fb3b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_12ff1bd31f77080f55398b412c956589> >   bsscriptivirtualmachine.h:537
namespace f4m_1412fb3c0 {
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

extern char DAT_142d8eb90;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8eb90;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412fb3c0

// @f4 0x1412fb430
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >   bsscriptivirtualmachine.h:537
namespace f4m_1412fb440 {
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

extern char DAT_142d8ebc0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8ebc0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412fb440

// @f4 0x1412fb4b0
// GameScript::SaveMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::HitFilterSet,GameScript::SortBySaveIDFunctor,<lambda_d3ac920323600563096ad98ba   bgsgamescriptutils.h:172
namespace f4m_1412fb4c0 {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs;
  unsigned char alignment[4];
  StreamBuffer *buffer;
  bool buffered;
  template <class T> __forceinline StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}

namespace BSScript
{
class Object;
struct IHandleReaderWriter;

// src: reasoned (only the slot SaveMap's key lambda calls: +0x40 gives an object's save ID)
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual unsigned __int64 GetSaveID(const Object* apObject) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
// Writes an empty set's size (0).  src: PC_PDB_2019 0x14135bfb0 (GameScript::SaveEmptySet)
__forceinline bool SaveEmptySet(BSStorage& arStorage)
{
    unsigned int uiSize = 0;
    return arStorage.put(uiSize) == Written;
}

namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet)
class HitFilterSet
{
public:
    // HitFilterSet::Save (0x1412ed110); the class sits in another unit's anonymous namespace, so the member is bound by address.
    bool GameScript_HitFilterSet_Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       BSStorage& arStorage) const;
};
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

// src: PC_PDB_2019 (GameScript::SortBySaveIDFunctor; SaveMap does not use it)
struct SortBySaveIDFunctor
{
    const BSScript::IVMSaveLoadInterface* saveLoad;
};

// The key-save lambda: writes the key object's save ID.  src: PC_PDB_2019 (<lambda_d3ac920323600563096ad98bae52a445>)
struct lambda_d3ac920323600563096ad98bae52a445
{
    BSStorage* parStorage;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;

    __forceinline bool operator()(const ObjectPtr& aspObject) const
    {
        unsigned __int64 uiSaveID = paSaveLoadInterface->GetSaveID(aspObject.pPtr);
        BSStorage* output = parStorage;
        auto reserve = [output](StorageSize count) -> StorageError {
            StorageError error = Written;
            if (output->buffer->remaining() < count) {
                error = flush(output);
                if (error == Written && output->buffer->remaining() < count)
                    error = NoSpace;
            }
            return error;
        };

        StorageError error = Written;
        if (output->buffered && output->buffer) {
            error = reserve(sizeof(uiSaveID));
            if (error == Written) {
                StreamBuffer* active = output->buffer;
                *reinterpret_cast<uint64_t*>(active->cursor) = uiSaveID;
                active->cursor += sizeof(uiSaveID);
            }
        } else {
            error = output->write(sizeof(uiSaveID), &uiSaveID);
        }
        return error == Written;
    }
};

// The closure of SaveMap's per-entry save lambda (captures by reference; inlined here).  src: reasoned
struct HitFilterSetSaveEntryFunctor
{
    bool* pbretVal;
    const lambda_d3ac920323600563096ad98bae52a445* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    __forceinline BSContainer::ForEachResult operator()(const ObjectPtr& akKey, const HitFilterSetPtr& aspValue) const
    {
        *pbretVal = *pbretVal && (*paSaveKeyFunctor)(akKey);
        bool bKeySaved = *pbretVal;
        if (aspValue.pPtr)
            *pbretVal = bKeySaved && aspValue.pPtr->GameScript_HitFilterSet_Save(*paSaveLoadInterface, *paHandleReaderWriter, *parStorage);
        else
            *pbretVal = bKeySaved && SaveEmptySet(*parStorage);
        return *pbretVal ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// SaveMap<BSTSmartPointer<BSScript::Object>, HitFilterSet, SortBySaveIDFunctor, <lambda_d3ac920323600563096ad98bae52a445>>:
// saves the map's size, then each key and its set (an empty set for a null value). The game's name carries the other
// unit's anonymous-namespace tag, so the instantiation is defined by its address.
// src: PC_PDB_2019 0x1412fb4c0
bool GameScript_SaveMap(const BSTHashMap<ObjectPtr, HitFilterSetPtr, BSTDefaultScatterTable>& aMapToSave, const SortBySaveIDFunctor& aCompareFunctor,
                   const lambda_d3ac920323600563096ad98bae52a445& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.put(uiSize) == Written;
    if (bretVal) {
        typedef BSTHashMap<ObjectPtr, HitFilterSetPtr, BSTDefaultScatterTable> MapType;
        MapType::const_iterator it = aMapToSave.begin();
        MapType::Entry* pEnd = aMapToSave.end();
        HitFilterSetSaveEntryFunctor saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter, &arStorage };
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}
}
}   // namespace f4m_1412fb4c0

// @f4 0x1412fb760
// GameScript::SaveMap<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,GameScript::SortBySaveIDFunctor,<lambda_a93e9d24ccf3   bgsgamescriptutils.h:172
namespace f4m_1412fb770 {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs;
  unsigned char alignment[4];
  StreamBuffer *buffer;
  bool buffered;
  template <class T> __forceinline StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}

namespace BSScript
{
class Object;
struct IHandleReaderWriter;

// src: reasoned (only the slot SaveMap's key lambda calls: +0x40 gives an object's save ID)
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual unsigned __int64 GetSaveID(const Object* apObject) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
// Writes an empty set's size (0).  src: PC_PDB_2019 0x14135bfb0 (GameScript::SaveEmptySet)
__forceinline bool SaveEmptySet(BSStorage& arStorage)
{
    unsigned int uiSize = 0;
    return arStorage.put(uiSize) == Written;
}

namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MagicEffectApplyFilterSet)
class MagicEffectApplyFilterSet
{
public:
    // MagicEffectApplyFilterSet::Save (0x1412eddb0); the class sits in another unit's anonymous namespace, so the member is bound by address.
    bool GameScript_MagicEffectApplyFilterSet_Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       BSStorage& arStorage) const;
};
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyFilterSetPtr;

// src: PC_PDB_2019 (GameScript::SortBySaveIDFunctor; SaveMap does not use it)
struct SortBySaveIDFunctor
{
    const BSScript::IVMSaveLoadInterface* saveLoad;
};

// The key-save lambda: writes the key object's save ID.  src: PC_PDB_2019 (<lambda_a93e9d24ccf3292806f50092f1fb0717>)
struct lambda_a93e9d24ccf3292806f50092f1fb0717
{
    BSStorage* parStorage;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;

    __forceinline bool operator()(const ObjectPtr& aspObject) const
    {
        unsigned __int64 uiSaveID = paSaveLoadInterface->GetSaveID(aspObject.pPtr);
        BSStorage* output = parStorage;
        auto reserve = [output](StorageSize count) -> StorageError {
            StorageError error = Written;
            if (output->buffer->remaining() < count) {
                error = flush(output);
                if (error == Written && output->buffer->remaining() < count)
                    error = NoSpace;
            }
            return error;
        };

        StorageError error = Written;
        if (output->buffered && output->buffer) {
            error = reserve(sizeof(uiSaveID));
            if (error == Written) {
                StreamBuffer* active = output->buffer;
                *reinterpret_cast<uint64_t*>(active->cursor) = uiSaveID;
                active->cursor += sizeof(uiSaveID);
            }
        } else {
            error = output->write(sizeof(uiSaveID), &uiSaveID);
        }
        return error == Written;
    }
};

// The closure of SaveMap's per-entry save lambda (captures by reference; inlined here).  src: reasoned
struct MagicEffectApplyFilterSetSaveEntryFunctor
{
    bool* pbretVal;
    const lambda_a93e9d24ccf3292806f50092f1fb0717* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    __forceinline BSContainer::ForEachResult operator()(const ObjectPtr& akKey, const MagicEffectApplyFilterSetPtr& aspValue) const
    {
        *pbretVal = *pbretVal && (*paSaveKeyFunctor)(akKey);
        bool bKeySaved = *pbretVal;
        if (aspValue.pPtr)
            *pbretVal = bKeySaved && aspValue.pPtr->GameScript_MagicEffectApplyFilterSet_Save(*paSaveLoadInterface, *paHandleReaderWriter, *parStorage);
        else
            *pbretVal = bKeySaved && SaveEmptySet(*parStorage);
        return *pbretVal ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// SaveMap<BSTSmartPointer<BSScript::Object>, MagicEffectApplyFilterSet, SortBySaveIDFunctor, <lambda_a93e9d24ccf3292806f50092f1fb0717>>:
// saves the map's size, then each key and its set (an empty set for a null value). The game's name carries the other
// unit's anonymous-namespace tag, so the instantiation is defined by its address.
// src: PC_PDB_2019 0x1412fb770
bool GameScript_SaveMap_2(const BSTHashMap<ObjectPtr, MagicEffectApplyFilterSetPtr, BSTDefaultScatterTable>& aMapToSave, const SortBySaveIDFunctor& aCompareFunctor,
                   const lambda_a93e9d24ccf3292806f50092f1fb0717& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.put(uiSize) == Written;
    if (bretVal) {
        typedef BSTHashMap<ObjectPtr, MagicEffectApplyFilterSetPtr, BSTDefaultScatterTable> MapType;
        MapType::const_iterator it = aMapToSave.begin();
        MapType::Entry* pEnd = aMapToSave.end();
        MagicEffectApplyFilterSetSaveEntryFunctor saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter, &arStorage };
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}
}
}   // namespace f4m_1412fb770

// @f4 0x1412fba10
// GameScript::SaveMap<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_a09b02c15e432f0d980b54733843f1ef>,<lambda_dbb40a797b8255cfdb5a0ed475f612be> >   bgsgamescriptutils.h:172
namespace f4m_1412fba20 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one.
    template <class T>
    BSStorageDefs::ErrorCode Write(const T& aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

namespace BSScript
{
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
namespace Internal
{
class HitRegistrationList;
}

typedef BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> HitRegistrationListPtr;

// The two functors SaveMap is given (their bodies are not used here).  src: PC_PDB_2019 (<lambda_a09b...>, <lambda_dbb4...>)
struct lambda_a09b02c15e432f0d980b54733843f1ef
{
};
struct lambda_dbb40a797b8255cfdb5a0ed475f612be
{
};

// The closure of SaveMap's per-entry save lambda (captures by reference).  src: PC_PDB_2019 (<lambda_afa2e97053b4a3b8869ee8086519c9d1>)
struct lambda_afa2e97053b4a3b8869ee8086519c9d1
{
    bool* pbretVal;
    const lambda_dbb40a797b8255cfdb5a0ed475f612be* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    BSContainer::ForEachResult operator()(const unsigned __int64& akKey, const HitRegistrationListPtr& aspValue) const
    {
        return lambda_afa2e970_op_call(akKey, aspValue);
    }
    // The lambda's operator() (0x1412f1f40); the shared map has no name for it.
    BSContainer::ForEachResult lambda_afa2e970_op_call(const unsigned __int64& akKey, const HitRegistrationListPtr& aspValue) const;
};

// Saves the map's size, then every entry through the save lambda.
template <class Key, class Value, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& aMapToSave,
             const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.Write(uiSize) == BSStorageDefs::kSuccess;
    if (bretVal) {
        lambda_afa2e97053b4a3b8869ee8086519c9d1 saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface,
                                                                &aHandleReaderWriter, &arStorage };
        typedef BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MapType;
        typename MapType::const_iterator it = aMapToSave.begin();
        typename MapType::Entry* pEnd = aMapToSave.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}

// src: PC_PDB_2019 0x1412fba20
template bool SaveMap<unsigned __int64, Internal::HitRegistrationList, lambda_a09b02c15e432f0d980b54733843f1ef,
                      lambda_dbb40a797b8255cfdb5a0ed475f612be>(
    const BSTHashMap<unsigned __int64, HitRegistrationListPtr, BSTDefaultScatterTable>& aMapToSave,
    const lambda_a09b02c15e432f0d980b54733843f1ef& aCompareFunctor, const lambda_dbb40a797b8255cfdb5a0ed475f612be& aSaveKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    BSStorage& arStorage);
}
}   // namespace f4m_1412fba20

// @f4 0x1412fbb60
// GameScript::SaveMap<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_a09b02c15e432f0d980b54733843f1ef>,<lambda_dbb40a797b8255cfdb5a0ed475f612be> >   bgsgamescriptutils.h:172
namespace f4m_1412fbb70 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one.
    template <class T>
    BSStorageDefs::ErrorCode Write(const T& aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

namespace BSScript
{
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
namespace Internal
{
class MagicEffectApplyRegistrationList;
}

typedef BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyRegistrationListPtr;

// The two functors SaveMap is given (their bodies are not used here).  src: PC_PDB_2019 (<lambda_a09b...>, <lambda_dbb4...>)
struct lambda_a09b02c15e432f0d980b54733843f1ef
{
};
struct lambda_dbb40a797b8255cfdb5a0ed475f612be
{
};

// The closure of SaveMap's per-entry save lambda (captures by reference).  src: PDB 1.10.155 (<lambda_8f48773a360e6f58f280288c18a1620c>)
struct lambda_8f48773a360e6f58f280288c18a1620c
{
    bool* pbretVal;
    const lambda_dbb40a797b8255cfdb5a0ed475f612be* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    BSContainer::ForEachResult operator()(const unsigned __int64& akKey, const MagicEffectApplyRegistrationListPtr& aspValue) const
    {
        return lambda_8f48773a_op_call(akKey, aspValue);
    }
    // The lambda's operator() (0x1412f2050); the shared map has no name for it.
    BSContainer::ForEachResult lambda_8f48773a_op_call(const unsigned __int64& akKey, const MagicEffectApplyRegistrationListPtr& aspValue) const;
};

// Saves the map's size, then every entry through the save lambda.
template <class Key, class Value, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& aMapToSave,
             const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.Write(uiSize) == BSStorageDefs::kSuccess;
    if (bretVal) {
        lambda_8f48773a360e6f58f280288c18a1620c saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface,
                                                                &aHandleReaderWriter, &arStorage };
        typedef BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MapType;
        typename MapType::const_iterator it = aMapToSave.begin();
        typename MapType::Entry* pEnd = aMapToSave.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}

// src: PC_PDB_2019 0x1412fbb70
template bool SaveMap<unsigned __int64, Internal::MagicEffectApplyRegistrationList, lambda_a09b02c15e432f0d980b54733843f1ef,
                      lambda_dbb40a797b8255cfdb5a0ed475f612be>(
    const BSTHashMap<unsigned __int64, MagicEffectApplyRegistrationListPtr, BSTDefaultScatterTable>& aMapToSave,
    const lambda_a09b02c15e432f0d980b54733843f1ef& aCompareFunctor, const lambda_dbb40a797b8255cfdb5a0ed475f612be& aSaveKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    BSStorage& arStorage);
}
}   // namespace f4m_1412fbb70

// @f4 0x1412fbcb0
// GameScript::SaveMap<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,<lambda_a09b02c15e432f0d980b54733843f1ef>,<lambda_dbb40a797b8255cfdb5a0ed475f612be> >   bgsgamescriptutils.h:172
namespace f4m_1412fbcc0 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNoError = 0
    };
}

struct BSStorageStreamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    char* m_pCur;

    void WriteUInt32(uint32_t aValue)
    {
        *reinterpret_cast<uint32_t*>(m_pCur) = aValue;
        m_pCur += sizeof(uint32_t);
    }
};

class BSStorage
{
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aSize);

public:
    virtual ~BSStorage();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode Write(size_t aSize, const void* apData);

    BSStorageDefs::ErrorCode WriteUInt32(uint32_t aValue)
    {
        BSStorageDefs::ErrorCode err;
        if (m_bBuffered && m_pBuffer)
        {
            err = PrepareStreamBuffer(sizeof(uint32_t));
            if (err == BSStorageDefs::kNoError)
            {
                m_pBuffer->WriteUInt32(aValue);
            }
        }
        else
        {
            err = Write(sizeof(uint32_t), &aValue);
        }
        return err;
    }

    uint64_t unk08;
    BSStorageStreamBuffer* m_pBuffer;
    bool m_bBuffered;
};

namespace BSScript
{
    class IVMSaveLoadInterface;

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual void VFunc1();
        virtual bool SaveHandle(BSStorage& arStorage, unsigned __int64 aHandle) const;
    };
}

namespace GameScript
{
    bool SaveEmptySet(BSStorage& arStorage);

    namespace Internal
    {
        class RadiationDamageRegistrationList
        {
        public:
            bool Save(
                const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                BSStorage& arStorage) const;
        };
    }

    struct RadiationDamageEntry
    {
        unsigned __int64 key;
        Internal::RadiationDamageRegistrationList* value;
        RadiationDamageEntry* pNext;
    };

    struct RadiationDamageIterator
    {
        RadiationDamageEntry* pEntry;
        RadiationDamageEntry* pEnd;

        RadiationDamageIterator() : pEntry(0), pEnd(0) {}

        void Start(RadiationDamageEntry* apFirst, RadiationDamageEntry* apEnd)
        {
            pEntry = apFirst;
            pEnd = apEnd;
            bool bSearching = true;
            while (bSearching && pEntry < pEnd)
            {
                if (pEntry->pNext != 0)
                {
                    bSearching = false;
                }
                else
                {
                    ++pEntry;
                }
            }
        }

        void Advance()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && pEntry->pNext == 0);
        }
    };

    struct RadiationDamageMap
    {
        uint64_t unk00;
        uint32_t unk08;
        uint32_t m_uiSize;
        uint32_t m_uiFreeCount;
        uint32_t m_uiLastFree;
        const RadiationDamageEntry* m_pSentinel;
        uint64_t unk20;
        RadiationDamageEntry* m_pEntries;

        template <typename Functor>
        void ForEach(Functor& arFunctor) const
        {
            RadiationDamageIterator it;
            if (m_pEntries)
            {
                it.Start(m_pEntries, m_pEntries + m_uiSize);
            }
            RadiationDamageEntry* pEnd = m_pEntries ? (m_pEntries + m_uiSize) : 0;

            int eResult = 1;
            while (it.pEntry != pEnd && eResult == 1)
            {
                eResult = arFunctor(*it.pEntry);
                it.Advance();
            }
        }
    };

    struct CompareFunctor
    {
    };

    struct SaveKeyFunctor
    {
        const BSScript::IHandleReaderWriter* m_pHandleReaderWriter;
        BSStorage* m_pStorage;

        bool operator()(unsigned __int64 aKey) const
        {
            return m_pHandleReaderWriter->SaveHandle(*m_pStorage, aKey);
        }
    };

    // src: PC_PDB_2019 0x1412fbcc0
    bool SaveMap(
        const RadiationDamageMap& aMapToSave,
        const CompareFunctor& aCompareFunctor,
        const SaveKeyFunctor& aSaveKeyFunctor,
        const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
        const BSScript::IHandleReaderWriter& aHandleReaderWriter,
        BSStorage& arStorage)
    {
        (void)aCompareFunctor;

        uint32_t uiCount = aMapToSave.m_uiSize - aMapToSave.m_uiFreeCount;
        bool bSuccess = (arStorage.WriteUInt32(uiCount) == BSStorageDefs::kNoError);
        if (bSuccess)
        {
            auto fn = [&](const RadiationDamageEntry& arEntry) -> int
            {
                bSuccess = bSuccess && aSaveKeyFunctor(arEntry.key);
                if (arEntry.value)
                {
                    bSuccess = bSuccess && arEntry.value->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
                }
                else
                {
                    bSuccess = bSuccess && SaveEmptySet(arStorage);
                }
                return bSuccess ? 1 : 0;
            };
            aMapToSave.ForEach(fn);
        }

        return bSuccess;
    }
}
}   // namespace f4m_1412fbcc0

// @f4 0x1412fbe40
// GameScript::SaveSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::SortBySaveIDFunctor,<lambda_60f920ac204a715cf4ab02b5f252b4df> >   bgsgamescriptutils.h:258
namespace f4m_1412fbe50 {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct SaveBuffer
{
	void* unk00;
	void* unk08;
	char* cursor;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct SaveStream
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	SaveBuffer* buffer;
	bool direct;

	template <class T>
	int Write(const T& a_value);
};

int BSStorage_PrepareStreamBuffer(SaveStream* a_stream, uint32_t a_size);

template <class T>
int SaveStream::Write(const T& a_value)
{
	int result;
	if (direct && buffer)
	{
		result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (result == 0)
		{
			SaveBuffer* out = buffer;
			*reinterpret_cast<T*>(out->cursor) = a_value;
			out->cursor += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner
{
	void* unk00;
	EntryPool pool;

	bool GameScript_SaveSet(void* a_unused, void* a_entry, SaveStream* a_stream);
};

struct Entry;

void BSTScatterTableBase_ForEachImpl_8(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to BSTScatterTableBase_ForEachImpl_8.
bool PoolOwner::GameScript_SaveSet(void* a_unused, void* a_entry, SaveStream* a_stream)
{
	bool ok = a_stream->Write(pool.FreeCount()) == 0;
	if (ok)
		BSTScatterTableBase_ForEachImpl_8(&pool, static_cast<Entry*>(a_entry));
	return ok;
}
}   // namespace f4m_1412fbe50

// @f4 0x1412fbee0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:438
namespace f4m_1412fbef0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    void IncRef() throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
};
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (the key-only storage policy of a scatter-table set)
struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// A set's entry holds the key only (16 bytes: key, next).
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}
    const Value& GetValue() const { return key; }
    void SetValue(const Value&) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->GetValue());
                        pCurrent->SetValue(aValue);
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_t;
typedef BSTScatterTableTraits<ObjectPtr_t, ObjectPtr_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr_t, ObjectPtr_t, BSTSetKeyValuePolicy> >, 8>
    ObjectSetTraits_t;
typedef BSTScatterTableKernel<ObjectSetTraits_t> ObjectSetKernel_t;

// src: PC_PDB_2019 0x1412fbef0
template bool ObjectSetKernel_t::SetAt<ObjectSetKernel_t::NoOpPreviousValueFunctor>(
    ObjectSetKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectSetKernel_t::Key& aKey, const ObjectSetKernel_t::Value& aValue, ObjectSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_1412fbef0

// @f4 0x1412fc040
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:438
namespace f4m_1412fc050 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    void IncRef() throw();   // Q14: declared nothrow so the /EHsc build inlines the empty-bucket entry with no exception frame, as the game does
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the allocator's block first, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace GameScript
{
namespace
{
class HitFilter;

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet, 32 bytes: reference count, then the filters)
class HitFilterSet
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;                                   // 0x00
    BSTArray<HitFilter*, BSTArrayHeapAllocator> FiltersA;       // 0x08
};
}
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment kept copy 0x14000d7d0)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }

    T* pPtr;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_t;
typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr_t;
typedef BSTScatterTableTraits<ObjectPtr_t, HitFilterSetPtr_t, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectPtr_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr_t, HitFilterSetPtr_t, BSTScatterTableDefaultKVStorage> >, 8>
    HitFilterTraits_t;
typedef BSTScatterTableKernel<HitFilterTraits_t> HitFilterKernel_t;

// src: PC_PDB_2019 0x1412fc050
template bool HitFilterKernel_t::SetAt<HitFilterKernel_t::NoOpPreviousValueFunctor>(
    HitFilterKernel_t::Entry* apTable, unsigned int auiHashValue, const HitFilterKernel_t::Key& aKey, const HitFilterKernel_t::Value& aValue, HitFilterKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_1412fc050

// @f4 0x1412fc1f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:438
namespace f4m_1412fc200 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    void IncRef() throw();   // Q14: declared nothrow so the /EHsc build inlines the empty-bucket entry with no exception frame, as the game does
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the allocator's block first, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace GameScript
{
namespace
{
class MagicEffectApplyFilter;

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MagicEffectApplyFilterSet, 32 bytes: reference count, then the filters)
class MagicEffectApplyFilterSet
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;                                   // 0x00
    BSTArray<MagicEffectApplyFilter*, BSTArrayHeapAllocator> FiltersA;       // 0x08
};
}
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment kept copy 0x14000d7d0)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }

    T* pPtr;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_t;
typedef BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyFilterSetPtr_t;
typedef BSTScatterTableTraits<ObjectPtr_t, MagicEffectApplyFilterSetPtr_t, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectPtr_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr_t, MagicEffectApplyFilterSetPtr_t, BSTScatterTableDefaultKVStorage> >, 8>
    MagicEffectApplyFilterTraits_t;
typedef BSTScatterTableKernel<MagicEffectApplyFilterTraits_t> MagicEffectApplyFilterKernel_t;

// src: PC_PDB_2019 0x1412fc200
template bool MagicEffectApplyFilterKernel_t::SetAt<MagicEffectApplyFilterKernel_t::NoOpPreviousValueFunctor>(
    MagicEffectApplyFilterKernel_t::Entry* apTable, unsigned int auiHashValue, const MagicEffectApplyFilterKernel_t::Key& aKey, const MagicEffectApplyFilterKernel_t::Value& aValue, MagicEffectApplyFilterKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_1412fc200

// @f4 0x1412fc3a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:438
namespace f4m_1412fc3b0 {
struct RefObj_1412fc3b0 {
    volatile long refCount;
};

struct SmartPtr_1412fc3b0 {
    RefObj_1412fc3b0* ptr;
    SmartPtr_1412fc3b0(const SmartPtr_1412fc3b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412fc3b0 {
    uint64_t key;
    SmartPtr_1412fc3b0 value;
    ScatterEntry_1412fc3b0* next;
    ScatterEntry_1412fc3b0(const uint64_t& newKey, const SmartPtr_1412fc3b0& newValue, ScatterEntry_1412fc3b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412fc3b0;
extern ScatterEntry_1412fc3b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1412fc3b0* table, ScatterEntry_1412fc3b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_4(SmartPtr_1412fc3b0* dst, const SmartPtr_1412fc3b0* src);

struct ScatterTable_1412fc3b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412fc3b0* sentinel;
    bool SetAt(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable_1412fc3b0::SetAt(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412fc3b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412fc3b0* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_4(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412fc3b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1412fc3b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412fc3b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412fc3b0), entry, sizeof(ScatterEntry_1412fc3b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412fc3b0

// @f4 0x1412fc540
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:438
namespace f4m_1412fc550 {
struct RefObj_1412fc3b0 {
    volatile long refCount;
};

struct SmartPtr_1412fc3b0 {
    RefObj_1412fc3b0* ptr;
    SmartPtr_1412fc3b0(const SmartPtr_1412fc3b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412fc3b0 {
    uint64_t key;
    SmartPtr_1412fc3b0 value;
    ScatterEntry_1412fc3b0* next;
    ScatterEntry_1412fc3b0(const uint64_t& newKey, const SmartPtr_1412fc3b0& newValue, ScatterEntry_1412fc3b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412fc3b0;
extern ScatterEntry_1412fc3b0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1412fc3b0* table, ScatterEntry_1412fc3b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(SmartPtr_1412fc3b0* dst, const SmartPtr_1412fc3b0* src);

struct ScatterTable_1412fc3b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412fc3b0* sentinel;
    bool BSTScatterTableKernel_SetAt_2(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable_1412fc3b0::BSTScatterTableKernel_SetAt_2(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412fc3b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412fc3b0* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412fc3b0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1412fc3b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412fc3b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412fc3b0), entry, sizeof(ScatterEntry_1412fc3b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412fc550

// @f4 0x1412fc6e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:438
namespace f4m_1412fc6f0 {
struct RefObj_1412fc3b0 {
    volatile long refCount;
};

struct SmartPtr_1412fc3b0 {
    RefObj_1412fc3b0* ptr;
    SmartPtr_1412fc3b0(const SmartPtr_1412fc3b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412fc3b0 {
    uint64_t key;
    SmartPtr_1412fc3b0 value;
    ScatterEntry_1412fc3b0* next;
    ScatterEntry_1412fc3b0(const uint64_t& newKey, const SmartPtr_1412fc3b0& newValue, ScatterEntry_1412fc3b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412fc3b0;
extern ScatterEntry_1412fc3b0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1412fc3b0* table, ScatterEntry_1412fc3b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_3(SmartPtr_1412fc3b0* dst, const SmartPtr_1412fc3b0* src);

struct ScatterTable_1412fc3b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412fc3b0* sentinel;
    bool BSTScatterTableKernel_SetAt(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable_1412fc3b0::BSTScatterTableKernel_SetAt(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412fc3b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412fc3b0* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_3(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412fc3b0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1412fc3b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412fc3b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412fc3b0), entry, sizeof(ScatterEntry_1412fc3b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412fc6f0

// @f4 0x1412fc880
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1058
namespace f4m_1412fc890 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1412fc890

// @f4 0x1412fc910
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1058
namespace f4m_1412fc920 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1412fc920

// @f4 0x1412fc9a0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1058
namespace f4m_1412fc9b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_1412fc9b0

// @f4 0x1412fca30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1058
namespace f4m_1412fca40 {
struct Table_1412fca40
{
    char pad00[0x20];
    void* entries;              // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(Table_1412fca40* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash_5(Table_1412fca40* table);

static inline uint32_t Hash_1412fca40(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Inserts the key, growing the table with BSTScatterTableBase_Rehash_5 until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(Table_1412fca40* table, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = Hash_1412fca40(*key);
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_5(table);
}
}   // namespace f4m_1412fca40

// @f4 0x1412fcac0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1058
namespace f4m_1412fcad0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_1412fcad0

// @f4 0x1412fcb50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1058
namespace f4m_1412fcb60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1412fcb60

// @f4 0x1412fd460
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:515
namespace f4m_1412fd2e0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ed38;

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
struct ScriptArrayCallbackImpl_898abd29 {
    explicit ScriptArrayCallbackImpl_898abd29(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d8ed38), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_898abd29_ResetAlloc_1412fd2e0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_898abd29));
    function->impl = new (block) ScriptArrayCallbackImpl_898abd29(*lambda);
}
}   // namespace f4m_1412fd2e0

// @f4 0x1412fd500
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_39ffcfa6da85b565c1035d777af94bf4> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_1412fd510 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec78;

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
struct ScriptArrayCallbackImpl_39ffcfa6 {
    explicit ScriptArrayCallbackImpl_39ffcfa6(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d8ec78), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_39ffcfa6_ResetAlloc_1412fd510(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_39ffcfa6));
    function->impl = new (block) ScriptArrayCallbackImpl_39ffcfa6(*lambda);
}
}   // namespace f4m_1412fd510

// @f4 0x1412fda00
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412fda10 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1412fda10

// @f4 0x1412fda20
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412fda30 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412fda30

// @f4 0x1412fde50
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >::   bstscattertable.h:1611
namespace f4m_1412fde60 {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct RefCounted_1412fde60 {
    volatile long refCount;
};

struct Result_1412fde60 {
    void* ptr0;
    RefCounted_1412fde60* ptr8;
};

extern "C" Result_1412fde60* BSTScatterTableDefaultKVStorage_ctor(Result_1412fde60* self, void** src, RefCounted_1412fde60** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    RefCounted_1412fde60* r = *src2;
    self->ptr8 = r;
    RefCounted_1412fde60* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace f4m_1412fde60

// @f4 0x1412fdea0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bstscattertable.h:1611
namespace f4m_1412fdeb0 {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct RefCounted_1412fde60 {
    volatile long refCount;
};

struct Result_1412fde60 {
    void* ptr0;
    RefCounted_1412fde60* ptr8;
};

extern "C" Result_1412fde60* BSTScatterTableDefaultKVStorage_ctor_2(Result_1412fde60* self, void** src, RefCounted_1412fde60** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    RefCounted_1412fde60* r = *src2;
    self->ptr8 = r;
    RefCounted_1412fde60* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace f4m_1412fdeb0

// @f4 0x1412fdf50
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy>::BSTScatterTableEntry<B   bstscattertable.h:70
namespace f4m_1412fdf60 {
extern "C" void BSScript_Object_IncRef(void* self);

struct FUN_1412fdf60_Result {
    void* unk00;
    void* unk08;
};

extern "C" FUN_1412fdf60_Result* BSTScatterTableEntry_ctor(FUN_1412fdf60_Result* self, void* param_rdx, void** param_r8)
{
    void* value = *param_r8;
    self->unk00 = value;
    if (*param_r8 != nullptr) {
        BSScript_Object_IncRef(*param_r8);
        self->unk08 = param_rdx;
    } else {
        self->unk08 = param_rdx;
    }
    return self;
}
}   // namespace f4m_1412fdf60

// @f4 0x1412fdfa0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BSTScatterTabl   bstscattertable.h:70
namespace f4m_1412fdfb0 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_2(char* arg0, char* arg1, char* arg2, char* arg3)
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
}   // namespace f4m_1412fdfb0

// @f4 0x1412fe000
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:70
namespace f4m_1412fe010 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_3(char* arg0, char* arg1, char* arg2, char* arg3)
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
}   // namespace f4m_1412fe010

// @f4 0x1412fe220
// BSTSetKeyValuePolicy<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::BSTSetKeyValuePolicy<BSTSmartPointer<BSScr   bstset.h:29
namespace f4m_1412fe230 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSetKeyValuePolicy_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    return arg0;
}
}   // namespace f4m_1412fe230

// @f4 0x1412fe4c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06ae58094c6c7679c62733e817acbeee> >::CachedErrorMessageImpl<<lambda_06ae58094c6c7679c62733e817acbeee> >   bsscripterrorlogger.h:159
namespace f4m_1412fe4d0 {
extern char DAT_142d8eba8;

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
    object->vtable = &DAT_142d8eba8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe4d0

// @f4 0x1412fe500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_12ff1bd31f77080f55398b412c956589> >::CachedErrorMessageImpl<<lambda_12ff1bd31f77080f55398b412c956589> >   bsscripterrorlogger.h:159
namespace f4m_1412fe510 {
extern char DAT_142d8eb90;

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
    object->vtable = &DAT_142d8eb90;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe510

// @f4 0x1412fe540
// BSScript::Internal::CachedErrorMessageImpl<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >::CachedErrorMessageImpl<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >   bsscripterrorlogger.h:159
namespace f4m_1412fe550 {
extern char DAT_142d8eb78;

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
    object->vtable = &DAT_142d8eb78;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe550

// @f4 0x1412fe580
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5894798851f4b1104f739189ff021882> >::CachedErrorMessageImpl<<lambda_5894798851f4b1104f739189ff021882> >   bsscripterrorlogger.h:159
namespace f4m_1412fe590 {
extern char DAT_142d8ebd8;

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
    object->vtable = &DAT_142d8ebd8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe590

// @f4 0x1412fe5c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >   bsscripterrorlogger.h:159
namespace f4m_1412fe5d0 {
extern char DAT_142d8ebc0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8ebc0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe5d0

// @f4 0x1412fea20
// GameScript::`anonymous namespace'::HitFilterSet::HitFilterSet   bgsgamescriptcombateventhandler.cpp:421
namespace f4m_1412fea30 {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker1412fea30 {
    uint32_t value;
    Array array;

    Tracker1412fea30();
};

Tracker1412fea30::Tracker1412fea30()
    : value(0)
{
}
}   // namespace f4m_1412fea30

// @f4 0x1412fead0
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::MagicEffectApplyFilterSet   bgsgamescriptcombateventhandler.cpp:709
namespace f4m_1412feae0 {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker1412feae0 {
    uint32_t value;
    Array array;

    Tracker1412feae0();
};

Tracker1412feae0::Tracker1412feae0()
    : value(0)
{
}
}   // namespace f4m_1412feae0

// @f4 0x1412feb60
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::~BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412feb70 {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_HitFilterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412feb70

// @f4 0x1412feba0
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::~BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412febb0 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412febb0

// @f4 0x1412feea0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >::
namespace f4m_1412feeb0 {
extern "C" void GameScript_HitFilterSet_scalar_deleting_destructor(void* self, int flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct FUN_1412feeb0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(FUN_1412feeb0_Struct* self)
{
    void* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(ref)) == 0) {
            GameScript_HitFilterSet_scalar_deleting_destructor(ref, 1);
        }
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        if (BSScript_Object_DecRef(obj) == 0) {
            BSScript_Object_dtor(obj);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412feeb0

// @f4 0x1412fef20
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive
namespace f4m_1412fef30 {
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(void* self, int flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct FUN_1412feeb0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_2(FUN_1412feeb0_Struct* self)
{
    void* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(ref)) == 0) {
            GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(ref, 1);
        }
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        if (BSScript_Object_DecRef(obj) == 0) {
            BSScript_Object_dtor(obj);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412fef30

// @f4 0x1412fefa0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSma
namespace f4m_1412fefb0 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_4(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_5();
struct SharedBlock_1412fefb0 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_1412fefb0 { void* owner; SharedBlock_1412fefb0* block; void Release(); };
void SharedHolder_1412fefb0::Release() { SharedBlock_1412fefb0* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_4(b->data, &BSTScatterTableKernel_NoOpFunctor_5, true); if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_1412fefb0

// @f4 0x1412ff000
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned _
namespace f4m_1412ff010 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_6(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_6();
struct SharedBlock_1412ff010 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_1412ff010 { void* owner; SharedBlock_1412ff010* block; void Release(); };
void SharedHolder_1412ff010::Release() { SharedBlock_1412ff010* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_6(b->data, &BSTScatterTableKernel_NoOpFunctor_6, true); if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_1412ff010

// @f4 0x1412ff060
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned __
namespace f4m_1412ff070 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_5(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_4();
struct SharedBlock_1412ff070 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_1412ff070 { void* owner; SharedBlock_1412ff070* block; void Release(); };
void SharedHolder_1412ff070::Release() { SharedBlock_1412ff070* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_5(b->data, &BSTScatterTableKernel_NoOpFunctor_4, true); if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_1412ff070

// @f4 0x1412ff0c0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy>::~BSTScatterTableEntry<   bstscattertable.h:73
namespace f4m_1412ff0d0 {
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_4(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    if (value1 != 0) {
        uint32_t result2 = BSScript_Object_DecRef(value1);
        if (result2 == 0) {
            BSScript_Object_dtor(value1);
            uint32_t value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value1, 0);
        }
        return;
    }
}
}   // namespace f4m_1412ff0d0

// @f4 0x1412ff150
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned __int   bstscattertable.h:73
namespace f4m_1412ff160 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_5(void* entry, void* value);
void BSTScatterTableBase_KillTable_4(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_4(&block->map, BSTScatterTableKernel_NoOpFunctor_5, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412ff160

// @f4 0x1412ff1c0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<u   bstscattertable.h:73
namespace f4m_1412ff1d0 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap_1412ff1d0;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_6(void* entry, void* value);
void BSTScatterTableBase_KillTable_6(SharedMap_1412ff1d0* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_1412ff1d0 {
    uint64_t unk00;
};

struct SharedMapBlock_1412ff1d0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_1412ff1d0 map;
};

struct SharedMapHandle_1412ff1d0 {
    uint64_t unk00;
    SharedMapBlock_1412ff1d0* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_2(SharedMapHandle_1412ff1d0* handle)
{
    SharedMapBlock_1412ff1d0* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_6(&block->map, BSTScatterTableKernel_NoOpFunctor_6, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412ff1d0

// @f4 0x1412ff230
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<un   bstscattertable.h:73
namespace f4m_1412ff240 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap_1412ff240;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_4(void* entry, void* value);
void BSTScatterTableBase_KillTable_5(SharedMap_1412ff240* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_1412ff240 {
    uint64_t unk00;
};

struct SharedMapBlock_1412ff240 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_1412ff240 map;
};

struct SharedMapHandle_1412ff240 {
    uint64_t unk00;
    SharedMapBlock_1412ff240* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_3(SharedMapHandle_1412ff240* handle)
{
    SharedMapBlock_1412ff240* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_5(&block->map, BSTScatterTableKernel_NoOpFunctor_4, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412ff240

// @f4 0x1412ff3a0
// BSTSetKeyValuePolicy<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::~BSTSetKeyValuePolicy<BSTSmartPointer<BSSc   bstset.h:31
namespace f4m_1412ff3b0 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412d0420_Struct
{
    void* unk00;
};

extern "C" void BSTSetKeyValuePolicy_dtor(FUN_1412d0420_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(ptr) != 0) {
        return;
    }
    BSScript_Object_dtor(ptr);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412ff3b0

// @f4 0x1412ff450
// BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412ff460 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_7[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_4(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_4(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_7, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412ff460

// @f4 0x1412ff4d0
// BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusi   bstsmartpointer.h:165
namespace f4m_1412ff4e0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_8[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_6(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_2(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_6(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_8, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412ff4e0

// @f4 0x1412ff530
// BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusive   bstsmartpointer.h:165
namespace f4m_1412ff540 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_9[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_5(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_3(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_5(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_9, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412ff540

// @f4 0x1412ff590
// BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::~BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScri   bstscrapfunction.h:95
namespace f4m_1412ff5a0 {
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
}   // namespace f4m_1412ff5a0

// @f4 0x1412ff5e0
// BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::~BSTThreadScrapFunction<void __cdecl(BSTSmartPoi   bstscrapfunction.h:95
namespace f4m_1412ff5f0 {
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
}   // namespace f4m_1412ff5f0

// @f4 0x1412ff630
// BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::~BSTThreadScrapFunction<void __cdecl(BSTSmartPoin   bstscrapfunction.h:95
namespace f4m_1412ff640 {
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
}   // namespace f4m_1412ff640

// @f4 0x1412ff6e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06ae58094c6c7679c62733e817acbeee> >::~CachedErrorMessageImpl<<lambda_06ae58094c6c7679c62733e817acbeee> >
namespace f4m_1412ff6f0 {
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
}   // namespace f4m_1412ff6f0

// @f4 0x1412ff700
// BSScript::Internal::CachedErrorMessageImpl<<lambda_12ff1bd31f77080f55398b412c956589> >::~CachedErrorMessageImpl<<lambda_12ff1bd31f77080f55398b412c956589> >
namespace f4m_1412ff710 {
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
}   // namespace f4m_1412ff710

// @f4 0x1412ff720
// BSScript::Internal::CachedErrorMessageImpl<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >::~CachedErrorMessageImpl<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >
namespace f4m_1412ff730 {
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
}   // namespace f4m_1412ff730

// @f4 0x1412ff740
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5894798851f4b1104f739189ff021882> >::~CachedErrorMessageImpl<<lambda_5894798851f4b1104f739189ff021882> >
namespace f4m_1412ff750 {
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
}   // namespace f4m_1412ff750

// @f4 0x1412ff760
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >::~CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >
namespace f4m_1412ff770 {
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
}   // namespace f4m_1412ff770

// @f4 0x1412ff780
// GameScript::DispatchAndClean<GameScript::Internal::HitRegistrationList>::~DispatchAndClean<GameScript::Internal::HitRegistrationList>   bgsgamescriptutils.h:368
namespace f4m_1412ff790 {
extern "C" void* DAT_142d8ea50;
extern "C" void* DAT_142c51f78;

typedef void (*FUN_VTABLE_FUNC_1412ff790)(void*, uint8_t);

struct Node_1412ff790 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_1412ff790* next;
};

struct Obj_1412ff790 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_1412ff790 node;
};

extern "C" void GameScript_DispatchAndClean_dtor(Obj_1412ff790* self)
{
    Node_1412ff790* node = &self->node;
    self->vtable = &DAT_142d8ea50;

    Node_1412ff790* p = node->next;
    if (p != nullptr) {
        FUN_VTABLE_FUNC_1412ff790 fn = reinterpret_cast<FUN_VTABLE_FUNC_1412ff790>(
            reinterpret_cast<void**>(p->vtable)[4]);
        fn(p, p != node ? 1 : 0);
        node->next = nullptr;
    }

    p = node->next;
    if (p != nullptr) {
        FUN_VTABLE_FUNC_1412ff790 fn = reinterpret_cast<FUN_VTABLE_FUNC_1412ff790>(
            reinterpret_cast<void**>(p->vtable)[4]);
        fn(p, p != node ? 1 : 0);
        node->next = nullptr;
    }

    self->vtable = &DAT_142c51f78;
}
}   // namespace f4m_1412ff790

// @f4 0x1412ff7f0
// GameScript::DispatchAndClean<GameScript::Internal::MagicEffectApplyRegistrationList>::~DispatchAndClean<GameScript::Internal::MagicEffectApplyRegistrationList>   bgsgamescriptutils.h:368
namespace f4m_1412ff800 {
extern "C" void* DAT_142d8ea68;
extern "C" void* DAT_142c51f78;

struct Cls_1412ff800 {
    void* vtable;
    uint8_t unk08[0x10];
    void* vtable18;
    uint8_t unk20[0x10];
    void* ptr30;
};

extern "C" void GameScript_DispatchAndClean_dtor_2(Cls_1412ff800* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x18;
    self->vtable = &DAT_142d8ea68;
    void* p = *reinterpret_cast<void**>(base + 0x18);
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    p = *reinterpret_cast<void**>(base + 0x18);
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    self->vtable = &DAT_142c51f78;
}
}   // namespace f4m_1412ff800

// @f4 0x1412ff900
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<voi   functional:515
namespace f4m_1412ff910 {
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
}   // namespace f4m_1412ff910

// @f4 0x1412ff930
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_F   functional:515
namespace f4m_1412ff940 {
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
}   // namespace f4m_1412ff940

// @f4 0x1412ff960
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Fu   functional:515
namespace f4m_1412ff970 {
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
}   // namespace f4m_1412ff970

// @f4 0x1412ff9f0
// std::function<void __cdecl(BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::~function<void __cdecl(BSTSmartPointer<GameScript::Internal::HitRegist   functional:637
namespace f4m_1412ffa00 {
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
}   // namespace f4m_1412ffa00

// @f4 0x1412ffa40
// std::function<void __cdecl(BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::~function<void __cdecl(BSTSmartPointer<GameScript::Intern   functional:637
namespace f4m_1412ffa50 {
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
}   // namespace f4m_1412ffa50

// @f4 0x1412ffa90
// std::function<void __cdecl(BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &)>::~function<void __cdecl(BSTSmartPointer<GameScript::Interna   functional:637
namespace f4m_1412ffaa0 {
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
}   // namespace f4m_1412ffaa0

// @f4 0x1412ffb40
// GameScript::`anonymous namespace'::HitFilterSet::~HitFilterSet
namespace f4m_1412ffb50 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void GameScript_HitFilterSet_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace f4m_1412ffb50

// @f4 0x1412ffbf0
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::~MagicEffectApplyFilterSet
namespace f4m_1412ffc00 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void GameScript_MagicEffectApplyFilterSet_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace f4m_1412ffc00

// @f4 0x1412ffc90
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BSTScatterTabl   bstscattertable.h:75
namespace f4m_1412ffca0 {
extern "C" void BSTSmartPointer_op_assign(void* self);
extern "C" void GameScript_HitFilterSet_scalar_deleting_destructor(void* self, int32_t flag);

struct RefCounted_1412d0550 {
    volatile long refCount;
};

struct Obj_1412d0550 {
    uint64_t unk00;
    RefCounted_1412d0550* ptr08;
    uint64_t unk10;
};

extern "C" Obj_1412d0550* BSTScatterTableEntry_op_assign(Obj_1412d0550* self, Obj_1412d0550* other)
{
    BSTSmartPointer_op_assign(self);

    RefCounted_1412d0550* src = other->ptr08;
    RefCounted_1412d0550* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_HitFilterSet_scalar_deleting_destructor(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1412ffca0

// @f4 0x1412ffcf0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:75
namespace f4m_1412ffd00 {
extern "C" void BSTSmartPointer_op_assign(void* self);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(void* self, int32_t flag);

struct RefCounted_1412d0550 {
    volatile long refCount;
};

struct Obj_1412d0550 {
    uint64_t unk00;
    RefCounted_1412d0550* ptr08;
    uint64_t unk10;
};

extern "C" Obj_1412d0550* BSTScatterTableEntry_op_assign_2(Obj_1412d0550* self, Obj_1412d0550* other)
{
    BSTSmartPointer_op_assign(self);

    RefCounted_1412d0550* src = other->ptr08;
    RefCounted_1412d0550* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1412ffd00

// @f4 0x1412ffd50
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1412ffd60 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_op_assign_4(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_op_assign_3(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_op_assign_4(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ffd60

// @f4 0x1412ffd90
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1412ffda0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_op_assign_2(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_op_assign_4(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_op_assign_2(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ffda0

// @f4 0x1412ffdd0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1412ffde0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_op_assign_3(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_op_assign_5(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_op_assign_3(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ffde0

// @f4 0x1412ffe10
// BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412ffe20 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void GameScript_HitFilterSet_scalar_deleting_destructor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_op_assign_5(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                GameScript_HitFilterSet_scalar_deleting_destructor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_1412ffe20

// @f4 0x1412ffe50
// BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412ffe60 {
void GameScript_HitFilterSet_scalar_deleting_destructor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_op_assign_6(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                GameScript_HitFilterSet_scalar_deleting_destructor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412ffe60

// @f4 0x1412ffe90
// BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412ffea0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_5;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_4(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_4(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_4(previous->payload, &BSTScatterTableKernel_NoOpFunctor_5, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412ffea0

// @f4 0x1412fff10
// BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412fff20 {
// BSTSmartPointer_op_assign_7: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_5 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_5(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_4(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_4(BSTScatterTableKernel_NoOpFunctor_5, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign_7(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign_7(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1412fff20

// @f4 0x1412fff90
// BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412fffa0 {
// BSTSmartPointer_op_assign_8: counted-pointer assignment: takes a reference on the new object, then drops
// the old one (destroying it with the last reference).

struct CountedBlock
{
    void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(unsigned int a_flags);

    long refCount;
};

struct CountedBlockPtr
{
    CountedBlockPtr* BSTSmartPointer_op_assign_8(const CountedBlockPtr& a_other);

    CountedBlock* ptr;
};

CountedBlockPtr* CountedBlockPtr::BSTSmartPointer_op_assign_8(const CountedBlockPtr& a_other)
{
    CountedBlock* incoming = a_other.ptr;
    CountedBlock* old = ptr;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        ptr = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(1);
        }
    }
    return this;
}
}   // namespace f4m_1412fffa0

// @f4 0x1412fffd0
// BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412fffe0 {
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(void* self, uint32_t flag);

struct RefCounted_1412fffe0 {
    long refCount;
};

extern "C" RefCounted_1412fffe0** BSTSmartPointer_op_assign_9(RefCounted_1412fffe0** self, RefCounted_1412fffe0* ptr)
{
    RefCounted_1412fffe0* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(old, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412fffe0

// @f4 0x141300010
// BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141300020 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_6;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_6(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_2(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_6(previous->payload, &BSTScatterTableKernel_NoOpFunctor_6, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141300020

// @f4 0x141300090
// BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1413000a0 {
// BSTSmartPointer_op_assign_10: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_6 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_6(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_6(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_6(BSTScatterTableKernel_NoOpFunctor_6, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign_10(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign_10(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413000a0

// @f4 0x141300110
// BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141300120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_4;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_5(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_3(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_5(previous->payload, &BSTScatterTableKernel_NoOpFunctor_4, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141300120

// @f4 0x141300190
// BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1413001a0 {
// BSTSmartPointer_op_assign_11: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_4 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_4(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_5(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_5(BSTScatterTableKernel_NoOpFunctor_4, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign_11(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign_11(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413001a0

// @f4 0x141300770
// GameScript::DispatchAndClean<GameScript::Internal::HitRegistrationList>::operator()   bgsgamescriptutils.h:374
namespace f4m_141300780 {
extern "C" const char* BGSRefAlias_CollType;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class HitRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void GameScript_GetFromMapCallAndClear_5(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300780
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::HitRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == BGSRefAlias_CollType)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        GameScript_GetFromMapCallAndClear_5(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_141300780

// @f4 0x1413007f0
// GameScript::DispatchAndClean<GameScript::Internal::MagicEffectApplyRegistrationList>::operator()   bgsgamescriptutils.h:374
namespace f4m_141300800 {
extern "C" const char* BGSRefAlias_CollType;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class MagicEffectApplyRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void GameScript_GetFromMapCallAndClear_6(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300800
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::MagicEffectApplyRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == BGSRefAlias_CollType)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        GameScript_GetFromMapCallAndClear_6(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_141300800

// @f4 0x141300870
// GameScript::DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList>::operator()   bgsgamescriptutils.h:374
namespace f4m_141300880 {
extern "C" const char* BGSRefAlias_CollType;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class RadiationDamageRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void GameScript_GetFromMapCallAndClear_7(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300880
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::RadiationDamageRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == BGSRefAlias_CollType)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        GameScript_GetFromMapCallAndClear_7(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_141300880

// @f4 0x141300920
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_141300930 {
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
}   // namespace f4m_141300930

// @f4 0x141300940
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::ope   functional:515
namespace f4m_141300950 {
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
}   // namespace f4m_141300950

// @f4 0x141300960
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::oper   functional:515
namespace f4m_141300970 {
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

void std_Func_class_op_call_3(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_141300970

// @f4 0x1413009f0
// BSTEventSink<BGSRadiationDamageEvent>::`scalar deleting destructor'
namespace f4m_141300a00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSRadiationDamageEvent;

// src: RTTI (BSTEventSink<BGSRadiationDamageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSRadiationDamageEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141300a00

// @f4 0x141300a40
// BSTEventSink<TESMagicEffectApplyEvent>::`scalar deleting destructor'
namespace f4m_141300a50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESMagicEffectApplyEvent;

// src: RTTI (BSTEventSink<TESMagicEffectApplyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TESMagicEffectApplyEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141300a50

// @f4 0x141300a90
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy>::`scalar deleting destr
namespace f4m_141300aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Object_dtor(void*);
int BSScript_Object_DecRef(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    if (value != 0)
    {
        int result = BSScript_Object_DecRef(value, apArg2);
        if (result == 0)
        {
            BSScript_Object_dtor(value);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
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
}   // namespace f4m_141300aa0

// @f4 0x141300b40
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BSTScatterTabl
namespace f4m_141300b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_141300b50

// @f4 0x141300ba0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRefCount>,B
namespace f4m_141300bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_2(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_141300bb0

// @f4 0x141300c00
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141300c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor(apArg1, apArg2);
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
}   // namespace f4m_141300c10

// @f4 0x141300c60
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destru
namespace f4m_141300c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_141300c70

// @f4 0x141300cc0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destruc
namespace f4m_141300cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_141300cd0

// @f4 0x141300d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06ae58094c6c7679c62733e817acbeee> >::`scalar deleting destructor'
namespace f4m_141300d30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300d30 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300d30* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141300d30* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300d30* CachedErrorMessageImpl141300d30::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141300d30

// @f4 0x141300d90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_12ff1bd31f77080f55398b412c956589> >::`scalar deleting destructor'
namespace f4m_141300da0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300da0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300da0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141300da0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300da0* CachedErrorMessageImpl141300da0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141300da0

// @f4 0x141300e00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >::`scalar deleting destructor'
namespace f4m_141300e10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300e10 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300e10* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141300e10* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300e10* CachedErrorMessageImpl141300e10::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141300e10

// @f4 0x141300e70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5894798851f4b1104f739189ff021882> >::`scalar deleting destructor'
namespace f4m_141300e80 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300e80 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300e80* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141300e80* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300e80* CachedErrorMessageImpl141300e80::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141300e80

// @f4 0x141300ee0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >::`scalar deleting destructor'
namespace f4m_141300ef0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300ef0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300ef0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141300ef0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300ef0* CachedErrorMessageImpl141300ef0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141300ef0

// @f4 0x141300f50
// GameScript::DispatchAndClean<GameScript::Internal::HitRegistrationList>::`scalar deleting destructor'
namespace f4m_141300f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_DispatchAndClean_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_DispatchAndClean_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_DispatchAndClean_dtor(apArg1, apArg2);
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
}   // namespace f4m_141300f60

// @f4 0x141300fb0
// GameScript::DispatchAndClean<GameScript::Internal::MagicEffectApplyRegistrationList>::`scalar deleting destructor'
namespace f4m_141300fc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_DispatchAndClean_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_DispatchAndClean_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    GameScript_DispatchAndClean_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_141300fc0

// @f4 0x141301010
// GameScript::DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList>::`scalar deleting destructor'
namespace f4m_141301020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_DispatchAndClean_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_DispatchAndClean_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    GameScript_DispatchAndClean_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_141301020

// @f4 0x141301070
// std::_Func_base<void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting
namespace f4m_141301080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eab8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d8eab8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301080

// @f4 0x1413010c0
// std::_Func_base<void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_1413010d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eaf8[];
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
    *self = DAT_142d8eaf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413010d0

// @f4 0x141301110
// std::_Func_base<void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scal
namespace f4m_141301120 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eb38[];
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
    *self = DAT_142d8eb38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301120

// @f4 0x141301160
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141301170 {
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

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301170

// @f4 0x1413011b0
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1413011c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eaf8[];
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
    *self = DAT_142d8eaf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413011c0

// @f4 0x141301200
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141301210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eab8[];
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
    *self = DAT_142d8eab8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301210

// @f4 0x141301250
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi
namespace f4m_141301260 {
extern const unsigned char DAT_142d8eb38[];  // base vtable (_Func_base)
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned int *fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// std::_Func_impl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
void *std_Func_impl_scalar_deleting_destructor_4(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142d8eb38;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_141301260

// @f4 0x1413012a0
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive
namespace f4m_1413012b0 {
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
}   // namespace f4m_1413012b0

// @f4 0x1413012f0
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin
namespace f4m_141301300 {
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

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301300

// @f4 0x141301340
// GameScript::CombatEventHandler::`scalar deleting destructor'
namespace f4m_141301350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_CombatEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_CombatEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_CombatEventHandler_dtor(apArg1, apArg2);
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
}   // namespace f4m_141301350

// @f4 0x1413013a0
// GameScript::`anonymous namespace'::HitFilterSet::`scalar deleting destructor'
namespace f4m_1413013b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1413013b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1413013b0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1413013b0
{
public:
    void* GameScript_HitFilterSet_scalar_deleting_destructor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_1413013b0<void*> items;    // 0x08
};

void* Holder_1413013b0::GameScript_HitFilterSet_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_1413013b0::~Holder_1413013b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1413013b0

// @f4 0x141301430
// GameScript::Internal::HitRegistrationList::`scalar deleting destructor'
namespace f4m_141301440 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_5(void* member);
void BSTScatterTableBase_KillTable_4(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* Internal_HitRegistrationList_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_4(object->members, BSTScatterTableKernel_NoOpFunctor_5, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141301440

// @f4 0x1413014a0
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::`scalar deleting destructor'
namespace f4m_1413014b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1413014b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1413014b0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1413014b0
{
public:
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_1413014b0<void*> items;    // 0x08
};

void* Holder_1413014b0::GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_1413014b0::~Holder_1413014b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1413014b0

// @f4 0x141301530
// GameScript::Internal::MagicEffectApplyRegistrationList::`scalar deleting destructor'
namespace f4m_141301540 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_6(void* member);
void BSTScatterTableBase_KillTable_6(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* Internal_MagicEffectApplyRegistrationList_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_6(object->members, BSTScatterTableKernel_NoOpFunctor_6, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141301540

// @f4 0x1413015a0
// GameScript::Internal::RadiationDamageRegistrationList::`scalar deleting destructor'
namespace f4m_1413015b0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_4(void* member);
void BSTScatterTableBase_KillTable_5(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* Internal_RadiationDamageRegistrationList_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_5(object->members, BSTScatterTableKernel_NoOpFunctor_4, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413015b0

// @f4 0x141301660
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141301670 {
// GameScript::`anonymous_namespace'::HitFilter
struct GameScript_Anonymous_namespace_HitFilter {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
};

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Anonymous_namespace_HitFilter& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Anonymous_namespace_HitFilterArray::Add(const GameScript_Anonymous_namespace_HitFilter& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Anonymous_namespace_HitFilter));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Anonymous_namespace_HitFilter*>(data)[index]) GameScript_Anonymous_namespace_HitFilter(item);
    }
    return index;
}
}   // namespace f4m_141301670

// @f4 0x1413016f0
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141301700 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_141301700

// @f4 0x141301770
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141301780 {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_HitFilterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(GameScript::`anonymous_namespace'::HitFilter) */);
}
}   // namespace f4m_141301780

// @f4 0x1413017b0
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1413017c0 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::`anonymous_namespace'::MagicEffectApplyFilter) */);
}
}   // namespace f4m_1413017c0

// @f4 0x1413017f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePo   bstscattertable.h:1665
namespace f4m_141301800 {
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

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301800

// @f4 0x141301840
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntr   bstscattertable.h:1665
namespace f4m_141301850 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301850

// @f4 0x141301890
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSma   bstscattertable.h:1665
namespace f4m_1413018a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413018a0

// @f4 0x1413018e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Alloc   bstscattertable.h:1665
namespace f4m_1413018f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413018f0

// @f4 0x141301930
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStor   bstscattertable.h:1665
namespace f4m_141301940 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301940

// @f4 0x141301980
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1665
namespace f4m_141301990 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301990

// @f4 0x141301cb0
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141301cc0 {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_HitFilterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141301cc0

// @f4 0x141301ce0
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141301cf0 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141301cf0

// @f4 0x141301dd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:209
namespace f4m_141301de0 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry(char* arg0, char* arg1, char* arg2)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        char* value2 = *reinterpret_cast<char**>(arg2);
        if (value2 != 0) {
            BSScript_Object_IncRef(value2);
        }
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
    }
}
}   // namespace f4m_141301de0

// @f4 0x141301e10
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:209
namespace f4m_141301e20 {
struct TargetObject
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

void BSScript_Object_IncRef(void* ptr);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_2(TargetObject* object, void* value, void** source, void** refCount)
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
}   // namespace f4m_141301e20

// @f4 0x141301e70
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:209
namespace f4m_141301e80 {
struct Resource;
struct CallbackTarget;

void BSScript_Object_IncRef(Resource* resource);

struct ResourceRef
{
    Resource* resource;

    void CopyFrom(const ResourceRef& source)
    {
        resource = source.resource;
        if (source.resource)
            BSScript_Object_IncRef(source.resource);
    }
};

struct CallbackRefCount
{
    long references;
};

struct CallbackLifetime
{
    CallbackRefCount* count;

    void CopyFrom(const CallbackLifetime& source)
    {
        count = source.count;
        if (source.count)
            _InterlockedIncrement(&source.count->references);
    }
};

struct ResourceCallback
{
    ResourceRef resource;
    CallbackLifetime lifetime;
    CallbackTarget* target;
};

void BSTScatterTableKernel_ConstructEntry_3(ResourceCallback* destination, CallbackTarget* target, const ResourceRef& resource, const CallbackLifetime& lifetime)
{
    if (destination)
    {
        destination->resource.CopyFrom(resource);
        destination->lifetime.CopyFrom(lifetime);
        destination->target = target;
    }
}
}   // namespace f4m_141301e80

// @f4 0x141301f60
// BSScript::TypeTraits<BGSProjectile const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_141301f70 {
void BSScript_Internal_CreateVarFromValue_3(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_3(apThis);
	return apThis;
}
}   // namespace f4m_141301f70

// @f4 0x141301f80
// BSScript::TypeTraits<EffectSetting const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_141301f90 {
void BSScript_Internal_CreateVarFromValue_4(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_4(apThis);
	return apThis;
}
}   // namespace f4m_141301f90

// @f4 0x141301fa0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePo   bstscattertable.h:1666
namespace f4m_141301fb0 {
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
}   // namespace f4m_141301fb0

// @f4 0x141301fe0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntr   bstscattertable.h:1666
namespace f4m_141301ff0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141301ff0

// @f4 0x141302020
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSma   bstscattertable.h:1666
namespace f4m_141302030 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141302030

// @f4 0x141302060
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deall   bstscattertable.h:1666
namespace f4m_141302070 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141302070

// @f4 0x1413020a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStor   bstscattertable.h:1666
namespace f4m_1413020b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413020b0

// @f4 0x1413020e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1666
namespace f4m_1413020f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413020f0

// @f4 0x1413023b0
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BST   bsthashmap.h:211
namespace f4m_1413023c0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1413023c0

// @f4 0x141302410
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bsthashmap.h:211
namespace f4m_141302420 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141302420

// @f4 0x1413024a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:301
namespace f4m_1413024b0 {
// Hash table lookup: walks the chain of the bucket the hash selects and returns the entry holding the key, or null.

struct KeyedEntry
{
	uint64_t key;        // 00
	void* value;         // 08
	KeyedEntry* next;    // 10 (null: bucket unused)
};

struct KeyedTable
{
	KeyedEntry* BSTScatterTableKernel_GetAt_6(KeyedEntry* a_entries, uint32_t a_hash, const uint64_t& a_key);

	uint32_t unk00;        // 00
	uint32_t capacity;     // 04
	uint32_t unk08;        // 08
	uint32_t unk0C;        // 0C
	KeyedEntry* eolPtr;    // 10
};

KeyedEntry* KeyedTable::BSTScatterTableKernel_GetAt_6(KeyedEntry* a_entries, uint32_t a_hash, const uint64_t& a_key)
{
	KeyedEntry* result = 0;
	if (a_entries) {
		KeyedEntry* entry = &a_entries[a_hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == a_key) {
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != eolPtr);
		}
	}
	return result;
}
}   // namespace f4m_1413024b0

// @f4 0x141302500
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:301
namespace f4m_141302510 {
struct ScatterEntry
{
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    ScatterEntry* endOfChain;

    ScatterEntry* BSTScatterTableKernel_GetAt_7(ScatterEntry* buckets, uint32_t hash, const void* const& key) const;
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetAt_7(ScatterEntry* buckets, uint32_t hash, const void* const& key) const
{
    ScatterEntry* found = 0;
    if (buckets)
    {
        const size_t mask = capacity - 1;
        ScatterEntry* entry = buckets + (mask & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != endOfChain);
        }
    }
    return found;
}
}   // namespace f4m_141302510

// @f4 0x141302560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:301
namespace f4m_141302570 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141302570

// @f4 0x1413025c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:301
namespace f4m_1413025d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1413025d0

// @f4 0x141302620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:301
namespace f4m_141302630 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141302630

// @f4 0x141302680
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1133
namespace f4m_141302690 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141302690
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_141302690::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_141302690* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141302690

// @f4 0x1413026e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1133
namespace f4m_1413026f0 {
// BSTScatterTableBase_GetAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1413026f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value);
};

void Table_1413026f0::BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value)
{
	Table_1413026f0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_3(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1413026f0

// @f4 0x141302740
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1133
namespace f4m_141302750 {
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

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_4(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_3(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_4(destination, &found->value);
    return result;
}
}   // namespace f4m_141302750

// @f4 0x1413027e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1133
namespace f4m_1413027f0 {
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

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_2(destination, &found->value);
    return result;
}
}   // namespace f4m_1413027f0

// @f4 0x141302880
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1133
namespace f4m_141302890 {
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

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_3(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_5(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_3(destination, &found->value);
    return result;
}
}   // namespace f4m_141302890

// @f4 0x141302940
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06ae58094c6c7679c62733e817acbeee> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141302950 {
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
extern char DAT_142d8e970[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
void* BSStringT_SPrintF_2(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_142d8e970, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_141302950

// @f4 0x141302a10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_12ff1bd31f77080f55398b412c956589> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141302a20 {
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
extern char DAT_142d8e920[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
void* BSStringT_SPrintF_2(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_142d8e920, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_141302a20

// @f4 0x141302ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_27609e082d300435ef7b7dfc7fa46b5e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141302af0 {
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

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_27609e08_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_27609e08_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141302af0

// @f4 0x141302b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5894798851f4b1104f739189ff021882> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141302b70 {
// src: PC_PDB_2019 0x141302b70
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, from BGSGameScriptCombatEventHandler.cpp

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

struct CombatEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sCombat Events:", apPrefix);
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

class CachedErrorMessageImpl_58947988 : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    CombatEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t DAT_1458d4178;          // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // empty BSFixedString
void QEmptyString_2_destroy_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedErrorMessageImpl_58947988::GetErrorMsg(BSFixedString& arMessage) const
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
}   // namespace f4m_141302b70

// @f4 0x141302c30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5f801f6d325daef8830fe3a0b0f34d4f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141302c40 {
// BSScript::Internal::CachedErrorMessageImpl<lambda>::vftable[1]  // src: RTTI
class BSFixedString {
public:
    const char* value;
    __declspec(nothrow) BSFixedString(const char* s);
    __declspec(nothrow) BSFixedString& operator=(const char* s);
};

struct VTableHeader {
    const void* first;
};
struct CallbackRef {
    VTableHeader* vtbl;
};
struct CachedErrorMessageImpl {
    void* reserved;
    CallbackRef* callback;
    BSFixedString message;
};

struct FormatBuffer {
    char text[1024];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(nullptr), length(0) {}
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    __declspec(nothrow) void QEmptyString_2_destroy_empty_2();
    extern const char DAT_142d8e9e0[];
    __declspec(nothrow) void atexit_f(void (*fn)());
    __declspec(nothrow) void BSStringT_SPrintF_2(FormatBuffer* buffer, const char* format, uint64_t arg);
    __declspec(nothrow) BSFixedString& BSFixedString_op_assign(BSFixedString& dst, const BSFixedString& src);
}

__declspec(nothrow) BSFixedString& Internal_CachedErrorMessageImpl_GetErrorMsg_4(CachedErrorMessageImpl* self, BSFixedString& out)
{
    const char* fallback = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        ::new (&DAT_1458d4170) BSFixedString(fallback);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->message.value == DAT_1458d4170.value) {
        FormatBuffer buf;
        BSStringT_SPrintF_2(&buf, DAT_142d8e9e0, (uint64_t)self->callback->vtbl->first);
        self->message = buf.result ? buf.result : fallback;
    }
    return BSFixedString_op_assign(out, self->message);
}
}   // namespace f4m_141302c40

// @f4 0x141302d60
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:236
namespace f4m_141302d70 {
struct HashEntry_141302d70
{
    uint64_t value;     // 00
    HashEntry_141302d70* next;    // 08
};

struct HashTable_141302d70
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141302d70* BSTScatterTableKernel_GetNewEntry_4(HashTable_141302d70* table, HashEntry_141302d70* entries)
{
    HashEntry_141302d70* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141302d70* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141302d70

// @f4 0x141302db0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:236
namespace f4m_141302dc0 {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::`anonymous_namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::`anonymous_namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141302dc0

// @f4 0x141302e10
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:236
namespace f4m_141302e20 {
struct ScatterSlot
{
    uint64_t key;
    uint64_t value;
    ScatterSlot* next;
};

struct ScatterTableState
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterSlot* BSTScatterTableKernel_GetNewEntry_5(ScatterSlot* entries);
};

ScatterSlot* ScatterTableState::BSTScatterTableKernel_GetNewEntry_5(ScatterSlot* entries)
{
    const uint32_t available = freeCount;
    ScatterSlot* result = 0;
    if (available)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterSlot* entry = &entries[freeHint];
            if (!entry->next)
                result = entry;
        }
        while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace f4m_141302e20

// @f4 0x141302e70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:236
namespace f4m_141302e80 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141302e80

// @f4 0x141302ed0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:236
namespace f4m_141302ee0 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141302ee0

// @f4 0x141302f30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:236
namespace f4m_141302f40 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141302f40

// @f4 0x141303090
// BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::Hash   bstscattertable.h:1634
namespace f4m_1413030a0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1413030a0

// @f4 0x141303330
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141303340 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize28(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x28);
}
}   // namespace f4m_141303340

// @f4 0x141303360
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141303370 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GameScript::`anonymous_namespace'::MagicEffectApplyFilter) */);
}
}   // namespace f4m_141303370

// @f4 0x141303390
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:148
namespace f4m_1413033a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1413033a0

// @f4 0x1413033a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:148
namespace f4m_1413033b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1413033b0

// @f4 0x1413033b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:148
namespace f4m_1413033c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_1413033c0

// @f4 0x1413033c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:148
namespace f4m_1413033d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_10()
{
}
}   // namespace f4m_1413033d0

// @f4 0x1413033d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:148
namespace f4m_1413033e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_11()
{
}
}   // namespace f4m_1413033e0

// @f4 0x1413033e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:148
namespace f4m_1413033f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_1413033f0

// @f4 0x1413033f0
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::QCaster   bgsgamescriptcombateventhandler.cpp:627
namespace f4m_141303400 {
// Returns the pointer the given holder starts with.
void* GameScript_MagicEffectApplyFilter_QCaster(void* const* holder)
{
    return *holder;
}
}   // namespace f4m_141303400

// @f4 0x141303400
// GameScript::`anonymous namespace'::HitFilter::QCause   bgsgamescriptcombateventhandler.cpp:279
namespace f4m_141303410 {
// The object whose first pointer this returns (src: reasoned name).
struct UnkObject_141303410
{
    void* unk00;
};

void* GameScript_HitFilter_QCause(UnkObject_141303410* object)
{
    return object->unk00;
}
}   // namespace f4m_141303410

// @f4 0x141303410
// GameScript::`anonymous namespace'::HitFilterSet::QEmpty   bgsgamescriptcombateventhandler.cpp:432
namespace f4m_141303420 {
struct Self141303420 {
    void* f00; void* f08; void* f10;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x18 is zero
bool GameScript_HitFilterSet_QEmpty(Self141303420* self)
{
    return !self->value;
}
}   // namespace f4m_141303420

// @f4 0x141303420
// GameScript::Internal::HitRegistrationList::QEmpty   bgsgamescriptcombateventhandler.cpp:907
namespace f4m_141303430 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141303430
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool Internal_HitRegistrationList_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141303430::Internal_HitRegistrationList_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141303430

// @f4 0x141303430
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::QEmpty   bgsgamescriptcombateventhandler.cpp:716
namespace f4m_141303440 {
// src: reasoned - negated dword field test at 0x18
bool GameScript_MagicEffectApplyFilterSet_QEmpty(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}
}   // namespace f4m_141303440

// @f4 0x141303440
// GameScript::Internal::MagicEffectApplyRegistrationList::QEmpty   bgsgamescriptcombateventhandler.cpp:1135
namespace f4m_141303450 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141303450
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool Internal_MagicEffectApplyRegistrationList_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141303450::Internal_MagicEffectApplyRegistrationList_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141303450

// @f4 0x141303450
// GameScript::Internal::RadiationDamageRegistrationList::QEmpty   bgsgamescriptcombateventhandler.cpp:1330
namespace f4m_141303460 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141303460
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool Internal_RadiationDamageRegistrationList_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141303460::Internal_RadiationDamageRegistrationList_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141303460

// @f4 0x141303460
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141303470 {
extern char DAT_145adcbb0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145adcbb0;
}
}   // namespace f4m_141303470

// @f4 0x141303470
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >::   bstscattertable.h:1615
namespace f4m_141303480 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141303480

// @f4 0x141303480
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bstscattertable.h:1615
namespace f4m_141303490 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_141303490

// @f4 0x141303490
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1413034a0 {
void* BSTScatterTableDefaultKVStorage_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_1413034a0

// @f4 0x1413034a0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1413034b0 {
void* BSTScatterTableDefaultKVStorage_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_1413034b0

// @f4 0x1413034b0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1413034c0 {
void* BSTScatterTableDefaultKVStorage_QKey_5(void* value)
{
    return value;
}
}   // namespace f4m_1413034c0

// @f4 0x1413034c0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_1413034d0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1413034d0

// @f4 0x1413034d0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BSTScatterTabl   bstscattertable.h:77
namespace f4m_1413034e0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1413034e0

// @f4 0x1413034e0
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:77
namespace f4m_1413034f0 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_1413034f0

// @f4 0x1413034f0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141303500 {
void* BSTScatterTableEntry_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141303500

// @f4 0x141303500
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141303510 {
void* BSTScatterTableEntry_QKey_5(void* value)
{
    return value;
}
}   // namespace f4m_141303510

// @f4 0x141303510
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141303520 {
void* BSTScatterTableEntry_QKey_6(void* value)
{
    return value;
}
}   // namespace f4m_141303520

// @f4 0x141303520
// BSTSetKeyValuePolicy<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::QKey   bstset.h:32
namespace f4m_141303530 {
void* BSTSetKeyValuePolicy_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141303530

// @f4 0x141303530
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BST   bsthashmap.h:309
namespace f4m_141303540 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303540

// @f4 0x141303540
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bsthashmap.h:309
namespace f4m_141303550 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303550

// @f4 0x141303550
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<Gam   bsthashmap.h:309
namespace f4m_141303560 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_3(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303560

// @f4 0x141303560
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSma   bsthashmap.h:309
namespace f4m_141303570 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_4(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303570

// @f4 0x141303570
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmar   bsthashmap.h:309
namespace f4m_141303580 {
struct FUN_141303580_Range {
    uint8_t base[0xc];
    int32_t end;
    int32_t start;
};

// Returns the length of the range (end minus start).
int32_t BSTHashMapBase_QSize_5(FUN_141303580_Range* range)
{
    return range->end - range->start;
}
}   // namespace f4m_141303580

// @f4 0x141303580
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::QSize   bstset.h:91
namespace f4m_141303590 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTSetBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303590

// @f4 0x141303590
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1243
namespace f4m_1413035a0 {
struct Record_1413035a0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1413035a0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035a0

// @f4 0x1413035a0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1243
namespace f4m_1413035b0 {
struct Record_1413035b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_1413035b0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035b0

// @f4 0x1413035b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1243
namespace f4m_1413035c0 {
struct Record_1413035c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_3(const Record_1413035c0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035c0

// @f4 0x1413035c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1243
namespace f4m_1413035d0 {
struct Record_1413035d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_4(const Record_1413035d0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035d0

// @f4 0x1413035d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1243
namespace f4m_1413035e0 {
struct Record_1413035e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_5(const Record_1413035e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035e0

// @f4 0x1413035e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1243
namespace f4m_1413035f0 {
struct Record_1413035f0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_6(const Record_1413035f0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035f0

// @f4 0x1413035f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:163
namespace f4m_141303600 {
extern char DAT_14380b50c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14380b50c;
}
}   // namespace f4m_141303600

// @f4 0x141303600
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:163
namespace f4m_141303610 {
extern char DAT_14380b51c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14380b51c;
}
}   // namespace f4m_141303610

// @f4 0x141303610
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:163
namespace f4m_141303620 {
extern char DAT_14380b520;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_14380b520;
}
}   // namespace f4m_141303620

// @f4 0x141303620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:163
namespace f4m_141303630 {
extern char DAT_14380b510;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_4() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_4() const
{
    return &DAT_14380b510;
}
}   // namespace f4m_141303630

// @f4 0x141303630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:163
namespace f4m_141303640 {
extern char DAT_14380b514;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_5() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_5() const
{
    return &DAT_14380b514;
}
}   // namespace f4m_141303640

// @f4 0x141303640
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:163
namespace f4m_141303650 {
extern char DAT_14380b518;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_6() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_6() const
{
    return &DAT_14380b518;
}
}   // namespace f4m_141303650

// @f4 0x141303650
// BSScript::TypeTraits<BGSProjectile const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_141303660 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 51, &p)) {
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
}   // namespace f4m_141303660

// @f4 0x1413036d0
// BSScript::TypeTraits<EffectSetting const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_1413036e0 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 21, &p)) {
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
}   // namespace f4m_1413036e0

// @f4 0x141303810
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:916
namespace f4m_141303820 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141303820
{
    unsigned __int64 key;
    Entry_FUN_141303820* next;
};

struct Table_FUN_141303820
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141303820* entries;
};

void BSTScatterTableKernel_SetAt_7(Table_FUN_141303820* table, Entry_FUN_141303820* entries, unsigned int hash, Entry_FUN_141303820* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_141303820* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141303820* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141303820* entries = (Entry_FUN_141303820*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141303820), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141303820* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_7(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141303820

// @f4 0x141303920
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:916
namespace f4m_141303930 {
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
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_3(ScatterTable* table)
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
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_8(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303930

// @f4 0x141303a30
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:916
namespace f4m_141303a40 {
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
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_4(ScatterTable* table)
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
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_9(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303a40

// @f4 0x141303b40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:916
namespace f4m_141303b50 {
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
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_5(ScatterTable* table)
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
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_10(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303b50

// @f4 0x141303c50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:916
namespace f4m_141303c60 {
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
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_6(ScatterTable* table)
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
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_11(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303c60

// @f4 0x141303d60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:916
namespace f4m_141303d70 {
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
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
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
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_12(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303d70

// @f4 0x141303e90
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::HitRegistrationList>::Release   bstsmartpointer.h:428
namespace f4m_141303ea0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_4(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_7(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141303ea0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release(Shared141303ea0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_4(shared->contents, BSTScatterTableKernel_NoOpFunctor_7, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141303ea0

// @f4 0x141303f10
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::MagicEffectApplyRegistrationList>::Release   bstsmartpointer.h:428
namespace f4m_141303f20 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_6(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_8(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141303f20 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_2(Shared141303f20* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_6(shared->contents, BSTScatterTableKernel_NoOpFunctor_8, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141303f20

// @f4 0x141303f70
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::RadiationDamageRegistrationList>::Release   bstsmartpointer.h:428
namespace f4m_141303f80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableKernel_NoOpFunctor_4(void* entry);
void BSTScatterTableBase_KillTable_5(void* table, void (*visit)(void* entry), bool clear);

struct Shared_141303f80
{
    volatile long refCount;     // 0x00
    char pad04[0xc];
    char table[0x8];            // 0x10
};

// Drops a reference; the last one clears the table with BSTScatterTableKernel_NoOpFunctor_4 and frees the object.
void BSTSmartPointerIntrusiveRefCount_Release_3(Shared_141303f80* shared)
{
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_5(shared->table, BSTScatterTableKernel_NoOpFunctor_4, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141303f80

// @f4 0x141303fd0
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141303fe0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141303fe0

// @f4 0x141304030
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141304040 {
// An array of 16-byte items.
struct Array_141304040 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_Remove_2(uint32_t index, uint32_t count);
};

// Removes count items starting at index.
void Array_141304040::BSTArray_Remove_2(uint32_t index, uint32_t count)
{
    if (count == size)
    {
        if (data)
        {
            size = 0;
        }
    }
    else
    {
        MoveItems(data, index, index + count, size - index - count, 0x10);
        size -= count;
    }
}
}   // namespace f4m_141304040

// @f4 0x141304090
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>,BST   bsthashmap.h:238
namespace f4m_1413040a0 {
struct HashEntry;

struct ScatterTable
{
    uint32_t capacity;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    bool Remove(const uint64_t& key);
};

struct Registry
{
    void* dispatch;
    ScatterTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

inline bool ScatterTable::Remove(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(this, entries, hash, key, &removedValue);
}

bool BSTHashMapBase_Remove(Registry* registry, const uint64_t& key)
{
    return registry->table.Remove(key);
}
}   // namespace f4m_1413040a0

// @f4 0x1413040e0
// BSTHashMapBase<BSTHashMapTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bsthashmap.h:238
namespace f4m_1413040f0 {
struct UnkTable_1413040f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413040f0
{
    uint64_t unk00;
    UnkTable_1413040f0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_3(UnkTable_1413040f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1413040f0* owner, uint64_t* key)
{
    UnkTable_1413040f0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413040f0

// @f4 0x141304130
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<Gam   bsthashmap.h:238
namespace f4m_141304140 {
struct UnkTable_141304140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141304140
{
    uint64_t unk00;
    UnkTable_141304140 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_4(UnkTable_141304140* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_141304140* owner, uint64_t* key)
{
    UnkTable_141304140* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_4(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141304140

// @f4 0x141304180
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSma   bsthashmap.h:238
namespace f4m_141304190 {
struct UnkTable_141304190
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141304190
{
    uint64_t unk00;
    UnkTable_141304190 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_5(UnkTable_141304190* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_4(UnkOwner_141304190* owner, uint64_t* key)
{
    UnkTable_141304190* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_5(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141304190

// @f4 0x1413041d0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmar   bsthashmap.h:238
namespace f4m_1413041e0 {
struct UnkTable_1413041e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413041e0
{
    uint64_t unk00;
    UnkTable_1413041e0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_6(UnkTable_1413041e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_5(UnkOwner_1413041e0* owner, uint64_t* key)
{
    UnkTable_1413041e0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_6(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413041e0

// @f4 0x141304220
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:691
namespace f4m_141304230 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141304230

// @f4 0x141304240
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:691
namespace f4m_141304250 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_141304250

// @f4 0x141304260
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:691
namespace f4m_141304270 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_141304270

// @f4 0x141304280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:691
namespace f4m_141304290 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_4(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_4(self, a, b, c, scratch);
}
}   // namespace f4m_141304290

// @f4 0x1413042a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:691
namespace f4m_1413042b0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_5(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_5(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_5(self, a, b, c, scratch);
}
}   // namespace f4m_1413042b0

// @f4 0x1413042c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:691
namespace f4m_1413042d0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_6(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_6(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_6(self, a, b, c, scratch);
}
}   // namespace f4m_1413042d0

// @f4 0x1413042e0
// GameScript::Internal::HitRegistrationList::RemoveAllRegistrations   bgsgamescriptcombateventhandler.cpp:903
namespace f4m_1413042f0 {
struct TableEntry_1413042f0;

// A hash table keyed by 64-bit values.
struct Table_1413042f0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_1413042f0* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_1413042f0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_1413042f0 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_2(Table_1413042f0* table, TableEntry_1413042f0* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool Internal_HitRegistrationList_RemoveAllRegistrations(TableOwner_1413042f0* owner, const uint64_t* key)
{
    Table_1413042f0* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1413042f0

// @f4 0x141304330
// GameScript::Internal::MagicEffectApplyRegistrationList::RemoveAllRegistrations   bgsgamescriptcombateventhandler.cpp:1131
namespace f4m_141304340 {
struct TableEntry_141304340;

// A hash table keyed by 64-bit values.
struct Table_141304340
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_141304340* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_141304340
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_141304340 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_3(Table_141304340* table, TableEntry_141304340* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool Internal_MagicEffectApplyRegistrationList_RemoveAllRegistrations(TableOwner_141304340* owner, const uint64_t* key)
{
    Table_141304340* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_141304340

// @f4 0x141304380
// GameScript::Internal::RadiationDamageRegistrationList::RemoveAllRegistrations   bgsgamescriptcombateventhandler.cpp:1326
namespace f4m_141304390 {
struct TableEntry_141304390;

// A hash table keyed by 64-bit values.
struct Table_141304390
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_141304390* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_141304390
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_141304390 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt(Table_141304390* table, TableEntry_141304390* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool Internal_RadiationDamageRegistrationList_RemoveAllRegistrations(TableOwner_141304390* owner, const uint64_t* key)
{
    Table_141304390* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_141304390

// @f4 0x1413043d0
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1413043e0 {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* BSTArray_RemoveAt(FXArray* array, FXIterator* result, volatile ActiveFX* where)
{
    __int64 index = ((const char*)where->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace f4m_1413043e0

// @f4 0x141304490
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1413044a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct FACTION_RANK
{
    uint64_t unk00;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt_1413044a0(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1413044a0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt_1413044a0(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt_1413044a0(BSTArrayIterator<FACTION_RANK>);
}   // namespace f4m_1413044a0

// @f4 0x141304530
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1442
namespace f4m_141304540 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, int seed);
    void BSTScatterTableEntry_op_assign(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor(void* slot);
}

struct Entry_141304540 {
    uint64_t key;
    uint64_t val;
    Entry_141304540* next;
};

struct Iter_141304540 {
    Entry_141304540* cur;
    Entry_141304540* end;
};

struct Table_141304540 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141304540* sentinel;
    uint64_t pad18;
    Entry_141304540* entries;

    Iter_141304540 RemoveAtImpl(Iter_141304540 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141304540
Iter_141304540 Table_141304540::RemoveAtImpl(Iter_141304540 pos)
{
    Entry_141304540* cur = pos.cur;
    if (cur) {
        Entry_141304540* next = cur->next;
        if (next) {
            Entry_141304540* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_141304540* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_op_assign(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSTScatterTableDefaultKVStorage_dtor(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_141304540* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141304540 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141304540

// @f4 0x141304620
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1442
namespace f4m_141304630 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, int seed);
    void BSTScatterTableEntry_op_assign_2(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_2(void* slot);
}

struct Entry_141304630 {
    uint64_t key;
    uint64_t val;
    Entry_141304630* next;
};

struct Iter_141304630 {
    Entry_141304630* cur;
    Entry_141304630* end;
};

struct Table_141304630 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141304630* sentinel;
    uint64_t pad18;
    Entry_141304630* entries;

    Iter_141304630 RemoveAtImpl(Iter_141304630 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141304630
Iter_141304630 Table_141304630::RemoveAtImpl(Iter_141304630 pos)
{
    Entry_141304630* cur = pos.cur;
    if (cur) {
        Entry_141304630* next = cur->next;
        if (next) {
            Entry_141304630* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_141304630* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_op_assign_2(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_2(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_141304630* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141304630 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141304630

// @f4 0x141304710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1442
namespace f4m_141304720 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor(HashEntry* entry);
extern void BSTSmartPointer_op_assign_4(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_op_assign_4(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141304720

// @f4 0x141304810
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1442
namespace f4m_141304820 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor_2(HashEntry* entry);
extern void BSTSmartPointer_op_assign_2(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_2(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_op_assign_2(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_2(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141304820

// @f4 0x141304910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1442
namespace f4m_141304920 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor_3(HashEntry* entry);
extern void BSTSmartPointer_op_assign_3(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_3(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_op_assign_3(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_3(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141304920

// @f4 0x141304a10
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_141304a20 {
struct UnkTable_141304a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141304a20
{
    uint64_t unk00;
    UnkTable_141304a20 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141304a20* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_141304a20* owner, uint64_t* key)
{
    UnkTable_141304a20* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141304a20

// @f4 0x141304a60
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141304a70 {
// BSTArray_RemoveFast: removes the 0x28-byte record an iterator points at from an array without keeping the order: the
// last record (if any follows) moves into its place, the size drops by one, and the iterator to the same place is
// returned (an empty iterator when the array became empty). The array uses include/BSTArray.h; the record and the
// iterator are private stand-ins in own words.

struct Record
{
    uint8_t unknown000[0x28];
};

// A position in an array of records.
class RecordIterator
{
public:
    RecordIterator(Record* record) : record(record) {}
    RecordIterator(const RecordIterator& other) : record(other.record) {}

    Record* record;
};

struct RecordArray
{
    RecordIterator BSTArray_RemoveFast(RecordIterator position);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

RecordIterator RecordArray::BSTArray_RemoveFast(RecordIterator position)
{
    uint32_t index = static_cast<uint32_t>(position.record - data());
    uint32_t tail = base.size - index - 1;
    uint32_t moveCount = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(Record));
    if (--base.size == 0)
        return RecordIterator(0);
    return RecordIterator(data() + index);
}
}   // namespace f4m_141304a70

// @f4 0x141304b10
// BSTArray<GameScript::`anonymous namespace'::HitFilter,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141304b20 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 40);
    array->elements.size -= count;
}
}   // namespace f4m_141304b20

// @f4 0x141304b70
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141304b80 {
namespace GameScript {
namespace {
class MagicEffectApplyFilter {
    unsigned char storage[16];
};
}
}
typedef GameScript::MagicEffectApplyFilter Filter;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<Filter, BSTArrayHeapAllocator> FilterArray;
typedef BSTArrayIterator<Filter> FilterIterator;

template<>
// src: PC_PDB_2019 0x141304b80
FilterIterator FilterArray::RemoveFast(FilterIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(Filter));
    --size;
    return FilterIterator(*this, index);
}
}   // namespace f4m_141304b80

// @f4 0x141304c00
// BSTArray<GameScript::`anonymous namespace'::MagicEffectApplyFilter,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141304c10 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_141304c10

// @f4 0x141304c60
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1159
namespace f4m_141304c70 {
struct HashMap_141304c70
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_141304c70* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141304c70* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304c70

// @f4 0x141304cb0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1159
namespace f4m_141304cc0 {
struct HashEntry;

struct ScatterTable
{
    uint32_t capacity;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

bool BSTScatterTableBase_RemoveImpl_2(ScatterTable* table, const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->entries, hash, key, &removedValue);
}
}   // namespace f4m_141304cc0

// @f4 0x141304d00
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1159
namespace f4m_141304d10 {
struct HashMap_141304d10
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_141304d10* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_141304d10* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304d10

// @f4 0x141304d50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1159
namespace f4m_141304d60 {
struct HashMap_141304d60
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(HashMap_141304d60* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_4(HashMap_141304d60* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_4(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304d60

// @f4 0x141304da0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1159
namespace f4m_141304db0 {
struct HashMap_141304db0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(HashMap_141304db0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_5(HashMap_141304db0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_5(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304db0

// @f4 0x141304df0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1159
namespace f4m_141304e00 {
struct HashMap_141304e00
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_6(HashMap_141304e00* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_6(HashMap_141304e00* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_6(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304e00

// @f4 0x141304e90
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1030
namespace f4m_141304ea0 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_2(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_141304ea0

// @f4 0x141304f50
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1030
namespace f4m_141304f60 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_3(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_141304f60

// @f4 0x141305010
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1030
namespace f4m_141305020 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_4(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_141305020

// @f4 0x1413050d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1030
namespace f4m_1413050e0 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_5(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_1413050e0

// @f4 0x141305190
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1030
namespace f4m_1413051a0 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_1413051a0

// @f4 0x141305340
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >::   bstscattertable.h:1621
namespace f4m_141305350 {
extern "C" void BSTSmartPointer_op_assign(void* self);
extern "C" void GameScript_HitFilterSet_scalar_deleting_destructor(void* self, int flags);

struct FUN_1412d3a60_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set(FUN_1412d3a60_Struct* self, FUN_1412d3a60_Struct* other)
{
    BSTSmartPointer_op_assign(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                GameScript_HitFilterSet_scalar_deleting_destructor(oldRef, 1);
            }
        }
    }
}
}   // namespace f4m_141305350

// @f4 0x141305390
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount> >::   bstscattertable.h:1619
namespace f4m_1413053a0 {
// A reference-counted object: the count lives at offset 0.
struct RefCountedObject {
    volatile long refCount;
};

// A holder whose tracked pointer lives at offset 8.
struct RefCountHolder {
    void* unk00;
    RefCountedObject* tracked;
};

extern "C" void BSTSmartPointer_op_assign(void* a, void* b, void* c, void* d);
extern "C" void GameScript_HitFilterSet_scalar_deleting_destructor(void* object, int reason);

void BSTScatterTableDefaultKVStorage_Set_2(RefCountHolder* holder, void* arg2, RefCountedObject** newSlot, void* arg4)
{
    BSTSmartPointer_op_assign(holder, arg2, newSlot, arg4);

    RefCountedObject* newObject = *newSlot;
    RefCountedObject* oldObject = holder->tracked;
    if (newObject != oldObject) {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        holder->tracked = newObject;
        if (oldObject) {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
                GameScript_HitFilterSet_scalar_deleting_destructor(oldObject, 1);
        }
    }
}
}   // namespace f4m_1413053a0

// @f4 0x1413053e0
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bstscattertable.h:1621
namespace f4m_1413053f0 {
extern "C" void BSTSmartPointer_op_assign(void* self);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(void* self, int flags);

struct FUN_1412d3a60_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set_3(FUN_1412d3a60_Struct* self, FUN_1412d3a60_Struct* other)
{
    BSTSmartPointer_op_assign(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(oldRef, 1);
            }
        }
    }
}
}   // namespace f4m_1413053f0

// @f4 0x141305430
// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointerIntrusive   bstscattertable.h:1619
namespace f4m_141305440 {
// A reference-counted object; the count sits in the first dword.  src: reasoned name
struct RefObject {
    volatile long refCount;  // 0x00
};

// An intrusive pointer to a RefObject.  src: reasoned name
struct RefPtr {
    RefObject* object;  // 0x00
};

// A holder of two such pointers.  src: reasoned name
struct RefHolder {
    RefPtr first;   // 0x00
    RefPtr second;  // 0x08
};

extern "C" void BSTSmartPointer_op_assign(RefHolder* holder, RefPtr* source);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(RefObject* object, int flags);

// Copies both referenced pointers, keeping the reference counts balanced.  src: reasoned name
void RefHolder_Copy(RefHolder* self, RefPtr* first, RefPtr* second)
{
    BSTSmartPointer_op_assign(self, first);

    RefObject* object = second->object;
    RefObject* old = self->second.object;
    if (object != old) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        self->second.object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            GameScript_MagicEffectApplyFilterSet_scalar_deleting_destructor(old, 1);
    }
}
}   // namespace f4m_141305440

// @f4 0x141305590
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,B   bstscattertable.h:370
namespace f4m_1413055a0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_7(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1413055a0

// @f4 0x141305730
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveR   bstscattertable.h:370
namespace f4m_141305740 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141305740

// @f4 0x141305880
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPoin   bstscattertable.h:370
namespace f4m_141305890 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141305890

// @f4 0x1413059d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:370
namespace f4m_1413059e0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1413059e0

// @f4 0x141305b20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:370
namespace f4m_141305b30 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141305b30

// @f4 0x141305c70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BST   bstscattertable.h:370
namespace f4m_141305c80 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141305c80

// @f4 0x141305dc0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1077
namespace f4m_141305dd0 {
struct HashMap_141305dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_141305dd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141305dd0* map);

void BSTScatterTableBase_SetAtImpl_7(HashMap_141305dd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141305dd0

// @f4 0x141305e50
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1077
namespace f4m_141305e60 {
struct HashMap_141305e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_141305e60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_141305e60* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_141305e60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_141305e60

// @f4 0x141305ee0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,BSTSmartPointe   bstscattertable.h:1077
namespace f4m_141305ef0 {
struct HashMap_141305ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_141305ef0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_141305ef0* map);

void BSTScatterTableBase_SetAtImpl_9(HashMap_141305ef0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_141305ef0

// @f4 0x141305f70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1077
namespace f4m_141305f80 {
struct HashMap_141305f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_141305f80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_5(HashMap_141305f80* map);

void BSTScatterTableBase_SetAtImpl_10(HashMap_141305f80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_5(map);
}
}   // namespace f4m_141305f80

// @f4 0x141306000
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1077
namespace f4m_141306010 {
struct HashMap_141306010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141306010* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_141306010* map);

void BSTScatterTableBase_SetAtImpl_11(HashMap_141306010* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_141306010

// @f4 0x141306090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSc   bstscattertable.h:1077
namespace f4m_1413060a0 {
struct HashMap_1413060a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1413060a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1413060a0* map);

void BSTScatterTableBase_SetAtImpl_12(HashMap_1413060a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1413060a0

// @f4 0x141306300
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306310 {
// The scrap allocator std::function uses for its stored callable.  src: RTTI
// (BSTThreadScrapSTLAllocator<void> is in the target's _Func_impl type).
template <class T>
class BSTThreadScrapSTLAllocator {
public:
    BSTThreadScrapSTLAllocator() {}
    ~BSTThreadScrapSTLAllocator() {}
};

// The shared scrap heap and its one-time initialisation state.  src: reasoned name
// (the lazy singleton and heap helpers used across this family).
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
// The std::_Func_impl vtable this callable is stamped with.  src: RTTI
extern "C" char DAT_142d8ec78;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)>:
// a vptr, three captured words and the (empty) scrap allocator.  src: RTTI
struct FuncImpl_141306310 {
    FuncImpl_141306310(const FuncImpl_141306310& other,
                       const BSTThreadScrapSTLAllocator<FuncImpl_141306310>& allocator)
        : vtable(&DAT_142d8ec78),
          capture08(other.capture08),
          capture10(other.capture10),
          capture18(other.capture18)
    {
    }
    void* vtable;
    uint64_t capture08;
    uint64_t capture10;
    uint64_t capture18;
    BSTThreadScrapSTLAllocator<FuncImpl_141306310> allocator;
};

// Virtual slot 0: clone this callable into _Where, or into a fresh block taken
// from this thread's scrap heap when _Where is null.  src: RTTI (slot 0).
void* std_Func_impl_Copy(FuncImpl_141306310* self, void* where)
{
    void* result = where;
    if (!result) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        result = ScrapHeap_Allocate(memory, sizeof(FuncImpl_141306310), __alignof(FuncImpl_141306310));
    }
    if (result)
        ::new (result) FuncImpl_141306310(*self, BSTThreadScrapSTLAllocator<FuncImpl_141306310>());
    return result;
}
}   // namespace f4m_141306310

// @f4 0x141306390
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306430 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8ecb8[];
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
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8ecb8), kCallable(a) {}
};

void* std_Func_impl_Copy_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141306430

// @f4 0x141306450
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413063a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ecf8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6ceeec5bb504410218d413efc75d68ec>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_6ceeec5b_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ecf8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_1413063a0

// @f4 0x1413064e0
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_141306580 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec38;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b3fc61b57caa2aa63196986f3e8b20fc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b3fc61b5_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ec38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_141306580

// @f4 0x141306570
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306610 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8ebf8[];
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
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8ebf8), kCallable(a) {}
};

void* std_Func_impl_Copy_3(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141306610

// @f4 0x141306630
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_1413064f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ed38;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_898abd29_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ed38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1413064f0

// @f4 0x1413066c0
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413066d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_39ffcfa6...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda39ffcfa6FuncImpl
{
    virtual Lambda39ffcfa6FuncImpl* _Copy(void* where) = 0;
    virtual Lambda39ffcfa6FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda39ffcfa6FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda39ffcfa6FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413066d0

// @f4 0x141306720
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306730 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6ceeec5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda6ceeec5bFuncImpl
{
    virtual Lambda6ceeec5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda6ceeec5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6ceeec5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6ceeec5bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141306730

// @f4 0x141306780
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306790 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7afa60fa...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda7afa60faFuncImpl
{
    virtual Lambda7afa60faFuncImpl* _Copy(void* where) = 0;
    virtual Lambda7afa60faFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7afa60faFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda7afa60faFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141306790

// @f4 0x1413067e0
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_1413067f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_898abd29...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda898abd29FuncImpl
{
    virtual Lambda898abd29FuncImpl* _Copy(void* where) = 0;
    virtual Lambda898abd29FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda898abd29FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda898abd29FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413067f0

// @f4 0x141306840
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306850 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b3fc61b5...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdab3fc61b5FuncImpl
{
    virtual Lambdab3fc61b5FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab3fc61b5FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab3fc61b5FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab3fc61b5FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141306850

// @f4 0x1413068a0
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_1413068b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c09462a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac09462a9FuncImpl
{
    virtual Lambdac09462a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac09462a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac09462a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac09462a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413068b0

// @f4 0x141306900
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306910 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_39ffcfa6_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_39ffcfa6_op_call(&apArg1->m8);
}
}   // namespace f4m_141306910

// @f4 0x141306910
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_6ceeec5b_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_6ceeec5b_op_call(&apArg1->m8);
}
}   // namespace f4m_141306920

// @f4 0x141306920
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_7afa60fa_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_7afa60fa_op_call(&apArg1->m8);
}
}   // namespace f4m_141306930

// @f4 0x141306930
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_141306970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_5d868184_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_5d868184_op_call(&apArg1->m8);
}
}   // namespace f4m_141306970

// @f4 0x141306940
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_6b2cf2e7_op_call(void*);

void std_Func_impl_Do_call_5(Object* apArg1)
{
    lambda_6b2cf2e7_op_call(&apArg1->m8);
}
}   // namespace f4m_141306960

// @f4 0x141306950
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_141306940 {
void Internal_RadiationDamageRegistrationList_HandleEvent(void*, void*, void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls Internal_RadiationDamageRegistrationList_HandleEvent).
void std_Func_impl_Do_call_6(void* p0, void* p1)
{
    Internal_RadiationDamageRegistrationList_HandleEvent(*static_cast<void**>(p1), *reinterpret_cast<void**>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8)) + 0x20), *reinterpret_cast<void**>(static_cast<char*>(p0) + 0x10), *reinterpret_cast<uint8_t*>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x18)) + 0x8));
}
}   // namespace f4m_141306940

// @f4 0x141306970
// std::_Callable_base<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>::_Get   xrefwrap:326
namespace f4m_141306980 {
// Returns the object it was given (src: reasoned name).
void* std_Callable_base_Get(void* object)
{
    return object;
}
}   // namespace f4m_141306980

// @f4 0x141306980
// std::_Callable_base<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>::_Get   xrefwrap:321
namespace f4m_141306990 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141306990

// @f4 0x141306990
// std::_Callable_base<<lambda_5d8681848633998c5ca861884ca1c57f>,0>::_Get   xrefwrap:326
namespace f4m_1413069a0 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_1413069a0

// @f4 0x1413069a0
// std::_Callable_base<<lambda_5d8681848633998c5ca861884ca1c57f>,0>::_Get   xrefwrap:321
namespace f4m_1413069b0 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_1413069b0

// @f4 0x1413069b0
// std::_Callable_base<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>::_Get   xrefwrap:326
namespace f4m_1413069c0 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_1413069c0

// @f4 0x1413069c0
// std::_Callable_base<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>::_Get   xrefwrap:321
namespace f4m_1413069d0 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_1413069d0

// @f4 0x1413069d0
// std::_Callable_base<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>::_Get   xrefwrap:326
namespace f4m_1413069e0 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_1413069e0

// @f4 0x1413069e0
// std::_Callable_base<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>::_Get   xrefwrap:321
namespace f4m_1413069f0 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_1413069f0

// @f4 0x1413069f0
// std::_Callable_base<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>::_Get   xrefwrap:326
namespace f4m_141306a00 {
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_141306a00

// @f4 0x141306a00
// std::_Callable_base<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>::_Get   xrefwrap:321
namespace f4m_141306a10 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_141306a10

// @f4 0x141306a10
// std::_Callable_base<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>::_Get   xrefwrap:326
namespace f4m_141306a20 {
void* std_Callable_base_Get_11(void* value)
{
    return value;
}
}   // namespace f4m_141306a20

// @f4 0x141306a20
// std::_Callable_base<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>::_Get   xrefwrap:321
namespace f4m_141306a30 {
void* std_Callable_base_Get_12(void* value)
{
    return value;
}
}   // namespace f4m_141306a30

// @f4 0x141306a30
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306a40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a40

// @f4 0x141306a40
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306a50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a50

// @f4 0x141306a50
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306a60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a60

// @f4 0x141306a60
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_141306a70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a70

// @f4 0x141306a70
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a80

// @f4 0x141306a80
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_141306a90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a90

// @f4 0x141306a90
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_141306aa0 {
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
}   // namespace f4m_141306aa0

// @f4 0x141306aa0
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Lo   functional:515
namespace f4m_141306ab0 {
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
}   // namespace f4m_141306ab0

// @f4 0x141306ab0
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Loc   functional:515
namespace f4m_141306ac0 {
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
}   // namespace f4m_141306ac0

// @f4 0x141306ac0
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306ad0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec78;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_39ffcfa6_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ec78;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_141306ad0

// @f4 0x141306eb0
// std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306ec0 {
// src: reasoned name

extern unsigned char DAT_14380b5b0[];

void* std_Func_impl_Target_type()
{
    return DAT_14380b5b0;
}
}   // namespace f4m_141306ec0

// @f4 0x141306ec0
// std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306ed0 {
// src: reasoned name

extern unsigned char DAT_14380b630[];

void* std_Func_impl_Target_type_2()
{
    return DAT_14380b630;
}
}   // namespace f4m_141306ed0

// @f4 0x141306ed0
// std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141306ee0 {
// src: reasoned name

extern unsigned char DAT_14380b5f0[];

void* std_Func_impl_Target_type_3()
{
    return DAT_14380b5f0;
}
}   // namespace f4m_141306ee0

// @f4 0x141306ee0
// std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPoi   functional:239
namespace f4m_141306ef0 {
// src: reasoned name

extern unsigned char DAT_14380b670[];

void* std_Func_impl_Target_type_4()
{
    return DAT_14380b670;
}
}   // namespace f4m_141306ef0

// @f4 0x141306ef0
// std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusive   functional:239
namespace f4m_141306f00 {
// src: reasoned name

extern unsigned char DAT_14380b570[];

void* std_Func_impl_Target_type_5()
{
    return DAT_14380b570;
}
}   // namespace f4m_141306f00

// @f4 0x141306f00
// std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPoin   functional:239
namespace f4m_141306f10 {
// src: reasoned name

extern unsigned char DAT_14380b530[];

void* std_Func_impl_Target_type_6()
{
    return DAT_14380b530;
}
}   // namespace f4m_141306f10

// @f4 0x141306f10
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_141306f20 {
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
}   // namespace f4m_141306f20

// @f4 0x141306f40
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Ti   functional:515
namespace f4m_141306f50 {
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
}   // namespace f4m_141306f50

// @f4 0x141306f70
// std::_Func_class<void,BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tid   functional:515
namespace f4m_141306f80 {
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
}   // namespace f4m_141306f80

// @f4 0x141306fa0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141306fb0 {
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
}   // namespace f4m_141306fb0

// @f4 0x141306ff0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141307050 {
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
    const size_t bytes = count * 96;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141307050

// @f4 0x141307040
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_141307000 {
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
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141307000

// @f4 0x141307090
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyR   bstscrapstlallocator.h:105
namespace f4m_1413070f0 {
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
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413070f0

// @f4 0x1413070e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationLi   bstscrapstlallocator.h:105
namespace f4m_141307140 {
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
    const size_t bytes = count * 96;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141307140

// @f4 0x141307130
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRe   bstscrapstlallocator.h:105
namespace f4m_1413070a0 {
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
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413070a0

// @f4 0x141307200
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_39ffcfa6da85b565c1035d777af94bf4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141307210 {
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
}   // namespace f4m_141307210

// @f4 0x141307250
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5d8681848633998c5ca861884ca1c57f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141307260 {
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
}   // namespace f4m_141307260

// @f4 0x1413072a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_6b2cf2e771362b4cc24788c5c0674dbe>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413072b0 {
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
}   // namespace f4m_1413072b0

// @f4 0x1413072f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_6ceeec5bb504410218d413efc75d68ec>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::MagicEffectApplyR   bstscrapstlallocator.h:114
namespace f4m_141307300 {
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
}   // namespace f4m_141307300

// @f4 0x141307340
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_7afa60fa4da988fe1a0e7577cf1a647a>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::HitRegistrationLi   bstscrapstlallocator.h:114
namespace f4m_141307350 {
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
}   // namespace f4m_141307350

// @f4 0x141307390
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_898abd2961a84fe7b4220d0b27c32717>,0>,BSTThreadScrapSTLAllocator<void>,void,BSTSmartPointer<GameScript::Internal::RadiationDamageRe   bstscrapstlallocator.h:114
namespace f4m_1413073a0 {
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
}   // namespace f4m_1413073a0

// @f4 0x142ad2b00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad2b10 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad2b10

// @f4 0x142ad2b20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad2b30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad2b30

// @f4 0x142ad2b40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad2b50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad2b50

// @f4 0x142ad2b50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad2b60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad2b60

// @f4 0x142ad2b70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad2b80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad2b80

// @f4 0x142ad2b90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad2ba0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad2ba0

// @f4 0x142ad2bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad2bc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad2bc0

// @f4 0x142ad2bd0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad2be0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad2be0

// @f4 0x142ad2c00
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad2c10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad2c10

// @f4 0x142ad2c30
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnHitEventC''   bgsgamescriptcombateventhandler.cpp:33
namespace f4m_142ad2c40 {
class BSFixedString;

extern BSFixedString sOnHitEventC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void GameScript_destroy_sOnHitEventC();
extern int atexit_f(void (*cleanup)());

void GameScript_init_sOnHitEventC()
{
    BSFixedString_ctor_2(&sOnHitEventC_f, "OnHit");
    atexit_f(GameScript_destroy_sOnHitEventC);
}
}   // namespace f4m_142ad2c40

// @f4 0x142ad2c60
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnMagicEffectApplyEventC''   bgsgamescriptcombateventhandler.cpp:34
namespace f4m_142ad2c70 {
class BSFixedString;

extern BSFixedString sOnMagicEffectApplyEventC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void GameScript_destroy_sOnMagicEffectApplyEventC();
extern int atexit_f(void (*cleanup)());

void GameScript_init_sOnMagicEffectApplyEventC()
{
    BSFixedString_ctor_2(&sOnMagicEffectApplyEventC_f, "OnMagicEffectApply");
    atexit_f(GameScript_destroy_sOnMagicEffectApplyEventC);
}
}   // namespace f4m_142ad2c70

// @f4 0x142ad2c90
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnRadiationDamageEventC''   bgsgamescriptcombateventhandler.cpp:35
namespace f4m_142ad2ca0 {
class BSFixedString;

extern BSFixedString sOnRadiationDamageEventC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void GameScript_destroy_sOnRadiationDamageEventC();
extern int atexit_f(void (*cleanup)());

void GameScript_init_sOnRadiationDamageEventC()
{
    BSFixedString_ctor_2(&sOnRadiationDamageEventC_f, "OnRadiationDamage");
    atexit_f(GameScript_destroy_sOnRadiationDamageEventC);
}
}   // namespace f4m_142ad2ca0

// @f4 0x142ad2cc0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad2cd0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad2cd0

// @f4 0x142ad2cf0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad2d00 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad2d00

// @f4 0x142ad2d20
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad2d30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad2d30

// @f4 0x142ad2d50
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad2d60 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad2d60

// @f4 0x142ad2d80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad2d90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcba4;
extern float DAT_145adcba8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adcba4 = fBS2HkScaleSC_f;
	DAT_145adcba8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad2d90

// @f4 0x142ad2db0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad2dc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcb94;
extern float DAT_145adcb98;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcb94 = fHk2BSScaleSC;
	DAT_145adcb98 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad2dc0

// @f4 0x142bf7120
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf7130 {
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
void DestroyNiPtrArray_142bf7130() {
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
}   // namespace f4m_142bf7130

// @f4 0x142bf71b0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf71c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf71c0

// @f4 0x142bf71c0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf71d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf71d0

// @f4 0x142bf71d0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnHitEventC''
namespace f4m_142bf71e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHitEventC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnHitEventC() { BSFixedString_dtor(&sOnHitEventC_f); }
}   // namespace f4m_142bf71e0

// @f4 0x142bf71e0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnMagicEffectApplyEventC''
namespace f4m_142bf71f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnMagicEffectApplyEventC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnMagicEffectApplyEventC() { BSFixedString_dtor(&sOnMagicEffectApplyEventC_f); }
}   // namespace f4m_142bf71f0

// @f4 0x142bf71f0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnRadiationDamageEventC''
namespace f4m_142bf7200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnRadiationDamageEventC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnRadiationDamageEventC() { BSFixedString_dtor(&sOnRadiationDamageEventC_f); }
}   // namespace f4m_142bf7200

// @f4 0x142bf7200
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf7210

// @f4 0x142bf7210
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf7220

// @f4 0x142bf7220
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf7230

// @f4 0x142bf7230
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf7240
