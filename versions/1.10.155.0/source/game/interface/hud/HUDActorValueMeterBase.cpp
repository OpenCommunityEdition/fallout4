#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140a0d980
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0d990 {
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
}   // namespace f4m_140a0d990

// @f4 0x140a0d9d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0d9e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a0d9e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a0d9e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a0d9e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a0d9e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a0d9e0** item)
{
    EntryManager140a0d9e0* manager = DAT_1458cd0a0;
    Entry140a0d9e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a0d9e0

// @f4 0x140a0dce0
// HUDActorValueMeterBase::CalculatePercent   hudactorvaluemeterbase.cpp:59
namespace f4m_140a0dcf0 {
class ProvidedObject;

void* HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(ProvidedObject* object);  // works on the provided object

// src: reasoned name. An object whose virtual at slot 0xe (+0x70) provides another object.
class ProviderObject {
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual ProvidedObject* Provide();  // slot 0xe

    void* HUDActorValueMeterBase_CalculatePercent();
};

// Forwards the provided object.
void* ProviderObject::HUDActorValueMeterBase_CalculatePercent()
{
    return HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(Provide());
}
}   // namespace f4m_140a0dcf0

// @f4 0x140a0dd00
// HUDActorValueMeterBase::BeginFlashingMeterBar   hudactorvaluemeterbase.cpp:66
namespace f4m_140a0dd10 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void UIUtils_PlayMenuSound(uint64_t);
extern uint64_t BSFixedString_QString(uint64_t);
extern uint64_t BSFixedString_QLength(uint64_t);
extern void BSGFxDisplayObject_GotoAndPlay(uint64_t, uint64_t);

void HUDActorValueMeterBase_BeginFlashingMeterBar(int64_t *argument1)
{
  char value1;
  int value2;
  uint64_t value3;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0x78)))());
  if ((value1 != '\0') && (value2 = (int)BSFixedString_QLength((uint64_t)(argument1 + 0x7c)), value2 != 0)) {
    value3 = BSFixedString_QString((uint64_t)(argument1 + 0x7c));
    UIUtils_PlayMenuSound((uint64_t)(value3));
  }
  if ((char)argument1[0x80] == '\0') {
    BSGFxDisplayObject_GotoAndPlay((uint64_t)(argument1 + 0x66), (uint64_t)("Start"));
  }
                     ((Callback1V)(*(uint64_t *)(*argument1 + 0x60)))((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a0dd10

// @f4 0x140a0dd80
// HUDActorValueMeterBase::OnBeginFlashingMeter   hudactorvaluemeterbase.cpp:80
namespace f4m_140a0dd90 {
struct Object_140a0dd90
{
    void HUDActorValueMeterBase_OnBeginFlashingMeter();

    uint8_t unk00[0x400];
    uint8_t value; // 0x400
};

// Sets the field at 0x400 to 1.
void Object_140a0dd90::HUDActorValueMeterBase_OnBeginFlashingMeter()
{
    value = 1;
}
}   // namespace f4m_140a0dd90

// @f4 0x140a0dd90
// HUDActorValueMeterBase::OnFinishedFlashingMeter   hudactorvaluemeterbase.cpp:86
namespace f4m_140a0dda0 {
// src: REASONED sets the field to the observed constant.
void SetByteAt400To0(uint8_t* fields) {
    fields[1024] = 0x0;
}
}   // namespace f4m_140a0dda0

// @f4 0x140a0dda0
// HUDActorValueMeterBase::onBarFlashedDark   hudactorvaluemeterbase.cpp:99
namespace f4m_140a0ddb0 {
class DispatchInterface140a0ddb0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
uint64_t UIUtils_PlayMenuSound(uint64_t);

uint64_t HUDActorValueMeterBase_onBarFlashedDark(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140a0ddb0_c*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = BSFixedString_QLength(arg1 + 0x3f0);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return callResult2;
    }
    const uint64_t callResult3 = BSFixedString_QString(arg1 + 0x3f0);
    return UIUtils_PlayMenuSound(callResult3);
}
}   // namespace f4m_140a0ddb0

// @f4 0x140a0ddf0
// HUDActorValueMeterBase::onBarFlashedBright   hudactorvaluemeterbase.cpp:108
namespace f4m_140a0de00 {
int BSFixedString_QLength(void* name);
const char* BSFixedString_QString(void* name);
void UIUtils_PlayMenuSound(const char* name);

class Object_140a0de00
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
    virtual bool IsEnabled();

    void HUDActorValueMeterBase_onBarFlashedBright();

    char pad08[0x3E8 - 0x8];
    char name[8];               // 0x3E8
};

void Object_140a0de00::HUDActorValueMeterBase_onBarFlashedBright()
{
    if (IsEnabled() && BSFixedString_QLength(name))
        UIUtils_PlayMenuSound(BSFixedString_QString(name));
}
}   // namespace f4m_140a0de00

