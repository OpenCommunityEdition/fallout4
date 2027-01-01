#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1407174f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140717500 {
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
}   // namespace f4m_140717500

// @f4 0x140717540
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140717550 {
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
}   // namespace f4m_140717550

// @f4 0x1407175b0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1407175c0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1407175c0

// @f4 0x140717610
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140717620 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140717620;

class Checker_140717620 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140717620* a_item);  // 20
};

struct Callback_140717620 {
    bool*              result;   // 00
    Checker_140717620* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140717620* a_item);
};

uint32_t Callback_140717620::lambda_8070c6ed_op_call(void* a_key, Item_140717620* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140717620

// @f4 0x140717650
// TESPackage::CreatePackage   package.cpp:593
namespace f4m_140717660 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

// src: reasoned name (memory context of this thread)
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (saves the thread's memory context and sets a new one until Restore)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESObjectREFR;
class TESObjectCELL;

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (PTYPE)
enum PTYPE
{
};

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aPackageType);

    // src: symbol map (TESPackage::TESPackage); out of line
    TESPackage* TESPackage_ctor();
    void SetPackType(PTYPE aType);

    uint8_t pad20[0xc8 - 0x20];
};

// src: symbol map (DialoguePackage)
class DialoguePackage : public TESPackage
{
public:
    // src: symbol map (DialoguePackage::DialoguePackage); out of line
    DialoguePackage* DialoguePackage_ctor();

    uint8_t padc8[0xe8 - 0xc8];
};

// src: symbol map (AlarmPackage)
class AlarmPackage : public TESPackage
{
public:
    // src: symbol map (AlarmPackage constructor); out of line
    AlarmPackage* AlarmPackage_ctor();

    uint8_t padc8[0xe0 - 0xc8];
};

// src: symbol map (FleePackage)
class FleePackage : public TESPackage
{
public:
    // src: symbol map (FleePackage::FleePackage); out of line
    FleePackage* FleePackage_ctor(TESObjectREFR* apFleeFrom, TESObjectCELL* apCell, TESObjectREFR* apFleeTo);

    uint8_t padc8[0x100 - 0xc8];
};

// src: symbol map (TrespassPackage)
class TrespassPackage : public TESPackage
{
public:
    // src: symbol map (TrespassPackage::TrespassPackage); out of line
    TrespassPackage* TrespassPackage_ctor();

    uint8_t padc8[0xe8 - 0xc8];
};

// src: symbol map (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    // src: symbol map (SpectatorPackage::SpectatorPackage); out of line
    SpectatorPackage* SpectatorPackage_ctor();

    uint8_t padc8[0x110 - 0xc8];
};

// src: PC_PDB_2019 0x140717660
TESPackage* TESPackage::CreatePackage(PTYPE aPackageType)
{
    FormTypeScope scope(0x70);
    TESPackage* package = 0;
    switch (aPackageType) {
    case 15:
    case 28: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(DialoguePackage));
        package = memory ? static_cast<DialoguePackage*>(memory)->DialoguePackage_ctor() : 0;
        break;
    }
    case 21: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(AlarmPackage));
        package = memory ? static_cast<AlarmPackage*>(memory)->AlarmPackage_ctor() : 0;
        break;
    }
    case 22: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(FleePackage));
        package = memory ? static_cast<FleePackage*>(memory)->FleePackage_ctor(0, 0, 0) : 0;
        break;
    }
    case 23: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(TrespassPackage));
        package = memory ? static_cast<TrespassPackage*>(memory)->TrespassPackage_ctor() : 0;
        break;
    }
    case 24: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(SpectatorPackage));
        package = memory ? static_cast<SpectatorPackage*>(memory)->SpectatorPackage_ctor() : 0;
        break;
    }
    case -1:
    case 9:
    case 17:
    case 45:
        break;
    default: {
        void* memory = GetMemoryManager().Allocate(sizeof(TESPackage), 0, false);
        package = memory ? static_cast<TESPackage*>(memory)->TESPackage_ctor() : 0;
        break;
    }
    }
    if (package)
        package->SetPackType(aPackageType);
    scope.Restore();
    return package;
}
}   // namespace f4m_140717660

// @f4 0x140717810
// TESPackage::TESPackage   package.cpp:502
namespace f4m_140717820 {
struct Member50
{
	char data[0x10];
};

struct Member60
{
	char data[0x18];
};

struct Member78
{
	char data[0x18];
};

struct Member90
{
	char data[0x18];
};

struct Membera8
{
	char data[0x1c];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x35];
	Member50 k50;
	Member60 k60;
	Member78 k78;
	Member90 k90;
	Membera8 ka8;
	unsigned int uc4;
};
void TESForm_ctor(Object* apThis);
extern void* DAT_142cfb9e8[];
void PackageSchedule_ctor(void* apThis);
void TESCondition_ctor(void* apThis);
void PackageEventAction_ctor(void* apThis);
void TESPackage_InitializeData(Object* apThis);

Object* TESPackage_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142cfb9e8;
	PackageSchedule_ctor(&apThis->k50);
	TESCondition_ctor(&apThis->k60);
	PackageEventAction_ctor(&apThis->k78);
	PackageEventAction_ctor(&apThis->k90);
	PackageEventAction_ctor(&apThis->ka8);
	apThis->uc4 = 0;
	apThis->u1a = 0x52;
	TESPackage_InitializeData(apThis);
	return apThis;
}
}   // namespace f4m_140717820

// @f4 0x140717880
// TESPackage::~TESPackage   package.cpp:516
namespace f4m_140717890 {
struct Object;
struct Type_1458cf080;
struct Type_145a73360;

struct Member50_Object
{
	char data[0x10];
};

struct Member60_Object
{
	char data[0x18];
};

struct Member78_Object
{
	char data[0x18];
};

struct Member90_Object
{
	char data[0x18];
};

struct Membera8_Object
{
	char data[0x1c];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0x8];
	unsigned int u20;
	unsigned char u24;
	char pad25[0x2b];
	Member50_Object k50;
	Member60_Object k60;
	Member78_Object k78;
	Member90_Object k90;
	Membera8_Object ka8;
	unsigned int uc4;
};

struct Type_1458cf080
{
	char pad00[0x100d];
	unsigned char u100d;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_1458cf080* DAT_1458cf080;
extern Type_145a73360* pSaveLoadGame;
extern unsigned __int64 DAT_1458cee98;
extern void* DAT_142cfb9e8[];
void ProcessLists_NullOutActorsPackage(unsigned __int64, Object*);
unsigned char TESDataHandler_IsFormIDCreated(Type_1458cf080*, unsigned int);
void TESPackage_ClearData(Object*);
void PackageEventAction_dtor(void*);
void TESCondition_dtor(void*);
void PackageSchedule_dtor(void*);
void TESForm_dtor(Object*);

void TESPackage_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cfb9e8;
	Type_1458cf080* v0;
	v0 = DAT_1458cf080;
	if (!DAT_1458cf080->u100d)
	{
	++apThis->uc4;
	if (((unsigned char)(pSaveLoadGame->u360 >> 1) & 1) || apThis->u24 != 0x1a)
	{
	ProcessLists_NullOutActorsPackage(DAT_1458cee98, apThis);
	}
	--apThis->uc4;
	v0 = DAT_1458cf080;
	}
	unsigned char r1 = TESDataHandler_IsFormIDCreated(v0, apThis->u14);
	if ((unsigned char)r1)
	{
	apThis->u20 = apThis->u20 & 0xfffff7ff;
	}
	TESPackage_ClearData(apThis);
	PackageEventAction_dtor(&apThis->ka8);
	PackageEventAction_dtor(&apThis->k90);
	PackageEventAction_dtor(&apThis->k78);
	TESCondition_dtor(&apThis->k60);
	PackageSchedule_dtor(&apThis->k50);
	TESForm_dtor(apThis);
}
}   // namespace f4m_140717890

// @f4 0x140717940
// TESPackage::SetWaiting   package.cpp:2903
namespace f4m_140717950 {
struct FormRegistry;
extern FormRegistry* DAT_1458cf080;
bool TESDataHandler_IsFormIDCreated(FormRegistry* registry, uint32_t formId);

struct RuntimeForm
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void MarkChanged(uint32_t changeMask);
    virtual void ClearChanged(uint32_t changeMask);

    uintptr_t unknown08;
    uint32_t unknown10;
    uint32_t formId;
    uintptr_t unknown18;
    uint32_t runtimeFlags;

    void TESPackage_SetWaiting(bool enabled);
};

void RuntimeForm::TESPackage_SetWaiting(bool enabled)
{
    if (enabled)
    {
        runtimeFlags |= 0x10000;
        if (!TESDataHandler_IsFormIDCreated(DAT_1458cf080, formId))
            MarkChanged(0x40000000);
    }
    else
    {
        runtimeFlags &= ~0x10000u;
        if (!TESDataHandler_IsFormIDCreated(DAT_1458cf080, formId))
            ClearChanged(0x40000000);
    }
}
}   // namespace f4m_140717950

// @f4 0x1407179c0
// TESPackage::CopyAllFlags   package.cpp:8709
namespace f4m_1407179d0 {
struct PackageOptions {
    unsigned char formData[0x20];
    unsigned int flags;
    unsigned short packageType;
    unsigned char preferredSpeed;
    unsigned char interruptOverride;
    unsigned short interruptFlags;
    unsigned char scheduleData[0x3e];
    void* relatedPackage;
};

template<class T>
inline bool PackageFlag(T flags, unsigned int bit)
{
    return ((flags >> bit) & 1) != 0;
}

template<class T>
inline void SetPackageFlag(T& flags, unsigned int bit, bool enabled)
{
    T mask = static_cast<T>(1u << bit);
    if (enabled)
        flags |= mask;
    else
        flags &= static_cast<T>(~mask);
}

inline bool PackageFlagCleared(unsigned int flags, unsigned int bit)
{
    return !PackageFlag(flags, bit);
}

inline void SetInvertedPackageFlag(unsigned int& flags, unsigned int bit, bool enabled)
{
    if (!enabled)
        flags |= 1u << bit;
    else
        flags &= ~(1u << bit);
}

void TESPackage_CopyAllFlags(PackageOptions& destination, const PackageOptions& source)
{
    SetPackageFlag(destination.interruptFlags, 0, PackageFlag(source.interruptFlags, 0));
    SetPackageFlag(destination.interruptFlags, 1, PackageFlag(source.interruptFlags, 1));
    SetPackageFlag(destination.interruptFlags, 2, PackageFlag(source.interruptFlags, 2));
    SetPackageFlag(destination.interruptFlags, 3, PackageFlag(source.interruptFlags, 3));
    SetPackageFlag(destination.interruptFlags, 4, PackageFlag(source.interruptFlags, 4));
    SetPackageFlag(destination.interruptFlags, 5, PackageFlag(source.interruptFlags, 5));
    SetPackageFlag(destination.interruptFlags, 6, PackageFlag(source.interruptFlags, 6));
    SetPackageFlag(destination.interruptFlags, 7, PackageFlag(source.interruptFlags, 7));
    SetPackageFlag(destination.interruptFlags, 8, PackageFlag(source.interruptFlags, 8));
    SetPackageFlag(destination.interruptFlags, 9, PackageFlag(source.interruptFlags, 9));
    SetPackageFlag(destination.interruptFlags, 10, PackageFlag(source.interruptFlags, 10));
    SetPackageFlag(destination.flags, 23, PackageFlag(source.flags, 23));
    SetPackageFlag(destination.flags, 20, PackageFlag(source.flags, 20));
    SetPackageFlag(destination.flags, 21, PackageFlag(source.flags, 21));
    SetPackageFlag(destination.flags, 13, PackageFlag(source.flags, 13));
    SetPackageFlag(destination.flags, 17, PackageFlag(source.flags, 17));
    SetInvertedPackageFlag(destination.flags, 27, PackageFlagCleared(source.flags, 27));
    destination.relatedPackage = source.relatedPackage;
    SetPackageFlag(destination.flags, 26, PackageFlag(source.flags, 26));
    SetPackageFlag(destination.flags, 22, PackageFlag(source.flags, 22));
    SetPackageFlag(destination.flags, 19, PackageFlag(source.flags, 19));
    SetPackageFlag(destination.flags, 18, PackageFlag(source.flags, 18));
    SetInvertedPackageFlag(destination.flags, 28, PackageFlagCleared(source.flags, 28));
    SetPackageFlag(destination.flags, 29, PackageFlag(source.flags, 29));
    destination.preferredSpeed = source.preferredSpeed;
}
}   // namespace f4m_1407179d0

// @f4 0x140717c50
// TESPackage::GetUnlockDoorsAtStart   package.cpp:649
namespace f4m_140717c60 {
struct Flags
{
	char pad00[0x20];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool TESPackage_GetUnlockDoorsAtStart(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140717c60

// @f4 0x140717c60
// TESPackage::SetUnlockDoorsAtStart   package.cpp:659
namespace f4m_140717c70 {
// TESPackage_SetUnlockDoorsAtStart: sets or clears flag 0x40 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717c70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetUnlockDoorsAtStart(bool a_set);
};

void Object_140717c70::TESPackage_SetUnlockDoorsAtStart(bool a_set)
{
    if (a_set) {
        flags |= 0x40;
    } else {
        flags &= ~0x40u;
    }
}
}   // namespace f4m_140717c70

// @f4 0x140717c80
// TESPackage::GetUnlockDoorsAtEnd   package.cpp:669
namespace f4m_140717c90 {
struct FlagHolder {
    int unk00; int unk04; int unk08; int unk0c;
    int unk10; int unk14; int unk18; int unk1c;
    uint8_t : 7;
    uint8_t flag7 : 1;
    bool TESPackage_GetUnlockDoorsAtEnd() const;
};

bool FlagHolder::TESPackage_GetUnlockDoorsAtEnd() const {
    return flag7;
}
}   // namespace f4m_140717c90

// @f4 0x140717c90
// TESPackage::SetUnlockDoorsAtEnd   package.cpp:679
namespace f4m_140717ca0 {
// TESPackage_SetUnlockDoorsAtEnd: sets or clears flag 0x80 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717ca0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetUnlockDoorsAtEnd(bool a_set);
};

void Object_140717ca0::TESPackage_SetUnlockDoorsAtEnd(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80u;
    }
}
}   // namespace f4m_140717ca0

// @f4 0x140717cb0
// TESPackage::GetOncePerDay   package.cpp:689
namespace f4m_140717cc0 {
// src: RTTI
class TESPackage {
public:
    bool GetOncePerDay();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 10 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::GetOncePerDay()
{
    return ((flags >> 10) & 1) ? true : false;
}
}   // namespace f4m_140717cc0

// @f4 0x140717cc0
// TESPackage::SetOncePerDay   package.cpp:699
namespace f4m_140717cd0 {
// TESPackage_SetOncePerDay: sets or clears flag 0x400 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717cd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetOncePerDay(bool a_set);
};

void Object_140717cd0::TESPackage_SetOncePerDay(bool a_set)
{
    if (a_set) {
        flags |= 0x400;
    } else {
        flags &= ~0x400u;
    }
}
}   // namespace f4m_140717cd0

// @f4 0x140717ce0
// TESPackage::GetIsCreated   package.cpp:2800
namespace f4m_140717cf0 {
// src: RTTI
class TESPackage {
public:
    bool GetIsCreated();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 11 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::GetIsCreated()
{
    return ((flags >> 11) & 1) ? true : false;
}
}   // namespace f4m_140717cf0

// @f4 0x140717cf0
// TESPackage::SetIsCreated   package.cpp:2810
namespace f4m_140717d00 {
// The manager the range query runs through.  src: reasoned name
extern "C" void* DAT_1458cf080;

extern "C" bool TESDataHandler_IsFormIDCreated(void* pManager, uint32_t uiValue);

// The object whose flag word is updated.  src: reasoned name
struct FlagOwner
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uiValue14;    // +0x14
    uint8_t  m_auGap18[0x08];
    uint32_t m_uiFlags20;    // +0x20
};

// Sets or clears the 0x800 flag when the object's id is in the reserved range.
// src: reasoned name
void TESPackage_SetIsCreated(FlagOwner* self, uint8_t bEnable)
{
    if (TESDataHandler_IsFormIDCreated(DAT_1458cf080, self->m_uiValue14))
    {
        if (bEnable)
            self->m_uiFlags20 |= 0x800;
        else
            self->m_uiFlags20 &= ~0x800;
    }
}
}   // namespace f4m_140717d00

// @f4 0x140717d50
// TESPackage::GetLoadIntoFurniture   package.cpp:2825
namespace f4m_140717d60 {
struct Record_140717d60
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int flags;
};

// src: reasoned - returns the inverse of flag bit twelve.
unsigned char IsTwelfthFlagClear(const Record_140717d60* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(static_cast<unsigned char>(~bits) & 1ULL);
}
}   // namespace f4m_140717d60

// @f4 0x140717d70
// TESPackage::SetLoadIntoFurniture   package.cpp:2835
namespace f4m_140717d80 {
struct Flags
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

void TESPackage_SetLoadIntoFurniture(Flags* object, bool enable)
{
    if (enable)
        object->unknown020 &= 0xffffefff;
    else
        object->unknown020 |= 0x1000;
}
}   // namespace f4m_140717d80

// @f4 0x140717d90
// TESPackage::IsScriptPackage   package.cpp:2846
namespace f4m_140717da0 {
// src: RTTI
class TESPackage {
public:
    bool IsScriptPackage();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 14 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::IsScriptPackage()
{
    return ((flags >> 14) & 1) ? true : false;
}
}   // namespace f4m_140717da0

// @f4 0x140717da0
// TESPackage::SetScriptPackage   package.cpp:2856
namespace f4m_140717db0 {
// TESPackage_SetScriptPackage: sets or clears flag 0x4000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717db0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetScriptPackage(bool a_set);
};

void Object_140717db0::TESPackage_SetScriptPackage(bool a_set)
{
    if (a_set) {
        flags |= 0x4000;
    } else {
        flags &= ~0x4000u;
    }
}
}   // namespace f4m_140717db0

// @f4 0x140717dc0
// TESPackage::IsNeverToRun   package.cpp:2868
namespace f4m_140717dd0 {
// src: RTTI
class TESPackage {
public:
    bool IsNeverToRun();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 15 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::IsNeverToRun()
{
    return ((flags >> 15) & 1) ? true : false;
}
}   // namespace f4m_140717dd0

// @f4 0x140717ed0
// TESPackage::GetPackageSecondLocation   package.cpp:1688
namespace f4m_140717ee0 {
class PackageLocation;

struct PACKAGE_DATA {
    uint32_t iPackFlags;        // 0x00
    uint8_t cPackType;          // 0x04
    uint8_t unk05[0xb];
};

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESPackageDataLocation : public TESPackageData {
public:
    PackageLocation* pLocation;     // 0x08
};

class TESPackageDataSecondLocation : public TESPackageData {
public:
    uint64_t unk08;
    PackageLocation* pLocation;     // 0x10
};

class TESPackageDataTwoLocations : public TESPackageData {
public:
    uint64_t unk08;
    uint64_t unk10;
    PackageLocation* pLocation2;    // 0x18
};

class TESPackage {
public:
    PackageLocation* GetPackageSecondLocation();

    uint8_t unk00[0x20];
    PACKAGE_DATA PackData;          // 0x20
    TESPackageData* pPackData;      // 0x30
};

// src: PC_PDB_2019 0x140717ee0
PackageLocation* TESPackage::GetPackageSecondLocation()
{
    if (pPackData && (PackData.cPackType == 15 || PackData.cPackType == 28))
        return static_cast<TESPackageDataTwoLocations*>(pPackData)->pLocation2;
    if (pPackData && PackData.cPackType == 3)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 2)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 9)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 8)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 1)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 16)
        return static_cast<TESPackageDataSecondLocation*>(pPackData)->pLocation;
    return 0;
}
}   // namespace f4m_140717ee0

// @f4 0x140717f50
// TESPackage::GetPackageSearchLocation   package.cpp:1738
namespace f4m_140717f60 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: symbol map (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

class TESPackageData;

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    PackageLocation* GetPackageSearchLocation();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
};

