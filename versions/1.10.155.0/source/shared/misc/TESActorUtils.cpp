#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1401e6a70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e6a80 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e6a80

// @f4 0x1401e6ac0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e6ad0 {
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
}   // namespace f4m_1401e6ad0

// @f4 0x1401e6bc0
// ActorUtils::GetBodyPart3D   tesactorutils.cpp:68
namespace f4m_1401e6bd0 {
struct Object;

struct Object
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x19d];
	unsigned __int64 u1b8;
};

unsigned __int64 TESRace_GetBodyPartData(unsigned __int64);
unsigned __int64 ActorUtils_GetBodyPart3D(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 ActorUtils_GetBodyPart3D_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	unsigned __int64 v2;
	v2 = 0;
	if (apThis->u1a == 0x2d)
	{
	unsigned __int64 v0 = apThis->u1b8;
	unsigned __int64 v1;
	v1 = 0;
	if (v0)
	{
	unsigned __int64 r0 = TESRace_GetBodyPartData(v0);
	v1 = r0;
	}
	unsigned __int64 r1 = ActorUtils_GetBodyPart3D(v1, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3));
	v2 = r1;
	}
	return v2;
}
}   // namespace f4m_1401e6bd0

// @f4 0x1401e6c20
// ActorUtils::GetWeaponBoneName   tesactorutils.cpp:86
namespace f4m_1401e6c30 {
extern uint32_t DAT_1458d4178;
extern uint8_t DAT_1458d4170[];
extern const char DAT_142c4bb83;
extern void BSFixedString_ctor(void* str, const char* text);
extern void __cdecl QEmptyString_2_destroy_empty();
extern int __cdecl atexit(void (*func)());
extern uint32_t BSFixedString_QLength(const void* str);
extern uint32_t BGSEquipIndex_DEFAULT;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESRace
{
public:
    char pad000[0x5d8];
    uint8_t* EquipSlotArray;
    char pad5e0[8];
    uint32_t EquipSlotArraySize;
};

class BSFixedString;

namespace ActorUtils
{
    const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

extern const BSFixedString FixedStrings_strWeapon;
extern const BSFixedString FixedStrings_strWeaponLeft;

// src: PC_PDB_2019 0x1401e6c30
const BSFixedString& ActorUtils::GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex)
{
    uint8_t* name;
    if (aEquipIndex.uiIndex < arRace.EquipSlotArraySize)
    {
        name = arRace.EquipSlotArray;
        uint64_t offset = aEquipIndex.uiIndex;
        name += 8;
        offset <<= 4;
        name += offset;
    }
    else
    {
        uint32_t guard = DAT_1458d4178;
        name = DAT_1458d4170;
        if (!(guard & 1))
        {
            DAT_1458d4178 = guard | 1;
            BSFixedString_ctor(name, &DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
    }
    if (BSFixedString_QLength(name))
        return *(const BSFixedString*)name;
    const BSFixedString* result;
    if (aEquipIndex.uiIndex == BGSEquipIndex_DEFAULT)
        result = &FixedStrings_strWeapon;
    else
        result = &FixedStrings_strWeaponLeft;
    return *result;
}
}   // namespace f4m_1401e6c30

// @f4 0x1401e6cc0
// ActorUtils::IsImmobile   tesactorutils.cpp:96
namespace f4m_1401e6cd0 {
// src: PC_PDB_2019 0x1401e6cd0 (declaration types; members are read and written at byte offsets)

class TESRace1401e6cd0 {
public:
    enum { kImmobile = 9 };

    uint8_t unk000[0x1a0];
    uint32_t flags;  // 1A0: DATA flags

    bool IsImmobile() const { return ((flags >> kImmobile) & 1) != 0; }
};

class TESBoundObject1401e6cd0 {
public:
    uint8_t unk000[0x1b8];
};

class TESNPC1401e6cd0 : public TESBoundObject1401e6cd0 {
public:
    TESRace1401e6cd0* race;  // 1B8
};

class TESObjectREFR {
public:
    uint8_t unk000[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk01b[0xe0 - 0x1b];
    TESBoundObject1401e6cd0* objectReference;  // E0

    TESBoundObject1401e6cd0* GetObjectReference() const { return objectReference; }

    // Checked downcast: the reference itself when its form type is T's, otherwise null.
    template <class T>
    const T* As() const
    {
        return formType == T::kFormType ? static_cast<const T*>(this) : 0;
    }
};

class Actor1401e6cd0 : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };
};

namespace ActorUtils {
    bool IsImmobile(const TESObjectREFR& ref);
}

bool ActorUtils::IsImmobile(const TESObjectREFR& ref)
{
    TESNPC1401e6cd0* npc = ref.As<Actor1401e6cd0>() ? static_cast<TESNPC1401e6cd0*>(ref.GetObjectReference()) : 0;
    return npc && npc->race && npc->race->IsImmobile();
}
}   // namespace f4m_1401e6cd0

// @f4 0x1401e6d00
// <lambda_f6d2f8fef4392794fabe984054eadf92>::<lambda_f6d2f8fef4392794fabe984054eadf92>   bsqueuedresourcecollection.h:216
namespace f4m_1401e6d10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_f6d2f8fe_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401e6d10

// @f4 0x1401e6d10
// <lambda_f6d2f8fef4392794fabe984054eadf92>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e6d20 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f6d2f8fe_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e6d20

// @f4 0x1401e6d90
// <lambda_51c468aec7d34223c071986f31c9cd2d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e6da0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_51c468ae_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e6da0

// @f4 0x1401e6e20
// <lambda_59c32d61d204fa38a19b122cf17802b0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e6e30 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_59c32d61_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e6e30

// @f4 0x1401e6e40
// <lambda_59c32d61d204fa38a19b122cf17802b0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e6e50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_59c32d61(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e6e50

// @f4 0x1401e6e90
// <lambda_257183ab9ffc8f0302e731e226e6701b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e6ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_257183ab_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e6ea0

// @f4 0x1401e6ee0
// <lambda_257183ab9ffc8f0302e731e226e6701b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e6ef0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_257183ab(ManagedObject* const& object)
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
}   // namespace f4m_1401e6ef0

