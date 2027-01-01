#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140a36c10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a36c20 {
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
}   // namespace f4m_140a36c20

// @f4 0x140a36c60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a36c70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a36c70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a36c70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a36c70* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a36c70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a36c70** item)
{
    EntryManager140a36c70* manager = DAT_1458cd0a0;
    Entry140a36c70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a36c70

// @f4 0x140a36cb0
// HUDFloatingQuestMarkers::HUDFloatingQuestMarkers   hudfloatingquestmarkers.cpp:77
namespace f4m_140a36cc0 {
struct Object;

struct Memberf8_Object
{
	char data[0x10];
};

struct Member108_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
	Member108_Object k108;
	unsigned char u110;
};

extern unsigned char DAT_1437825b0;
extern void* DAT_142d15cd8[];
extern void* DAT_142d15d28[];
unsigned __int64 nsHUDModes_QFQMModesA();
void HUDComponentBase_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void HUDComponentBase_SetWidgetDisplayEnabled(Object*, unsigned int);

Object* HUDFloatingQuestMarkers_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = nsHUDModes_QFQMModesA();
	unsigned __int64 v0 = r0;
	HUDComponentBase_ctor(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = DAT_142d15cd8;
	apThis->pVtable50 = DAT_142d15d28;
	BSTArrayHeapAllocator_ctor(&apThis->kf8);
	BSTArrayBase_ctor(&apThis->k108);
	apThis->u110 = (unsigned char)DAT_1437825b0;
	HUDComponentBase_SetWidgetDisplayEnabled(apThis, DAT_1437825b0);
	return apThis;
}
}   // namespace f4m_140a36cc0

// @f4 0x140a36d40
// HUDFloatingQuestMarkers::UpdateDisplayObject   hudfloatingquestmarkers.cpp:142
namespace f4m_140a36d50 {
extern "C" uint8_t DAT_1437825b0;
extern "C" void HUDComponentBase_SetWidgetDisplayEnabled(void* self, uint8_t value);
extern "C" void HUDFloatingQuestMarkers_UpdateFloatingQuestMarkers(void* self);
extern "C" void HUDComponentBase_UpdateDisplayObject(void* self);

struct Cls_140a36d50 {
    void** vtable;
    uint8_t unk08[0x108];
    uint8_t f110;
};

extern "C" void HUDFloatingQuestMarkers_UpdateDisplayObject(Cls_140a36d50* self)
{
    uint8_t value = DAT_1437825b0;
    if (self->f110 != value) {
        self->f110 = value;
        HUDComponentBase_SetWidgetDisplayEnabled(self, DAT_1437825b0);
    }
    void** vt = self->vtable;
    typedef bool (*Fn38)(void*);
    if (reinterpret_cast<Fn38>(vt[7])(self)) {
        HUDFloatingQuestMarkers_UpdateFloatingQuestMarkers(self);
    }
    HUDComponentBase_UpdateDisplayObject(self);
}
}   // namespace f4m_140a36d50

// @f4 0x140a36da0
// HUDFloatingQuestMarkers::SetColor   hudfloatingquestmarkers.cpp:82
namespace f4m_140a36db0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The HUD colors.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum HUDColorTypes {
    HUDColorTypes_0,
    HUDColorTypes_1,
    HUDColorTypes_2,
    HUDColorTypes_3,
    HUDColorTypes_4,
    HUDColorTypes_5
};

// A HUD movie clip whose color follows the HUD color setting.  src: RTTI
class BSGFxShaderFXTarget {
public:
    // BSGFxShaderFXTarget::SetToHUDColor  // src: modding community (Buffout 4 PDB)
    void BSGFxShaderFXTarget_SetToHUDColor(bool useAltColor);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  // src: modding community (Buffout 4 PDB)
    void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes color, float strength);

    uint8_t pad000[0xf0];
    bool useAltColor;  // src: reasoned (+0xf0)
    uint8_t pad0f1[0xbf];  // src: reasoned (the size is 0xb0 in the meters)
};