// src: PC_PDB_2019 0x140717f60
PackageLocation* TESPackage::GetPackageSearchLocation()
{
    switch (PackData.cPackType) {
    case 0:
    case 12:
    case 17:
    case 28:
        return pPackLoc;
    case 2:
    case 3:
    case 8:
    case 16:
        {
            PackageLocation* location = GetPackageSecondLocation();
            if (location && location->GetLocType() == 7)
                return pPackLoc;
        }
        return GetPackageSecondLocation();
    }
    return 0;
}
}   // namespace f4m_140717f60

// @f4 0x140717ff0
// TESPackage::GetDialogueTopic   package.cpp:1205
namespace f4m_140718000 {
// The dialogue package data's pointer at +0x10, for package types 0xF and 0x1C only; null otherwise or without data.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESDialoguePackageData; TESPackageData first); fields are named by their offset
class TESDialoguePackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    void* unknown010;      // 10
    unsigned char unknown018[0x9];
    uint8_t unknown021;    // 21
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    void* TESPackage_GetDialogueTopic() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

void* TESPackage::TESPackage_GetDialogueTopic() const
{
    void* result = NULL;
    if (data.packType == 0xF || data.packType == 0x1C)
    {
        const TESDialoguePackageData* dialogue = static_cast<const TESDialoguePackageData*>(packData);
        if (dialogue)
            result = dialogue->unknown010;
    }
    return result;
}
}   // namespace f4m_140718000

// @f4 0x140718020
// TESPackage::GetDialogueNoHeadtrack   package.cpp:1259
namespace f4m_140718030 {
struct PACKAGE_DATA { uint32_t iPackFlags; uint8_t cPackType; uint8_t pad[11]; };
struct TESPackageData { uint8_t pad[0x20]; bool bNoHeadtrack; };
class TESPackage { public: uint8_t pad0[0x20]; PACKAGE_DATA PackData; TESPackageData* pPackData; bool GetDialogueNoHeadtrack(); };
// src: PC_PDB_2019 0x140718030
bool TESPackage::GetDialogueNoHeadtrack() {
bool ret = false; if ((PackData.cPackType == 15 || PackData.cPackType == 28) && pPackData) ret = pPackData->bNoHeadtrack; return ret;
}
}   // namespace f4m_140718030

// @f4 0x140718050
// TESPackage::GetDialogueFOV   package.cpp:1286
namespace f4m_140718060 {
extern float DAT_142c48d60;

float TESPackage_GetDialogueFOV(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x24);
    const float value2 = DAT_142c48d60;
    if (static_cast<uint8_t>(static_cast<uint32_t>(value1)) == 15) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (value3 == 0) {
            return value2;
        }
        const float value4 = *reinterpret_cast<const float*>(value3 + 0x8);
        return value4;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(value1)) != 0x1c) {
        return value2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value3 == 0) {
        return value2;
    }
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x8);
    return value4;
}
}   // namespace f4m_140718060

// @f4 0x140718080
// TESPackage::GetDialogueDoNotControlTarget   package.cpp:1231
namespace f4m_140718090 {
// The dialogue package data's byte at +0x21, for package types 0xF and 0x1C only; zero otherwise or without data.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESDialoguePackageData; TESPackageData first); fields are named by their offset
class TESDialoguePackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    void* unknown010;      // 10
    unsigned char unknown018[0x9];
    uint8_t unknown021;    // 21
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    uint8_t TESPackage_GetDialogueDoNotControlTarget() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

uint8_t TESPackage::TESPackage_GetDialogueDoNotControlTarget() const
{
    uint8_t result = 0;
    if (data.packType == 0xF || data.packType == 0x1C)
    {
        const TESDialoguePackageData* dialogue = static_cast<const TESDialoguePackageData*>(packData);
        if (dialogue)
            result = dialogue->unknown021;
    }
    return result;
}
}   // namespace f4m_140718090

// @f4 0x1407180b0
// TESPackage::GetDialogueSpeakerWalkTalk   package.cpp:1313
namespace f4m_1407180c0 {
struct PACKAGE_DATA
{
    uint32_t iPackFlags;
    uint8_t cPackType;
    uint8_t pad[11];
};

struct TESPackageData
{
    uint8_t pad[0x22];
    bool bSpeakerWalkTalk;
};

class TESPackage
{
public:
    uint8_t pad0[0x20];
    PACKAGE_DATA PackData;
    TESPackageData* pPackData;

    bool GetDialogueSpeakerWalkTalk();
};

// src: PC_PDB_2019 0x1407180c0
bool TESPackage::GetDialogueSpeakerWalkTalk()
{
    bool ret = false;
    if ((PackData.cPackType == 15 || PackData.cPackType == 28) && pPackData)
    {
        ret = pPackData->bSpeakerWalkTalk;
    }
    return ret;
}
}   // namespace f4m_1407180c0

// @f4 0x1407180e0
// TESPackage::GetDialogueSpeakerDistanceTalk   package.cpp:1339
namespace f4m_1407180f0 {
// name: form types 0xf/0x1c

struct TESFormRef {
    uint32_t pad0[9];
    uint8_t typeCode;
    uint8_t pad1[0xb];
    void* form;
};

// src: reasoned name (returns the referenced form's value at +0x24, or 0 for other type codes)
float GetReferencedFormFloat_1407180f0(TESFormRef* ref)
{
    uint8_t typeCode = ref->typeCode;
    if (typeCode == 0xf || typeCode == 0x1c) {
        void* form = ref->form;
        if (form) {
            return *(float*)((char*)form + 0x24);
        }
    }
    return 0.0f;
}
}   // namespace f4m_1407180f0

// @f4 0x140718110
// TESPackage::GetAcquireRadius   package.cpp:1371
namespace f4m_140718120 {
struct TypedValueSource_140718120 {
    char unk00[0x24];
    uint8_t kind;
};

uint32_t TESPackage_GetLocationRadius(TypedValueSource_140718120* source);

bool TESPackage_GetAcquireRadius(TypedValueSource_140718120* source, int unused, float* result)
{
    *result = 0.0f;
    if (source->kind == 0xc) {
        uint32_t value = TESPackage_GetLocationRadius(source);
        *result = (float)value;
        return true;
    }
    return false;
}
}   // namespace f4m_140718120

// @f4 0x140718180
// TESPackage::SetPackType   package.cpp:712
namespace f4m_140718190 {
struct PackageData { virtual ~PackageData(); };
struct PackageLocation { virtual ~PackageLocation(); };
struct PackageTarget;
struct Package {
    char form[0x20];
    unsigned flags;
    signed char type;
    char scheduling[5];
    unsigned short procedureFlags;
    PackageData* data;
    PackageLocation* location;
    PackageTarget* target;
};
extern void* AllocateDefaultAlignedBytes(size_t);
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void*, int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
extern PackageLocation* TESPackage_GetPackageSecondLocation(Package*);
extern void TESPackage_SetPackageSecondLocation(Package*, PackageLocation*);
extern PackageLocation* PackageLocation_ctor(void*);
extern PackageTarget* PackageTarget_ctor(void*);
extern void PackageTarget_dtor(PackageTarget*);
extern int PackageTarget_GetTargType(PackageTarget*);
extern void PackageTarget_SetTargType(PackageTarget*, int);
extern PackageData* TESAmbushPackageData_ctor(void*);
extern PackageData* TESCustomPackageData_ctor(void*);
extern PackageData* TESDialoguePackageData_ctor(void*);
extern PackageData* TESEatPackageData_ctor(void*);
extern PackageData* TESEscortPackageData_ctor(void*);
extern PackageData* TESFollowPackageData_ctor(void*);
extern PackageData* TESPatrolPackageData_ctor(void*);
extern PackageData* TESUseItemPackageData_ctor(void*);
extern PackageData* TESUseWeaponPackageData_ctor(void*);

// Package data constructor names come from RTTI.
enum PackageKind {
    Find = 0, Follow = 1, Escort = 2, Eat = 3, Sleep = 4, Wander = 5, Travel = 6, Accompany = 7, UseItem = 8, Ambush = 9, Sandbox = 12, Patrol = 13, Guard = 14, Dialogue = 15, UseWeapon = 16, FindAlternate = 17, Custom = 18, CustomAlternate = 19, DialogueAlternate = 28
};
template<class T, size_t Size, T* (*Construct)(void*)>
static T* Create() {
    void* storage = AllocateDefaultAlignedBytes(Size);
    return storage ? Construct(storage) : 0;
}

void TESPackage_SetPackType(Package* package, int kind) {
    if (kind == FindAlternate) kind = Find;
    if (kind == package->type) return;
    if ((kind == Custom && package->type == CustomAlternate) ||
        (kind == CustomAlternate && package->type == Custom)) {
        package->type = static_cast<signed char>(kind);
        return;
    }
    delete package->data;
    package->data = 0;
    switch (kind) {
    case Sleep: case Wander: case Travel: case Patrol:
        {
            PackageTarget* target = package->target;
            if (target) {
                PackageTarget_dtor(target);
                if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, target, false);
            }
            package->target = 0;
        }
        break;
    case Sandbox:
        {
            PackageTarget* target = package->target;
            if (target) {
                PackageTarget_dtor(target);
                if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, target, false);
            }
            package->target = 0;
        }
        TESPackage_SetPackageSecondLocation(package, 0);
        break;
    case Find: case Follow: case Escort: case UseItem: case Ambush: case 10: case 11:
    case Guard: case UseWeapon:
        TESPackage_SetPackageSecondLocation(package, 0);
        break;
    case Accompany:
        delete package->location;
        package->location = 0;
        break;
    }
    switch (kind) {
    case Ambush:
        if (!package->location) package->location = Create<PackageLocation, 32, PackageLocation_ctor>();
        package->data = Create<PackageData, 16, TESAmbushPackageData_ctor>();
        break;
    case Escort:
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        if (!package->location) package->location = Create<PackageLocation, 32, PackageLocation_ctor>();
        package->data = Create<PackageData, 24, TESEscortPackageData_ctor>();
        break;
    case Dialogue: case DialogueAlternate:
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        package->data = Create<PackageData, 48, TESDialoguePackageData_ctor>();
        break;
    case Follow:
        package->data = Create<PackageData, 24, TESFollowPackageData_ctor>();
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        break;
    case Find: case Accompany: case Guard: case FindAlternate:
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        break;
    case UseItem:
        package->data = Create<PackageData, 16, TESUseItemPackageData_ctor>();
        if (!package->location) package->location = Create<PackageLocation, 32, PackageLocation_ctor>();
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        break;
    case UseWeapon:
        package->flags |= 0x800000;
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        package->data = Create<PackageData, 56, TESUseWeaponPackageData_ctor>();
        break;
    case Patrol:
        package->data = Create<PackageData, 16, TESPatrolPackageData_ctor>();
        if (!package->location) package->location = Create<PackageLocation, 32, PackageLocation_ctor>();
        break;
    case Sleep: case Wander: case Travel: case Sandbox:
        if (!package->location) package->location = Create<PackageLocation, 32, PackageLocation_ctor>();
        break;
    case Eat:
        if (!package->target) package->target = Create<PackageTarget, 24, PackageTarget_ctor>();
        if (!PackageTarget_GetTargType(package->target)) PackageTarget_SetTargType(package->target, 2);
        package->data = Create<PackageData, 16, TESEatPackageData_ctor>();
        if (!package->location) package->location = Create<PackageLocation, 32, PackageLocation_ctor>();
        break;
    case Custom: case CustomAlternate:
        package->data = Create<PackageData, 64, TESCustomPackageData_ctor>();
        break;
    }
    package->procedureFlags = 0;
    if (kind == Sandbox) package->procedureFlags = 0;
    package->type = static_cast<signed char>(kind);
    if (kind == Ambush && !TESPackage_GetPackageSecondLocation(package)) {
        PackageLocation* location = Create<PackageLocation, 32, PackageLocation_ctor>();
        TESPackage_SetPackageSecondLocation(package, location);
        delete location;
    }
}
}   // namespace f4m_140718190

// @f4 0x1407186d0
// TESPackage::SetPackageLocation   package.cpp:952
namespace f4m_1407186e0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct DeletingMember_1407186e0
{
    virtual void unk00(int flags);
    virtual void unk08();
};

struct Owner_1407186e0
{
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DeletingMember_1407186e0* unk38;   
};

DeletingMember_1407186e0* PackageLocation_ctor(void* memory);
void PackageLocation_Copy(DeletingMember_1407186e0* member, void* arg, int mode);

void TESPackage_SetPackageLocation(Owner_1407186e0* owner, void* arg)
{
    if (arg != 0)
    {
        if (owner->unk38 == 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            owner->unk38 = memory ? PackageLocation_ctor(memory) : 0;
        }
        PackageLocation_Copy(owner->unk38, arg, 0);
    }
    else
    {
        DeletingMember_1407186e0* member = owner->unk38;
        if (member != 0)
            member->unk00(1);
        owner->unk38 = 0;
    }
}
}   // namespace f4m_1407186e0

// @f4 0x140718780
// TESPackage::SetPackageSecondLocation   package.cpp:972
namespace f4m_140718790 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    // src: symbol map (PackageLocation::Copy)
    void Copy(const PackageLocation* apLoc, bool abCopyAll);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESEatPackageData)
class TESEatPackageData : public TESPackageData
{
public:
    // src: symbol map (TESEatPackageData::TESEatPackageData); out of line
    TESEatPackageData* TESEatPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData
{
public:
    // src: symbol map (TESEscortPackageData::TESEscortPackageData); out of line
    TESEscortPackageData* TESEscortPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData
{
public:
    // src: symbol map (TESAmbushPackageData::TESAmbushPackageData); out of line
    TESAmbushPackageData* TESAmbushPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData
{
public:
    // src: symbol map (TESFollowPackageData::TESFollowPackageData); out of line
    TESFollowPackageData* TESFollowPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData
{
public:
    // src: symbol map (TESUseItemPackageData::TESUseItemPackageData); out of line
    TESUseItemPackageData* TESUseItemPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor();

    uint8_t pad08[0x18 - 0x08];
    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 18
    uint8_t pad20[0x30 - 0x20];
};

// src: symbol map (TESUseWeaponPackageData)
class TESUseWeaponPackageData : public TESPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 10
};

class TESPackage : public TESForm
{
public:
    void SetPackageSecondLocation(PackageLocation* apPackLoc);

    // src: symbol map (TESPackage::GetOrCreateUseWeaponPackageData)
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: reasoned name (stores a copy of the location in the data's second-location slot, or clears it)
template <class T>
__forceinline void SetSecondLocation(T* data, const PackageLocation* apPackLoc)
{
    if (!apPackLoc) {
        delete data->pSecondLocation;
        data->pSecondLocation = 0;
    } else {
        if (!data->pSecondLocation) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(PackageLocation));
            data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
        }
        data->pSecondLocation->Copy(apPackLoc, false);
    }
}

// src: PC_PDB_2019 0x140718790
void TESPackage::SetPackageSecondLocation(PackageLocation* apPackLoc)
{
    const char type = PackData.cPackType;
    if (type == 0xf || type == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor() : 0;
            pPackData = data;
        }
        if (!apPackLoc) {
            delete data->pSecondLocation;
            data->pSecondLocation = 0;
        } else {
            if (!data->pSecondLocation) {
                void* memory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
                data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            }
            data->pSecondLocation->Copy(apPackLoc, false);
        }
    } else if (type == 3) {
        TESEatPackageData* data = static_cast<TESEatPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESEatPackageData));
            data = memory ? static_cast<TESEatPackageData*>(memory)->TESEatPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 2) {
        TESEscortPackageData* data = static_cast<TESEscortPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESEscortPackageData));
            data = memory ? static_cast<TESEscortPackageData*>(memory)->TESEscortPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 9) {
        TESAmbushPackageData* data = static_cast<TESAmbushPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESAmbushPackageData));
            data = memory ? static_cast<TESAmbushPackageData*>(memory)->TESAmbushPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 1) {
        TESFollowPackageData* data = static_cast<TESFollowPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESFollowPackageData));
            data = memory ? static_cast<TESFollowPackageData*>(memory)->TESFollowPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 8) {
        TESUseItemPackageData* data = static_cast<TESUseItemPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESUseItemPackageData));
            data = memory ? static_cast<TESUseItemPackageData*>(memory)->TESUseItemPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 0x10) {
        TESUseWeaponPackageData* data = GetOrCreateUseWeaponPackageData();
        if (apPackLoc) {
            if (!data->pSecondLocation) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(PackageLocation));
                data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            }
            data->pSecondLocation->Copy(apPackLoc, false);
        } else {
            delete data->pSecondLocation;
            data->pSecondLocation = 0;
        }
    }
}
}   // namespace f4m_140718790

// @f4 0x140718b20
// TESPackage::SetPackageSchedule   package.cpp:1821
namespace f4m_140718b30 {
// Initializes the value.  src: reasoned name
extern "C" void PackageSchedule_ctor(void* aOut);

// Copies the value.  src: reasoned name
extern "C" void PackageSchedule_Copy(void* aOut, const void* aIn);

// Releases the value.  src: reasoned name
extern "C" void PackageSchedule_dtor(void* aValue);

// The 12-byte value.  src: reasoned name
struct Local
{
    unsigned int m_u0;     // 0x00
    unsigned char m_u4;    // 0x04
    char pad005[3];
    unsigned int m_u8;     // 0x08
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x50];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void TESPackage_SetPackageSchedule(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        PackageSchedule_Copy((char*)self + 0x50, a2);
    }
    else
    {
        Local local;
        PackageSchedule_ctor(&local);
        PackageSchedule_Copy((char*)self + 0x50, &local);
        PackageSchedule_dtor(&local);
    }
}
}   // namespace f4m_140718b30

// @f4 0x140718b70
// TESPackage::SetPackageConditions   package.cpp:1839
namespace f4m_140718b80 {
// Initializes the value.  src: reasoned name
extern "C" void TESCondition_ctor(void* aOut);

// Copies the value.  src: reasoned name
extern "C" void TESCondition_dtor(void* aValue);

// Assigns the value.  src: reasoned name
extern "C" void TESCondition_Copy(void* aOut, const void* aIn, int aFlags);

// The value.  src: reasoned name
struct Local
{
    void* m_p0;   // 0x00
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x60];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void TESPackage_SetPackageConditions(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        TESCondition_Copy((char*)self + 0x60, a2, 0);
    }
    else
    {
        Local local;
        TESCondition_ctor(&local);
        TESCondition_Copy((char*)self + 0x60, &local, 0);
        TESCondition_dtor(&local);
    }
}
}   // namespace f4m_140718b80

// @f4 0x140718bc0
// TESPackage::SetPackageIdles   package.cpp:1799
namespace f4m_140718bd0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct DeletingObject_140718bd0
{
    virtual void unk00(int flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* value);
};

struct Owner_140718bd0
{
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t field30;
    uint64_t unk38;
    uint64_t unk40;
    DeletingObject_140718bd0* unk48;
};

DeletingObject_140718bd0* BGSIdleCollection_ctor(void* memory);

void TESPackage_SetPackageIdles(Owner_140718bd0* owner, void* value)
{
    if (value != 0)
    {
        if (owner->unk48 == 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            owner->unk48 = memory ? BGSIdleCollection_ctor(memory) : 0;
        }
        owner->unk48->unk30(value);
    }
    else
    {
        DeletingObject_140718bd0* old = owner->unk48;
        if (old)
            old->unk00(1);
        owner->unk48 = 0;
    }
}
}   // namespace f4m_140718bd0

// @f4 0x140718c70
// TESPackage::SetDialogueTopic   package.cpp:1466
namespace f4m_140718c80 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESTopic;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor();

    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x30 - 0x18];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueTopic(TESTopic* apTopic);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718c80
void TESPackage::SetDialogueTopic(TESTopic* apTopic)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor() : 0;
            pPackData = data;
        }
        data->pTopic = apTopic;
    }
}
}   // namespace f4m_140718c80

// @f4 0x140718d00
// TESPackage::SetDialogueNoHeadTrack   package.cpp:1542
namespace f4m_140718d10 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESTopic;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor();

    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x20 - 0x18];
    // src: reasoned name (whether the speaker skips head tracking)
    bool bNoHeadTrack;                  // 20
    uint8_t pad21[0x30 - 0x21];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueNoHeadTrack(bool abHead);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718d10