// @f4 0x140a0de40
// HUDActorValueMeterBase::onBarFlashingDone   hudactorvaluemeterbase.cpp:117
namespace f4m_140a0de50 {
// Same code as 0x140024db0 (matched). Original name unknown.
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};

void HUDActorValueMeterBase_onBarFlashingDone(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_140a0de50

// @f4 0x140a0de50
// HUDActorValueMeterBase::ProcessHUDMessage   hudactorvaluemeterbase.cpp:126
namespace f4m_140a0de60 {
extern const void* HUDCRC32_HDT_HIDE_METER;
extern const void* HUDCRC32_HDT_REFRESH_METERS;
extern const void* HUDCRC32_HDT_FLASH_METER;
struct FormLike { char unk00[0x14]; unsigned int m_id; };
class HUDDataBase { public: void* vtbl; char unk08[0x10]; const void* MessageType; int eClassType; char unk24[0x1c]; unsigned int m_value; };
class HUDMeter
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void SetFlag(bool b);
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual FormLike* GetForm();
protected:
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
public:
    char unk08[0x318];
    float m_pct;
};
class HUDActorValueMeterBase : public HUDMeter
{
protected:
    void BeginFlashingMeterBar();
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
};
// src: PC_PDB_2019 0x140a0de60
bool HUDActorValueMeterBase::ProcessHUDMessage(const HUDDataBase& d)
{
    bool r = HUDMeter::ProcessHUDMessage(d);
    if (!r && d.eClassType == 1)
    {
        FormLike* f = GetForm();
        unsigned int val = d.m_value;
        if (val == f->m_id || d.MessageType == HUDCRC32_HDT_HIDE_METER || d.MessageType == HUDCRC32_HDT_REFRESH_METERS)
        {
            if (d.MessageType == HUDCRC32_HDT_HIDE_METER)
            {
                m_pct = (float)(unsigned long long)val;
            }
            else if (d.MessageType == HUDCRC32_HDT_FLASH_METER)
            {
                BeginFlashingMeterBar();
                r = true;
            }
            else if (d.MessageType == HUDCRC32_HDT_REFRESH_METERS)
            {
                SetFlag(true);
                r = false;
            }
        }
    }
    return r;
}
}   // namespace f4m_140a0de60