// A BSTArray of HUD clips.  src: modding community (Buffout 4 PDB, name); layout src: shared header
struct FXTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BSGFxShaderFXTarget** begin() { return empty() ? 0 : static_cast<BSGFxShaderFXTarget**>(data); }
    BSGFxShaderFXTarget** end() { return empty() ? 0 : static_cast<BSGFxShaderFXTarget**>(data) + size; }
};

// The quest markers floating over the world.  src: RTTI
class HUDFloatingQuestMarkers {
public:
    // HUDFloatingQuestMarkers::SetColor  // src: modding community (Buffout 4 PDB)
    void SetColor();

    uint8_t pad000[0xf8];  // src: reasoned (the markers start at +0xf8)
    FXTargetArray markers;
};

// Gives every marker the HUD color.
void HUDFloatingQuestMarkers::SetColor()
{
    for (BSGFxShaderFXTarget* marker : markers) {
        marker->BSGFxShaderFXTarget_SetToHUDColor(marker->useAltColor);
    }
}
}   // namespace f4m_140a36db0

// @f4 0x140a37350
// HUDFloatingQuestMarkers::QuestMarker::QuestMarker   hudfloatingquestmarkers.cpp:31
namespace f4m_140a37360 {
struct Object;

struct Memberb0_Object
{
	char data[0x38];
};

struct Membere8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	Memberb0_Object kb0;
	Membere8_Object ke8;
	unsigned char uf0;
};

extern void* DAT_142d15ca8[];
extern void* DAT_142d15cc0[];
void BSGFxShaderFXTarget_ctor();
void HUDMarkerData_ctor(void*);
void BSFixedStringCS_ctor(void*);
void BSGFxShaderFXTarget_SetToHUDColor(Object*, unsigned int);

Object* HUDFloatingQuestMarkers_QuestMarker_ctor(Object* apThis)
{
	BSGFxShaderFXTarget_ctor();
	apThis->pVtable = DAT_142d15ca8;
	apThis->pVtable50 = DAT_142d15cc0;
	HUDMarkerData_ctor(&apThis->kb0);
	BSFixedStringCS_ctor(&apThis->ke8);
	apThis->uf0 = 0;
	BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
	return apThis;
}
}   // namespace f4m_140a37360

// @f4 0x140a37510
// HUDFloatingQuestMarkers::QuestMarker::SetCompassMarkerDataInvalid   hudfloatingquestmarkers.cpp:67
namespace f4m_140a37520 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetAlpha(DisplayObjectView* view, float alpha);  // sets its alpha

// src: reasoned name. A display object with a fade counter at +0xd4.
struct FadedDisplay {
    char unk000[0xd4];
    uint32_t fadeTicks;  // D4
};

// src: reasoned name. Resets the fade and makes the display fully transparent through a temporary view.
void HUDFloatingQuestMarkers_QuestMarker_SetCompassMarkerDataInvalid(FadedDisplay* display)
{
    display->fadeTicks = 0;
    DisplayObjectView view;
    BSGFxDisplayObjectScopedUpdate_ctor(&view, display);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(&view, 0.0f);
    BSGFxDisplayObjectScopedUpdate_dtor(&view);
}
}   // namespace f4m_140a37520

// @f4 0x140a37590
// <lambda_cc8ffeeb3f3b20e7582981c8e43b017a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a375a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_cc8ffeeb_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a375a0

// @f4 0x140a37610
// <lambda_b0fa6e1249ad8970ddcd382b36efb47a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a37620 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b0fa6e12_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a37620

// @f4 0x140a376a0
// <lambda_fe708001900ccf7997f886ce924e4273>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a376b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fe708001_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a376b0

// @f4 0x140a376f0
// <lambda_fe708001900ccf7997f886ce924e4273>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a37700 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fe708001(ManagedObject* const& object)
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
}   // namespace f4m_140a37700

