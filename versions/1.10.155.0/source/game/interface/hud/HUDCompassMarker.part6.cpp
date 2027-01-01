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
#include <intrin.h>

// @f4 0x140a211b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a211c0 {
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
}   // namespace f4m_140a211c0

// @f4 0x140a21200
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a21210 {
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
}   // namespace f4m_140a21210

// @f4 0x140a21440
// HUDCompassMarkerBase::SetCompassMarkerColor   hudcompassmarker.cpp:82
namespace f4m_140a21450 {
// src: reasoned name. An object with a byte at +0xb0.
struct ByteAtb0 {
    char unk00[0xb0];
    uint8_t value;  // b0
};

void BSGFxShaderFXTarget_SetToHUDColor(ByteAtb0* object, uint8_t value);  // takes the object and the byte

// src: reasoned name (one instance of a forwarding template). Calls 0x1420f1d40 with the object and its byte at +0xb0.
void HUDCompassMarkerBase_SetCompassMarkerColor(ByteAtb0* object)
{
    BSGFxShaderFXTarget_SetToHUDColor(object, object->value);
}
}   // namespace f4m_140a21450

// @f4 0x140a21460
// HUDCompassMarkerBase::HUDCompassMarkerBase   hudcompassmarker.cpp:37
namespace f4m_140a21470 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	unsigned char ub0;
};

extern void* DAT_142d14858[];
extern void* DAT_142d14890[];
void BSGFxShaderFXTarget_ctor();
void BSGFxShaderFXTarget_SetToHUDColor(Object*, unsigned int);

Object* HUDCompassMarkerBase_ctor(Object* apThis)
{
	BSGFxShaderFXTarget_ctor();
	apThis->pVtable = DAT_142d14858;
	apThis->ub0 = 0;
	apThis->pVtable50 = DAT_142d14890;
	BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
	return apThis;
}
}   // namespace f4m_140a21470

// @f4 0x140a214b0
// HUDCompassDirectionMarker::HUDCompassDirectionMarker   hudcompassmarker.cpp:91
namespace f4m_140a214c0 {
struct HUDCompassDirectionMarker
{
    void* m0;
    uint8_t pad8[0x48];
    void* m50;
    uint8_t pad58[0x58];
    unsigned char mb0;
    uint8_t padb1[0x7];
    unsigned char mb8;
    uint8_t padb9[0x7];
    unsigned char mc0;
    uint8_t padc1[0x47];
    float fHeading;
};

struct ObjectInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint32_t padc;
    void* m10;
};

struct DisplayObjectInit
{
    uint8_t pad0[0xe0];
    void* me0;
    void* me8;
    uint8_t padf0[0x8];
    void* mf8;
    uint64_t m100;
};

extern ObjectInterface* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142d14858[];
extern unsigned char DAT_142d14890[];
extern unsigned char DAT_142d148a8[];
extern unsigned char DAT_142d148e0[];
void Scaleform_ConstructorCPP_DestructArray(void*, void*);
void BSFixedStringCS_dtor(void*);
void Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* BSGFxObject_GetMember(void*, void*, const char*);
void BSGFxObject_SetMemberString(void*, const char*, const char*);
void BSGFxShaderFXTarget_ctor(void*, void*, void*);
void BSGFxShaderFXTarget_SetToHUDColor(void*, int);
void* BSGFxDisplayObject_DisplayObjectInit_ctor(void*, const char*);
void BSGFxDisplayObject_ctor(void*, void*);
bool BSGFxDisplayObject_SetText(void*, void*);

