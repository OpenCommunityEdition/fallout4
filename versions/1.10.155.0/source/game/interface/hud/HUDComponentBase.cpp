#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140a229c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a229d0 {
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
}   // namespace f4m_140a229d0

// @f4 0x140a22a10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a22a20 {
struct Item_140a22a20
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager_140a22a20
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager_140a22a20* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* queue, Item_140a22a20* item);

struct Visitor_140a22a20
{
    bool lambda_4b841932_op_call(Item_140a22a20* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor_140a22a20::lambda_4b841932_op_call(Item_140a22a20* const& item)
{
    Item_140a22a20* current = item;
    Manager_140a22a20* manager = DAT_1458cd0a0;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace f4m_140a22a20

// @f4 0x140a22c00
// HUDComponentBase::UpdateHUDMode   hudcomponentbase.cpp:66
namespace f4m_140a22c10 {
struct MeterControl_140a22c10 {
    char unknown[0x24];
};

struct HUDActionPointMeter;

struct MeterUpdate_FUN_14210dd70 {
    char unknown[0x1c8];

    ~MeterUpdate_FUN_14210dd70() throw();
    void BSGFxDisplayObjectScopedUpdate_SetAlpha(float percentage) throw();
};

void HUDModes_OnHUDModesChanged(MeterControl_140a22c10* control);
MeterUpdate_FUN_14210dd70* BSGFxDisplayObjectScopedUpdate_ctor(MeterUpdate_FUN_14210dd70* update,
                                       HUDActionPointMeter* meter) throw();

struct HUDActionPointMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual uint8_t ReadMeterState();

    char unknown[0xc0];
    MeterControl_140a22c10 control;
    uint32_t displayState;

    void HUDComponentBase_UpdateHUDMode();
};

void HUDActionPointMeter::HUDComponentBase_UpdateHUDMode()
{
    HUDModes_OnHUDModesChanged(&control);
    const uint8_t state = ReadMeterState();
    const float percentage = state ? 100.0f : 0.0f;
    {
        MeterUpdate_FUN_14210dd70 update;
        BSGFxDisplayObjectScopedUpdate_ctor(&update, this)->BSGFxDisplayObjectScopedUpdate_SetAlpha(percentage);
    }
    displayState = state == 0;
}
}   // namespace f4m_140a22c10

// @f4 0x140a22c90
// HUDComponentBase::SetColor   hudcomponentbase.cpp:79
namespace f4m_140a22ca0 {
// src: reasoned name. An object with a byte at +0xf2.
struct ByteAtf2 {
    char unk00[0xf2];
    uint8_t value;  // f2
};

void BSGFxShaderFXTarget_SetToHUDColor(ByteAtf2* object, uint8_t value);  // takes the object and the byte

// src: reasoned name (one instance of a forwarding template). Calls 0x1420f1d40 with the object and its byte at +0xf2.
void HUDComponentBase_SetColor(ByteAtf2* object)
{
    BSGFxShaderFXTarget_SetToHUDColor(object, object->value);
}
}   // namespace f4m_140a22ca0

// @f4 0x140a22cb0
// HUDComponentBase::EnableWidgetDisplay   hudcomponentbase.cpp:127
namespace f4m_140a22cc0 {
// src: reasoned name. An object with a flag at +0xf1 and one at +0xc0.
struct TwoFlags_f1_c0 {
    char unk00[0xc0];
    bool second;  // c0
    char unkc1[0x30];
    bool first;   // f1
};

// src: reasoned name (one instance of a template). Sets the flag at +0xf1 to 1 and clears the one at +0xc0.
void HUDComponentBase_EnableWidgetDisplay(TwoFlags_f1_c0* object)
{
    object->first = true;
    object->second = false;
}
}   // namespace f4m_140a22cc0

// @f4 0x140a22cd0
// HUDComponentBase::DisableWidgetDisplay   hudcomponentbase.cpp:133
namespace f4m_140a22ce0 {
// src: reasoned name. An object with a flag at +0xf1 and one at +0xc0.
struct TwoFlags_f1_c0 {
    char unk00[0xc0];
    bool second;  // c0
    char unkc1[0x30];
    bool first;   // f1
};

// src: reasoned name (one instance of a template). Sets the flag at +0xf1 to 0 and clears the one at +0xc0.
void HUDComponentBase_DisableWidgetDisplay(TwoFlags_f1_c0* object)
{
    object->first = false;
    object->second = false;
}
}   // namespace f4m_140a22ce0

// @f4 0x140a22cf0
// HUDComponentBase::EnableWidgetDisplayMS   hudcomponentbase.cpp:142
namespace f4m_140a22d00 {
extern uint64_t DAT_145b5b6d8;  // the current time stamp

// src: reasoned name. A timer: start and end stamps at +0xb0/+0xb8, a running flag at +0xc0, a done flag at +0xf1.
struct StampTimer {
    char unk00[0xb0];
    uint64_t start;   // B0
    uint64_t end;     // B8
    bool running;     // C0
    char unkC1[0x30];
    bool done;        // F1
};

// src: reasoned name. Starts the timer for the duration from now.
void HUDComponentBase_EnableWidgetDisplayMS(StampTimer* timer, uint32_t duration)
{
    timer->done = false;
    timer->start = DAT_145b5b6d8;
    timer->end = DAT_145b5b6d8 + duration;
    timer->running = true;
}
}   // namespace f4m_140a22d00

// @f4 0x140a22d30
// HUDComponentBase::SetWidgetDisplayEnabled   hudcomponentbase.cpp:148
namespace f4m_140a22d40 {
void HUDComponentBase_SetWidgetDisplayEnabled(int64_t argument1,char argument2)
{
  if (argument2 != '\0') {
    *(uint8_t *)(argument1 + 0xc0) = 0;
    *(uint8_t *)(argument1 + 0xf1) = 1;
    return;
  }
  *(uint8_t *)(argument1 + 0xc0) = 0;
  *(uint8_t *)(argument1 + 0xf1) = 0;
  return;
}
}   // namespace f4m_140a22d40

// @f4 0x140a22d60
// HUDComponentBase::IsWidgetDisplayEnabled   hudcomponentbase.cpp:160
namespace f4m_140a22d70 {
extern uint64_t DAT_145b5b6d8;  // the current time stamp

// src: reasoned name. An entry with a deadline at +0xb8, a deadline-enabled flag at +0xc0 and a forced flag at
// +0xf1.
class TimedEntry {
public:
    bool HUDComponentBase_IsWidgetDisplayEnabled() const;

    char unk00[0xb8];
    uint64_t deadline;  // b8
    bool timed;         // c0
    char unkc1[0xf1 - 0xc1];
    bool forced;  // f1
};

// Whether the entry is still active: forced, or timed with its deadline not yet reached.
bool TimedEntry::HUDComponentBase_IsWidgetDisplayEnabled() const
{
    return forced || (timed && DAT_145b5b6d8 < deadline);
}
}   // namespace f4m_140a22d70

// @f4 0x140a22d90
// HUDComponentBase::OnRegisterFlashElements   hudcomponentbase.cpp:121
namespace f4m_140a22da0 {
// Stand-in for the unidentified class this flag setter belongs to;
// only the byte field at 0xF0 is known so far.
struct UnkA22DA0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    unsigned char unkF0;

    void HUDComponentBase_OnRegisterFlashElements();
};

// Sets the one-byte flag at 0xF0.
void UnkA22DA0::HUDComponentBase_OnRegisterFlashElements()
{
    unkF0 = 1;
}
}   // namespace f4m_140a22da0

// @f4 0x140a22da0
// HUDComponentBase::CanBeVisible   hudcomponentbase.cpp:57
namespace f4m_140a22db0 {
class HUDComponentBase;

struct HUDComponentBase_vtbl {
    void* unk00[8];
    bool (*CanShow)(HUDComponentBase* self);
};

// The player as the HUD asks it: slot 192 answers whether the HUD is hidden for the given reason.
class PlayerHUDState;
struct PlayerHUDState_vtbl {
    void* unk000[192];
    bool (*IsHUDHidden)(PlayerHUDState* self, int reason);
};
class PlayerHUDState {
public:
    PlayerHUDState_vtbl* vtbl;
};

extern PlayerHUDState* pPlayer;
extern uint64_t DAT_145b5b6d8;       // the frame counter the components' fade-in time is compared against

// A HUD element: always shown when forced, else only while its fade-in is pending.  src: F4SE 0.6.23 (GameMenus.h)
class HUDComponentBase {
public:
    HUDComponentBase_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    uint64_t showUntil;
    bool fading;
    char unkC1[0xf1 - 0xc1];
    bool forceVisible;

