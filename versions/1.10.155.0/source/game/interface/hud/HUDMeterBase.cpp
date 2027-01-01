#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140a4e2b0
// HUDMeterBase::HUDMeterBase   hudmeterbase.cpp:35
namespace f4m_140a4e2c0 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        Value_ObjectInterface_ObjectRelease(interface, this, object);
}

GFxValue* BSGFxObject_GetMember(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) throw() {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};



// src: RTTI at the base-class construction helper.
class __declspec(novtable) HUDComponentBase_FUN_140a22a70
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDComponentBase_FUN_140a22a70(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char componentState[0x50];
};

typedef BSGFxShaderFXTarget_FUN_1420f1770 DisplayTarget;

void BSGFxObject_AcquireOptionalMember(GFxValue*, DisplayTarget**, const char*) throw();

// src: named primary and ApplyColorUpdateEvent vtables, and the meter child names.
class HUDMeterBase : public HUDComponentBase_FUN_140a22a70 {
public:
    HUDMeterBase(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget label;
    DisplayTarget meterBar;
    DisplayTarget bracket;
    DisplayTarget* optionalClip;
    void* optionalState;
    bool initialized;
};

HUDMeterBase::HUDMeterBase(const GFxValue& parent, void* context, void* options) throw()
    : HUDComponentBase_FUN_140a22a70(parent, context, options),
      label(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "DisplayText_tf")),
      meterBar(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "MeterBar_mc")),
      bracket(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "Bracket_mc"))
{
    BSGFxObject_AcquireOptionalMember(&value, &optionalClip, "Optional_mc");
    initialized = false;
    children.Add(&label);
    children.Add(&meterBar);
    children.Add(&bracket);
    DisplayTarget* clip = optionalClip;
    if (clip)
        children.Add(clip);
}
}   // namespace f4m_140a4e2c0

// @f4 0x140a4e4e0
// HUDMeterBase::SetMeterPercent   hudmeterbase.cpp:54
namespace f4m_140a4e4f0 {
struct Object;

struct Member1b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1b0];
	Member1b0_Object k1b0;
};

extern char DAT_142d157c0[];
void BSGFxObject_SetMemberFloat(void*, void*, float);

void HUDMeterBase_SetMeterPercent(Object* apThis, float afArg1)
{
	BSGFxObject_SetMemberFloat(&apThis->k1b0, DAT_142d157c0, afArg1 * 0.01f);
}
}   // namespace f4m_140a4e4f0

// @f4 0x140a4e510
// HUDMeterBase::SetBackgroundPercent   hudmeterbase.cpp:64
namespace f4m_140a4e520 {
void BSGFxObject_SetMemberFloat(void* target, const char* name, float value);  // sets a named number on the target

// src: reasoned name. An object with an optional display holder at +0x308 (its target at +8).
struct PercentDisplayOwner {
    char unk000[0x308];
    char* display;  // 308
};

// src: reasoned name. Shows the percentage as a fraction on the display's "Percent" member, if there is a display.
void HUDMeterBase_SetBackgroundPercent(PercentDisplayOwner* owner, float percent)
{
    char* display = owner->display;
    if (display) {
        BSGFxObject_SetMemberFloat(display + 8, "Percent", percent * 0.01f);
    }
}
}   // namespace f4m_140a4e520

// @f4 0x140a4e5f0
// HUDMeterBase::SetMeterFlashing   hudmeterbase.cpp:92
namespace f4m_140a4e600 {
// src: reasoned name. The fields this function touches.
struct Record_140a4e600 {
    char unk0[0x1a8];
    void* part;  // 1a8
};

extern char DAT_142d16d80[];  // the setting used when enabling

void BSGFxDisplayObject_GotoAndPlay(void* part, void* setting);  // enables
void BSGFxDisplayObject_GotoAndStopI(void* part, uint32_t value);  // disables

// src: reasoned name. Enables the part at +0x1a8 with DAT_142d16d80, or disables it.
void HUDMeterBase_SetMeterFlashing(Record_140a4e600* record, bool enable)
{
    if (enable) {
        BSGFxDisplayObject_GotoAndPlay(&record->part, DAT_142d16d80);
    } else {
        BSGFxDisplayObject_GotoAndStopI(&record->part, 1);
    }
}
}   // namespace f4m_140a4e600