void TESPackage::SetDialogueNoHeadTrack(bool abHead)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor() : 0;
            pPackData = data;
        }
        data->bNoHeadTrack = abHead;
    }
}
}   // namespace f4m_140718d10

// @f4 0x140718d90
// TESPackage::SetDialogueFOV   package.cpp:1580
namespace f4m_140718da0 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESTopic;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor();

    // src: reasoned name (the field of view the speaker uses)
    float fFOV;                         // 08
    uint8_t pad0c[0x10 - 0x0c];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x20 - 0x18];
    // src: reasoned name (whether the speaker skips head tracking)
    bool bNoHeadTrack;                  // 20
    uint8_t pad21[0x30 - 0x21];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueFOV(float afFov);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718da0
void TESPackage::SetDialogueFOV(float afFov)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor() : 0;
            pPackData = data;
        }
        data->fFOV = afFov;
    }
}
}   // namespace f4m_140718da0

// @f4 0x140718e10
// TESPackage::SetDialogueDoNotControlTarget   package.cpp:1505
namespace f4m_140718e20 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Extra
{
    uint8_t pad[0x21];
    uint8_t value;      // 0x21
};

struct Node
{
    uint8_t pad[0x24];
    uint8_t type;       // 0x24
    uint8_t pad2[0xb];
    Extra* extra;       // 0x30
};

Extra* TESDialoguePackageData_ctor(void* memory) throw();

void TESPackage_SetDialogueDoNotControlTarget(Node* node, uint8_t value)
{
    if (node->type == 0xf || node->type == 0x1c)
    {
        Extra* e = node->extra;
        if (!e)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
            e = memory ? TESDialoguePackageData_ctor(memory) : 0;
            node->extra = e;
        }
        e->value = value;
    }
}
}   // namespace f4m_140718e20

// @f4 0x140718ea0
// TESPackage::SetDialogueSayToFlag   package.cpp:1428
namespace f4m_140718eb0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct Extra {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    uint8_t enabled;
};

struct Node {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t field20;
    uint8_t type;
    uint8_t field25;
    uint16_t field26;
    uint32_t field28;
    uint32_t field2c;
    Extra* extra;
};

Extra* TESDialoguePackageData_ctor(void* memory);

void TESPackage_SetDialogueSayToFlag(Node* self, uint8_t enabled)
{
    if (self->type == 0xf || self->type == 0x1c) {
        Extra* extra = self->extra;
        if (!extra) {
            void* memory = HeapAllocate(0x30);
            if (memory)
                extra = TESDialoguePackageData_ctor(memory);
            else
                extra = 0;
            self->extra = extra;
        }
        extra->enabled = enabled;
    }
}
}   // namespace f4m_140718eb0

// @f4 0x140718f30
// TESPackage::GetOnBeginTopicInfo   package.cpp:8774
namespace f4m_140718f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void PackageEventAction_GetTopicInfo(void*);

void TESPackage_GetOnBeginTopicInfo(Object* apArg1)
{
    PackageEventAction_GetTopicInfo(&apArg1->m78);
}
}   // namespace f4m_140718f40

// @f4 0x140718f40
// TESPackage::GetOnEndTopicInfo   package.cpp:8782
namespace f4m_140718f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void PackageEventAction_GetTopicInfo(void*);

void TESPackage_GetOnEndTopicInfo(Object* apArg1)
{
    PackageEventAction_GetTopicInfo(&apArg1->m90);
}
}   // namespace f4m_140718f50

// @f4 0x140718f60
// TESPackage::GetOnChangeTopicInfo   package.cpp:8790
namespace f4m_140718f70 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char m8; // +0x8
};

void PackageEventAction_GetTopicInfo(void*);

void TESPackage_GetOnChangeTopicInfo(Object* apArg1)
{
    PackageEventAction_GetTopicInfo(&apArg1->m8);
}
}   // namespace f4m_140718f70

// @f4 0x140718f80
// TESPackage::SetOwnerQuest   package.cpp:8742
namespace f4m_140718f90 {
struct UnkObject {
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
    void* unk70;
};

void TESPackage_SetOwnerQuest(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_140718f90

// @f4 0x140718f90
// TESPackage::QInterruptOverrideType   package.cpp:8748
namespace f4m_140718fa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    int8_t unk25;
};

int TESPackage_QInterruptOverrideType(UnkObject* self) {
    return self->unk25;
}
}   // namespace f4m_140718fa0

// @f4 0x140718fa0
// TESPackage::SetInterruptOverrideType   package.cpp:8754
namespace f4m_140718fb0 {
// Stand-in for the object whose byte field at 0x25 is written.
struct UnkObject_140718fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

void TESPackage_SetInterruptOverrideType(UnkObject_140718fb0* self, char value) {
    self->unk25 = value;
}
}   // namespace f4m_140718fb0

// @f4 0x140718fb0
// TESPackage::QMaxSpeed   package.cpp:8760
namespace f4m_140718fc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
};

unsigned int TESPackage_QMaxSpeed(UnkObject* self) {
    return self->unk26;
}
}   // namespace f4m_140718fc0

// @f4 0x140718fc0
// TESPackage::SetMaxSpeed   package.cpp:8766
namespace f4m_140718fd0 {
// Stores a byte at offset 0x26 of the object.
// src: reasoned name from the stored field offset
void TESPackage_SetMaxSpeed(char* object, char value)
{
    object[0x26] = value;
}
}   // namespace f4m_140718fd0

// @f4 0x140718fd0
// TESPackage::InitializeData   package.cpp:539
namespace f4m_140718fe0 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

// src: reasoned name (thread flag read by InitializeData)
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: symbol map (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t aiFormID);
};
// src: reasoned name (the data handler singleton)
extern TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: PC_PDB_2019 (PackageSchedule)
class PackageSchedule
{
public:
    // src: symbol map (PackageSchedule::PackageSchedule); out of line
    PackageSchedule* PackageSchedule_ctor();
    // src: symbol map (PackageSchedule::~PackageSchedule); out of line
    void PackageSchedule_dtor();
    // src: symbol map (PackageSchedule::Copy)
    void Copy(PackageSchedule* apSched);

    uint8_t pad00[0x10];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    // src: symbol map (TESCustomPackageData::TESCustomPackageData); out of line
    TESCustomPackageData* TESCustomPackageData_ctor();

    uint8_t pad08[0x40 - 0x08];
};

class PackageLocation;
class PackageTarget;
class BGSIdleCollection;
class TESCombatStyle;
class TESQuest;

class TESPackage : public TESForm
{
public:
    virtual void InitializeData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    BGSIdleCollection* pIdleCollection; // 48
    PackageSchedule packSched;          // 50
    void* packConditions;               // 60
    TESCombatStyle* pCombatStyle;       // 68
    TESQuest* pOwnerQuest;              // 70
    uint8_t pad78[0xc0 - 0x78];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x140718fe0
void TESPackage::InitializeData()
{
    PackData.wFOBehaviorFlags = 0xffff;
    PackData.wPackageSpecificFlags = 0;
    PackData.iPackFlags = 0;
    pPackLoc = 0;
    pPackTarg = 0;
    pIdleCollection = 0;
    pCombatStyle = 0;
    pOwnerQuest = 0;
    pPackData = 0;
    PackData.cInterruptOverrideType = 0;
    PackData.cMaxSpeed = 2;
    PackageSchedule schedule;
    schedule.PackageSchedule_ctor();
    packSched.Copy(&schedule);
    schedule.PackageSchedule_dtor();
    ePROCEDURE_TYPE = (uint32_t)-1;
    PackData.cPackType = -1;
    if (!TESDataHandler_bSaveLoad) {
        delete pPackData;
        pPackData = 0;
        void* memory = AllocateDefaultAlignedBytes(sizeof(TESCustomPackageData));
        pPackData = memory ? static_cast<TESCustomPackageData*>(memory)->TESCustomPackageData_ctor() : 0;
        PackData.wPackageSpecificFlags = 0;
        PackData.cPackType = 0x12;
    }
    if (DAT_1458cf080->IsFormIDCreated(iFormID))
        PackData.iPackFlags &= ~0x800;
}
}   // namespace f4m_140718fe0

// @f4 0x1407190c0
// TESPackage::ClearData   package.cpp:569
namespace f4m_1407190d0 {
struct Object;
class Type1_38;
class Type2_48;
class Type3_30;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Type3_30* p30;
	Type1_38* p38;
	unsigned __int64 u40;
	Type2_48* p48;
	char pad50[0x10];
	Member60_Object k60;
};

class Type1_38
{

public:
	virtual void V0(unsigned int);
};

class Type2_48
{

public:
	virtual void V0(unsigned int);
};

class Type3_30
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void PackageTarget_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_ClearAllConditionItems(void*);
void TESForm_ClearData(Object*);

void TESPackage_ClearData(Object* apThis)
{
	Type1_38* v0 = apThis->p38;
	if (v0)
	{
	v0->V0(1);
	}
	unsigned __int64 v1 = apThis->u40;
	if (v1)
	{
	PackageTarget_dtor(v1);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	Type2_48* v2 = apThis->p48;
	if (v2)
	{
	v2->V0(1);
	}
	Type3_30* v3 = apThis->p30;
	if (v3)
	{
	v3->V0(1);
	}
	TESCondition_ClearAllConditionItems(&apThis->k60);
	TESForm_ClearData(apThis);
}
}   // namespace f4m_1407190d0

// @f4 0x140719c20
// TESPackage::InitItemImpl   package.cpp:2599
namespace f4m_140719c30 {
class TESFile;

// src: symbol map (operator new)
void* op_new(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
    // src: symbol map (TESForm::GetFile)
    TESFile* TESForm_GetFile(int32_t index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void TESForm_AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: symbol map (TESForm::SetInitialized)
    void TESForm_SetInitialized(bool initialized);

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESQuest : public TESForm
{
};

class TESCombatStyle : public TESForm
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    virtual ~PackageLocation();

    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    // src: symbol map (PackageLocation::SetLocType)
    void PackageLocation_SetLocType(uint32_t type);
    // src: symbol map (PackageLocation::InitItem)
    void PackageLocation_InitItem(TESForm* owner);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: symbol map (PackageTarget::PackageTarget); out of line
    PackageTarget* PackageTarget_ctor();
    // src: symbol map (PackageTarget::SetTargType)
    void PackageTarget_SetTargType(uint32_t type);
    // src: symbol map (PackageTarget::InitItem)
    void PackageTarget_InitItem(TESForm* owner);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (BGSIdleCollection)
class BGSIdleCollection
{
public:
    virtual ~BGSIdleCollection();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    // src: reasoned name (slot 4, resolves the idle form IDs for the owner)
    virtual void InitItem(TESForm* owner);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    // src: reasoned name (slot 3, resolves the data's form IDs for the owner)
    virtual void InitItem(TESForm* owner);
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    // src: symbol map (TESCondition::InitItem)
    void TESCondition_InitItem(TESForm* owner);

    void* pHead;
};

// src: PC_PDB_2019 (PackageEventAction)
struct PackageEventAction
{
    // src: symbol map (PackageEventAction::InitItem)
    void PackageEventAction_InitItem(TESForm* owner);

    void* pIdle;            // 00
    uint32_t eType;         // 08
    uint8_t pad0c[0x18 - 0x0c];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];

    // src: reasoned name (tests one bit of the type-specific package flags)
    bool GetPackageSpecificFlag(uint32_t bit) const { return (wPackageSpecificFlags >> bit) & 1; }
};

class TESPackage : public TESForm
{
public:
    virtual void InitItemImpl();

    // src: symbol map (TESPackage::GetPackageSecondLocation)
    PackageLocation* TESPackage_GetPackageSecondLocation();
    // src: symbol map (TESPackage::SetPackageLocation)
    void TESPackage_SetPackageLocation(const PackageLocation* location);
    // src: symbol map (TESPackage::SetPackageTarget)
    void TESPackage_SetPackageTarget(PackageTarget* target);
    // src: symbol map (TESPackage::CalculateProcedureType)
    void TESPackage_CalculateProcedureType(TESObjectREFR* ref);

    // src: reasoned name
    TESCondition* GetConditions() { return &packConditions; }

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    BGSIdleCollection* pIdleCollection; // 48
    uint8_t packSched[0x10];            // 50
    TESCondition packConditions;        // 60
    TESCombatStyle* pCombatStyle;       // 68
    TESQuest* pOwnerQuest;              // 70
    PackageEventAction OnBegin;         // 78
    PackageEventAction OnEnd;           // 90
    PackageEventAction OnChange;        // a8
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x140719c30
void TESPackage::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitempInt = (uint32_t)(uintptr_t)pOwnerQuest;
    if (uitempInt) {
        TESForm_AddCompileIndex(uitempInt, TESForm_GetFile(-1));
        TESForm* form = TESForm_GetFormByNumericID(uitempInt);
        if (form && form->m_formType == 0x50)
            pOwnerQuest = static_cast<TESQuest*>(form);
        else
            pOwnerQuest = 0;
    }
    if (pPackLoc)
        pPackLoc->PackageLocation_InitItem(this);
    if (TESPackage_GetPackageSecondLocation())
        TESPackage_GetPackageSecondLocation()->PackageLocation_InitItem(this);
    if (pPackTarg)
        pPackTarg->PackageTarget_InitItem(this);
    if (GetConditions())
        GetConditions()->TESCondition_InitItem(this);
    if (pIdleCollection)
        pIdleCollection->InitItem(this);
    if (pPackData)
        pPackData->InitItem(this);
    uitempInt = (uint32_t)(uintptr_t)pCombatStyle;
    if (uitempInt) {
        TESForm_AddCompileIndex(uitempInt, TESForm_GetFile(-1));
        pCombatStyle = dynamic_cast<TESCombatStyle*>(TESForm_GetFormByNumericID(uitempInt));
    }
    OnBegin.eType = 0;
    OnEnd.eType = 1;
    OnChange.eType = 2;
    OnBegin.PackageEventAction_InitItem(this);
    OnEnd.PackageEventAction_InitItem(this);
    OnChange.PackageEventAction_InitItem(this);
    switch (PackData.cPackType) {
    case 9:
        if (PackData.GetPackageSpecificFlag(1))
            pPackLoc->PackageLocation_SetLocType(6);
        break;
    case 12:
        if (PackData.GetPackageSpecificFlag(6))
            pPackLoc->PackageLocation_SetLocType(6);
        break;
    case 13:
        if (!pPackLoc) {
            void* memory = op_new(sizeof(PackageLocation));
            PackageLocation* location = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            location->PackageLocation_SetLocType(6);
            TESPackage_SetPackageLocation(location);
            delete location;
        }
        break;
    case 14:
        if (PackData.GetPackageSpecificFlag(1)) {
            if (!pPackTarg) {
                void* memory = op_new(sizeof(PackageTarget));
                TESPackage_SetPackageTarget(memory ? static_cast<PackageTarget*>(memory)->PackageTarget_ctor() : 0);
            }
            pPackTarg->PackageTarget_SetTargType(3);
        }
        break;
    }
    TESForm_SetInitialized(true);
    TESPackage_CalculateProcedureType(0);
}
}   // namespace f4m_140719c30

// @f4 0x140719e80
// TESPackage::IsReadyToRun   package.cpp:2109
namespace f4m_140719e90 {
struct ConditionForm;
struct Reference;
int32_t PackageLocation_GetLocType(ConditionForm* form);
Reference* TESObjectREFR_GetLinkedRef(Reference* reference, bool resolve);

struct Condition
{
    void* dispatch;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    int8_t type;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint16_t flags;
    uint32_t unk2C;
    void* unk30;
    ConditionForm* form;

    // Bit 6 of the flags word: the condition always needs the reference.
    bool UsesReference() const { return (flags >> 6) & 1; }
};

// Returns false only when the condition needs a reference (its form kind is 6,
// or the flag forces it) and the reference does not resolve.
bool TESPackage_IsReadyToRun(Condition* condition, Reference* reference)
{
    switch (condition->type)
    {
    case 6:
    case 13:
        return PackageLocation_GetLocType(condition->form) != 6 || TESObjectREFR_GetLinkedRef(reference, false) != 0;
    case 12:
        return (!condition->UsesReference() && (!condition->form || PackageLocation_GetLocType(condition->form) != 6)) ||
               TESObjectREFR_GetLinkedRef(reference, false) != 0;
    default:
        return true;
    }
}
}   // namespace f4m_140719e90

// @f4 0x140719f20
// TESPackage::GetOrCreateUseWeaponPackageData   package.cpp:1623
namespace f4m_140719f30 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESUseWeaponPackageData)
class TESUseWeaponPackageData : public TESPackageData
{
public:
    // src: symbol map (TESUseWeaponPackageData::TESUseWeaponPackageData); out of line
    TESUseWeaponPackageData* TESUseWeaponPackageData_ctor();

    uint8_t pad08[0x38 - 0x08];
};

class TESPackage : public TESForm
{
public:
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140719f30
TESUseWeaponPackageData* TESPackage::GetOrCreateUseWeaponPackageData()
{
    TESUseWeaponPackageData* data = static_cast<TESUseWeaponPackageData*>(pPackData);
    if (!data) {
        void* memory = GetMemoryManager().Allocate(sizeof(TESUseWeaponPackageData), 0, false);
        data = memory ? static_cast<TESUseWeaponPackageData*>(memory)->TESUseWeaponPackageData_ctor() : 0;
        pPackData = data;
    }
    return data;
}
}   // namespace f4m_140719f30

// @f4 0x140719f90
// TESPackage::GetOrCreatePatrolPackageData   package.cpp:1645
namespace f4m_140719fa0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

// src: RTTI (class name)
class TESPatrolPackageData
{
public:
    TESPatrolPackageData() throw();
    virtual ~TESPatrolPackageData();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    uint64_t data08;
};

class Owner_140719fa0
{
public:
    TESPatrolPackageData* TESPackage_GetOrCreatePatrolPackageData();

    char pad00[0x30];
    TESPatrolPackageData* patrolData;
};

TESPatrolPackageData* Owner_140719fa0::TESPackage_GetOrCreatePatrolPackageData()
{
    TESPatrolPackageData* data = patrolData;
    if (!data)
    {
        data = new TESPatrolPackageData();
        patrolData = data;
    }
    return data;
}
}   // namespace f4m_140719fa0

// @f4 0x14071a000
// TESPackage::GetOrCreateEscortPackageData   package.cpp:1667
namespace f4m_14071a010 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct Created_14071a010;
Created_14071a010* TESEscortPackageData_ctor(void* memory) throw();

struct Owner_14071a010
{
    char pad00[0x30];
    Created_14071a010* created;     // 0x30

    Created_14071a010* TESPackage_GetOrCreateEscortPackageData() throw();
};

Created_14071a010* Owner_14071a010::TESPackage_GetOrCreateEscortPackageData() throw()
{
    Created_14071a010* result = created;
    if (!result)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
        result = memory ? TESEscortPackageData_ctor(memory) : 0;
        created = result;
    }
    return result;
}
}   // namespace f4m_14071a010

// @f4 0x14071a070
// TESPackage::GetCustomPackageData   package.cpp:9052
namespace f4m_14071a080 {
// The package's own data, for package types 0x12 and 0x13 only; null for the others.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData;

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    TESPackageData* TESPackage_GetCustomPackageData() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

TESPackageData* TESPackage::TESPackage_GetCustomPackageData() const
{
    if (data.packType != 0x12 && data.packType != 0x13)
        return NULL;
    return packData;
}
}   // namespace f4m_14071a080

// @f4 0x14071a090
// TESPackage::ComputeInitialTarget   package.cpp:6116
namespace f4m_14071a0a0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

class BGSKeyword;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

class Actor : public TESObjectREFR
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: symbol map (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    PACK_TARG_TYPE GetTargType() const;
};

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    TESObjectREFR* ComputeInitialTarget(Actor* apMob);

    uint8_t pad20[0x40 - 0x20];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x14071a0a0
