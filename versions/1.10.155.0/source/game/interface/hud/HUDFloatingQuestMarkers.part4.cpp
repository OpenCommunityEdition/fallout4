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