// @f4 0x140a37770
// <lambda_ffe156b663fe3011c89a9d45184af6bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a37780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ffe156b6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a37780

// @f4 0x140a37790
// <lambda_ffe156b663fe3011c89a9d45184af6bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a377a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_ffe156b6(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a377a0

// @f4 0x140a377c0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<HUDFloatingQuestMarkers::QuestMarker *>   bstarray.inl:629
namespace f4m_140a377d0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a377d0

// @f4 0x140a37820
// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>::Add<HUDFloatingQuestMarkers::QuestMarker *>   bstarray.inl:629
namespace f4m_140a37830 {
struct ArrayEntry;
extern const void* const DAT_142c4a948[];

struct EntryArray;
struct ArrayAllocatorCall
{
    const void* const* vtable;
    EntryArray* array;
};

struct ArrayCount
{
    uint32_t value;
};

uint32_t BSTArrayBase_AddUninitialized(ArrayCount* count, ArrayAllocatorCall* allocator, uint32_t capacity, uint32_t stride);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArrayCount count;

    uint32_t BSTArray_Add_2(ArrayEntry* entry);
};

uint32_t EntryArray::BSTArray_Add_2(ArrayEntry* entry)
{
    ArrayAllocatorCall allocator = { DAT_142c4a948, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, capacity, sizeof(*entries));
    if (index != uint32_t(-1))
    {
        ArrayEntry** slot = entries + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_140a37830

// @f4 0x140a37880
// BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>,BSGFxDisplayObject::Displa   bsgfxdisplayobject.h:72
namespace f4m_140a37890 {
// Globals used by the function.
extern "C" unsigned int DAT_1438cce00;            // MemoryManager init fence
extern "C" unsigned char DAT_1438cc980[];         // MemoryManager instance
extern "C" const unsigned char DAT_142c4a948[];   // allocator functor vtable
extern "C" const unsigned char DAT_142d15ca8[];   // QuestMarker display-object vtable
extern "C" const unsigned char DAT_142d15cc0[];   // QuestMarker event-sink vtable

// Callees.  src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* instance, unsigned int* pFence);            // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(unsigned char* instance, uint32_t size, uint32_t align, bool zeroed);  // MemoryManager::Allocate
void BSGFxShaderFXTarget_ctor(void* object, void* parent, const void* arInit);           // BSGFxShaderFXTarget::BSGFxShaderFXTarget
void HUDMarkerData_ctor(void* markerData);                                        // HUDMarkerData::HUDMarkerData
void BSFixedStringCS_ctor(void* string);                                            // BSFixedStringCS::BSFixedStringCS
void BSGFxShaderFXTarget_SetToHUDColor(void* object, bool useHUDColor);                          // BSGFxShaderFXTarget::SetToHUDColor

// The marker data block embedded in a quest marker.  src: PDB 1.10.155
struct HUDMarkerData {
    unsigned char data[0x38];
};

// A Scaleform string handle.  src: PDB 1.10.155
struct BSFixedStringCS {
    void* data;
};

// HUDFloatingQuestMarkers::QuestMarker: a shader FX target with marker data, a frame label and a colour flag.
// src: PDB 1.10.155
struct QuestMarker {
    const void* pVtblDisplayObject;   // +0x00  BSGFxDisplayObject vtable
    unsigned char pad008[0x48];       // +0x08  Scaleform value and display state
    const void* pVtblEventSink;       // +0x50  BSTEventSink<ApplyColorUpdateEvent> vtable
    unsigned char pad058[0x58];       // +0x58  shader colours and child array
    HUDMarkerData CompassMarkerData;  // +0xB0
    BSFixedStringCS MajorFrameLabel;  // +0xE8
    bool bShowHUDWarningColor;        // +0xF0
};

// The engine's dynamic array; data at +0, capacity at +8, size at +0x10.  src: PDB 1.10.155
template <class T, class Alloc>
struct BSTArray : Alloc, BSTArrayBase {
};

// Creates a quest marker, appends it to the array and returns the array's last marker.
// BSGFxDisplayObject::AddChild<...>  src: PDB 1.10.155
QuestMarker* BSGFxDisplayObject_AddChild(void* parent, BSTArray<QuestMarker*, BSTArrayHeapAllocator>* arArray, const void* arInit)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    QuestMarker* marker = (QuestMarker*)MemoryManager_Allocate(DAT_1438cc980, 0xF8, 0, false);
    if (marker != nullptr)
    {
        BSGFxShaderFXTarget_ctor(marker, parent, arInit);
        marker->pVtblDisplayObject = DAT_142d15ca8;
        marker->pVtblEventSink = DAT_142d15cc0;
        HUDMarkerData_ctor(&marker->CompassMarkerData);
        BSFixedStringCS_ctor(&marker->MajorFrameLabel);
        marker->bShowHUDWarningColor = false;
        BSGFxShaderFXTarget_SetToHUDColor(marker, false);
    }
    else
    {
        marker = nullptr;
    }

    unsigned int capacity = arArray->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(arArray);
    unsigned int index = arArray->AddUninitialized(arFunctor, capacity, 8);
    if (index != 0xFFFFFFFF)
    {
        QuestMarker** slot = (QuestMarker**)arArray->data + index;
        if (slot != nullptr)
            *slot = marker;
    }

    unsigned int count = arArray->size;
    QuestMarker** pBuffer = (QuestMarker**)arArray->data;
    return pBuffer[count - 1];
}
}   // namespace f4m_140a37890

// @f4 0x140a37a10
// BSScrapArray<HUDMarkerData *>::BSScrapArray<HUDMarkerData *>   bsscraparray.inl:35
namespace f4m_140a37a20 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a37a20

// @f4 0x140a37a80
// BSScrapArray<HUDFloatingQuestMarkers::QuestMarker *>::BSScrapArray<HUDFloatingQuestMarkers::QuestMarker *>   bsscraparray.inl:35
namespace f4m_140a37a90 {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray of pointers.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
    ScrapPointerArray* BSScrapArray_ctor_2(uint32_t count);
};

// Builds an empty array, then sizes it to count pointers.
ScrapPointerArray* ScrapPointerArray::BSScrapArray_ctor_2(uint32_t count)
{
    allocator = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(void*));
    return this;
}
}   // namespace f4m_140a37a90