TESObjectREFR* TESPackage::ComputeInitialTarget(Actor* apMob)
{
    TESObjectREFR* ref = 0;
    if (pPackTarg) {
        switch (pPackTarg->GetTargType()) {
        case 0: {
            NiPointer<TESObjectREFR> spref = GetRefFromHandle(pPackTarg->GetTargReference());
            ref = spref.m_pObject;
            if (ref)
                ref->DecRefHandle();
            break;
        }
        case 3:
            ref = apMob->GetLinkedRef(0);
            break;
        case 6:
            ref = apMob;
            break;
        }
    }
    return ref;
}
}   // namespace f4m_14071a0a0

// @f4 0x14071a3b0
// TESPackage::GetLocationCell   package.cpp:6228
namespace f4m_14071a3c0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;
class TESPackage;
class TESForm;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    // src: symbol map (TESObjectREFR::GetPackageStartLocationInteriorCell)
    TESObjectCELL* TESObjectREFR_GetPackageStartLocationInteriorCell() const;

    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;  // b8
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning() const;
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;
};

class Actor : public TESObjectREFR
{
public:
    TESObjectCELL* GetEditorLocationInteriorCell();

    uint8_t padc0[0x300 - 0xc0];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefHandle();
    }

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
    // src: symbol map (PackageLocation::GetLocObject)
    TESForm* PackageLocation_GetLocCell() const;
};

class TESPackage : public TESForm
{
public:
    // src: PC_PDB_2019 (TESPackage::GetLocationCell); the shared symbol map binds that name to 0x14071aed0
    TESObjectCELL* TESPackage_GetLocationCell(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071a3c0 (TESPackage::GetLocationCell)
TESObjectCELL* TESPackage::TESPackage_GetLocationCell(Actor* apActor)
{
    TESObjectCELL* pCell = 0;
    PackageLocation* pLoc = pPackLoc;
    if (pLoc && pLoc->GetLocType() != 2) {
        TESObjectREFR* ref = 0;
        switch (pLoc->GetLocType()) {
            case 1:
                pCell = (TESObjectCELL*)pLoc->PackageLocation_GetLocCell();
                break;
            case 0:
                if (pLoc->GetLocReference())
                    pCell = pLoc->GetLocReference()->parentCell;
                break;
            case 6:
                if (apActor && apActor->GetLinkedRef(0))
                    pCell = apActor->GetLinkedRef(0)->parentCell;
                break;
            case 3:
            case 13:
                if (apActor)
                    pCell = apActor->GetEditorLocationInteriorCell();
                break;
            case 4:
            case 5:
                if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning() == this) {
                    NiPointer<TESObjectREFR> spref = GetRefFromHandle(apActor->pCurrentProcess->GetGenericLocation());
                    TESObjectREFR* pGeneric = spref.m_pObject;
                    if (pGeneric) {
                        pCell = pGeneric->parentCell;
                        pGeneric->DecRefHandle();
                    } else {
                        pCell = apActor->parentCell;
                    }
                }
                break;
            case 8:
            case 9: {
                NiPointer<TESObjectREFR> spref = GetLocationReference(apActor);
                if (spref.m_pObject)
                    pCell = spref.m_pObject->parentCell;
                else
                    pCell = apActor->parentCell;
                ref = spref.m_pObject;
                break;
            }
            case 14: {
                NiPointer<TESObjectREFR> spref = GetLocationReference(apActor);
                if (spref.m_pObject)
                    pCell = spref.m_pObject->parentCell;
                else
                    pCell = apActor->parentCell;
                ref = spref.m_pObject;
                break;
            }
        }
        if (ref)
            ref->DecRefHandle();
    } else if (apActor) {
        pCell = apActor->TESObjectREFR_GetPackageStartLocationInteriorCell();
        if (!pCell)
            pCell = apActor->parentCell;
    }
    return pCell;
}
}   // namespace f4m_14071a3c0

// @f4 0x14071a5d0
// TESPackage::GetLocationCoord   package.cpp:6303
namespace f4m_14071a5e0 {
class HandleManager;
class BGSKeyword;
class BGSLocation;
class DoorTeleportData;
class TESPackage;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference, as IncRefCount does on the engine's other counted classes)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes, the members of TESPackage start at 20)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    // Q14: the copy is written out member by member; with the implicit copy TESPackage::GetLocationCoord copies
    // its start value with integer moves, saves one register less and keeps its values in other saved registers
    // (different code, 4 bytes longer).
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    // Q14: the assignment is written out member by member; with the implicit assignment
    // TESPackage::GetLocationCoord compiles to the same instructions, but keeps the package location and this in
    // other saved registers.
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    TESObjectREFR* GetFirstRefr();                       // src: PC_PDB_2019 0x1403e3270
    void GetWorldXandY(float& arX, float& arY) const;    // src: PC_PDB_2019 0x1403b10f0

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetStartingLocation is slot 106, hexadecimal 6a, of the primary virtual
    // table; the slots before it, TESForm's and this class's own, are not used here and carry their number)
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69();
    virtual NiPoint3 GetStartingLocation() const;                // 6a

    DoorTeleportData* GetTeleport() const;                       // src: PC_PDB_2019 0x14047fc20
    // src: PC_PDB_2019 0x14047fc40 (TESObjectREFR::GetLinkedDoorTeleportRotation)
    // It returns the teleport position of the door this one is linked to, or NiPoint3_ZERO without one.
    const NiPoint3& TESObjectREFR_GetLinkedDoorTeleportPosition();
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);          // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();              // src: PC_PDB_2019 0x140482e70

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added, or adds one of its own to an object handed
// over as a plain pointer, and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* PackageLocation_GetLocCell() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
class TESPackage : public TESForm
{
public:
    const NiPoint3 GetLocationCoord(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);   // src: PC_PDB_2019 0x14071aa30

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members)
    void* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
};

// src: modding-community layout (the pointer to the player character)
extern Actor* pPlayer;

// src: reasoned name (the point the result starts as: an object in the part of the engine's data that is zero
// when the program starts, taken to be the engine's zero point)
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14071a5e0
const NiPoint3 TESPackage::GetLocationCoord(Actor* apActor)
{
    // The package's location, and the result with its start value.
    PackageLocation* pLocation = pPackLoc;
    NiPoint3 result(NiPoint3_ZERO);
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a location, or near the package start: the point the actor started its package at.
        if (apActor)
            result = apActor->GetPackageStartLocationCoord();
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code (4 bytes longer).
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL: {
            // The location's object is the cell: the position of its first reference or, for an exterior cell
            // without one, the cell's world X and Y at height 0.
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pLocation->PackageLocation_GetLocCell());
            if (pCell) {
                TESObjectREFR* pFirstRef = pCell->GetFirstRefr();
                if (pFirstRef) {
                    result = pFirstRef->location;
                } else if (!pCell->IsInterior()) {
                    // Q14: the cell is fetched from the location a second time; calling through pCell compiles
                    // to different code (one call less, 8 bytes shorter).
                    static_cast<TESObjectCELL*>(pLocation->PackageLocation_GetLocCell())->GetWorldXandY(result.x, result.y);
                    result.z = 0.0f;
                }
            }
            break;
        }
        case PACK_LOC_NEAR_REFERENCE: {
            // The position of the location's reference; for the player, when that reference has teleport
            // data, the teleport position of the door it is linked to instead.
            TESObjectREFR* pRef = pLocation->GetLocReference();
            if (pRef) {
                result = pRef->location;
                if (apActor == pPlayer && pRef->GetTeleport())
                    result = pRef->TESObjectREFR_GetLinkedDoorTeleportPosition();
            }
            break;
        }
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The position of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                result = apActor->GetLinkedRef(0)->location;
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The point the actor was placed at (Actor's version of this virtual function returns
            // EditorLocCoord).
            if (apActor)
                result = apActor->GetStartingLocation();
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            // While the actor runs this package: the position of the object its process picked as the
            // location, else the actor's own position.
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning() == this) {
                // Q14: the pointer is looked up through the helper, held without ownership and handed to the
                // owning holder inside the found branch. Looked up without the helper, the pointer is zeroed
                // before the handle is fetched, not after it; with one owning holder declared before the test,
                // the release code shared with the alias case moves into this case (4 bytes longer).
                NiPointer<TESObjectREFR> spfound(
                    LookupRefByHandle(apActor->pCurrentProcess->GetGenericLocation()));
                if (spfound) {
                    BSScopedHandleRef<TESObjectREFR> spref(spfound);
                    result = spref->location;
                } else {
                    result = apActor->location;
                }
            }
            break;
        case PACK_LOC_ALIAS_REFERENCE:
        case PACK_LOC_ALIAS_LOCATION:
        case PACK_LOC_ALIAS_REF_COLLECTION: {
            // The position of the package's location reference, which is held counted meanwhile, else the
            // actor's own position.
            // Q14: this case picks the position with a conditional expression and the case above with if/else;
            // if/else here compiles to different code (48 bytes shorter), and so does a conditional expression
            // there (16 bytes shorter).
            BSScopedHandleRef<TESObjectREFR> spref(GetLocationReference(apActor));
            result = spref ? spref->location : apActor->location;
            break;
        }
        }
    }
    return result;
}
}   // namespace f4m_14071a5e0

// @f4 0x14071a8d0
// TESPackage::GetLocationBoundingRadius   package.cpp:6502
namespace f4m_14071a8e0 {
struct Object;
struct Result0;
struct Type2_e0;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

struct Result0
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* PackageLocation_GetRunningPackageLocReference(unsigned __int64);
float TESBoundObject_GetBoundSize(Type2_e0*);
unsigned int PackageLocation_GetRadius(unsigned __int64);

unsigned int TESPackage_GetLocationBoundingRadius(Object* apThis)
{
	unsigned __int64 v0 = apThis->u38;
	if (v0)
	{
	Result0* r0 = PackageLocation_GetRunningPackageLocReference(v0);
	if (r0)
	{
	Type2_e0* v1 = r0->pe0;
	if (r0->pe0->u1a == 0x1b)
	{
	float r1 = TESBoundObject_GetBoundSize(v1);
	return (unsigned int)(__int64)(r1);
	}
	}
	return PackageLocation_GetRadius(v0);

	}
	return 0;
}
}   // namespace f4m_14071a8e0

// @f4 0x14071b0d0
// TESPackage::GetSecondLocationCoord   package.cpp:5881
namespace f4m_14071b0e0 {
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESPackage;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes, the members of TESPackage start at 20)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (NiPoint3)
// Q14: the copy constructor and the assignment are written out member by member. With the implicit assignment
// TESPackage::GetSecondLocationCoord compiles to the same instructions, but the actor and the result trade their
// saved registers; with the implicit copy constructor its start value is copied through an integer register, one
// saved register less is used and it is 16 bytes longer.
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    TESObjectREFR* GetFirstRefr();                       // src: PC_PDB_2019 0x1403e3270
    void GetWorldXandY(float& arX, float& arY) const;    // src: PC_PDB_2019 0x1403b10f0

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetStartingLocation is slot 106, hexadecimal 6a, of the primary virtual
    // table, the slot in front of SetStartingPosition; the slots before it, TESForm's and this class's own, are
    // not called here and carry their number)
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0a();
    virtual void Unk0b(); virtual void Unk0c(); virtual void Unk0d(); virtual void Unk0e(); virtual void Unk0f();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1a(); virtual void Unk1b(); virtual void Unk1c(); virtual void Unk1d(); virtual void Unk1e();
    virtual void Unk1f(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2a(); virtual void Unk2b(); virtual void Unk2c(); virtual void Unk2d();
    virtual void Unk2e(); virtual void Unk2f(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3a(); virtual void Unk3b(); virtual void Unk3c();
    virtual void Unk3d(); virtual void Unk3e(); virtual void Unk3f(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4a(); virtual void Unk4b();
    virtual void Unk4c(); virtual void Unk4d(); virtual void Unk4e(); virtual void Unk4f(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5a();
    virtual void Unk5b(); virtual void Unk5c(); virtual void Unk5d(); virtual void Unk5e(); virtual void Unk5f();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual NiPoint3 GetStartingLocation() const;        // 6a

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);  // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();      // src: PC_PDB_2019 0x140482e70

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;   // src: PC_PDB_2019 0x140e2b8e0
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);         // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (looks a reference up by its handle and holds it: the lookup adds a reference to an object it
// finds, and the holder drops that reference when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    // The same for a handle that is not const, which the engine looks up with a function of its own.
    explicit BSScopedHandleRef(BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* PackageLocation_GetLocCell() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0; 0xc8 bytes)
class TESPackage : public TESForm
{
public:
    const NiPoint3 GetSecondLocationCoord(Actor* apActor);
    PackageLocation* GetPackageSecondLocation();   // src: PC_PDB_2019 0x140717ee0

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    // src: modding-community layout (the package flags at 20 and the package type at 24)
    uint32_t packFlags;             // 20
    uint8_t packType;               // 24
    uint8_t unk25;                  // 25
    uint16_t unk26;                 // 26
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members; the member structures are written as plain words)
    void* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
    void* pPackTarg;                // 40  PackageTarget
    void* pIdleCollection;          // 48  BGSIdleCollection
    uint64_t packSched;             // 50  PackageSchedule, 50 to 60
    uint64_t unk58;                 // 58
    void* packConditions;           // 60  TESCondition
    void* pCombatStyle;             // 68  TESCombatStyle
    void* pOwnerQuest;              // 70  TESQuest
    uint64_t OnBegin;               // 78  PackageEventAction, 78 to 90
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t OnEnd;                 // 90  PackageEventAction, 90 to a8
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t OnChange;              // a8  PackageEventAction, a8 to c0
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint32_t ePROCEDURE_TYPE;       // c0
    uint32_t uiRefCount;            // c4
};

// src: RTTI (DialoguePackage, a package class of the game with members of its own behind TESPackage's)
// src: reasoned name (the members; a package of type 0x1c is taken to be of this class, and the reference handle
// read at cc to be the reference the conversation is with)
class DialoguePackage : public TESPackage
{
public:
    uint32_t unkc8;                             // c8
    BSPointerHandle<TESObjectREFR> hTarget;     // cc
};

// src: modding-community layout (the pointer to the player character)
extern Actor* pPlayer;

// src: reasoned name (the point the answer starts as: an object in the part of the engine's data that is zero
// when the program starts, taken to be the engine's zero point)
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14071b0e0
const NiPoint3 TESPackage::GetSecondLocationCoord(Actor* apActor)
{
    PackageLocation* pLocation = GetPackageSecondLocation();
    // The answer starts as the point declared above and stays that when nothing below applies.
    NiPoint3 result(NiPoint3_ZERO);
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a second location, or near the package start: the point kept as the actor's package start
        // location.
        if (apActor)
            result = apActor->GetPackageStartLocationCoord();
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 4 bytes longer.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL: {
            // The location's object is the cell: the position of its first reference or, for an exterior cell
            // without one, the cell's world X and Y at height zero.
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pLocation->PackageLocation_GetLocCell());
            if (pCell) {
                TESObjectREFR* pFirstRef = pCell->GetFirstRefr();
                if (pFirstRef) {
                    result = pFirstRef->location;
                } else if (!pCell->IsInterior()) {
                    // Q14: the cell is fetched from the location a second time; calling through pCell compiles
                    // to different code (one call less, 4 bytes shorter).
                    static_cast<TESObjectCELL*>(pLocation->PackageLocation_GetLocCell())->GetWorldXandY(result.x, result.y);
                    result.z = 0.0f;
                }
            }
            break;
        }
        case PACK_LOC_NEAR_REFERENCE:
            // The position of the location's reference.
            if (pLocation->GetLocReference())
                result = pLocation->GetLocReference()->location;
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The position of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                result = apActor->GetLinkedRef(0)->location;
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The point the actor was placed at: for an actor this virtual gives its EditorLocCoord.
            if (apActor)
                result = apActor->GetStartingLocation();
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning() == this) {
                // While the actor runs this package: the position of the object its process picked as the second
                // location, else the actor's own position.
                BSScopedHandleRef<TESObjectREFR> spgenericsecondloc(
                    apActor->pCurrentProcess->GetSecondGenericLocation());
                if (spgenericsecondloc)
                    result = spgenericsecondloc->location;
                else
                    result = apActor->location;
            } else if (apActor == pPlayer && packType == 0x1c) {
                // The player in a package of type 0x1c, taken to be a conversation package: the position of
                // the reference that package holds.
                BSScopedHandleRef<TESObjectREFR> spref(static_cast<DialoguePackage*>(this)->hTarget);
                if (spref)
                    result = spref->location;
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14071b0e0

// @f4 0x14071b370
// TESPackage::GetSecondLocationReference   package.cpp:5979
namespace f4m_14071b380 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;
class TESPackage;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning() const;
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
};

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    TESObjectREFR* GetSecondLocationReference(Actor* apActor);
};

// src: PC_PDB_2019 0x14071b380
TESObjectREFR* TESPackage::GetSecondLocationReference(Actor* apActor)
{
    PackageLocation* pLoc = GetPackageSecondLocation();
    TESObjectREFR* pRef = 0;
    if (pLoc && pLoc->GetLocType() != 2) {
        switch (pLoc->GetLocType()) {
            case 0:
                if (pLoc->GetLocReference())
                    pRef = pLoc->GetLocReference();
                break;
            case 6:
                if (apActor && apActor->GetLinkedRef(0))
                    pRef = apActor->GetLinkedRef(0);
                break;
            case 3:
            case 13:
                if (apActor)
                    pRef = apActor;
                break;
            case 4:
            case 5:
                if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning() == this) {
                    NiPointer<TESObjectREFR> spref = GetRefFromHandle(apActor->pCurrentProcess->GetSecondGenericLocation());
                    TESObjectREFR* pGeneric = spref.m_pObject;
                    if (pGeneric) {
                        pRef = pGeneric;
                        pGeneric->DecRefHandle();
                    } else {
                        pRef = apActor;
                    }
                }
                break;
        }
    } else if (apActor) {
        pRef = apActor;
    }
    return pRef;
}
}   // namespace f4m_14071b380

// @f4 0x14071b520
// TESPackage::GetSearchLocationCell   package.cpp:6038
namespace f4m_14071b530 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

unsigned __int64 TESPackage_GetPackageSearchLocation();
void TESPackage_GetLocationCell(Object*, unsigned __int64);
void TESPackage_GetSecondLocationCell(Object*, unsigned __int64);

void TESPackage_GetSearchLocationCell(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = TESPackage_GetPackageSearchLocation();
	if (r0 == apThis->u38)
	{
	TESPackage_GetLocationCell(apThis, auiArg1);
	return;
	}
	TESPackage_GetSecondLocationCell(apThis, auiArg1);
}
}   // namespace f4m_14071b530

// @f4 0x14071b570
// TESPackage::GetSearchLocationCoord   package.cpp:6047
namespace f4m_14071b580 {
struct Arg1;
struct Object;
struct Localm28;
struct Result2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

struct Memberc_Localm28
{
	char data[0x8];
};

struct Localm28
{
	char pad00[0xc];
	Memberc_Localm28 kc;
	char pad14[0xc];
};

struct Result2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

unsigned __int64 TESPackage_GetPackageSearchLocation();
unsigned __int64 TESPackage_GetLocationCoord(Object*, void*, unsigned __int64);
Result2* TESPackage_GetSecondLocationCoord(Object*, void*, unsigned __int64);

Arg1* TESPackage_GetSearchLocationCoord(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = TESPackage_GetPackageSearchLocation();
	Result2* v0;
	if (r0 == apThis->u38)
	{
	unsigned __int64 r1 = TESPackage_GetLocationCoord(apThis, &kLocalm28, auiArg2);
	v0 = (Result2*)r1;
	}
	else
	{
	Result2* r2 = TESPackage_GetSecondLocationCoord(apThis, &kLocalm28.kc, auiArg2);
	v0 = (Result2*)r2;
	}
	apArg1->u0 = v0->u0;
	apArg1->u4 = v0->u4;
	apArg1->u8 = v0->u8;
	return apArg1;
}
}   // namespace f4m_14071b580

