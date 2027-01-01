#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1409ff840
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409ff850 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409ff850

// @f4 0x1409ff890
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409ff8a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409ff8a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409ff8a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409ff8a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409ff8a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409ff8a0** item)
{
    EntryManager1409ff8a0* manager = DAT_1458cd0a0;
    Entry1409ff8a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409ff8a0

// @f4 0x1409ff8e0
// CompanionListener::UpdatePickRef   companionlistener.cpp:35
namespace f4m_1409ff8f0 {
class Actor;
enum COMMAND_TYPE {};
class ExtraDataList;
class PlayerCharacter;
class TBO_InstanceData;
class TESObjectREFR;
namespace UIUtils { char const * GetHUDTextForCommandOnTarget(COMMAND_TYPE, TESObjectREFR *); }
void CompanionListener_UpdatePickRef(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    TBO_InstanceData * GetInstanceData() const;
};
class PlayerCharacter {
public:
    Actor * GetActorDoingPlayerCommand();
    COMMAND_TYPE EvaluateForCommandType(Actor *, TESObjectREFR *) const;
    bool ObjectCloseEnoughToPickUp(TESObjectREFR const *) const;
};

extern uint64_t DAT_1458df008;
extern uint8_t * DAT_1458e2b30;
extern char CompanionListener_CompanionModeActiveS;
extern uint32_t CompanionListener_CurrCompanion;
extern uint8_t * pPlayer;
bool BSPointerHandleManagerInterface_GetSmartPointer(uint8_t *, uint8_t *);

uint64_t GetAsActor(uint8_t *);
uint8_t * ViewCasterBase_QActivatePickRef(uint8_t *, uint8_t *);
bool BSTValueEventSource_SetValueIfDifferent(uint8_t *, bool *);

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void CompanionListener_UpdatePickRef(uint8_t *self,uint8_t *a1)
{
    uint64_t v3;
    uint8_t *v4;
    bool v5;
    char v6;
    uint32_t CVar7;
    uint8_t *v8;
    uint8_t *v9;
    uint8_t *v10;
    uint8_t *v11;
    char *v12;
    bool home_18;
    uint64_t home_20;
    uint8_t *s28 [2];

    if (CompanionListener_CompanionModeActiveS == '\0') {
        return;
    }
    s28[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer((uint8_t *)&CompanionListener_CurrCompanion, (uint8_t *)s28);
    v4 = s28[0];
    v8 = (uint8_t *)GetAsActor(s28[0]);
    v3 = DAT_1458df008;
    v9 = ((uint8_t *)(((PlayerCharacter *)(pPlayer))->GetActorDoingPlayerCommand()));
    if ((((v8 != (uint8_t *)0x0) && (bit_26(*(uint32_t *)(v8 + 0x2d0)))) && (v8 == v9)) && (((v5 = ((PlayerCharacter *)(pPlayer))->ObjectCloseEnoughToPickUp((TESObjectREFR const *)(v4)), v5 && ((*(uint32_t *)(v8 + 0x130) & 0x1e0000) != 0xe0000)) && (v10 = ViewCasterBase_QActivatePickRef(DAT_1458e2b30,(uint8_t *)(&home_20)), *(int *)v10 == CompanionListener_CurrCompanion)))) {
        v11 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(v8 + 0x100)))->GetInstanceData()));
        v6 = (*(char (**)(uint8_t *, uint64_t, uint8_t *))(*(int64_t *)(v8 + 0x50) + 8))(v8 + 0x50,v3,v11);
        home_18 = true;
        if (v6 == '\0') goto LAB_1409ff9de;
    }
    home_18 = false;
LAB_1409ff9de:
    BSTValueEventSource_SetValueIfDifferent((uint8_t *)(self + 0x18),&home_18);
    if (self[0x20] != (uint8_t)0x0) {
        CVar7 = ((uint32_t)(((PlayerCharacter *)(pPlayer))->EvaluateForCommandType((Actor *)(v9), (TESObjectREFR *)(v4))));
        v12 = ((char *)(UIUtils::GetHUDTextForCommandOnTarget((COMMAND_TYPE)(CVar7), (TESObjectREFR *)(v4))));
        *(char **)(self + 0x10) = v12;
    }
    if (v4 != (uint8_t *)0x0) {
        DecRefCount(v4 + 0x20);
    }
    return;
}
}   // namespace f4m_1409ff8f0