// @f4 0x140a0df30
// HUDActorValueMeterBase::GetValueInfo   hudactorvaluemeterbase.cpp:157
namespace f4m_140a0df40 {
// src: reasoned name. An object with a void* field at +0x3f8.
struct FieldHolder_ptr_3f8 {
    char unk00[0x3f8];
    void* field;  // 3f8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* HUDActorValueMeterBase_GetValueInfo(const FieldHolder_ptr_3f8* holder)
{
    return holder->field;
}
}   // namespace f4m_140a0df40

// @f4 0x140a0df40
// HUDActorValueMeterBase::CanPlaySoundEffects   hudactorvaluemeterbase.cpp:93
namespace f4m_140a0df50 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void HUDActorValueMeterBase_CanPlaySoundEffects(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_140a0df50

// @f4 0x140a0df50
// <lambda_db0d8d6c1f9e57094b46f72e3ba92f2f>::<lambda_db0d8d6c1f9e57094b46f72e3ba92f2f>   bsqueuedresourcecollection.h:216
namespace f4m_140a0df60 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_db0d8d6c_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_db0d8d6c_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a0df60

// @f4 0x140a0df60
// <lambda_db0d8d6c1f9e57094b46f72e3ba92f2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0df70 {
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
bool lambda_db0d8d6c_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0df70

// @f4 0x140a0dfe0
// <lambda_c0e7150dffa912af2b85d10d96f99420>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0dff0 {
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
bool lambda_c0e7150d_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0dff0

// @f4 0x140a0e070
// <lambda_adc91ed22234a77c56ae37df80629ee7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0e080 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a0e080 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a0e080 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a0e080* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a0e080* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_adc91ed2_op_call(void* context, Entry140a0e080** item)
{
    EntryManager140a0e080* manager = DAT_1438ccfd0;
    Entry140a0e080* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a0e080

// @f4 0x140a0e0c0
// <lambda_adc91ed22234a77c56ae37df80629ee7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0e0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adc91ed2(ManagedObject* const& object)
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
}   // namespace f4m_140a0e0d0

// @f4 0x140a0e140
// <lambda_c8de4002f843b74509cc10c4a9311b53>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0e150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c8de4002_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a0e150

// @f4 0x140a0e160
// <lambda_c8de4002f843b74509cc10c4a9311b53>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0e170 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c8de4002(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a0e170

// @f4 0x140a0e190
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Add<BSTFunction<HUDActorValueMeterBase> *>   bstarray.inl:629
namespace f4m_140a0e1a0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a0e1a0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray_140a0e1a0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a0e1a0

// @f4 0x140a0e1f0
// UsesBSGFXFunctionHandler::AddFunction<HUDActorValueMeterBase>   bsgfxfunctionhandler.h:122
namespace f4m_140a0e200 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

// First base of the meter: 0x28 bytes with its own vtable.
struct MeterPrimaryBase140a0e200 {
    virtual void Unk00();
    uint8_t unk08[0x20];
};

// Second base of the meter at +0x28; the callback base keeps a pointer to it.
struct MeterCallbackTarget140a0e200 {
    uint64_t unk00;
};

// src: RTTI
class HUDActorValueMeterBase : public MeterPrimaryBase140a0e200, public MeterCallbackTarget140a0e200 {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase140a0e200 {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, MeterCallbackTarget140a0e200* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase140a0e200 {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<HUDActorValueMeterBase> MeterFunction140a0e200;

// Builds the shared part with its constructor, then the bound method on top of it.
inline MeterFunction140a0e200* ConstructMeterFunction140a0e200(void* memory, HUDActorValueMeterBase* meter, MeterFunction140a0e200::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, meter, arg1, arg2);
    return new (memory) MeterFunction140a0e200(meter, method);
}

// Array of the meter's bound callbacks.
struct MeterFunctionArray140a0e200 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(MeterFunction140a0e200* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(MeterFunction140a0e200*));
        if (index != 0xFFFFFFFF)
            new (static_cast<MeterFunction140a0e200**>(data) + index) MeterFunction140a0e200*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction(HUDActorValueMeterBase* meter, MeterFunction140a0e200::Method method, void* arg1, void* arg2);
};

// Binds a method of the meter into a new callback and appends it to the array (a null entry when allocation fails).
void MeterFunctionArray140a0e200::UsesBSGFXFunctionHandler_AddFunction(HUDActorValueMeterBase* meter, MeterFunction140a0e200::Method method, void* arg1, void* arg2)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(MeterFunction140a0e200), 0, false);
    MeterFunction140a0e200* function = memory ? ConstructMeterFunction140a0e200(memory, meter, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace f4m_140a0e200

// @f4 0x140a0e320
// BSTFunction<HUDActorValueMeterBase>::BSTFunction<HUDActorValueMeterBase>   bsgfxfunctionhandler.h:88
namespace f4m_140a0e330 {
extern uint8_t DAT_142d13e78[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_ctor(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d13e78;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140a0e330

// @f4 0x140a0e3b0
// BSTFunction<HUDActorValueMeterBase>::`scalar deleting destructor'
namespace f4m_140a0e3c0 {
extern const void* const DAT_142d13e78[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfHUDActorValueMeterBase; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfHUDActorValueMeterBase(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d13e78;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a0e3c0

// @f4 0x140a0e410
// HUDActorValueMeterBase::`scalar deleting destructor'
namespace f4m_140a0e420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDActorValueMeterBase), seen only as the parts its destructor destroys.
struct HUDActorValueMeterBaseView {
    char unk000[0x330];
    char part330[8];  // 330
    char unk338[0xa8];
    char part3E0[8];  // 3E0
    char part3E8[8];  // 3E8
    char part3F0[8];  // 3F0
};

void BSFixedString_dtor(void* part);  // destroys a member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys a member
void HUDMeterBase_dtor(void* object);  // a base part's destructor

// src: RTTI (slot 0 of HUDActorValueMeterBase's vtable: its scalar deleting destructor, written out). Destroys the member at +0x3f0, the member at +0x3e8, the member at +0x3e0, the member at +0x330, the base part,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDActorValueMeterBase_scalar_deleting_destructor(HUDActorValueMeterBaseView* object, unsigned int flags)
{
    BSFixedString_dtor(object->part3F0);
    BSFixedString_dtor(object->part3E8);
    BSFixedString_dtor(object->part3E0);
    BSGFxShaderFXTarget_dtor(object->part330);
    HUDMeterBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a0e420

// @f4 0x140a0e4a0
// BSTFunction<HUDActorValueMeterBase>::CallFlashFunction   bsgfxfunctionhandler.h:98
namespace f4m_140a0e4b0 {
struct VirtualTable_140a0e4b0
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void BSTFunction_CallFlashFunction(void* self)
{
    VirtualTable_140a0e4b0* vtable = static_cast<VirtualTable_140a0e4b0*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140a0e4b0

// @f4 0x140a0e4b0
// HUDDataBase::IsType   uimessagedata.h:56
namespace f4m_140a0e4c0 {
// An object that holds a handle-like value at +0x18 (its earlier fields are not known here).
struct HandleOwner_140a0e4c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_handle;  // 18

	bool HUDDataBase_IsType(void* const& a_handle) const;
};

// Whether the value held at +0x18 equals the one passed by reference.
bool HandleOwner_140a0e4c0::HUDDataBase_IsType(void* const& a_handle) const
{
	return m_handle == a_handle;
}
}   // namespace f4m_140a0e4c0

// @f4 0x142a782a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a782b0 {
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
}   // namespace f4m_142a782b0

// @f4 0x142a782d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a782e0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a782e0

// @f4 0x142a782e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a782f0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a782f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a782f0

// @f4 0x142a78330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a78340 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a78340

// @f4 0x142a78340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a78350 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a78350

// @f4 0x142a78350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a78360 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a78360

// @f4 0x142a78360
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a78370 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a78370

// @f4 0x142a78380
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a78390 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a78390

// @f4 0x142a783a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a783b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a783b0

// @f4 0x142a783b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a783c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a783c0

// @f4 0x142a783d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a783e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a783e0

// @f4 0x142a783f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a78400 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a78400

// @f4 0x142a78410
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a78420 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a78420

// @f4 0x142a78430
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a78440 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60544;
extern float DAT_145a60548;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60544 = fBS2HkScaleSC_f;
	DAT_145a60548 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a78440

// @f4 0x142a78460
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a78470 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60534;
extern float DAT_145a60538;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60534 = fHk2BSScaleSC;
	DAT_145a60538 = fHk2BSScaleSC;
}
}   // namespace f4m_142a78470

// @f4 0x142bc7f90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7fa0 {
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
void DestroyNiPtrArray_142bc7fa0() {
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
}   // namespace f4m_142bc7fa0

// @f4 0x142bc7ff0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8000

// @f4 0x142bc8000
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc8010

// @f4 0x142bc8010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8020