// @f4 0x14071b5e0
// TESPackage::GetSearchLocationRadius   package.cpp:6057
namespace f4m_14071b5f0 {
// TESPackage::GetSearchLocationRadius  // src: PDB 1.10.155
// Returns the radius of the package's current search location, or that of
// the secondary location when the primary one is not active.

extern void* TESPackage_GetPackageSearchLocation(void* aPackage);        // TESPackage::GetPackageSearchLocation  // src: PDB 1.10.155
extern void* TESPackage_GetPackageSecondLocation(void* aPackage);        // TESPackage::GetPackageSecondLocation  // src: PDB 1.10.155
extern unsigned int TESPackage_GetLocationRadius(void* aPackage, void* aActor); // TESPackage::GetLocationRadius  // src: PDB 1.10.155
extern unsigned int PackageLocation_GetRadius(void* aLocation); // PackageLocation::GetRadius  // src: PDB 1.10.155

// Layout of TESPackage up to the active search-location pointer. // src: PDB 1.10.155
struct TESPackage
{
    char Reserved[0x38];
    void* pPackLoc;
};

unsigned int TESPackage_GetSearchLocationRadius(TESPackage* aPackage, void* aActor)
{
    if (TESPackage_GetPackageSearchLocation(aPackage) == aPackage->pPackLoc)
        return TESPackage_GetLocationRadius(aPackage, aActor);

    void* secondLocation = TESPackage_GetPackageSecondLocation(aPackage);
    if (secondLocation != nullptr)
        return PackageLocation_GetRadius(secondLocation);
    return 0;
}
}   // namespace f4m_14071b5f0

// @f4 0x14071b640
// TESPackage::GetUseWeaponPackageData   package.cpp:6069
namespace f4m_14071b650 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* TESPackage_GetUseWeaponPackageData(Obj* self) { return self->m_type == 16 ? self->m_value : 0; }
}   // namespace f4m_14071b650

// @f4 0x14071b660
// TESPackage::GetPatrolPackageData   package.cpp:6079
namespace f4m_14071b670 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* TESPackage_GetPatrolPackageData(Obj* self) { return self->m_type == 13 ? self->m_value : 0; }
}   // namespace f4m_14071b670

// @f4 0x14071b680
// TESPackage::GetFollowPackageData   package.cpp:6088
namespace f4m_14071b690 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* TESPackage_GetFollowPackageData(Obj* self) { return self->m_type == 1 ? self->m_value : 0; }
}   // namespace f4m_14071b690

// @f4 0x14071b6a0
// TESPackage::GetGuardPackageData   package.cpp:6097
namespace f4m_14071b6b0 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* TESPackage_GetGuardPackageData(Obj* self) { return self->m_type == 14 ? self->m_value : 0; }
}   // namespace f4m_14071b6b0

// @f4 0x14071b6c0
// TESPackage::GetEscortPackageData   package.cpp:6106
namespace f4m_14071b6d0 {
struct Obj {
    char m_pad_0x0[0x24];
    unsigned char m_type;
    char m_pad_0x25[0xb];
    void* m_value;
};

void* TESPackage_GetEscortPackageData(Obj* self) { return self->m_type == 2 ? self->m_value : 0; }
}   // namespace f4m_14071b6d0

// @f4 0x14071c720
// TESPackage::GetInitialTargetCount   package.cpp:1393
namespace f4m_14071c730 {
struct Info {
    int PackageTarget_GetTargType();
    int PackageTarget_GetTargValue();
};
struct Pkg {
    char pad[0x40]; Info* info; char pad2[0x78]; int type;
    int TESPackage_GetInitialTargetCount();
};
int Pkg::TESPackage_GetInitialTargetCount() {
    Info* i = info;
    if (!i) return 0;
    if (i->PackageTarget_GetTargType() == 0 || i->PackageTarget_GetTargType() == 3 || i->PackageTarget_GetTargType() == 6) return 1;
    int n = i->PackageTarget_GetTargValue();
    if (n > 0) return n;
    if (type == 0x1a) return 1;
    if (type == 2 || type == 3 || type == 0x18) return 0x7fffffff;
    return 0;
}
}   // namespace f4m_14071c730

// @f4 0x14071c7c0
// TESPackage::IsInterruptPackage   package.cpp:7743
namespace f4m_14071c7d0 {
// A package's data block.  src: reasoned name
struct PACKAGE_DATA {
    uint8_t m_pad000[4];
    int8_t type;   // +0x04
};

// A package (an AI behaviour).  src: PC_PDB_2019 0x14071c7d0
class TESPackage {
public:
    // Whether this package interrupts the current one.  src: PC_PDB_2019 0x14071c7d0
    bool IsInterruptPackage();

    uint8_t m_pad000[0x20];
    PACKAGE_DATA PackData;   // +0x20
};

// Every package type in the interrupt range is an interrupt package except 26
// and 30.
bool TESPackage::IsInterruptPackage()
{
    bool result = false;

    switch (PackData.type)
    {
    case 20: case 21: case 22: case 23: case 24: case 25:
    case 27: case 28: case 29:
    case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
        result = true;
        break;
    case 26:
    case 30:
        break;
    }

    return result;
}
}   // namespace f4m_14071c7d0

// @f4 0x14071c820
// TESPackage::CalculateProcedureType   package.cpp:7241
namespace f4m_14071c830 {
// src: TESPackage::CalculateProcedureType, reasoned from the New Vegas twin (same switch on package type)

enum
{
    kACTI = 0x1B,
    kCONT = 0x1F,
    kDOOR = 0x20,
    kSTAT = 0x24,
    kSCOL = 0x25,
    kTREE = 0x28,
    kFLOR = 0x29,
    kFURN = 0x2A,
    kNPC_ = 0x2D,
    kTERM = 0x37
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* AllocateDefaultAlignedBytes(size_t size);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142cfbfe0[];

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    uint32_t refCount;        // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void* unk30; void* unk38; void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78; void* unk80; void* unk88;
    void* unk90; void* unk98; void* unkA0; void* unkA8; void* unkB0; void* unkB8;
    void* unkC0; void* unkC8; void* unkD0; void* unkD8;
    TESForm* baseForm;        // E0
};

class RefPointer
{
public:
    RefPointer() : ptr(0) {}
    void Release() { static_cast<BSHandleRefObject*>(ptr)->DecRefHandle(); }
    TESObjectREFR* ptr;
};

class ObjectRefHandle;
void BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& handle, RefPointer& out);
static inline RefPointer LookupRef(const ObjectRefHandle& handle)
{
    RefPointer ref;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    return ref;
}

class ObjectRefHandle
{
public:
    ObjectRefHandle(uint32_t h) : handle(h) {}
    uint32_t handle;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& handle, RefPointer& out);

class PackageLocation
{
public:
    int PackageTarget_GetTargType();
    TESForm* PackageTarget_GetTargObject();
    int PackageTarget_GetTargObjectType();
    ObjectRefHandle PackageTarget_GetTargReference();
};
void PackageTarget_dtor(PackageLocation* loc);

class PackageTarget
{
public:
    uint64_t unk00;
    uint32_t unk08;
    int32_t unk0C;
};
PackageTarget* PackageLocation_ctor(void* mem);

class PackageData
{
public:
    virtual ~PackageData();
};

class PackageProcedure;
int PackageLocation_GetLocType(PackageProcedure* p);
void* PackageLocation_GetLocReference(PackageProcedure* p);
void* PackageLocation_GetLocObject(PackageProcedure* p);
int PackageLocation_GetLocObjectType(PackageProcedure* p);

class TESPackage
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID();

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
    uint8_t unk1B;            // 1B
    uint32_t unk1C;           // 1C
    uint32_t packFlags;       // 20
    int8_t type;              // 24
    uint8_t interruptOverride;// 25
    uint8_t preferredSpeed;   // 26
    uint16_t foBehaviorFlags; // 28
    uint16_t typeSpecificFlags; // 2A
    PackageData* data;        // 30
    PackageTarget* target;    // 38
    PackageLocation* location;// 40
    void* unk48; void* unk50; void* unk58; void* unk60; void* unk68; void* unk70;
    void* unk78; void* unk80; void* unk88; void* unk90; void* unk98; void* unkA0;
    void* unkA8; void* unkB0; void* unkB8;
    int32_t procedureType;    // C0

    PackageProcedure* TESPackage_GetPackageSecondLocation();
    void TESPackage_CalculateProcedureType(TESObjectREFR* actor);
};

static inline void FreeHeap(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

void TESPackage::TESPackage_CalculateProcedureType(TESObjectREFR* actor)
{
    switch (type)
    {
    case 18:
    case 19:
        procedureType = 0x2E;
        break;
    case 5:
        procedureType = 1;
        break;
    case 6:
        procedureType = 0;
        break;
    case 0:
        if (!location)
        {
            PackageTarget* t = target;
            if (t && t->unk0C != 0)
                procedureType = 1;
            else
                procedureType = 0;
            break;
        }
        else
        {
            bool isObject = false;
            if (location->PackageTarget_GetTargReference().handle == 0 && !location->PackageTarget_GetTargObject() && !location->PackageTarget_GetTargObjectType())
                break;
            switch (location->PackageTarget_GetTargType())
            {
            case 0:
                {
                    RefPointer ref = LookupRef(location->PackageTarget_GetTargReference());
                    if (ref.ptr)
                    {
                        switch (ref.ptr->baseForm->cFormType)
                        {
                        case kNPC_:
                            procedureType = 0x14;
                            ref.Release();
                            return;
                        case kACTI: case kCONT: case kDOOR: case kSTAT: case kSCOL:
                        case kTREE: case kFLOR: case kFURN: case kTERM:
                            isObject = true;
                            break;
                        }
                        ref.Release();
                    }
                }
                break;
            case 3:
                if (actor)
                {
                    switch (actor->baseForm->cFormType)
                    {
                    case kNPC_:
                        procedureType = 0x14;
                        return;
                    case kACTI: case kCONT: case kDOOR: case kSTAT: case kSCOL:
                    case kTREE: case kFLOR: case kFURN: case kTERM:
                        isObject = true;
                        break;
                    }
                }
                break;
            case 1:
                switch (location->PackageTarget_GetTargObject()->cFormType)
                {
                default:
                    procedureType = 0x18;
                    return;
                case kNPC_:
                    procedureType = 0x14;
                    return;
                case kACTI: case kDOOR: case kSTAT: case kSCOL:
                case kTREE: case kFLOR: case kFURN: case kTERM:
                    isObject = true;
                    break;
                }
                break;
            case 2:
                switch (location->PackageTarget_GetTargObjectType())
                {
                case 25:
                    procedureType = 0x14;
                    return;
                case 1: case 5: case 9: case 10: case 26: case 27:
                    isObject = true;
                    break;
                default:
                    procedureType = 0x18;
                    return;
                }
                break;
            }
            if (isObject)
                procedureType = 2;
            else
                procedureType = 3;
        }
        break;
    case 3:
        procedureType = 5;
        break;
    case 4:
        procedureType = 4;
        break;
    case 1:
        if (location)
        {
            PackageProcedure* p = TESPackage_GetPackageSecondLocation();
            if (p && (PackageLocation_GetLocType(p) == 6 || PackageLocation_GetLocReference(p) || PackageLocation_GetLocObject(p) || PackageLocation_GetLocObjectType(p)))
                procedureType = 7;
            else
                procedureType = 0x2B;
        }
        else
            procedureType = -1;
        break;
    case 15:
    case 28:
        procedureType = 0xA;
        break;
    case 2:
        {
            bool isNPC = false;
            if (location)
            {
                switch (location->PackageTarget_GetTargType())
                {
                case 0:
                    {
                        RefPointer ref = LookupRef(location->PackageTarget_GetTargReference());
                        if (ref.ptr)
                        {
                            TESForm* base = ref.ptr->baseForm;
                            if (base && base->cFormType == kNPC_)
                                isNPC = true;
                            ref.Release();
                        }
                    }
                    break;
                case 1:
                    if (location->PackageTarget_GetTargObject() && location->PackageTarget_GetTargObject()->cFormType == kNPC_)
                        isNPC = true;
                    break;
                case 2:
                    if (location->PackageTarget_GetTargObjectType() == 25)
                        isNPC = true;
                    break;
                case 3:
                    if (actor && actor->baseForm && actor->baseForm->cFormType == kNPC_)
                        isNPC = true;
                    break;
                }
                if (isNPC)
                    procedureType = 8;
                else
                    procedureType = 9;
            }
            else
                procedureType = -1;
        }
        break;
    case 20: procedureType = 0xC; break;
    case 21: procedureType = 0xB; break;
    case 23: procedureType = 0x12; break;
    case 26: procedureType = 0x13; break;
    case 27: procedureType = 0x17; break;
    case 7: procedureType = 0x19; break;
    case 8: procedureType = 0x1A; break;
    case 16: procedureType = 0x2A; break;
    case 9: procedureType = 0x1C; break;
    case 29: procedureType = 0x1D; break;
    case 22: procedureType = 0x11; break;
    case 10: procedureType = 0x1E; break;
    case 24: procedureType = 0xE; break;
    case 30: procedureType = 0x1F; break;
    case 31: procedureType = 0x22; break;
    case 12: procedureType = 0x23; break;
    case 13: procedureType = 0x24; break;
    case 32: procedureType = 0x25; break;
    case 33: procedureType = 0x26; break;
    case 14: procedureType = 0x27; break;
    case 34: procedureType = 0x28; break;
    case 35: procedureType = 0x29; break;
    case 36: procedureType = 0x2C; break;
    case 39: procedureType = 0x2F; break;
    case 41: procedureType = 0x15; break;
    case 42: procedureType = 0x16; break;
    case 43: procedureType = 0x20; break;
    case 44: procedureType = 0x33; break;
    default:
        procedureType = -1;
        break;
    }

    if (procedureType == -1)
    {
        char buffer[260];
        FormatTextBuffer(buffer, sizeof(buffer), DAT_142cfbfe0, GetFormEditorID());
        procedureType = 0;
        if (type != 6)
        {
            delete data;
            data = 0;
            PackageLocation* loc = location;
            if (loc)
            {
                PackageTarget_dtor(loc);
                FreeHeap(loc);
            }
            location = 0;
            if (!target)
            {
                void* mem = AllocateDefaultAlignedBytes(0x20);
                target = mem ? PackageLocation_ctor(mem) : 0;
            }
            typeSpecificFlags = 0;
            type = 6;
        }
    }
}
}   // namespace f4m_14071c830

// @f4 0x14071d420
// TESPackage::GetEscortFollowDistance   package.cpp:7670
namespace f4m_14071d430 {
// The escort package's value at +0x10 of its data, or 256 for a package of another type (type 2 is escort).
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    uint32_t unknown010;   // 10
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    uint32_t TESPackage_GetEscortFollowDistance() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

uint32_t TESPackage::TESPackage_GetEscortFollowDistance() const
{
    if (data.packType != 2)
        return 256;
    return static_cast<TESEscortPackageData*>(packData)->unknown010;
}
}   // namespace f4m_14071d430

// @f4 0x14071d440
// TESPackage::EvaluateEscortReference   package.cpp:7683
namespace f4m_14071d450 {
class TESBoundObject;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual void vf1f();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2a();
    virtual void vf2b();
    virtual void vf2c();
    virtual void vf2d();
    // src: reasoned name (slot 46, whether the form is a bound object)
    virtual bool IsBoundObject();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:

    virtual void vfa02f();
    virtual void vfa030();
    virtual void vfa031();
    virtual void vfa032();
    virtual void vfa033();
    virtual void vfa034();
    virtual void vfa035();
    virtual void vfa036();
    virtual void vfa037();
    virtual void vfa038();
    virtual void vfa039();
    virtual void vfa03a();
    virtual void vfa03b();
    virtual void vfa03c();
    virtual void vfa03d();
    virtual void vfa03e();
    virtual void vfa03f();
    virtual void vfa040();
    virtual void vfa041();
    virtual void vfa042();
    virtual void vfa043();
    virtual void vfa044();
    virtual void vfa045();
    virtual void vfa046();
    virtual void vfa047();
    virtual void vfa048();
    virtual void vfa049();
    virtual void vfa04a();
    virtual void vfa04b();
    virtual void vfa04c();
    virtual void vfa04d();
    virtual void vfa04e();
    virtual void vfa04f();
    virtual void vfa050();
    virtual void vfa051();
    virtual void vfa052();
    virtual void vfa053();
    virtual void vfa054();
    virtual void vfa055();
    virtual void vfa056();
    virtual void vfa057();
    virtual void vfa058();
    virtual void vfa059();
    virtual void vfa05a();
    virtual void vfa05b();
    virtual void vfa05c();
    virtual void vfa05d();
    virtual void vfa05e();
    virtual void vfa05f();
    virtual void vfa060();
    virtual void vfa061();
    virtual void vfa062();
    virtual void vfa063();
    virtual void vfa064();
    virtual void vfa065();
    virtual void vfa066();
    virtual void vfa067();
    virtual void vfa068();
    virtual void vfa069();
    virtual void vfa06a();
    virtual void vfa06b();
    virtual void vfa06c();
    virtual void vfa06d();
    virtual void vfa06e();
    virtual void vfa06f();
    virtual void vfa070();
    virtual void vfa071();
    virtual void vfa072();
    virtual void vfa073();
    virtual void vfa074();
    virtual void vfa075();
    virtual void vfa076();
    virtual void vfa077();
    virtual void vfa078();
    virtual void vfa079();
    virtual void vfa07a();
    virtual void vfa07b();
    virtual void vfa07c();
    virtual void vfa07d();
    virtual void vfa07e();
    virtual void vfa07f();
    virtual void vfa080();
    virtual void vfa081();
    virtual void vfa082();
    virtual void vfa083();
    virtual void vfa084();
    virtual void vfa085();
    virtual void vfa086();
    virtual void vfa087();
    virtual void vfa088();
    virtual void vfa089();
    virtual void vfa08a();
    virtual void vfa08b();
    virtual void vfa08c();
    virtual void vfa08d();
    virtual void vfa08e();
    virtual void vfa08f();
    virtual void vfa090();
    virtual void vfa091();
    virtual void vfa092();
    virtual void vfa093();
    virtual void vfa094();
    virtual void vfa095();
    virtual void vfa096();
    virtual void vfa097();
    virtual void vfa098();
    virtual void vfa099();
    virtual void vfa09a();
    virtual void vfa09b();
    virtual void vfa09c();
    virtual void vfa09d();
    virtual void vfa09e();
    virtual void vfa09f();
    virtual void vfa0a0();
    virtual void vfa0a1();
    virtual void vfa0a2();
    virtual void vfa0a3();
    virtual void vfa0a4();
    virtual void vfa0a5();
    virtual void vfa0a6();
    virtual void vfa0a7();
    virtual void vfa0a8();
    virtual void vfa0a9();
    virtual void vfa0aa();
    virtual void vfa0ab();
    virtual void vfa0ac();
    virtual void vfa0ad();
    virtual void vfa0ae();
    virtual void vfa0af();
    virtual void vfa0b0();
    virtual void vfa0b1();
    virtual void vfa0b2();
    virtual void vfa0b3();
    virtual void vfa0b4();
    virtual void vfa0b5();
    virtual void vfa0b6();
    virtual void vfa0b7();
    virtual void vfa0b8();
    virtual void vfa0b9();
    virtual void vfa0ba();
    virtual void vfa0bb();
    virtual void vfa0bc();
    virtual void vfa0bd();
    virtual void vfa0be();
    virtual void vfa0bf();
    // src: reasoned name (slot 192, whether the actor is dead)
    virtual bool IsDead(bool abNotEssential);

    bool GetIsOfType(TESBoundObject* apObject);
};

class TESPackage;

class Actor : public TESObjectREFR
{
public:
    TESPackage* GetCurrentPackage() const;
    bool HasFollower(Actor* apFollower);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: reasoned name (the escort reference search passes this through aiEnumData)
struct EscortReferenceSearch
{
    TESBoundObject* pObject;    // 00
    Actor* pEscorter;           // 08
    bool bCheckFollowers;       // 10
};

// src: reasoned name (the reference the escort search found)
extern TESObjectREFR* pTempTarget;

class TESPackage : public TESForm
{
public:
    static bool EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiEnumData);

    PACKAGE_DATA PackData;              // 20
};