// @f4 0x1409ffd80
// CompanionListener::EndCompanionCommandState   companionlistener.cpp:177
namespace f4m_1409ffd90 {
struct BSHandleRefObject {
	virtual void Destroy();
	virtual void DeleteThis();
	volatile long refCount;
	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

struct TESObjectREFR {
	void* vtbl;
	unsigned long long formData0;
	unsigned long long formData1;
	unsigned short formFlags;
	unsigned char formType;
	unsigned char formPad[5];
	BSHandleRefObject refObject;
};

struct Actor : TESObjectREFR {
	void SetCommandState(bool state, bool force);
};

extern unsigned int CompanionListener_CurrCompanion;
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned int& handle, TESObjectREFR*& out);

class CompanionListener {
public:
	static void EndCompanionCommandState();
};

// src: PC_PDB_2019 0x1409ffd90
void CompanionListener::EndCompanionCommandState()
{
	TESObjectREFR* spref = 0;
	BSPointerHandleManagerInterface_GetSmartPointer(CompanionListener_CurrCompanion, spref);
	if (!spref)
		return;
	Actor* actor = spref->formType == 0x41 ? static_cast<Actor*>(spref) : 0;
	if (actor) {
		spref->refObject.IncRef();
		Actor* held = static_cast<Actor*>(spref);
		held->SetCommandState(false, false);
		held->refObject.DecRef();
	}
	spref->refObject.DecRef();
}
}   // namespace f4m_1409ffd90

// @f4 0x1409ffe40
// <lambda_331fc8b9c65096ddafc14aeb9f311596>::operator()   aiprocess.h:1380
namespace f4m_1409ffe50 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_331fc8b9_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_1409ffe50

// @f4 0x1409ffe70
// <lambda_edcbb15f67ffcfa9cead7edc9a971c21>::operator()   aiprocess.h:1395
namespace f4m_1409ffe80 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_edcbb15f_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_1409ffe80

// @f4 0x1409ffea0
// <lambda_77fb63081b6f4bdc5efeb5f805dee316>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409ffeb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_77fb6308_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409ffeb0

// @f4 0x1409fff20
// <lambda_7987a394a7b6c8f90df91f8f7a90e1d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fff30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_7987a394_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fff30

// @f4 0x1409fffa0
// <lambda_ad8cf89efd5f18af7f7276c72a829462>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fffb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ad8cf89e_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fffb0

// @f4 0x140a00020
// <lambda_ea2a105292c192f0673d5fcf3372ab86>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a00030 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458d0800;  // the host singleton