HUDCompassDirectionMarker* HUDCompassDirectionMarker_ctor(HUDCompassDirectionMarker* apThis, void* arParentObject, float afDirection, void* apLocalizationString)
{
    DisplayObjectInit init;
    GFxValue direction;
    void* pInit = BSGFxDisplayObject_DisplayObjectInit_ctor(&init, "DirectionMarkerWidget");
    BSGFxShaderFXTarget_ctor(apThis, arParentObject, pInit);
    apThis->m0 = DAT_142d14858;
    apThis->m50 = DAT_142d14890;
    apThis->mb0 = 0;
    BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
    Scaleform_ConstructorCPP_DestructArray(init.mf8, (void*)(init.m100));
    if (init.mf8 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(init.mf8);
    }
    BSFixedStringCS_dtor(&init.me8);
    BSFixedStringCS_dtor(&init.me0);
    apThis->m0 = DAT_142d148a8;
    apThis->m50 = DAT_142d148e0;
    void* result = BSGFxObject_GetMember((uint8_t*)apThis + 8, &direction, "Direction_tf");
    BSGFxDisplayObject_ctor(&apThis->mb8, result);
    uint32_t flags = direction.m8;
    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        Value_ObjectInterface_ObjectRelease(direction.m0, &direction, direction.m10);
    }
    apThis->fHeading = afDirection;
    BSGFxObject_SetMemberString(&apThis->mc0, "autoSize", "center");
    BSGFxDisplayObject_SetText(&apThis->mb8, apLocalizationString);
    return apThis;
}
}   // namespace f4m_140a214c0

// @f4 0x140a21d70
// HUDCompassMarker::SetCompassMarkerDataInvalid   hudcompassmarker.cpp:202
namespace f4m_140a21d80 {
// HUDCompassMarker_SetCompassMarkerDataInvalid: sets the 32-bit value at +0xDC to zero.
// src: reasoned (name unknown)
struct Object_140a21d80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint32_t unkD8;  // D8
    uint32_t value;  // DC

    void HUDCompassMarker_SetCompassMarkerDataInvalid();
};

void Object_140a21d80::HUDCompassMarker_SetCompassMarkerDataInvalid()
{
    value = 0;
}
}   // namespace f4m_140a21d80

// @f4 0x140a21d90
// <lambda_684490c1f73a32e0a263d0ce9924daa2>::<lambda_684490c1f73a32e0a263d0ce9924daa2>   bsqueuedresourcecollection.h:216
namespace f4m_140a21da0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_684490c1_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_684490c1_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a21da0

// @f4 0x140a21da0
// <lambda_684490c1f73a32e0a263d0ce9924daa2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a21db0 {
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
bool lambda_684490c1_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a21db0

// @f4 0x140a21e20
// <lambda_84e30d7bfdad2abe64b6a5589fcd7215>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a21e30 {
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
bool lambda_84e30d7b_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a21e30

// @f4 0x140a21eb0
// <lambda_305c46d4a34349c366b4b154f20d6280>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a21ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_305c46d4_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a21ec0

// @f4 0x140a21f00
// <lambda_305c46d4a34349c366b4b154f20d6280>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a21f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_305c46d4(ManagedObject* const& object)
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
}   // namespace f4m_140a21f10

// @f4 0x140a21f80
// <lambda_3b02fd82862c0077281ede4d324af52f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a21f90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3b02fd82_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a21f90

// @f4 0x140a21fa0
// <lambda_3b02fd82862c0077281ede4d324af52f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a21fb0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_3b02fd82(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a21fb0

// @f4 0x140a21ff0
// UIUtils::IfDifferentThenUpdate<BSFixedStringCS>   uiutils.h:75
namespace f4m_140a22000 {
// src: modding community (BSFixedString: equal strings share one pool entry)
class BSFixedString {
public:
    BSFixedString& BSFixedStringCS_op_assign(const BSFixedString& other);  // takes the other's entry

    void* data;
};

// src: reasoned name. Points the string at the other's entry; returns whether it changed.
bool UIUtils_IfDifferentThenUpdate(BSFixedString* string, const BSFixedString* other)
{
    if (string->data != other->data) {
        string->BSFixedStringCS_op_assign(*other);
        return true;
    }
    return false;
}
}   // namespace f4m_140a22000

// @f4 0x140a220d0
// Scaleform::GFx::Value::Value   gfx_player.h:842
namespace f4m_140a220e0 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _140a220e0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140a220e0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140a220e0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140a220e0_Obj(const _140a220e0_Obj& o);
};

_140a220e0_Obj::_140a220e0_Obj(const _140a220e0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_140a220e0

// @f4 0x140a22350
// HUDCompassDirectionMarker::`scalar deleting destructor'
namespace f4m_140a22360 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDCompassDirectionMarker), seen only as the member destroyed at +0xb8.
struct HUDCompassDirectionMarkerView {
    char unk000[0xb8];
    char member[8];  // b8
};