// @f4 0x140a37af0
// BSTArray<HUDMarkerData *,BSScrapArrayAllocator>::BSTArray<HUDMarkerData *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140a37b00 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a37b00

// @f4 0x140a37b60
// BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>::BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140a37b70 {
// Constructors and array helpers that are not declared in the shared headers yet.
void BSTArrayBase_ctor(BSTArrayBase* array);
uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                       uint32_t capacity, uint32_t itemSize);

// Scrap allocator with an embedded array of eight-byte elements.
class BSScrapArrayAllocator {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

// Constructs a scrap allocator with room for capacity elements.  src: RTTI
BSScrapArrayAllocator* BSTArray_ctor_2(BSScrapArrayAllocator* self, uint32_t capacity) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    BSTArrayBase_InitialReserve(&self->array, functor, capacity, 8);
    return self;
}
}   // namespace f4m_140a37b70

// @f4 0x140a37bd0
// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::Ques   bstarray.inl:43
namespace f4m_140a37be0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a37be0

// @f4 0x140a37c80
// BSScrapArray<HUDMarkerData *>::~BSScrapArray<HUDMarkerData *>
namespace f4m_140a37c90 {
struct HUDMarkerData;  // HUDMarkerData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDMarkerData*, BSScrapArrayAllocator>
struct HUDMarkerDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDMarkerDataPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140a37c90

// @f4 0x140a37cb0
// BSScrapArray<HUDFloatingQuestMarkers::QuestMarker *>::~BSScrapArray<HUDFloatingQuestMarkers::QuestMarker *>
namespace f4m_140a37cc0 {
struct HUDFloatingQuestMarkers_QuestMarker;  // HUDFloatingQuestMarkers::QuestMarker
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDFloatingQuestMarkers::QuestMarker*, BSScrapArrayAllocator>
struct HUDFloatingQuestMarkers_QuestMarkerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDFloatingQuestMarkers_QuestMarkerPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140a37cc0

// @f4 0x140a37ce0
// BSTArray<HUDMarkerData *,BSScrapArrayAllocator>::~BSTArray<HUDMarkerData *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140a37cf0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140a37cf0

// @f4 0x140a37d10
// BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>::~BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140a37d20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140a37d20

// @f4 0x140a37d40
// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::Que   bstarray.inl:155
namespace f4m_140a37d50 {
struct Object_140a37d50
{
    virtual ~Object_140a37d50();
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of owned objects.
struct Array_140a37d50 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_3();
};

// Destructor: deletes every element and frees the storage.
void Array_140a37d50::BSTArray_dtor_3()
{
    if (data)
    {
        Object_140a37d50** element = static_cast<Object_140a37d50**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (*element)
                {
                    delete *element;
                }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a37d50

// @f4 0x140a37e30
// HUDFloatingQuestMarkers::~HUDFloatingQuestMarkers
namespace f4m_140a37e40 {
// src: reasoned name. A part embedded at +0xf8 that is handled first.
class EmbeddedPartF8 {
public:
    void BSTArray_dtor_3();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwnerF8 {
public:
    void HUDComponentBase_dtor();  // handles the object itself
    void HUDFloatingQuestMarkers_dtor();

    char unk00[0xf8];
    EmbeddedPartF8 part;  // f8
};

// Handles the part at +0xf8, then the object.
void PartOwnerF8::HUDFloatingQuestMarkers_dtor()
{
    part.BSTArray_dtor_3();
    HUDComponentBase_dtor();
}
}   // namespace f4m_140a37e40

// @f4 0x140a37e60
// HUDFloatingQuestMarkers::QuestMarker::~QuestMarker
namespace f4m_140a37e70 {
// HUDFloatingQuestMarkers_QuestMarker_dtor: runs BSFixedStringCS_dtor on its part at +0xE8, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140a37e70 {
    uint64_t unk00;  // 00

    void BSFixedStringCS_dtor();
};

struct Object_140a37e70 {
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
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    Inner_140a37e70 part;  // E8

    void BSGFxShaderFXTarget_dtor();
    void HUDFloatingQuestMarkers_QuestMarker_dtor();
};

void Object_140a37e70::HUDFloatingQuestMarkers_QuestMarker_dtor()
{
    part.BSFixedStringCS_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace f4m_140a37e70

// @f4 0x140a37f60
// std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >::`scalar deleting destructor'
namespace f4m_140a37f70 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_destructor(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a37f70

// @f4 0x140a37fd0
// HUDFloatingQuestMarkers::`scalar deleting destructor'
namespace f4m_140a37fe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDFloatingQuestMarkers), seen only as the member destroyed at +0xf8.
struct HUDFloatingQuestMarkersView {
    char unk000[0xf8];
    char member[8];  // f8
};

void BSTArray_dtor_3(void* member);  // the member's destructor
void HUDComponentBase_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDFloatingQuestMarkers's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xf8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDFloatingQuestMarkers_scalar_deleting_destructor(HUDFloatingQuestMarkersView* object, unsigned int flags)
{
    BSTArray_dtor_3(object->member);
    HUDComponentBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a37fe0

// @f4 0x140a38040
// HUDFloatingQuestMarkers::QuestMarker::`scalar deleting destructor'
namespace f4m_140a38050 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDFloatingQuestMarkers::QuestMarker), seen only as the member destroyed at +0xe8.
struct HUDFloatingQuestMarkers_QuestMarkerView {
    char unk000[0xe8];
    char member[8];  // e8
};

void BSFixedStringCS_dtor(void* member);  // the member's destructor
void BSGFxShaderFXTarget_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDFloatingQuestMarkers::QuestMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xe8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDFloatingQuestMarkers_QuestMarker_scalar_deleting_destructor(HUDFloatingQuestMarkers_QuestMarkerView* object, unsigned int flags)
{
    BSFixedStringCS_dtor(object->member);
    BSGFxShaderFXTarget_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a38050

// @f4 0x140a380b0
// BSTArray<HUDMarkerData *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140a380c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_3(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_140a380c0

// @f4 0x140a38110
// BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140a38120 {
class ArrayItem;

// BSTArray<ArrayItem*, BSScrapArrayAllocator>
struct ScrapItemArray : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_4(ArrayItem* const& item);
};

// Appends one pointer, growing the scrap block when needed, and returns its index.
uint32_t ScrapItemArray::BSTArray_Add_4(ArrayItem* const& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(ArrayItem*));
    new (static_cast<ArrayItem**>(data) + index) ArrayItem*(item);
    return index;
}
}   // namespace f4m_140a38120

// @f4 0x140a38170
// BSTArray<HUDMarkerData *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a38180 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a38180

// @f4 0x140a381b0
// BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a381c0 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a381c0

// @f4 0x140a381f0
// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a38200 {
struct Std_unique_ptrHUDFloatingQuestMarkers_QuestMarker;  // std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>

// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>, BSTArrayHeapAllocator>
struct Std_unique_ptrHUDFloatingQuestMarkers_QuestMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrHUDFloatingQuestMarkers_QuestMarkerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>) */);
}
}   // namespace f4m_140a38200

// @f4 0x140a38230
// BSTArray<HUDMarkerData *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a38240 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140a38240

// @f4 0x140a38260
// BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a38270 {
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_Clear_2(bool freeMemory);
};