void BSResource_Streamer_RescheduleEntry_4(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ea2a1052_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a00030

// @f4 0x140a000a0
// <lambda_fe98326ce4433340562367a09e737d57>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a000b0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cf070;  // the host singleton

void BSResource_Streamer_RescheduleEntry_5(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_fe98326c_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a000b0

// @f4 0x140a00130
// <lambda_300d56f42d3fa4f7bebc7d84fdeec055>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a00140 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a00140 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a00140 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a00140* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a00140* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_300d56f4_op_call(void* context, Entry140a00140** item)
{
    EntryManager140a00140* manager = DAT_1438ccfd0;
    Entry140a00140* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a00140

// @f4 0x140a00180
// <lambda_300d56f42d3fa4f7bebc7d84fdeec055>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a00190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_300d56f4(ManagedObject* const& object)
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
}   // namespace f4m_140a00190

// @f4 0x140a00200
// <lambda_6061818815ef3be52a757a15270f555b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a00210 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_60618188_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a00210

// @f4 0x140a00220
// <lambda_6061818815ef3be52a757a15270f555b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a00230 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_60618188(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a00230

// @f4 0x140a00250
// <lambda_8b5f5f1dbad137f250ebf157b54c91ad>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a00260 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a00260 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a00260 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a00260* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a00260* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8b5f5f1d_op_call(void* context, Entry140a00260** item)
{
    EntryManager140a00260* manager = DAT_1458cd0a0;
    Entry140a00260* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a00260

// @f4 0x140a002a0
// <lambda_8b5f5f1dbad137f250ebf157b54c91ad>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a002b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8b5f5f1d(ManagedObject* const& object)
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
}   // namespace f4m_140a002b0

// @f4 0x140a00300
// <lambda_e1f8f28b1092b7194199b7fd2133b374>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a00310 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_e1f8f28b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140a00310

// @f4 0x140a00320
// <lambda_e1f8f28b1092b7194199b7fd2133b374>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a00330 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_e1f8f28b(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140a00330

// @f4 0x140a00350
// <lambda_8c5f02ce311180b680a090389077a40e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a00360 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_8c5f02ce_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140a00360

// @f4 0x140a00370
// <lambda_8c5f02ce311180b680a090389077a40e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a00380 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_8c5f02ce(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140a00380

// @f4 0x140a003e0
// <lambda_8aeb058083c994459e410f5a410816b0>::operator()   aiprocess.h:1441
namespace f4m_140a003f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_8aeb0580_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a003f0

// @f4 0x140a00420
// <lambda_85167c0602db4e1b220b1e6e3e330a80>::operator()   aiprocess.h:1453
namespace f4m_140a00430 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_85167c06_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_140a00430

// @f4 0x140a00460
// <lambda_92deb7ab4f95af3fdcec81712fa35fe0>::operator()   aiprocess.h:1441
namespace f4m_140a00470 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_92deb7ab_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a00470

// @f4 0x140a004d0
// Find<BSTEventSink<CompanionMenuEnabled> *,ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *,BSTEventSink<CompanionMenuEnabled> *>,BSTArrayHeapAllocator,BSTEventSink<CompanionMenuEnabled> *>   bstarrayalg.h:197
namespace f4m_140a004e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a004e0

// @f4 0x140a00520
// Find<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator,BSTEventSink<CompanionMenuEnabled> *>   bstarrayalg.h:220
namespace f4m_140a00530 {
struct ListEntry;

struct EntryList
{
    ListEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t Find_2(ListEntry* const& entry) const;
};

int32_t EntryList::Find_2(ListEntry* const& entry) const
{
    int32_t foundIndex = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (foundIndex != -1)
        {
            break;
        }
        if (entries[index] == entry)
        {
            foundIndex = index;
        }
    }
    return foundIndex;
}
}   // namespace f4m_140a00530

// @f4 0x140a00570
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a00580 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60080;   // the static object
extern LazyResult* DAT_145a60070;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60070) {
        DAT_145a60070 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60080, argument);
    }
}
}   // namespace f4m_140a00580

// @f4 0x140a005a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled> > > >::InitSDM<BSTGlobalEvent::KillSD   bstsingleton.h:111
namespace f4m_140a005b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60080;   // the static object
extern LazyResult* DAT_145a60070;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60070) {
        DAT_145a60070 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60080, argument);
    }
}
}   // namespace f4m_140a005b0

// @f4 0x140a005d0
// IsInArray<BSTEventSink<CompanionMenuEnabled> *,ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *,BSTEventSink<CompanionMenuEnabled> *>,BSTArrayHeapAllocator,BSTEventSink<CompanionMenuEnabled> *>   bstarrayalg.h:305
namespace f4m_140a005e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a005e0

// @f4 0x140a00630
// IsInArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator,BSTEventSink<CompanionMenuEnabled> *>   bstarrayalg.h:310
namespace f4m_140a00640 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a00640

// @f4 0x140a00690
// BSTGlobalEvent::Notify<CompanionMenuEnabled>   bstglobalevent.h:86
namespace f4m_140a006a0 {
// 0x140a006a0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60070;
extern "C" char DAT_145a60080;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void*, void*);
extern "C" void BSTEventSource_Notify(void*, void*);

void BSTGlobalEvent_Notify(void* self) {
    void* p = DAT_145a60070;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor(&DAT_145a60080, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60070 = p;
    }
    BSTEventSource_Notify((char*)p + 0x10, self);
}
}   // namespace f4m_140a006a0

// @f4 0x140a006e0
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a006f0 {
// BSTArrayHeapAllocator and BSTArrayBase constructors (not declared in BSTArray.h yet).  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array: the heap block first, then the element count.  src: modding community (BSTArray layout)
struct ArrayHolder {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    ArrayHolder* BSTArray_ctor();
};

// Constructs an empty array.
ArrayHolder* ArrayHolder::BSTArray_ctor()
{
    BSTArrayHeapAllocator_ctor(&heap);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_140a006f0

// @f4 0x140a00720
// BSTEventSource<CompanionMenuEnabled>::BSTEventSource<CompanionMenuEnabled>   bstevent.h:126
namespace f4m_140a00730 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A00730 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A00730();
};

// Starts unlocked with empty lists.
LockedLists140A00730::LockedLists140A00730() : flag(false)
{
}
}   // namespace f4m_140a00730

