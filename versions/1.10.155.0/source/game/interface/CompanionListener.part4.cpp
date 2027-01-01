#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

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

// @f4 0x142bc7ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bc7ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bc7ae0