// @f4 0x1429b3990
// `dynamic initializer for 'CompanionDisableMenuAllDO_SC''   tesactorutils.cpp:24
namespace f4m_1429b39a0 {
extern unsigned char CompanionDisableMenuAllDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CompanionDisableMenuAllDO_SC();

void init_CompanionDisableMenuAllDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuAllDO_SC_f, "CompanionDisableMenuAll_DO", 4, "Disables all companion-based menu use.");
    atexit_f(destroy_CompanionDisableMenuAllDO_SC);
}
}   // namespace f4m_1429b39a0

// @f4 0x1429b39d0
// `dynamic initializer for 'CompanionDisableMenuCommandDO_SC''   tesactorutils.cpp:25
namespace f4m_1429b39e0 {
extern unsigned char CompanionDisableMenuCommandDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CompanionDisableMenuCommandDO_SC();

void init_CompanionDisableMenuCommandDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuCommandDO_SC_f, "CompanionDisableMenuCommand_DO", 4, "Disables the ability to command a companion.");
    atexit_f(destroy_CompanionDisableMenuCommandDO_SC);
}
}   // namespace f4m_1429b39e0

// @f4 0x1429b3a10
// `dynamic initializer for 'CompanionDisableMenuDialogueDO_SC''   tesactorutils.cpp:26
namespace f4m_1429b3a20 {
extern unsigned char CompanionDisableMenuDialogueDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CompanionDisableMenuDialogueDO_SC();

void init_CompanionDisableMenuDialogueDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuDialogueDO_SC_f, "CompanionDisableMenuDialogue_DO", 4, "Disables the ability to enter dialogue with a companion.");
    atexit_f(destroy_CompanionDisableMenuDialogueDO_SC);
}
}   // namespace f4m_1429b3a20

// @f4 0x1429b3a50
// `dynamic initializer for 'CompanionDisableMenuDismissDO_SC''   tesactorutils.cpp:27
namespace f4m_1429b3a60 {
extern unsigned char CompanionDisableMenuDismissDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CompanionDisableMenuDismissDO_SC();

void init_CompanionDisableMenuDismissDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuDismissDO_SC_f, "CompanionDisableMenuDismiss_DO", 4, "Disables the ability to dismiss a companion.");
    atexit_f(destroy_CompanionDisableMenuDismissDO_SC);
}
}   // namespace f4m_1429b3a60