// src: PC_PDB_2019 0x14071d450
bool TESPackage::EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiEnumData)
{
    EscortReferenceSearch* search = (EscortReferenceSearch*)aiEnumData;
    if (!search)
        return false;
    TESBoundObject* object = search->pObject;
    const bool checkFollowers = search->bCheckFollowers;
    Actor* escorter = search->pEscorter;
    if (object->IsBoundObject() && apRef->GetIsOfType(object) && !apRef->IsDeleted()) {
        Actor* actor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
        if (actor) {
            if (actor == escorter || actor->IsDead(true))
                return false;
            if (checkFollowers) {
                TESPackage* package = actor->GetCurrentPackage();
                if (package && package->PackData.cPackType == 1)
                    return false;
                if (escorter->HasFollower(actor))
                    return false;
            }
        }
        pTempTarget = apRef;
        return true;
    }
    return false;
}
}   // namespace f4m_14071d450

// @f4 0x14071d5a0
// TESPackage::ComparePackageSchedules   package.cpp:8005
namespace f4m_14071d5b0 {
struct PackageSchedule
{
    signed char month;       // 0x00: 0 is any
    signed char dayOfWeek;   // 0x01: -1 is any
    signed char date;        // 0x02
    signed char hour;        // 0x03: -1 is any
};

class TESPackage : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48;
    PackageSchedule schedule;   // 0x50
};

// src: reasoned name (sorts the array of TESPackage pointers in AIProcess::UpdateMissedPackages)
// Orders the packages by the start in their schedule; a package that starts at any time goes last.
int ComparePackageSchedules(TESPackage* left, TESPackage* right)
{
    int result = 0;
    if (left && right) {
        if ((left->schedule.month == 0 && right->schedule.month == 0) || left->schedule.month == right->schedule.month) {
            if ((left->schedule.date == 0 && right->schedule.date == -1) || left->schedule.date == right->schedule.date) {
                if ((left->schedule.dayOfWeek == -1 && right->schedule.dayOfWeek == -1) || left->schedule.dayOfWeek == right->schedule.dayOfWeek) {
                    if (!((left->schedule.hour == -1 && right->schedule.hour == -1) || left->schedule.hour == right->schedule.hour))
                        result = (left->schedule.hour != -1 && (right->schedule.hour == -1 || left->schedule.hour < right->schedule.hour)) ? -1 : 1;
                } else {
                    result = (left->schedule.dayOfWeek != -1 && (right->schedule.dayOfWeek == -1 || left->schedule.dayOfWeek < right->schedule.dayOfWeek)) ? -1 : 1;
                }
            } else {
                result = (left->schedule.date != -1 && (right->schedule.date == -1 || left->schedule.date < right->schedule.date)) ? -1 : 1;
            }
        } else {
            result = (left->schedule.month != 0 && (right->schedule.month == 0 || left->schedule.month < right->schedule.month)) ? -1 : 1;
        }
    }
    return result;
}
}   // namespace f4m_14071d5b0

// @f4 0x14071d650
// TESPackage::GetShouldReserveTarget   package.cpp:8016
namespace f4m_14071d660 {
struct Object
{
    uint8_t unknown000[0xc0];
    int32_t unknown0c0;
};

bool TESPackage_GetShouldReserveTarget(const Object* object)
{
    int64_t index = object->unknown0c0;
    return (uint32_t)index <= 0x31 &&
           (0x340000100003cULL & (1ULL << index)) != 0;
}
}   // namespace f4m_14071d660

// @f4 0x14071d680
// TESPackage::IsTargetAnActor   package.cpp:8098
namespace f4m_14071d690 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    uint8_t GetFormType() const { return cFormType; }

    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

class Actor : public TESObjectREFR
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: symbol map (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    // src: reasoned name (PackageTarget::GetTargObject, out of line)
    TESForm* PackageTarget_GetTargObject() const;
};

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    bool IsTargetAnActor(Actor* apActor);

    uint8_t pad20[0x40 - 0x20];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x14071d690
bool TESPackage::IsTargetAnActor(Actor* apActor)
{
    bool result = false;
    PackageTarget* target = pPackTarg;
    if (!target)
        return false;
    switch (target->GetTargType()) {
        case 3:
            if (apActor->GetLinkedRef(0)) {
                TESObjectREFR* linked = apActor->GetLinkedRef(0);
                result = (linked->GetFormType() == 0x41 ? static_cast<Actor*>(linked) : 0) != 0;
            }
            break;
        case 2:
            target->GetTargObjectType();
        case 6:
            result = true;
            break;
        case 1:
            if (target->PackageTarget_GetTargObject()->GetFormType() == 0x2d)
                result = true;
            break;
        case 0: {
            NiPointer<TESObjectREFR> sptarg = GetRefFromHandle(target->GetTargReference());
            TESObjectREFR* ref = sptarg.m_pObject;
            if (ref) {
                if ((ref->GetFormType() == 0x41 ? static_cast<Actor*>(ref) : 0) != 0)
                    result = true;
                ref->DecRefHandle();
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14071d690

// @f4 0x14071d7e0
// TESPackage::IsitDayofTheWeek   package.cpp:8032
namespace f4m_14071d7f0 {
// src: PC_PDB_2019 (DAYS_OF_THE_WEEK)
enum DAYS_OF_THE_WEEK
{
    DAY_SUNDAY = 0,
    DAY_MONDAY = 1,
    DAY_TUESDAY = 2,
    DAY_WEDNESDAY = 3,
    DAY_THURSDAY = 4,
    DAY_FRIDAY = 5,
    DAY_SATURDAY = 6
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    DAYS_OF_THE_WEEK GetDayOfTheWeek() const;
};

// src: symbol map (Calendar::pinstanceS)
extern Calendar* DAT_1458d0ac0;

// src: reasoned name (the package schedule's day field values)
enum PACKAGE_SCHEDULE_DAY
{
    SCHED_SUNDAY = 0,
    SCHED_MONDAY = 1,
    SCHED_TUESDAY = 2,
    SCHED_WEDNESDAY = 3,
    SCHED_THURSDAY = 4,
    SCHED_FRIDAY = 5,
    SCHED_SATURDAY = 6,
    SCHED_WEEKDAYS = 7,
    SCHED_WEEKENDS = 8,
    SCHED_MWF = 9,
    SCHED_TT = 10
};

// src: PC_PDB_2019 (PACK_SCHED_DATA)
struct PACK_SCHED_DATA
{
    char cMonth;        // 00
    char cDayOfWeek;    // 01
    char cDate;         // 02
    char cTime;         // 03
    char cMinute;       // 04
    uint8_t pad05[3];
    int32_t iDuration;  // 08
    uint8_t pad0c[4];
};

// src: PC_PDB_2019 (PackageSchedule)
class PackageSchedule
{
public:
    PACK_SCHED_DATA SchedData;  // 00
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESPackage : public TESForm
{
public:
    bool IsitDayofTheWeek(bool bTestPreviousDay);

    uint8_t pad20[0x50 - 0x20];
    PackageSchedule packSched;  // 50
};

// src: PC_PDB_2019 0x14071d7f0
bool TESPackage::IsitDayofTheWeek(bool bTestPreviousDay)
{
    char cDay = (char)DAT_1458d0ac0->GetDayOfTheWeek();
    if (bTestPreviousDay) {
        --cDay;
        if (cDay < 0)
            cDay = DAY_SATURDAY;
    }
    bool bResult = false;
    switch (packSched.SchedData.cDayOfWeek) {
        case SCHED_SUNDAY:
            if (cDay == DAY_SUNDAY)
                bResult = true;
            break;
        case SCHED_MONDAY:
            if (cDay == DAY_MONDAY)
                bResult = true;
            break;
        case SCHED_TUESDAY:
            if (cDay == DAY_TUESDAY)
                bResult = true;
            break;
        case SCHED_WEDNESDAY:
            if (cDay == DAY_WEDNESDAY)
                bResult = true;
            break;
        case SCHED_THURSDAY:
            if (cDay == DAY_THURSDAY)
                bResult = true;
            break;
        case SCHED_FRIDAY:
            if (cDay == DAY_FRIDAY)
                bResult = true;
            break;
        case SCHED_SATURDAY:
            if (cDay == DAY_SATURDAY)
                bResult = true;
            break;
        case SCHED_WEEKDAYS:
            bResult = true;
            if (cDay == DAY_SUNDAY || cDay == DAY_SATURDAY)
                bResult = false;
            break;
        case SCHED_WEEKENDS:
            if (cDay == DAY_SUNDAY || cDay == DAY_SATURDAY)
                bResult = true;
            break;
        case SCHED_MWF:
            if (cDay == DAY_MONDAY || cDay == DAY_WEDNESDAY || cDay == DAY_FRIDAY)
                bResult = true;
            break;
        case SCHED_TT:
            if (cDay == DAY_TUESDAY || cDay == DAY_THURSDAY)
                bResult = true;
            break;
    }
    return bResult;
}
}   // namespace f4m_14071d7f0

// @f4 0x14071d980
// TESPackage::SaveGame   package.cpp:8154
namespace f4m_14071d990 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;   // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t formID);
};

// src: symbol map (TESDataHandler::pinstanceS)
extern TESDataHandler* DAT_1458cf080;


// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value)
    {
        if (sizeof(T) > 8) {
            SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
        } else {
            const T copy = value;
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                ExpandBuffer(size);
            *(T*)(m_buffer + m_size) = copy;
            m_size = size;
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    // src: reasoned name (slot 4, writes the data to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071d990
void TESPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (!DAT_1458cf080->IsFormIDCreated(iFormID))
        return;
    apSaveGameBuffer->SaveDataEndian(&PackData, 12, 1, 0);
    char csavedDataFlags = 0;
    if (pPackLoc)
        csavedDataFlags = 1;
    if (pPackTarg)
        csavedDataFlags |= 2;
    if (pPackData)
        csavedDataFlags |= 4;
    apSaveGameBuffer->Write(csavedDataFlags);
    if (pPackLoc)
        pPackLoc->SaveGame(apSaveGameBuffer);
    if (pPackTarg)
        pPackTarg->SaveGame(apSaveGameBuffer);
    if (pPackData)
        pPackData->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&ePROCEDURE_TYPE, 4, 4, 0);
}
}   // namespace f4m_14071d990

// @f4 0x14071daa0
// TESPackage::LoadGame   package.cpp:8186
namespace f4m_14071dab0 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}


class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;   // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t formID);
};

// src: symbol map (TESDataHandler::pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    bool GetChangeFlag30() const { return (uiChangeFlags >> 30) & 1; }

    uint8_t pad08[0x40 - 0x08];
    uint32_t uiChangeFlags;     // 40
    uint8_t pad44[0x50 - 0x44];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: symbol map (PackageTarget::PackageTarget); out of line
    PackageTarget* PackageTarget_ctor();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    // src: reasoned name (slot 5, reads the data from the save)
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071dab0
void TESPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!DAT_1458cf080->IsFormIDCreated(iFormID)) {
        if (apLoadGameBuffer->uiChangeFlags & 0x80000000)
            PackData.iPackFlags |= 0x8000;
        if (apLoadGameBuffer->GetChangeFlag30())
            PackData.iPackFlags |= 0x10000;
    } else {
        apLoadGameBuffer->LoadDataEndian(&PackData, 12, 1);
        char csavedDataFlags = 0;
        apLoadGameBuffer->LoadDataEndian(&csavedDataFlags, 1, 1);
        if (csavedDataFlags & 1) {
            void* memory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
            pPackLoc = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            pPackLoc->LoadGame(apLoadGameBuffer);
        }
        if (csavedDataFlags & 2) {
            void* memory = GetMemoryManager().Allocate(sizeof(PackageTarget), 0, false);
            pPackTarg = memory ? static_cast<PackageTarget*>(memory)->PackageTarget_ctor() : 0;
            pPackTarg->LoadGame(apLoadGameBuffer);
        }
        if (csavedDataFlags & 4)
            pPackData->LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&ePROCEDURE_TYPE, 4, 4);
    }
}
}   // namespace f4m_14071dab0

// @f4 0x14071dc30
// TESPackage::Revert   package.cpp:8229
namespace f4m_14071dc40 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x8];
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
};

extern unsigned __int64 DAT_1458cf080;
unsigned char TESDataHandler_IsFormIDCreated(unsigned __int64, unsigned int);

void TESPackage_Revert(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = TESDataHandler_IsFormIDCreated(DAT_1458cf080, apThis->u14);
	if (!(unsigned char)r0)
	{
	if ((apArg1->u44 & 0x80000000))
	{
	apThis->u20 = apThis->u20 & 0xffff7fff;
	}
	unsigned int v0 = apArg1->u44 >> 0x1e;
	if (((unsigned char)(v0) & 1))
	{
	apThis->u20 = apThis->u20 & 0xfffeffff;
	}
	}
}
}   // namespace f4m_14071dc40

// @f4 0x14071df90
// TESPackage::InitializeChosenPackage   package.cpp:8368
namespace f4m_14071dfa0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void RemoveFollower(BSPointerHandle<Actor> ahFollower);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);

    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetIdleTarget)
    BSPointerHandle<TESObjectREFR> AIProcess_GetTarget() const;
    void ChangePackage(Actor* apActor, TESPackage* apPackage);
    void SetPackageDoneOnce(bool abDone);
};

class Actor : public TESObjectREFR
{
public:
    TESPackage* GetCurrentPackage() const;
    BSPointerHandle<Actor> GetActorHandle();

    uint8_t pad108[0x300 - 0x108];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    void CalculateProcedureType(TESObjectREFR* apRef);
    void InitializeChosenPackage(Actor* apActor);

    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0xc0 - 0x30];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071dfa0
void TESPackage::InitializeChosenPackage(Actor* apActor)
{
    TESPackage* pCurrent;
    NiPointer<TESObjectREFR> spref;
    TESObjectREFR* ref;
    Actor* pLeader;
    ExtraDataList* pList;
    if (ePROCEDURE_TYPE == (uint32_t)-1)
        CalculateProcedureType(apActor->GetLinkedRef(0));
    if (apActor) {
        pCurrent = apActor->GetCurrentPackage();
        if (pCurrent && pCurrent != this) {
            if (pCurrent->PackData.cPackType == 1) {
                spref = GetRefFromHandle(apActor->pCurrentProcess->AIProcess_GetTarget());
                ref = spref.m_pObject;
                if (ref) {
                    pLeader = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                    if (pLeader) {
                        pList = pLeader->pExtraList;
                        pList->RemoveFollower(apActor->GetActorHandle());
                    }
                    ref->DecRefHandle();
                }
            }
            apActor->pCurrentProcess->ChangePackage(apActor, pCurrent);
            apActor->pCurrentProcess->SetPackageDoneOnce(false);
        }
    }
}
}   // namespace f4m_14071dfa0

// @f4 0x14071e410
// TESPackage::GetObjectTypeFromForm   package.cpp:8397
namespace f4m_14071e420 {
struct InventoryForm;
struct FormMethods {
  void *preceding[113];
  bool (*isSpecial)(InventoryForm *);
};
struct InventoryForm {
  FormMethods *methods;
  char recordHeader[0x12];
  unsigned char type;
};
struct LinkedForm : InventoryForm {
  char recordData[0xc8 - sizeof(InventoryForm)];
  void *payload;
};
struct WeaponForm : InventoryForm {
  char weaponData[0x2cf - sizeof(InventoryForm)];
  signed char weaponType;
  bool isCategory19() const {
    return static_cast<unsigned>(weaponType + 1) <= 7;
  }
  bool isCategory20() const {
    switch (weaponType) {
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
    }
  }
};

extern bool TESFormUtils_IsSpellForm(InventoryForm *form);

unsigned TESPackage_GetObjectTypeFromForm(InventoryForm *form) {
  unsigned category = 0;
  if (form) {
    switch (form->type) {
    case 27:
      category = 1;
      break;
    case 30:
      category = 3;
      break;
    case 31:
      category = 4;
      break;
    case 32:
      category = 5;
      break;
    case 34:
      category = 7;
      break;
    case 35:
    case 143:
      category = 8;
      break;
    case 40:
      if (static_cast<LinkedForm *>(form)->payload)
        category = 9;
      break;
    case 41:
      category = 9;
      break;
    case 42:
    case 55:
      category = 10;
      break;
    case 45:
      category = 25;
      break;
    case 47:
      category = 13;
      break;
    case 48:
      category = form->methods->isSpecial(form) ? 15 : 14;
      break;
    case 33:
      category = form->methods->isSpecial(form) ? 15 : 6;
      break;
    case 29:
      category = 2;
      break;
    case 43: {
      const WeaponForm *weapon = static_cast<const WeaponForm *>(form);
      category = 11;
      if (weapon->isCategory19())
        category = 19;
      else if (weapon->isCategory20())
        category = 20;
    } break;
    case 44:
      category = 12;
      break;
    case 123:
      category = 28;
      break;
    default:
      if (TESFormUtils_IsSpellForm(form))
        category = 21;
    }
  }
  return category;
}
}   // namespace f4m_14071e420

// @f4 0x14071e660
// TESPackage::GetObjectTypeName   package.cpp:8978
namespace f4m_14071e670 {
// The name of the package's type, from the table of package type names.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern const char* PackageTypeNames[];   // the package type names

// PACKAGE_DATA after CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESPackage); data after CommonLibF4 TESPackages.h
class TESPackage
{
public:
    virtual ~TESPackage();
    const char* TESPackage_GetObjectTypeName() const;

    unsigned char unknown008[0x18];
    PACKAGE_DATA data;   // 020
};

const char* TESPackage::TESPackage_GetObjectTypeName() const
{
    return PackageTypeNames[data.packType];
}
}   // namespace f4m_14071e670

// @f4 0x14071e680
// TESPackage::GetPackageRadiusActorToLocation   package.cpp:7780
namespace f4m_14071e690 {
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual bool vf1e() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;      // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* pXMarker;

// src: symbol map (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    bool IsFurniture() const;
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float TESObjectREFR_GetModelBoundSize();

    uint8_t pad20[0xe0 - 0x20];
    TESForm* pObjectReference;  // e0
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE)
enum SIT_SLEEP_STATE
{
};

// src: symbol map (ActorState)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01();
    virtual void vs02();
    virtual void vs03();
    virtual void vs04();
    virtual void vs05();
    virtual void vs06();
    virtual void vs07();
    virtual void vs08();
    virtual void vs09();
    virtual void vs0a();
    virtual void vs0b();
    virtual void vs0c();
    virtual void vs0d();
    virtual void vs0e();
    virtual void vs0f();
    virtual void vs10();
    virtual void vs11();
    virtual void vs12();
    virtual void vs13();
    virtual void vs14();
    virtual void vs15();
    virtual void vs16();
    virtual void vs17();
    virtual void vs18();
    virtual void vs19();
    virtual void vs1a();
    virtual void vs1b();
    virtual void vs1c();
    virtual void vs1d();
    virtual void vs1e();
    virtual void vs1f();
    virtual void vs20();
    virtual void vs21();
    virtual void vs22();
    virtual void vs23();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pade8[0x128 - 0xe8];
    ActorState actorState;  // 128
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

private:
    uint32_t GetRadius() const;

    friend class TESPackage;
};

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    float GetPackageRadiusActorToLocation(Actor* apMobileObject, bool abSecondLoc);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071e690
float TESPackage::GetPackageRadiusActorToLocation(Actor* apMobileObject, bool abSecondLoc)
{
    PackageLocation* pLoc;
    if (abSecondLoc)
        pLoc = GetPackageSecondLocation();
    else
        pLoc = pPackLoc;
    if (pLoc) {
        float fRadius = (float)pLoc->GetRadius();
        int iRadius = pLoc->GetRadius();
        if (!iRadius) {
            TESObjectREFR* pRef = pLoc->GetRunningPackageLocReference(apMobileObject);
            if (pRef) {
                Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                if (pRef->IsFurniture())
                    iRadius = 10;
                else if (pActor) {
                    if (pActor->actorState.GetSitSleepState() == 7)
                        iRadius = 90;
                    else
                        iRadius = (int)pRef->TESObjectREFR_GetModelBoundSize() + 20;
                } else if (pRef->pObjectReference->vf1e() || pRef->pObjectReference == pXMarker)
                    iRadius = 20;
                else
                    iRadius = (int)pRef->TESObjectREFR_GetModelBoundSize() + 20;
                if (iRadius < 0)
                    iRadius = 0;
            } else if (pLoc->GetLocType() == 3) {
                iRadius = 10;
            }
        }
        if (iRadius)
            fRadius = (float)iRadius;
        else
            fRadius = 100.0f;
        return fRadius;
    }
    return 0.0f;
}
}   // namespace f4m_14071e690

