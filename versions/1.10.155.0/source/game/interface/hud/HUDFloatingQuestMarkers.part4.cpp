#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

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