    bool Impl_IsVisible();
};

bool HUDComponentBase::Impl_IsVisible()
{
    if (forceVisible || (fading && DAT_145b5b6d8 < showUntil)) {
        if (vtbl->CanShow(this) && !pPlayer->vtbl->IsHUDHidden(pPlayer, 0))
            return true;
    }
    return false;
}
}   // namespace f4m_140a22db0

// @f4 0x140a22e00
// HUDComponentBase::IsValidHUDMode   hudcomponentbase.cpp:43
namespace f4m_140a22e10 {
// src: reasoned name. An object with a uint8_t field at +0xe4.
struct FieldHolder_u8_e4 {
    char unk00[0xe4];
    uint8_t field;  // e4
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t HUDComponentBase_IsValidHUDMode(const FieldHolder_u8_e4* holder)
{
    return holder->field;
}
}   // namespace f4m_140a22e10

// @f4 0x140a22e10
// HUDComponentBase::SetDisplayWarningColor   hudcomponentbase.cpp:48
namespace f4m_140a22e20 {
struct Object_140a22e20
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Update(); // slot 6

    void HUDComponentBase_SetDisplayWarningColor(bool value);

    uint8_t unk08[0xEA];
    bool    flag; // 0xF2
};

// Sets the flag and updates the object when it changes.
void Object_140a22e20::HUDComponentBase_SetDisplayWarningColor(bool value)
{
    if (flag != value)
    {
        flag = value;
        Update();
    }
}
}   // namespace f4m_140a22e20

// @f4 0x140a22e30
// <lambda_0c82993fea6cbc4b43c23b2acaf527e2>::<lambda_0c82993fea6cbc4b43c23b2acaf527e2>   bsqueuedresourcecollection.h:216
namespace f4m_140a22e40 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_0c82993f_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_0c82993f_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a22e40

// @f4 0x140a22e40
// <lambda_0c82993fea6cbc4b43c23b2acaf527e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a22e50 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_0c82993f_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a22e50

// @f4 0x140a22ec0
// <lambda_3961cbb6e8a43736405a5a01b4d1e472>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a22ed0 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3961cbb6_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a22ed0

// @f4 0x140a22f50
// <lambda_59c1e923bf2a760586ed262a50ae67ef>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a22f60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_59c1e923_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a22f60

// @f4 0x140a22f70
// <lambda_59c1e923bf2a760586ed262a50ae67ef>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a22f80 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;
bool BSResource_EntryDB_Force(ResourceRegistry* registry, const ResourceHandle& handle);

bool lambda_59c1e923(const ResourceHandle& handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a22f80

// @f4 0x140a22fc0
// <lambda_6622243ad679ee375856b14cf27f5203>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a22fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6622243a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a22fd0

// @f4 0x140a23010
// <lambda_6622243ad679ee375856b14cf27f5203>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a23020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6622243a(ManagedObject* const& object)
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
}   // namespace f4m_140a23020

// @f4 0x140a23090
// HUDComponentBase::`scalar deleting destructor'
namespace f4m_140a230a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDComponentBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDComponentBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDComponentBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a230a0

// @f4 0x142a78e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a78e20 {
struct ReferenceObject;

struct ReferenceSlot {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

extern ReferenceSlot DAT_1438cd038[0x200000];
void destroy_HandleEntries();
int atexit_f(void (*cleanup)());

int init_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->object = 0;
        ++slot;
    } while (remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a78e20

// @f4 0x142a78e40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a78e50 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a78e50

// @f4 0x142a78e50
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a78e60 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78e60()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a78e60

// @f4 0x142a78ea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a78eb0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a78eb0

// @f4 0x142a78eb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a78ec0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a78ec0

// @f4 0x142a78ec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a78ed0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a78ed0

// @f4 0x142a78ed0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a78ee0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a78ee0

// @f4 0x142a78ef0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a78f00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a78f00

// @f4 0x142a78f10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a78f20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a78f20

// @f4 0x142a78f20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a78f30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a78f30

// @f4 0x142a78fb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a78fc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a78fc0

// @f4 0x142a78fd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a78fe0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a78fe0

// @f4 0x142a78ff0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a79000 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a79000

// @f4 0x142a79010
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a79020 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60bb4;
extern float DAT_145a60bb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60bb4 = fBS2HkScaleSC_f;
	DAT_145a60bb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a79020

// @f4 0x142a79040
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a79050 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60ba4;
extern float DAT_145a60ba8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60ba4 = fHk2BSScaleSC;
	DAT_145a60ba8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a79050

// @f4 0x142bc83c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc83d0 {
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
void DestroyNiPtrArray_142bc83d0() {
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
}   // namespace f4m_142bc83d0

// @f4 0x142bc8420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8430

// @f4 0x142bc8430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc8440

// @f4 0x142bc8440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8450