// @f4 0x14071e7d0
// TESPackage::GetPackageRadiusActorToRefTarget   package.cpp:7836
namespace f4m_14071e7e0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d();
    virtual bool vf1e() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* pXMarker;

class TESPackage;
class PackageTarget;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESPackage* GetPackageExtra() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual void vr8b();
    virtual void vr8c();
    virtual void vr8d();
    virtual void vr8e();
    virtual void vr8f();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    // src: reasoned name (slot 148, the top corner of the reference's bound box)
    virtual NiPoint3 GetBoundMax() const;

    bool IsFurniture() const;
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float TESObjectREFR_GetModelBoundSize();

    uint8_t pad30[0xc0 - 0x30];
    NiPoint3 angle;             // c0
    uint8_t padcc[0xd0 - 0xcc];
    NiPoint3 location;          // d0
    uint8_t paddc[0xe0 - 0xdc];
    TESForm* pObjectReference;  // e0
    uint8_t pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;  // 100
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();
    float GetReach() const;
    float GetEyeLevel() const;
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    int GetTargValue() const;
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    uint8_t pad05[0x10 - 0x05];
};

class TESPackage : public TESForm
{
public:
    float GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool);

    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0x40 - 0x30];
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071e7e0
float TESPackage::GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool)
{
    Actor* pActor = apMobileObject->cFormType == 0x41 ? apMobileObject : 0;
    NiPointer<TESObjectREFR> sptargref = GetRefFromHandle(apMobileObject->GetCurrentTarget());
    NiPointer<TESObjectREFR> spref = sptargref;
    int iRadius = 0;
    if (spref.m_pObject) {
        if (spref.m_pObject->IsFurniture()) {
            iRadius = 10;
        } else if (spref.m_pObject->pObjectReference->vf1e() || spref.m_pObject->pObjectReference == pXMarker) {
            iRadius = 20;
        } else {
            TESPackage* pPackage = pActor->pExtraList->GetPackageExtra();
            if (PackData.cPackType == 0x1c && pPackage && pPackage->pPackTarg)
                iRadius = pPackage->pPackTarg->GetTargValue();
            else if (pPackTarg && ePROCEDURE_TYPE != 0x18)
                iRadius = pPackTarg->GetTargValue();
            if (!iRadius) {
                Actor* pTargActor = spref.m_pObject->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                if (!pTargActor) {
                    iRadius = (int)spref.m_pObject->TESObjectREFR_GetModelBoundSize();
                    const int type = spref.m_pObject->pObjectReference->cFormType;
                    if (type != 0x1b && type != 0x1f && type != 0x24 && type != 0x25) {
                        float fReach = pActor->GetReach();
                        iRadius += (int)fReach;
                        float fHeight = pActor->GetEyeLevel() + pActor->location.z - fReach;
                        if (fHeight > spref.m_pObject->location.z) {
                            fHeight -= spref.m_pObject->location.z;
                            if (!(fHeight >= apMobileObject->GetBoundMax().z * 0.5f))
                                iRadius += (int)(apMobileObject->GetBoundMax().z * 0.5f);
                        }
                    }
                }
            }
        }
    }
    float fRadius;
    if (iRadius)
        fRadius = (float)iRadius;
    else
        fRadius = 100.0f;
    if (spref.m_pObject)
        spref.m_pObject->DecRefHandle();
    return fRadius;
}
}   // namespace f4m_14071e7e0

// @f4 0x14071e9f0
// TESPackage::GetPackageRadiusTargetToLocation   package.cpp:7918
namespace f4m_14071ea00 {
struct TypedValueSource_140718120;

extern float DAT_14371b438;
uint32_t TESPackage_GetLocationRadius(TypedValueSource_140718120*);
void* TESPackage_GetPackageSecondLocation(void* subject);
void* PackageLocation_GetRunningPackageLocReference(void* value, void* arg);
bool TESObjectREFR_IsFurniture(void* value);
float TESObjectREFR_GetModelBoundSize(void* value);

struct Subject_14071ea00 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    void* unk38;                    
};

float TESPackage_GetPackageRadiusTargetToLocation(Subject_14071ea00* subject, void* arg, bool flag)
{
    int value = TESPackage_GetLocationRadius((TypedValueSource_140718120*)subject);
    if (value == 0) {
        void* current;
        if (flag)
            current = TESPackage_GetPackageSecondLocation(subject);
        else
            current = subject->unk38;

        if (current == 0)
            return DAT_14371b438;

        current = PackageLocation_GetRunningPackageLocReference(current, arg);
        if (current == 0)
            return DAT_14371b438;

        if (TESObjectREFR_IsFurniture(current)) {
            __m128i ten = _mm_cvtsi32_si128(10);
            return _mm_cvtss_f32(_mm_cvtepi32_ps(ten));
        }

        value = (int)TESObjectREFR_GetModelBoundSize(current);
    }

    if (value > 0)
        return (float)value;

    return DAT_14371b438;
}
}   // namespace f4m_14071ea00

// @f4 0x14071eab0
// TESPackage::RebuildProcedureTypeIfNecessary   package.cpp:9495
namespace f4m_14071eac0 {
struct Record_14071eac0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8;
    int state;
};
extern void TESPackage_CalculateProcedureType(Record_14071eac0* record, void* context);

// src: reasoned - invokes initialization when the cached state has the uninitialized sentinel.
void InitializeStateIfNeeded(Record_14071eac0* record, void* context)
{
    if (record->state == -1)
        TESPackage_CalculateProcedureType(record, context);
}
}   // namespace f4m_14071eac0

// @f4 0x14071ead0
// TESPackage::GetSecondLocationRadius   package.cpp:5966
namespace f4m_14071eae0 {
void* TESPackage_GetPackageSecondLocation(void);
void PackageLocation_GetRadius(void*);

void TESPackage_GetSecondLocationRadius(void)
{
    void* result = TESPackage_GetPackageSecondLocation();
    if (result != 0)
    {
        PackageLocation_GetRadius(result);
    }
}
}   // namespace f4m_14071eae0

// @f4 0x14071eb00
// GetObjectbyPackObjTypeFunctor::operator()   package.cpp:9505
namespace f4m_14071eb10 {
uint64_t TESPackage_FormMatchesPackageObjectType(uint64_t, uint32_t);
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);

uint32_t GetObjectbyPackObjTypeFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = TESPackage_FormMatchesPackageObjectType(value2, value1);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
        const uint64_t callResult2 = BGSInventoryItem_SumStackCounts(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(callResult2);
        return 0;
    }
    return 1;
}
}   // namespace f4m_14071eb10

// @f4 0x14071eb70
// <lambda_e75f9ae4d080f9cac7de3803686e213f>::operator()   aiprocess.h:1380
namespace f4m_14071eb80 {
void BSTArray_Add(void* target);

int32_t lambda_e75f9ae4_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_14071eb80

// @f4 0x14071eba0
// <lambda_5246dfff5140f3fdd78e5f2980601ebc>::operator()   aiprocess.h:1395
namespace f4m_14071ebb0 {
void BSTArray_Add_2(void* target);

int32_t lambda_5246dfff_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_14071ebb0

// @f4 0x14071ebc0
// <lambda_7c768cf660988380ccab5888a5597e19>::operator()   bgsbasealias.h:166
namespace f4m_14071ebd0 {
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
int lambda_7c768cf6_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14071ebd0

// @f4 0x14071ebf0
// <lambda_7c768cf660988380ccab5888a5597e19>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14071ec00 {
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
int lambda_7c768cf6(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14071ec00

// @f4 0x14071ec70
// <lambda_9ca2198170afa1e0f3761a567c0b2643>::<lambda_9ca2198170afa1e0f3761a567c0b2643>   bsqueuedresourcecollection.h:216
namespace f4m_14071ec80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_9ca21981_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14071ec80

// @f4 0x14071ec80
// <lambda_9ca2198170afa1e0f3761a567c0b2643>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14071ec90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9ca21981_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071ec90

// @f4 0x14071ed00
// <lambda_1659cfbd4d132275192c1bd6a9aed0dc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14071ed10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1659cfbd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071ed10

// @f4 0x14071ed80
// <lambda_978cb94da8db4a3173e191dee09802e9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14071ed90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_978cb94d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071ed90

// @f4 0x14071ee30
// <lambda_71833390ed4850fa974ef8acefebb6b6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14071ee40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_71833390_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14071ee40

// @f4 0x14071ee50
// <lambda_71833390ed4850fa974ef8acefebb6b6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14071ee60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_71833390(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14071ee60

// @f4 0x14071ee80
// <lambda_ad61be8c0e58e18eda20d744375b0fb3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14071ee90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad61be8c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14071ee90

// @f4 0x14071eed0
// <lambda_ad61be8c0e58e18eda20d744375b0fb3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14071eee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad61be8c(ManagedObject* const& object)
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
}   // namespace f4m_14071eee0

// @f4 0x14071ef90
// <lambda_a6d31c02b5655ae013c84148ce9192dc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14071efa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14071efa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14071efa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14071efa0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14071efa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a6d31c02_op_call(void* context, Entry14071efa0** item)
{
    EntryManager14071efa0* manager = DAT_1438ccfd0;
    Entry14071efa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14071efa0

// @f4 0x14071efe0
// <lambda_a6d31c02b5655ae013c84148ce9192dc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14071eff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a6d31c02(ManagedObject* const& object)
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
}   // namespace f4m_14071eff0

// @f4 0x14071f060
// <lambda_7aca7f657ae8e9659e4c07b7558c6934>::operator()   aiprocess.h:1441
namespace f4m_14071f070 {
// src: modding community (TESForm_14071f070, formType at 0x1A)
struct TESForm_14071f070
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_14071f070* const& form);

struct FormTypeFilter_14071f070
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_7aca7f65_op_call(const FormTypeFilter_14071f070* filter, TESForm_14071f070* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_14071f070

// @f4 0x14071f0a0
// <lambda_a86ae0e619568715ec5618f7243c2f57>::operator()   aiprocess.h:1453
namespace f4m_14071f0b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_a86ae0e6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14071f0b0

// @f4 0x14071f0e0
// <lambda_f61600cd36ed77c8f022158a3d44808e>::operator()   aiprocess.h:1441
namespace f4m_14071f0f0 {
struct Form_14071f0f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14071f0f0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_14071f0f0** form);

struct Functor_14071f0f0
{
    const uint8_t* formType;
    Collector_14071f0f0** collector;

    uint32_t operator()(Form_14071f0f0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_f61600cd_op_call(Functor_14071f0f0* self, Form_14071f0f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_14071f0f0

// @f4 0x14071f120
// DialoguePackage::DialoguePackage   dialoguepackage.h:41
namespace f4m_14071f130 {
// src: PC_PDB_2019 0x14071f130 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TESPackage
{
protected:
    TESPackage();
    virtual ~TESPackage();
    uint8_t pad08[0xc0];
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4() : unk00(0) {}

    uint32_t unk00;   // 00
};

class DialoguePackage : public TESPackage
{
public:
    DialoguePackage();

    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d hTalkingActor;   // C8 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9 hGenericSecondLoc;   // CC BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0 hActor;   // D0 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4 hTargetActor;   // D4 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    bool bActorHeadTrack;   // D8
    bool bCreatedPack;   // D9
    float fEventWaitTimer;   // DC
    float fListenTimer;   // E0
    bool bSceneGenerated;   // E4
};

DialoguePackage::DialoguePackage()
    : TESPackage(), hTalkingActor(), hGenericSecondLoc(), hActor(), hTargetActor(), bActorHeadTrack(true), bCreatedPack(false), fEventWaitTimer(0.0f), fListenTimer(0.0f)
{
}
}   // namespace f4m_14071f130

// @f4 0x14071f180
// PackageCreator::PackageCreator   package.cpp:121
namespace f4m_14071f190 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142cfbf08[];

uint64_t PackageCreator_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfbf08);
    IFormFactory_RegisterFormFactory(0x52, arg1);
    return arg1;
}
}   // namespace f4m_14071f190

// @f4 0x14071f1b0
// PackageCreator::~PackageCreator   package.cpp:122
namespace f4m_14071f1c0 {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DAT_142cfbf08[];

uint64_t PackageCreator_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfbf08);
    IFormFactory_UnregisterFormFactory(0x52);
    return IFormFactory_dtor(arg1);
}
}   // namespace f4m_14071f1c0

// @f4 0x14071f1e0
// DialoguePackage::`scalar deleting destructor'
namespace f4m_14071f1f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void DialoguePackage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialoguePackage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DialoguePackage_dtor(apArg1, apArg2);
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
}   // namespace f4m_14071f1f0

// @f4 0x14071f240
// PackageCreator::`scalar deleting destructor'
namespace f4m_14071f250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfbf08[];
extern unsigned char DAT_1438cc980[];
void* IFormFactory_dtor(void*);
void* IFormFactory_UnregisterFormFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PackageCreator_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfbf08;
    IFormFactory_UnregisterFormFactory(0x52, apArg2);
    IFormFactory_dtor(apArg1);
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
}   // namespace f4m_14071f250

// @f4 0x14071f2b0
// TESPackage::`scalar deleting destructor'
namespace f4m_14071f2c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESPackage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESPackage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESPackage_dtor(apArg1, apArg2);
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
}   // namespace f4m_14071f2c0

// @f4 0x14071f320
// PackageCreator::Create   package.cpp:124
namespace f4m_14071f330 {
class MemoryManager;
class TESPackage;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESPackage* TESPackage_ctor(void* storage);

class PackageCreator {
public:
    virtual ~PackageCreator();
    virtual TESPackage* Create();
};

// src: RTTI identifies PackageCreator and TESPackage. Create describes the guarded construction.
TESPackage* PackageCreator::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return TESPackage_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14071f330

// @f4 0x14071f4b0
// PackageCreator::GetFormID   package.cpp:126
namespace f4m_14071f4c0 {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t PackageCreator_GetFormID();  // vtable slot 3
    virtual uint32_t PackageCreator_GetObjectType();  // vtable slot 5
    virtual uint32_t PackageCreator_GetObjectCategory();  // vtable slot 6
};

// Returns the constant 82 for this class.
uint32_t PackageCreator::PackageCreator_GetFormID()
{
    return 82;
}
}   // namespace f4m_14071f4c0

// @f4 0x14071f4c0
// PackageCreator::GetFormName   package.cpp:125
namespace f4m_14071f4d0 {
class PackageCreator {
public:
    virtual const char* GetFormName() const;
};

// src: RTTI identifies the factory. The form factory interface defines the name accessor.
const char* PackageCreator::GetFormName() const
{
    return "Package";
}
}   // namespace f4m_14071f4d0

// @f4 0x14071f4d0
// TESPackage::GetGuardWarnBehavior   package.h:161
namespace f4m_14071f4e0 {
struct Record_14071f4e0
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int flags;
};

// src: reasoned - returns the inverse of flag bit twenty-eight.
unsigned char IsFlagTwentyEightClear(const Record_14071f4e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 28);
    return static_cast<unsigned char>(static_cast<unsigned char>(~bits) & 1ULL);
}
}   // namespace f4m_14071f4e0

// @f4 0x14071f4e0
// PackageCreator::GetObjectCategory   package.cpp:128
namespace f4m_14071f4f0 {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t PackageCreator_GetFormID();  // vtable slot 3
    virtual uint32_t PackageCreator_GetObjectType();  // vtable slot 5
    virtual uint32_t PackageCreator_GetObjectCategory();  // vtable slot 6
};

// Returns the constant 5 for this class.
uint32_t PackageCreator::PackageCreator_GetObjectCategory()
{
    return 5;
}
}   // namespace f4m_14071f4f0

// @f4 0x14071f4f0
// PackageCreator::GetObjectName   package.cpp:129
namespace f4m_14071f500 {
class PackageCreator {
public:
    virtual const char* GetObjectName() const;
};

// src: RTTI identifies the factory. The form factory interface defines the name accessor.
const char* PackageCreator::GetObjectName() const
{
    return "Package";
}
}   // namespace f4m_14071f500

// @f4 0x14071f500
// PackageCreator::GetObjectType   package.cpp:127
namespace f4m_14071f510 {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t PackageCreator_GetFormID();  // vtable slot 3
    virtual uint32_t PackageCreator_GetObjectType();  // vtable slot 5
    virtual uint32_t PackageCreator_GetObjectCategory();  // vtable slot 6
};

// Returns the constant 47 for this class.
uint32_t PackageCreator::PackageCreator_GetObjectType()
{
    return 47;
}
}   // namespace f4m_14071f510