void BSGFxDisplayObject_dtor(void* member);  // the member's destructor
void BSGFxShaderFXTarget_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCompassDirectionMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xb8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDCompassDirectionMarker_scalar_deleting_destructor(HUDCompassDirectionMarkerView* object, unsigned int flags)
{
    BSGFxDisplayObject_dtor(object->member);
    BSGFxShaderFXTarget_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a22360

// @f4 0x140a223c0
// HUDCompassMarker::`scalar deleting destructor'
namespace f4m_140a223d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x7];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x7];
    Object3* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);
void* BSGFxShaderFXTarget_dtor(void*);

void* HUDCompassMarker_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m108 != 0)
    {
        apArg1->m108->vf0(1);
    }
    if (apArg1->m100 != 0)
    {
        apArg1->m100->vf0(1);
    }
    BSFixedStringCS_dtor(&apArg1->mf8);
    BSFixedStringCS_dtor(&apArg1->mf0);
    BSGFxShaderFXTarget_dtor(apArg1);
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
}   // namespace f4m_140a223d0

// @f4 0x140a22460
// HUDCompassMarkerBase::`scalar deleting destructor'
namespace f4m_140a22470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGFxShaderFXTarget_dtor(void*, int);

void* HUDCompassMarkerBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSGFxShaderFXTarget_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a22470

// @f4 0x140a22500
// HUDCompassMarker::CanStickToSides   hudcompassmarker.h:71
namespace f4m_140a22510 {
// src: reasoned name. An object with a 32-bit kind at +0xdc.
struct KindAtdc {
    char unk00[0xdc];
    uint32_t kind;  // dc
};

// src: reasoned name (one instance of a test template). Whether the kind is between 1 and 2.
bool HUDCompassMarker_CanStickToSides(const KindAtdc* object)
{
    return object->kind - 1 <= 1;
}
}   // namespace f4m_140a22510

// @f4 0x140a22560
// HUDMarkerData::DisplaysMarkerDistance   hudmarkerdata.h:114
namespace f4m_140a22570 {
// src: reasoned name. An object with a 32-bit kind at +0x24.
struct KindAt24 {
    char unk00[0x24];
    uint32_t kind;  // 24
};

// src: reasoned name (one instance of a test template). Whether the kind is between 1 and 3.
bool HUDMarkerData_DisplaysMarkerDistance(const KindAt24* object)
{
    return object->kind - 1 <= 2;
}
}   // namespace f4m_140a22570

// @f4 0x142a78b20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a78b30 {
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
}   // namespace f4m_142a78b30

// @f4 0x142a78b50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a78b60 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a78b60

// @f4 0x142a78b60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a78b70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78b70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a78b70

// @f4 0x142a78bb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a78bc0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a78bc0

// @f4 0x142a78bc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a78bd0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a78bd0

// @f4 0x142a78bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a78be0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a78be0

// @f4 0x142a78c40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a78c50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a78c50

// @f4 0x142a78c50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a78c60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a78c60

// @f4 0x142a78d50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a78d60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a78d60

// @f4 0x142a78d70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a78d80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a78d80

// @f4 0x142a78d90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a78da0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a78da0

// @f4 0x142a78db0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a78dc0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60b74;
extern float DAT_145a60b78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60b74 = fBS2HkScaleSC_f;
	DAT_145a60b78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a78dc0

// @f4 0x142a78de0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a78df0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60b64;
extern float DAT_145a60b68;
// src: reasoned name; initializes three floating-point components from one default.
void InitializeUniformFloatComponents()
{
    float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f = value;
    DAT_145a60b64 = value;
    DAT_145a60b68 = value;
}
}   // namespace f4m_142a78df0

// @f4 0x142bc82b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc82c0 {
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
void DestroyNiPtrArray_142bc82c0() {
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
}   // namespace f4m_142bc82c0

// @f4 0x142bc8310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8320

// @f4 0x142bc8320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc8330

// @f4 0x142bc8330
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8340