// @f4 0x1429b3a90
// `dynamic initializer for 'CompanionDisableMenuTradeDO_SC''   tesactorutils.cpp:28
namespace f4m_1429b3aa0 {
extern unsigned char CompanionDisableMenuTradeDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CompanionDisableMenuTradeDO_SC();

void init_CompanionDisableMenuTradeDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuTradeDO_SC_f, "CompanionDisableMenuTrade_DO", 4, "Disables the ability to trade with a companion.");
    atexit_f(destroy_CompanionDisableMenuTradeDO_SC);
}
}   // namespace f4m_1429b3aa0

// @f4 0x1429b3ad0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429b3ae0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429b3ae0

// @f4 0x1429b3af0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429b3b00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429b3b00

// @f4 0x1429b3b10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b3b20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b3b20

// @f4 0x1429b3b20
// `dynamic initializer for 'FastTravelFlightLandingLinkedRefKeyword_DO''   tesactorutils.cpp:30
namespace f4m_1429b3b30 {
extern unsigned char FastTravelFlightLandingLinkedRefKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FastTravelFlightLandingLinkedRefKeyword_DO();

void init_FastTravelFlightLandingLinkedRefKeyword_DO()
{
    BGSDefaultObject_ctor(FastTravelFlightLandingLinkedRefKeyword_DO_f, "FastTravelFlightLandingLinkedRefKeyword_DO", 4, "Used to point flying creatures to a perch reference so they don't land right on a map marker.");
    atexit_f(destroy_FastTravelFlightLandingLinkedRefKeyword_DO);
}
}   // namespace f4m_1429b3b30

// @f4 0x1429b3b60
// `dynamic initializer for 'PassengerMountCanFastTravel_DO''   tesactorutils.cpp:31
namespace f4m_1429b3b70 {
extern unsigned char PassengerMountCanFastTravel_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PassengerMountCanFastTravel_DO();

void init_PassengerMountCanFastTravel_DO()
{
    BGSDefaultObject_ctor(PassengerMountCanFastTravel_DO_f, "PassengerMountCanFastTravel_DO", 4, "Used to identify whether a passenger mount is capable of doing fast travel.");
    atexit_f(destroy_PassengerMountCanFastTravel_DO);
}
}   // namespace f4m_1429b3b70

// @f4 0x1429b3ba0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429b3bb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429b3bb0

// @f4 0x1429b3bc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429b3bd0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429b3bd0

// @f4 0x1429b3be0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429b3bf0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429b3bf0

// @f4 0x142b5b420
// `dynamic atexit destructor for 'CompanionDisableMenuAllDO_SC''
namespace f4m_142b5b430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuAllDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CompanionDisableMenuAllDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuAllDO_SC_f); }
}   // namespace f4m_142b5b430

// @f4 0x142b5b430
// `dynamic atexit destructor for 'CompanionDisableMenuCommandDO_SC''
namespace f4m_142b5b440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuCommandDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CompanionDisableMenuCommandDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuCommandDO_SC_f); }
}   // namespace f4m_142b5b440

// @f4 0x142b5b440
// `dynamic atexit destructor for 'CompanionDisableMenuDialogueDO_SC''
namespace f4m_142b5b450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuDialogueDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CompanionDisableMenuDialogueDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuDialogueDO_SC_f); }
}   // namespace f4m_142b5b450

// @f4 0x142b5b450
// `dynamic atexit destructor for 'CompanionDisableMenuDismissDO_SC''
namespace f4m_142b5b460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuDismissDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CompanionDisableMenuDismissDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuDismissDO_SC_f); }
}   // namespace f4m_142b5b460

// @f4 0x142b5b460
// `dynamic atexit destructor for 'CompanionDisableMenuTradeDO_SC''
namespace f4m_142b5b470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuTradeDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CompanionDisableMenuTradeDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuTradeDO_SC_f); }
}   // namespace f4m_142b5b470

// @f4 0x142b5b470
// `dynamic atexit destructor for 'FastTravelFlightLandingLinkedRefKeyword_DO''
namespace f4m_142b5b480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelFlightLandingLinkedRefKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FastTravelFlightLandingLinkedRefKeyword_DO() { BGSDefaultObject_dtor(&FastTravelFlightLandingLinkedRefKeyword_DO_f); }
}   // namespace f4m_142b5b480

// @f4 0x142b5b480
// `dynamic atexit destructor for 'PassengerMountCanFastTravel_DO''
namespace f4m_142b5b490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PassengerMountCanFastTravel_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PassengerMountCanFastTravel_DO() { BGSDefaultObject_dtor(&PassengerMountCanFastTravel_DO_f); }
}   // namespace f4m_142b5b490