// @f4 0x140a00930
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a00940 {
struct BSTEventSinkCompanionMenuEnabled;  // BSTEventSink<CompanionMenuEnabled>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CompanionMenuEnabled>*, BSTArrayHeapAllocator>
struct BSTEventSinkCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCompanionMenuEnabledPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a00940

// @f4 0x140a00990
// BSTEventSource<CompanionMenuEnabled>::~BSTEventSource<CompanionMenuEnabled>
namespace f4m_140a009a0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage) throw();
void BSTArrayBase_dtor(uint32_t* count) throw();
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage) throw();

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;

    __forceinline ~ManagedArray() throw()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayBundle
{
    void* owner;
    ManagedArray primary;
    ManagedArray secondary;
    ManagedArray deferred;

    __forceinline ~ArrayBundle() throw() {}
    void BSTEventSource_dtor();
};

void ArrayBundle::BSTEventSource_dtor()
{
    this->ArrayBundle::~ArrayBundle();
}
}   // namespace f4m_140a009a0

// @f4 0x140a00a60
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>::~EventSource<CompanionMenuEnabled>
namespace f4m_140a00a70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60070;

struct EventSource140a00a70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a00a70::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60070 = NULL;
}
}   // namespace f4m_140a00a70

// @f4 0x140a00af0
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>::`scalar deleting destructor'
namespace f4m_140a00b00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60070;

struct EventSource140a00b00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a00b00* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a00b00* EventSource140a00b00::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60070 = NULL;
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
}   // namespace f4m_140a00b00

// @f4 0x140a00b60
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a00b70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a00b70

// @f4 0x140a00bc0
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a00bd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a00bd0

// @f4 0x140a00c00
// BSTValueEventSource<CompanionMenuEnabled>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a00c10 {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;

    void Release()
    {
        const long previousDepth = depth;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

struct StateChange
{
    uint8_t state;
    bool hasState;

    StateChange() : hasState(false) {}
    explicit StateChange(uint8_t state) : state(state), hasState(true) {}
};

struct EventSource;

struct GlobalEventSource
{
    void* sinkVtable;
    void* registration;
    EventSource* Source() { return reinterpret_cast<EventSource*>(this + 1); }
};

struct EventRegistry
{
    void* registryVtable;
    void* registration;
    uint8_t sinks;
};

extern GlobalEventSource* DAT_145a60070;
extern GlobalEventSource DAT_145a60080;
extern EventRegistry* DAT_1458cec18;

GlobalEventSource* BSTGlobalEvent_EventSource_ctor(GlobalEventSource* source, void* sinks);
void BSTEventSource_Notify(EventSource* source, const StateChange& change);

inline GlobalEventSource* GetEventSource()
{
    if (!DAT_145a60070)
        DAT_145a60070 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60080, &DAT_1458cec18->sinks);
    return DAT_145a60070;
}

struct StatePublisher
{
    void* dispatch;
    uint8_t state;
    bool hasState;
    SpinLock lock;

    void BSTValueEventSource_BroadcastEvent();
};

void StatePublisher::BSTValueEventSource_BroadcastEvent()
{
    LockScope guard;
    guard.Enter(&lock);
    if (hasState)
    {
        StateChange change(state);
        BSTEventSource_Notify(GetEventSource()->Source(), change);
    }
    else
    {
        StateChange change;
        BSTEventSource_Notify(GetEventSource()->Source(), change);
    }
    guard.Leave();
}
}   // namespace f4m_140a00c10

// @f4 0x140a00cd0
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a00ce0 {
struct BSTEventSinkCompanionMenuEnabled;  // BSTEventSink<CompanionMenuEnabled>

// BSTArray<BSTEventSink<CompanionMenuEnabled>*, BSTArrayHeapAllocator>
struct BSTEventSinkCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCompanionMenuEnabledPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a00ce0

// @f4 0x140a00d50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a00d60 {
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceCompanionMenuEnabled* g_145a60070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCompanionMenuEnabledSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCompanionMenuEnabledSingleton::KillSDM()
{
    if (g_145a60070) {
        g_145a60070->~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
        g_145a60070 = nullptr;
    }
}
}   // namespace f4m_140a00d60

// @f4 0x140a00d80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a00d90 {
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceCompanionMenuEnabled* g_145a60070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>
struct BSTGlobalEvent_EventSourceCompanionMenuEnabledSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCompanionMenuEnabledSDMBase::KillSDM()
{
    if (g_145a60070) {
        g_145a60070->~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
        g_145a60070 = nullptr;
    }
}
}   // namespace f4m_140a00d90

// @f4 0x140a00db0
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a00dc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a00dc0

// @f4 0x140a00de0
// BSTEventSource<CompanionMenuEnabled>::Notify   bstevent.h:207
namespace f4m_140a00df0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a00df0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a00df0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a00df0;
class Unknown140a00df0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a00df0 {
public:
    virtual ~UnknownSink140a00df0();
    virtual int ProcessEvent(const UnknownEvent140a00df0* event, Unknown140a00df0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a00df0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a00df0*> sinks;
    BSTArray<UnknownSink140a00df0*> pendingRegisters;
    BSTArray<UnknownSink140a00df0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a00df0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a00df0::BSTEventSource_Notify(const UnknownEvent140a00df0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a00df0

// @f4 0x140a010e0
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a010f0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct CompanionMenuEnabled;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<CompanionMenuEnabled >* g_145a60070;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CompanionMenuEnabled >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a60070) {
        g_145a60070->~EventSource();
        g_145a60070 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a010f0

// @f4 0x140a011a0
// BSTArray<BSTEventSink<CompanionMenuEnabled> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a011b0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a011b0

// @f4 0x140a01270
// BSTValueEventSource<CompanionMenuEnabled>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a01280 {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        const long count = lockCount;
        const long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spins);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct CachedByte
{
    const void* dispatch;
    uint8_t value;
    bool initialized;
    SpinLock lock;

    bool BSTValueEventSource_SetValueIfDifferent(const uint8_t& incoming);
};

void BSTValueEventSource_BroadcastEvent(CachedByte* value);

bool CachedByte::BSTValueEventSource_SetValueIfDifferent(const uint8_t& incoming)
{
    LockScope scope;
    scope.Enter(&lock);
    const uint32_t unchanged = initialized && value == incoming ? 1u : 0u;
    const bool changed = !static_cast<uint8_t>(unchanged);
    if (changed)
    {
        value = incoming;
        if (!initialized)
            initialized = true;
        BSTValueEventSource_BroadcastEvent(this);
    }
    scope.Leave();
    return changed;
}
}   // namespace f4m_140a01280

// @f4 0x142a77540
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a77550 {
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
}   // namespace f4m_142a77550

// @f4 0x142a77570
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a77580 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a77580

// @f4 0x142a77580
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a77590 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77590()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a77590

// @f4 0x142a775d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a775e0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a775e0

// @f4 0x142a775e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a775f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a775f0

// @f4 0x142a775f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a77600 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a77600

// @f4 0x142a77600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a77610 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a77610

// @f4 0x142a77610
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a77620 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a77620

// @f4 0x142a77620
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a77630 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a77630

// @f4 0x142a77630
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a77640 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a77640

// @f4 0x142a77650
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a77660 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a77660

// @f4 0x142a77670
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a77680 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a77680

// @f4 0x142a77680
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a77690 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a77690

// @f4 0x142a776a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a776b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a776b0

// @f4 0x142a776c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a776d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a776d0

// @f4 0x142a776e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a776f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a776f0

// @f4 0x142a77700
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a77710 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a77710

// @f4 0x142a77720
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a77730 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60064;
extern float DAT_145a60068;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60064 = fBS2HkScaleSC_f;
	DAT_145a60068 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a77730

// @f4 0x142a77750
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a77760 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60054;
extern float DAT_145a60058;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float component = fHk2BSScaleSC;
    vHk2BSScaleSC_f = component;
    DAT_145a60054 = component;
    DAT_145a60058 = component;
}
}   // namespace f4m_142a77760

// @f4 0x142bc7a20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7a30 {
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
void DestroyNiPtrArray_142bc7a30() {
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
}   // namespace f4m_142bc7a30

// @f4 0x142bc7a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc7a90

// @f4 0x142bc7a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc7aa0

// @f4 0x142bc7aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bc7ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc7ab0

// @f4 0x142bc7ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc7ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc7ac0

// @f4 0x142bc7ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bc7ad0

// @f4 0x142bc7ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bc7ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bc7ae0