// @f4 0x140a4e620
// HUDMeter::HUDMeter   hudmeterbase.cpp:108
namespace f4m_140a4e630 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x2c8];
	unsigned int u320;
	unsigned int u324;
	char pad328[0x4];
	unsigned char u32c;
};

extern unsigned int DAT_143806870;
extern void* DAT_142d16cc8[];
extern void* DAT_142d16d30[];
void HUDMeterBase_ctor();

Object* HUDMeter_ctor(Object* apThis)
{
	HUDMeterBase_ctor();
	apThis->pVtable = DAT_142d16cc8;
	apThis->u320 = 0x42c80000;
	apThis->pVtable50 = DAT_142d16d30;
	unsigned int v0 = DAT_143806870;
	apThis->u32c = 0;
	apThis->u324 = v0;
	return apThis;
}
}   // namespace f4m_140a4e630

// @f4 0x140a4e6e0
// HUDMeter::CalculatePercent   hudmeterbase.cpp:130
namespace f4m_140a4e6f0 {
extern float DAT_142c4b7a8;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float HUDMeter_CalculatePercent()
{
    return DAT_142c4b7a8;
}
}   // namespace f4m_140a4e6f0

// @f4 0x140a4e6f0
// HUDMeter::UpdateDisplayObject   hudmeterbase.cpp:135
namespace f4m_140a4e700 {
// src: reasoned name. An object whose virtual at slot 9 (+0x48) takes its mode byte at +0x32c.
class ModedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void ApplyMode(uint8_t mode);  // slot 9

    void HUDComponentBase_UpdateDisplayObject();  // finishes the update
    void HUDMeter_UpdateDisplayObject();

    char unk008[0x32c - 8];
    uint8_t mode;  // 32c
};

// Applies the current mode, then finishes the update.
void ModedObject::HUDMeter_UpdateDisplayObject()
{
    ApplyMode(mode);
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace f4m_140a4e700

// @f4 0x140a4e720
// HUDMeter::ProcessHUDMessage   hudmeterbase.cpp:141
namespace f4m_140a4e730 {
struct CriticalMeterEvent_140a4e730 {
    char unknown0[0x18];
    const void* source;
    char unknown1[0x1c];
    unsigned char state;
    char unknown2[3];
    unsigned meterId;
};

extern const void* HUDCRC32_HDT_SET_FORCE_SHOW_METER;

struct HUDCriticalMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetState(unsigned char state);

    char unknown[0x320];
    unsigned meterId;

    bool HUDMeter_ProcessHUDMessage(const CriticalMeterEvent_140a4e730& event);
};

bool HUDCriticalMeter::HUDMeter_ProcessHUDMessage(const CriticalMeterEvent_140a4e730& event)
{
    if (event.source != HUDCRC32_HDT_SET_FORCE_SHOW_METER || event.meterId != meterId) {
        return false;
    }
    SetState(event.state);
    return true;
}
}   // namespace f4m_140a4e730

// @f4 0x140a4e770
// <lambda_c2edd99e119bb33f67f0817fde72733c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a4e780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c2edd99e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a4e780

// @f4 0x140a4e7f0
// <lambda_53bcbba01ee0a670e65d4478a79a7154>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a4e800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_53bcbba0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a4e800

// @f4 0x140a4e880
// <lambda_8cb48fd3884aae193baceab0c8049813>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a4e890 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a4e890 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a4e890 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a4e890* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a4e890* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8cb48fd3_op_call(void* context, Entry140a4e890** item)
{
    EntryManager140a4e890* manager = DAT_1438ccfd0;
    Entry140a4e890* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a4e890

// @f4 0x140a4e8d0
// <lambda_8cb48fd3884aae193baceab0c8049813>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a4e8e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8cb48fd3(ManagedObject* const& object)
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
}   // namespace f4m_140a4e8e0

// @f4 0x140a4e950
// <lambda_9a8e58aec73d16a77ab72a657746a378>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a4e960 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9a8e58ae_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a4e960