// @f4 0x14071f510
// TESPackage::GetPackageConditions   package.h:277
namespace f4m_14071f520 {
struct UnkObject {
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
    uint8_t unk60;
};

void* TESPackage_GetPackageConditions(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_14071f520

// @f4 0x14071f520
// TESPackage::GetPackageLocation   package.h:272
namespace f4m_14071f530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* TESPackage_GetPackageLocation(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_14071f530

// @f4 0x14071f530
// TESPackage::GetPackageTarget   package.h:275
namespace f4m_14071f540 {
struct UnkObject {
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

void* TESPackage_GetPackageTarget(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14071f540

// @f4 0x14071f540
// TESPackage::GetRefCount   package.h:489
namespace f4m_14071f550 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    unsigned char padc0;
    unsigned char padc1;
    unsigned char padc2;
    unsigned char padc3;
    unsigned int unkc4;
};

unsigned int TESPackage_GetRefCount(C* self)
{
    return self->unkc4;
}
}   // namespace f4m_14071f550

// @f4 0x14071f550
// PackageSchedule::GetStartDate   packageschedule.h:120
namespace f4m_14071f560 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
};

unsigned int PackageSchedule_GetStartDate(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_14071f560

// @f4 0x14071f560
// PackageSchedule::GetStartDayOfWeek   packageschedule.h:113
namespace f4m_14071f570 {
struct UnkObject {
    uint8_t unk00;
    int8_t unk01;
};

int PackageSchedule_GetStartDayOfWeek(UnkObject* self) {
    return self->unk01;
}
}   // namespace f4m_14071f570

// @f4 0x14071f570
// PackageSchedule::GetStartMonth   packageschedule.h:106
namespace f4m_14071f580 {
// src: reasoned name: reads a signed byte and widens it to int.
int ReadSignedByte(const signed char *value) { return *value; }
}   // namespace f4m_14071f580

// @f4 0x14071f580
// TESPackage::GetUsePrefSpeed   package.h:522
namespace f4m_14071f590 {
struct Record_14071f590
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char TESPackage_GetUsePrefSpeed(const Record_14071f590* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14071f590

// @f4 0x14071f590
// TESPackage::GetWearSleepOutfit   package.h:527
namespace f4m_14071f5a0 {
struct Record_14071f5a0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char TESPackage_GetWearSleepOutfit(const Record_14071f5a0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 29);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14071f5a0

// @f4 0x14071f5a0
// TESPackage::GuardGetTargetIsLinkedRef   package.h:207
namespace f4m_14071f5b0 {
struct Flags
{
	char pad00[0x2a];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool TESPackage_GuardGetTargetIsLinkedRef(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14071f5b0

// @f4 0x14071f5b0
// Actor::IsMountDismount   actor.h:1169
namespace f4m_14071f5c0 {
// Reasoned: bit 3 of the flags at 0x43c.
struct FUN_14071f5c0_Object
{
    bool Actor_IsMountDismount() const;
    bool IsBit() const { return bit3 ? true : false; }

    uint8_t  unk00[0x43c];
    uint32_t unkLow : 3; // 0x43c
    uint32_t bit3 : 1;
    uint32_t unkHigh : 28;
};

bool FUN_14071f5c0_Object::Actor_IsMountDismount() const
{
    return IsBit();
}
}   // namespace f4m_14071f5c0

// @f4 0x14071f5c0
// TESPackage::IsPackageOwner   package.h:493
namespace f4m_14071f5d0 {
class TESPackage;

bool TESPackage_IsPackageOwner(const TESPackage*)
{
    return true;
}
}   // namespace f4m_14071f5d0

// @f4 0x14071f5d0
// PackageLocation::IsRadiusNonZero   packagelocation.h:159
namespace f4m_14071f5e0 {
// PackageLocation_IsRadiusNonZero: whether the 32-bit value at +0x0C is not zero.
// src: reasoned (name unknown)
struct Object_14071f5e0 {
    uint64_t unk00;  // 00
    uint32_t unk08;  // 08
    uint32_t value;  // 0C

    bool PackageLocation_IsRadiusNonZero();
};

bool Object_14071f5e0::PackageLocation_IsRadiusNonZero()
{
    return value != 0;
}
}   // namespace f4m_14071f5e0

// @f4 0x14071f5e0
// TESPackage::QIgnoreCombat   package.h:167
namespace f4m_14071f5f0 {
struct Record_14071f5f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char TESPackage_QIgnoreCombat(const Record_14071f5f0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 20);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14071f5f0

// @f4 0x14071f5f0
// TESPackage::QPackageConditionsConst   package.h:278
namespace f4m_14071f600 {
struct UnkObject {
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
    uint8_t unk60;
};

void* TESPackage_QPackageConditionsConst(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_14071f600

// @f4 0x14071f600
// PackageLocation::QRefCollectionIndex   packagelocation.h:136
namespace f4m_14071f610 {
// Stand-in for the object whose 32-bit field at 0x10 is read.
struct UnkObject_14071f610 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

uint32_t PackageLocation_QRefCollectionIndex(UnkObject_14071f610* self)
{
    return self->unk10;
}
}   // namespace f4m_14071f610

// @f4 0x14071f610
// PackageSchedule::QStartHour   packageschedule.h:127
namespace f4m_14071f620 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
};

unsigned int PackageSchedule_QStartHour(UnkObject* self) {
    return self->unk03;
}
}   // namespace f4m_14071f620

// @f4 0x14071f620
// TESPackage::SandboxGetLocationIsLinkedRef   package.h:216
namespace f4m_14071f630 {
struct Flags
{
	char pad00[0x2a];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool TESPackage_SandboxGetLocationIsLinkedRef(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14071f630

// @f4 0x14071f630
// TESPackage::SandboxSetAllowConversation   package.h:227
namespace f4m_14071f640 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void TESPackage_SandboxSetAllowConversation(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfffb;
	return;
	}
	apThis->u2a = apThis->u2a | 4;
}
}   // namespace f4m_14071f640

// @f4 0x14071f650
// TESPackage::SandboxSetAllowEating   package.h:225
namespace f4m_14071f660 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void TESPackage_SandboxSetAllowEating(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfffe;
	return;
	}
	apThis->u2a = apThis->u2a | 1;
}
}   // namespace f4m_14071f660

// @f4 0x14071f670
// TESPackage::SandboxSetAllowFurniture   package.h:229
namespace f4m_14071f680 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void TESPackage_SandboxSetAllowFurniture(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xffef;
	return;
	}
	apThis->u2a = apThis->u2a | 0x10;
}
}   // namespace f4m_14071f680

// @f4 0x14071f690
// TESPackage::SandboxSetAllowIdleMarkers   package.h:228
namespace f4m_14071f6a0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void TESPackage_SandboxSetAllowIdleMarkers(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfff7;
	return;
	}
	apThis->u2a = apThis->u2a | 8;
}
}   // namespace f4m_14071f6a0

// @f4 0x14071f6b0
// TESPackage::SandboxSetAllowSleeping   package.h:226
namespace f4m_14071f6c0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void TESPackage_SandboxSetAllowSleeping(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfffd;
	return;
	}
	apThis->u2a = apThis->u2a | 2;
}
}   // namespace f4m_14071f6c0

// @f4 0x14071f6d0
// TESPackage::SandboxSetAllowWandering   package.h:230
namespace f4m_14071f6e0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void TESPackage_SandboxSetAllowWandering(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xffdf;
	return;
	}
	apThis->u2a = apThis->u2a | 0x20;
}
}   // namespace f4m_14071f6e0

// @f4 0x14071f6f0
// TESPackage::SandboxSetLocationIsLinkedRef   package.h:224
namespace f4m_14071f700 {
// TESPackage_SandboxSetLocationIsLinkedRef: sets or clears flag 0x40 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object_14071f700 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void TESPackage_SandboxSetLocationIsLinkedRef(bool a_set);
};

void Object_14071f700::TESPackage_SandboxSetLocationIsLinkedRef(bool a_set)
{
    if (a_set) {
        flags |= 0x40;
    } else {
        flags &= ~0x40;
    }
}
}   // namespace f4m_14071f700

// @f4 0x14071f710
// TESPackage::SetAllowFalls   package.h:153
namespace f4m_14071f720 {
// TESPackage_SetAllowFalls: sets or clears flag 0x80000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetAllowFalls(bool a_set);
};

void Object_14071f720::TESPackage_SetAllowFalls(bool a_set)
{
    if (a_set) {
        flags |= 0x80000;
    } else {
        flags &= ~0x80000u;
    }
}
}   // namespace f4m_14071f720

// @f4 0x14071f730
// TESPackage::SetAllowsSwim   package.h:128
namespace f4m_14071f740 {
// TESPackage_SetAllowsSwim: sets or clears flag 0x40000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetAllowsSwim(bool a_set);
};

void Object_14071f740::TESPackage_SetAllowsSwim(bool a_set)
{
    if (a_set) {
        flags |= 0x40000;
    } else {
        flags &= ~0x40000u;
    }
}
}   // namespace f4m_14071f740

// @f4 0x14071f750
// TESPackage::SetAlwaysSneak   package.h:127
namespace f4m_14071f760 {
// TESPackage_SetAlwaysSneak: sets or clears flag 0x20000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f760 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetAlwaysSneak(bool a_set);
};

void Object_14071f760::TESPackage_SetAlwaysSneak(bool a_set)
{
    if (a_set) {
        flags |= 0x20000;
    } else {
        flags &= ~0x20000u;
    }
}
}   // namespace f4m_14071f760

// @f4 0x14071f770
// TESPackage::SetCombatAlert   package.h:129
namespace f4m_14071f780 {
struct TargetData
{
    uint8_t unknown000[0x20];
    uint32_t flags;
};

void TESPackage_SetCombatAlert(TargetData* object, bool enabled)
{
    if (!enabled)
        object->flags |= 0x8000000;
    else
        object->flags &= 0xf7ffffff;
}
}   // namespace f4m_14071f780

// @f4 0x14071f790
// TESPackage::SetCombatStyle   package.h:312
namespace f4m_14071f7a0 {
struct UnkObject {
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
    void* unk68;
};

void TESPackage_SetCombatStyle(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_14071f7a0

// @f4 0x14071f7a0
// TESPackage::SetContinueDuringCombat   package.h:159
namespace f4m_14071f7b0 {
// TESPackage_SetContinueDuringCombat: sets or clears flag 0x4000000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f7b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetContinueDuringCombat(bool a_set);
};

void Object_14071f7b0::TESPackage_SetContinueDuringCombat(bool a_set)
{
    if (a_set) {
        flags |= 0x4000000;
    } else {
        flags &= ~0x4000000u;
    }
}
}   // namespace f4m_14071f7b0

// @f4 0x14071f7c0
// TESPackage::SetDefensive   package.h:147
namespace f4m_14071f7d0 {
// TESPackage_SetDefensive: sets or clears flag 0x400000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f7d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetDefensive(bool a_set);
};

void Object_14071f7d0::TESPackage_SetDefensive(bool a_set)
{
    if (a_set) {
        flags |= 0x400000;
    } else {
        flags &= ~0x400000u;
    }
}
}   // namespace f4m_14071f7d0

// @f4 0x14071f7e0
// TESPackage::SetDrawWeaponFlag   package.h:130
namespace f4m_14071f7f0 {
// TESPackage_SetDrawWeaponFlag: sets or clears flag 0x800000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f7f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetDrawWeaponFlag(bool a_set);
};

void Object_14071f7f0::TESPackage_SetDrawWeaponFlag(bool a_set)
{
    if (a_set) {
        flags |= 0x800000;
    } else {
        flags &= ~0x800000u;
    }
}
}   // namespace f4m_14071f7f0

// @f4 0x14071f800
// TESPackage::SetFOEnableAggroRadiusBehavior   package.h:181
namespace f4m_14071f810 {
// TESPackage_SetFOEnableAggroRadiusBehavior: sets or clears flag 0x40 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f810 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableAggroRadiusBehavior(bool a_set);
};

void Object_14071f810::TESPackage_SetFOEnableAggroRadiusBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x40;
    } else {
        flags &= ~0x40;
    }
}
}   // namespace f4m_14071f810

// @f4 0x14071f820
// TESPackage::SetFOEnableAvoidRadiationBehavior   package.h:183
namespace f4m_14071f830 {
// TESPackage_SetFOEnableAvoidRadiationBehavior: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableAvoidRadiationBehavior(bool a_set);
};

void Object_14071f830::TESPackage_SetFOEnableAvoidRadiationBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_14071f830

// @f4 0x14071f840
// TESPackage::SetFOEnableFriendlyFireComments   package.h:180
namespace f4m_14071f850 {
// TESPackage_SetFOEnableFriendlyFireComments: sets or clears flag 0x20 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f850 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableFriendlyFireComments(bool a_set);
};

void Object_14071f850::TESPackage_SetFOEnableFriendlyFireComments(bool a_set)
{
    if (a_set) {
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}
}   // namespace f4m_14071f850

// @f4 0x14071f860
// TESPackage::SetFOEnableGreetCorpseBehavior   package.h:178
namespace f4m_14071f870 {
// TESPackage_SetFOEnableGreetCorpseBehavior: sets or clears flag 0x8 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableGreetCorpseBehavior(bool a_set);
};

void Object_14071f870::TESPackage_SetFOEnableGreetCorpseBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x8;
    } else {
        flags &= ~0x8;
    }
}
}   // namespace f4m_14071f870

// @f4 0x14071f880
// TESPackage::SetFOEnableHellosToPlayer   package.h:175
namespace f4m_14071f890 {
void TESPackage_SetFOEnableHellosToPlayer(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_14071f890

// @f4 0x14071f8a0
// TESPackage::SetFOEnableIdleChatterBehavior   package.h:182
namespace f4m_14071f8b0 {
// TESPackage_SetFOEnableIdleChatterBehavior: sets or clears flag 0x80 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f8b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableIdleChatterBehavior(bool a_set);
};

void Object_14071f8b0::TESPackage_SetFOEnableIdleChatterBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80;
    }
}
}   // namespace f4m_14071f8b0

// @f4 0x14071f8c0
// TESPackage::SetFOEnableIdleChatterOffforScene   package.h:185
namespace f4m_14071f8d0 {
struct Obj_FUN_14071f8d0 {
    char pad[0x28];
    uint16_t flags;
};

void TESPackage_SetFOEnableIdleChatterOffforScene(Obj_FUN_14071f8d0* self, bool set) {
    if (set)
        self->flags |= 0x400;
    else
        self->flags &= ~0x400;
}
}   // namespace f4m_14071f8d0

// @f4 0x14071f8e0
// TESPackage::SetFOEnableObserveCombatBehavior   package.h:177
namespace f4m_14071f8f0 {
// TESPackage_SetFOEnableObserveCombatBehavior: sets or clears flag 0x4 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f8f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableObserveCombatBehavior(bool a_set);
};

void Object_14071f8f0::TESPackage_SetFOEnableObserveCombatBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_14071f8f0

// @f4 0x14071f900
// TESPackage::SetFOEnableRandomConversations   package.h:176
namespace f4m_14071f910 {
// TESPackage_SetFOEnableRandomConversations: sets or clears flag 0x2 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableRandomConversations(bool a_set);
};

void Object_14071f910::TESPackage_SetFOEnableRandomConversations(bool a_set)
{
    if (a_set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace f4m_14071f910

// @f4 0x14071f920
// TESPackage::SetFOEnableReactionToPlayerActions   package.h:179
namespace f4m_14071f930 {
// TESPackage_SetFOEnableReactionToPlayerActions: sets or clears flag 0x10 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableReactionToPlayerActions(bool a_set);
};

void Object_14071f930::TESPackage_SetFOEnableReactionToPlayerActions(bool a_set)
{
    if (a_set) {
        flags |= 0x10;
    } else {
        flags &= ~0x10;
    }
}
}   // namespace f4m_14071f930

// @f4 0x14071f940
// TESPackage::SetFOEnableWorldInteractions   package.h:184
namespace f4m_14071f950 {
// TESPackage_SetFOEnableWorldInteractions: sets or clears flag 0x200 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void TESPackage_SetFOEnableWorldInteractions(bool a_set);
};

void Object_14071f950::TESPackage_SetFOEnableWorldInteractions(bool a_set)
{
    if (a_set) {
        flags |= 0x200;
    } else {
        flags &= ~0x200;
    }
}
}   // namespace f4m_14071f950

// @f4 0x14071f960
// TESPackage::SetForceUnequipWeapon   package.h:131
namespace f4m_14071f970 {
// TESPackage_SetForceUnequipWeapon: sets or clears flag 0x200000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f970 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetForceUnequipWeapon(bool a_set);
};

void Object_14071f970::TESPackage_SetForceUnequipWeapon(bool a_set)
{
    if (a_set) {
        flags |= 0x200000;
    } else {
        flags &= ~0x200000u;
    }
}
}   // namespace f4m_14071f970

// @f4 0x14071f980
// TESPackage::SetGuardWarnBehavior   package.h:162
namespace f4m_14071f990 {
struct TargetData
{
    uint8_t unknown000[0x20];
    uint32_t flags;
};

void TESPackage_SetGuardWarnBehavior(TargetData* object, uint8_t enabled)
{
    if (!enabled)
        object->flags |= 0x10000000;
    else
        object->flags &= 0xefffffff;
}
}   // namespace f4m_14071f990

// @f4 0x14071f9a0
// TESPackage::SetIgnoreCombat   package.h:168
namespace f4m_14071f9b0 {
// TESPackage_SetIgnoreCombat: sets or clears flag 0x100000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f9b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetIgnoreCombat(bool a_set);
};

void Object_14071f9b0::TESPackage_SetIgnoreCombat(bool a_set)
{
    if (a_set) {
        flags |= 0x100000;
    } else {
        flags &= ~0x100000u;
    }
}
}   // namespace f4m_14071f9b0

// @f4 0x14071f9c0
// PackageEventAction::SetType   packageeventaction.h:67
namespace f4m_14071f9d0 {
// Stand-in for the object whose 32-bit field at 0x8 is written.
struct UnkObject_14071f9d0 {
    uint64_t unk00;
    uint32_t unk08;
};

void PackageEventAction_SetType(UnkObject_14071f9d0* self, uint32_t value)
{
    self->unk08 = value;
}
}   // namespace f4m_14071f9d0

// @f4 0x14071f9d0
// TESPackage::SetUseMaxSpeed   package.h:126
namespace f4m_14071f9e0 {
struct Object_14071f9e0
{
    void TESPackage_SetUseMaxSpeed(bool set);

    uint8_t  unk00[0x20];
    uint32_t flags; // 0x20
};

// Sets or clears flag 0x2000.
void Object_14071f9e0::TESPackage_SetUseMaxSpeed(bool set)
{
    if (set)
    {
        flags |= 0x2000;
    }
    else
    {
        flags &= ~0x2000u;
    }
}
}   // namespace f4m_14071f9e0

// @f4 0x14071f9f0
// TESPackage::SetWearSleepOutfit   package.h:132
namespace f4m_14071fa00 {
// TESPackage_SetWearSleepOutfit: sets or clears flag 0x20000000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071fa00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void TESPackage_SetWearSleepOutfit(bool a_set);
};

void Object_14071fa00::TESPackage_SetWearSleepOutfit(bool a_set)
{
    if (a_set) {
        flags |= 0x20000000;
    } else {
        flags &= ~0x20000000u;
    }
}
}   // namespace f4m_14071fa00

// @f4 0x142a626c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a626d0 {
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
}   // namespace f4m_142a626d0

// @f4 0x142a626f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a62700 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a62700

// @f4 0x142a62700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a62710 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a62710

// @f4 0x142a62710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a62720 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a62720

// @f4 0x142a62720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a62730 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a62730

// @f4 0x142a62730
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a62740 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a62740

// @f4 0x142a62740
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a62750 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a62750

// @f4 0x142a62750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a62760 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a62760

// @f4 0x142a62760
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62770 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_ctor(GlobalObject* object);
void destroy_ProcedureTypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName);
    return atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a62770

// @f4 0x142a62780
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62790 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_ctor(GlobalObject* object);
void destroy_ProcedureTypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_2()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_2);
    return atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a62790

// @f4 0x142a627a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a627b0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a627b0

// @f4 0x142a627c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a627d0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a627d0

// @f4 0x142a627e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a627f0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a627f0

// @f4 0x142a62800
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62810 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_4()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a62810

// @f4 0x142a62820
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62830 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_5;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_5();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_5()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_5);
    return atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a62830

// @f4 0x142a62840
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62850 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a62850

// @f4 0x142a62860
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62870 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_7;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_7()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_7);
    return atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a62870

// @f4 0x142a62880
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62890 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_8;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_8();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_8()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_8);
    return atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a62890

// @f4 0x142a628a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a628b0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_9;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_9);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a628b0

// @f4 0x142a628c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a628d0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_10;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_10();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_10()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_10);
    return atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a628d0

// @f4 0x142a628e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a628f0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_11;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_11();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_11()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_11);
    return atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a628f0

// @f4 0x142a62900
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a62910 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a62910

// @f4 0x142a62920
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a62930 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a62930

// @f4 0x142a62940
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a62950 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a62950

// @f4 0x142a62950
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a62960 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a62960

// @f4 0x142a62970
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a62980 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a62980

// @f4 0x142a62990
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a629a0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a629a0

// @f4 0x142a629b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a629c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a629c0

// @f4 0x142a629d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a629e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a629e0

// @f4 0x142a62ca0
// `anonymous namespace'::`dynamic initializer for 'sPackageFactory''   package.cpp:135
namespace f4m_142a62cb0 {
extern unsigned char sPackageFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sPackageFactory();

void init_sPackageFactory()
{
    IFormFactory_RegisterFormFactory(0x52, sPackageFactory_f);
    atexit_f(destroy_sPackageFactory);
}
}   // namespace f4m_142a62cb0

// @f4 0x142a62cd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a62ce0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05bd4;
extern float DAT_145a05bd8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05bd4 = fBS2HkScaleSC_f;
    DAT_145a05bd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a62ce0

// @f4 0x142a62d00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a62d10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05bc4;
extern float DAT_145a05bc8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05bc4 = fHk2BSScaleSC;
    DAT_145a05bc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a62d10

// @f4 0x142bbc7a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbc7b0 {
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
void DestroyNiPtrArray_142bbc7b0() {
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
}   // namespace f4m_142bbc7b0

// @f4 0x142bbc800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbc810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbc810

// @f4 0x142bbc810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbc820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbc820

// @f4 0x142bbc820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbc830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbc830

// @f4 0x142bbc830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbc840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbc840

// @f4 0x142bbc840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbc850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbc850

// @f4 0x142bbc850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbc860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbc860

// @f4 0x142bbc860
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbc870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbc870

// @f4 0x142bbc870
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::ProcedureTypeName''
namespace f4m_142bbc880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbc880

// @f4 0x142bbc880
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbc890

// @f4 0x142bbc890
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbc8a0

// @f4 0x142bbc8a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbc8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbc8b0

// @f4 0x142bbc8b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbc8c0

// @f4 0x142bbc8c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbc8d0

// @f4 0x142bbc8d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbc8e0

// @f4 0x142bbc8e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbc8f0

// @f4 0x142bbc8f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbc900

// @f4 0x142bbc900
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbc910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbc910

// @f4 0x142bbc910
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbc920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbc920

// @f4 0x142bbc920
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbc930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbc930

// @f4 0x142bbcaf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPackageFactory''
namespace f4m_142bbcb00 {
extern unsigned char DAT_142cfbf08[];
extern void* sPackageFactory_f;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void destroy_sPackageFactory()
{
    sPackageFactory_f = DAT_142cfbf08;
    IFormFactory_UnregisterFormFactory(0x52);
    IFormFactory_dtor(&sPackageFactory_f);
}
}   // namespace f4m_142bbcb00