// Empties the array, optionally releasing its block.
void ScrapArray::BSTArray_Clear_2(bool freeMemory)
{
    if (data) {
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140a38270

// @f4 0x140a38290
// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a382a0 {
struct OwnedObject
{
    virtual ~OwnedObject();
};

struct OwnedObjectArray
{
    OwnedObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArray_Clear_3(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(OwnedObjectArray* array);

void OwnedObjectArray::BSTArray_Clear_3(bool releaseStorage)
{
    OwnedObject** entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                delete *entry;
                ++entry;
            }
            while (--remaining);
        }

        if (releaseStorage)
        {
            BSTArrayHeapAllocator_Deallocate(this);
        }
        count = 0;
    }
}
}   // namespace f4m_140a382a0

// @f4 0x140a38330
// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a38340 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a38340

// @f4 0x140a383a0
// BSTArray<HUDMarkerData *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a383b0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140a383b0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140a383b0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a383b0

// @f4 0x140a383e0
// BSTArray<HUDFloatingQuestMarkers::QuestMarker *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a383f0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140a383f0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140a383f0::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a383f0

// @f4 0x142a7a4f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a7a500 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a7a500

// @f4 0x142a7a510
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a7a520 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a7a520

// @f4 0x142a7a530
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7a540 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7a540

// @f4 0x142a7a540
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a7a550 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a7a550

// @f4 0x142a7a560
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a7a570 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a7a570

// @f4 0x142a7a580
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a7a590 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a7a590

// @f4 0x142a7a5a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a7a5b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a7a5b0

// @f4 0x142a7a5c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a7a5d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a61454;
extern float DAT_145a61458;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a61454 = fBS2HkScaleSC_f;
	DAT_145a61458 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a7a5d0

// @f4 0x142a7a5f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a7a600 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a61444;
extern float DAT_145a61448;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a61444 = fHk2BSScaleSC;
	DAT_145a61448 = fHk2BSScaleSC;
}
}   // namespace f4m_142a7a600

// @f4 0x142bc8d00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8d10 {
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
void DestroyNiPtrArray_142bc8d10() {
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
}   // namespace f4m_142bc8d10