// @f4 0x140a4e970
// <lambda_9a8e58aec73d16a77ab72a657746a378>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a4e980 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_9a8e58ae(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a4e980

// @f4 0x140a4eb20
// std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >::operator=   memory:1381
namespace f4m_140a4eb30 {
struct _140a4eb30_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140a4eb30_Ptr {
    _140a4eb30_Base* p;

    // src: reasoned name
    _140a4eb30_Ptr* __fastcall MoveAssign(_140a4eb30_Ptr* rhs);
};

_140a4eb30_Ptr* __fastcall _140a4eb30_Ptr::MoveAssign(_140a4eb30_Ptr* rhs) {
    if (this != rhs) {
        _140a4eb30_Base* np = rhs->p;
        rhs->p = 0;
        _140a4eb30_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140a4eb30

// @f4 0x140a4eba0
// HUDMeter::`scalar deleting destructor'
namespace f4m_140a4ebb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDMeterBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDMeterBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a4ebb0

// @f4 0x140a4ec00
// HUDMeterBase::`scalar deleting destructor'
namespace f4m_140a4ec10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDMeterBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMeterBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDMeterBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a4ec10

// @f4 0x140a4ec60
// BSTOptional<BSFixedStringCS>::Create   bstoptional.h:348
namespace f4m_140a4ec70 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_ctor(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedStringCS_ctor(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a4ec70

// @f4 0x140a4ece0
// BSTOptional<BSFixedStringCS>::SetValue   bstoptional.h:242
namespace f4m_140a4ecf0 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_op_assign(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedStringCS_ctor(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_SetValue(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        BSFixedStringCS_op_assign(optional, value);
    } else {
        BSFixedStringCS_ctor(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a4ecf0

// @f4 0x140a4ed10
// BSTOptional<BSFixedStringCS>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_140a4ed20 {
struct Object_140a4ed20
{
    void* value;       
    uint8_t flag;      
};

void BSFixedStringCS_op_assign(Object_140a4ed20* object);
void BSFixedStringCS_ctor(Object_140a4ed20* object);

bool BSTOptional_SetValueIfDifferent(Object_140a4ed20* object, Object_140a4ed20* source)
{
    uint8_t flag = object->flag;
    int matches = flag != 0 && object->value == source->value;
    bool changed = !static_cast<uint8_t>(matches);
    if (changed)
    {
        if (flag != 0)
            BSFixedStringCS_op_assign(object);
        else
        {
            BSFixedStringCS_ctor(object);
            object->flag = 1;
        }
    }
    return changed;
}
}   // namespace f4m_140a4ed20

// @f4 0x140a4ed90
// std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >::reset   memory:1432
namespace f4m_140a4eda0 {
// src: reasoned name. An object owned through the holder (virtual destructor in slot 0).
class ResetOwnedObject {
public:
    virtual ~ResetOwnedObject();
};

// src: reasoned name. A holder owning one object.
struct ResetOwningHolder {
    ResetOwnedObject* object;  // 00
};

// src: reasoned name (an owning pointer's reset, one instance of the template, written out as a free function).
// Deletes the old object and takes the new one unless they are the same.
void std_unique_ptr_reset(ResetOwningHolder* holder, ResetOwnedObject* object)
{
    ResetOwnedObject* old = holder->object;
    if (object != old) {
        delete old;
        holder->object = object;
    }
}
}   // namespace f4m_140a4eda0

// @f4 0x142a7ade0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7adf0 {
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
}   // namespace f4m_142a7adf0

// @f4 0x142a7ae10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7ae20 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7ae20

// @f4 0x142a7ae20
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7ae30 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7ae30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7ae30

// @f4 0x142a7ae70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7ae80 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7ae80

// @f4 0x142a7ae80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7ae90 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7ae90

// @f4 0x142a7ae90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7aea0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7aea0

// @f4 0x142bc96d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc96e0 {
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
void DestroyNiPtrArray_142bc96e0() {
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
}   // namespace f4m_142bc96e0

// @f4 0x142bc9730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc9740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc9740

// @f4 0x142bc9740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc9750
