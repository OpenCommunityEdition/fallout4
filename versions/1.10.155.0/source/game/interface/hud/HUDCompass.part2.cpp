#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include <new>
#include <memory>
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140a1b750
// HUDCompassBase::HUDCompassBase   hudcompass.cpp:71
namespace f4m_140a1b760 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140a1b760 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value*, void*);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00
            };

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };
    }
}

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the constructor, the destructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the reserving constructor, the destructor, begin,
// end, Add, Clear, AddUninitialized, ConstructItems, DestructItems and InitialReserve)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    template <class P0>
    unsigned int Add(P0 aP0)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems(uiNewIndex, 1, aP0);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            pSlot->~T();
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (class, its size)
class UsesBSGFXFunctionHandler
{
private:
    uint8_t unknown00[0x18];
};

// src: PC_PDB_2019 0x1420f0dc0 (GetMember), 0x1420f1020 (GetMemberFloat); src: PDB 1.10.155 (bases)
class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value GetMember(const char* apMemberName) const;
    float GetMemberFloat(const char* apMemberName) const;
};

// src: PDB 1.10.155 (base, the destructor, size)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    uint8_t unknown40[0x10];
};

struct ApplyColorUpdateEvent;

// src: PC_PDB_2019 0x1420f1770 (the constructor); src: PDB 1.10.155 (bases, the destructor, ShaderFXObjectsA, size)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    virtual ~BSGFxShaderFXTarget();

private:
    uint8_t unknown58[0x38];

protected:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;

private:
    uint8_t unknowna8[0x8];
};

struct HUDModeInitParams;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, member)
class HUDModeType
{
private:
    BSFixedString ModeString;
};

// src: PDB 1.10.155 (class, member, size)
class HUDModes
{
private:
    BSTArray<HUDModeType, BSTArrayHeapAllocator> ValidHUDModesA;
    uint8_t unknown18[0x8];
};

// src: PC_PDB_2019 0x140a22a70 (the constructor); src: PDB 1.10.155 (base, size)
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams);

    // src: PDB 1.10.155 HUDComponentBase::EnableWidgetDisplay (no shared-map name)
    void HUDComponentBase_EnableWidgetDisplay();

private:
    uint8_t unknownb0[0x18];
    HUDModes ValidHUDModes;
    uint8_t unknowne8[0x10];
};

// src: PDB 1.10.155 (base, member, size)
class HUDCompassMarkerBase : public BSGFxShaderFXTarget
{
protected:
    bool bShowHUDWarningColor;
};

// src: PC_PDB_2019 0x140a214c0 (the constructor); src: PDB 1.10.155 (base, members)
class HUDCompassDirectionMarker : public HUDCompassMarkerBase
{
public:
    HUDCompassDirectionMarker(BSGFxDisplayObject& arParentObject, float afDirection, const char* apLocalizationString);

private:
    BSGFxDisplayObject Direction_tf;
    float fHeading;
};

// src: PDB 1.10.155 (base, size)
class HUDCompassMarker : public HUDCompassMarkerBase
{
private:
    uint8_t unknownb8[0x60];
};

// src: PDB 1.10.155 DEG_90 (this unit's own copy of a header constant; no shared-map name)
extern const float DEG_90_f;
// src: PDB 1.10.155 DEG_180 (this unit's own copy of a header constant; no shared-map name)
extern const float DEG_180_f;
// src: PDB 1.10.155 DEG_270 (this unit's own copy of a header constant; no shared-map name)
extern const float DEG_270_f;

// src: PC_PDB_2019 0x140a1b760; src: PDB 1.10.155 (base, members)
class HUDCompassBase : public HUDComponentBase
{
public:
    HUDCompassBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams);

protected:
    BSGFxShaderFXTarget CompassBar_mc;
    BSGFxShaderFXTarget CompassBGHolder_mc;

private:
    BSGFxShaderFXTarget QuestMask_mc;
    BSGFxShaderFXTarget QuestMarkerHolder_mc;
    BSTArray<std::unique_ptr<HUDCompassMarker>, BSTArrayHeapAllocator> QuestMarkersA;
    BSGFxShaderFXTarget OtherMask_mc;
    BSGFxShaderFXTarget OtherMarkerHolder_mc;
    BSTArray<std::unique_ptr<HUDCompassMarker>, BSTArrayHeapAllocator> OtherMarkersA;
    BSTArray<std::unique_ptr<HUDCompassDirectionMarker>, BSTArrayHeapAllocator> DirectionMarkersA;
    float fCompassRadius;
    float fCompassDirection;
};

// src: PC_PDB_2019 0x140a1b760
HUDCompassBase::HUDCompassBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams)
    : HUDComponentBase(arFlashObject, apMemberName, arInitParams),
      CompassBar_mc(GetMember("CompassBar_mc")),
      CompassBGHolder_mc(GetMember("CompassBGHolder_mc")),
      QuestMask_mc(GetMember("QuestMask_mc")),
      QuestMarkerHolder_mc(GetMember("QuestMarkerHolder_mc")),
      QuestMarkersA(16),
      OtherMask_mc(GetMember("OtherMask_mc")),
      OtherMarkerHolder_mc(GetMember("OtherMarkerHolder_mc")),
      OtherMarkersA(32),
      DirectionMarkersA(4),  // one slot per direction marker (likely the PDB's NumDirectionMarkers_SC, whose value it does not record)
      fCompassRadius((CompassBar_mc.GetMemberFloat("width") - 2.0f) * 0.5f),
      fCompassDirection(0.0f)
{
    HUDComponentBase_EnableWidgetDisplay();

    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, 0.0f, "$Compass_North"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DEG_90_f, "$Compass_East"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DEG_180_f, "$Compass_South"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DEG_270_f, "$Compass_West"));

    for (BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker> > iter = DirectionMarkersA.begin(), iterEnd = DirectionMarkersA.end();
         iter != iterEnd; ++iter)
        ShaderFXObjectsA.Add((*iter).get());
}
}   // namespace f4m_140a1b760

// @f4 0x140a1c980
// HUDCompass::HUDCompass   hudcompass.cpp:42
namespace f4m_140a1c990 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// A movie object the game holds.  src: PC_PDB_2019 (class name and layout)
class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad08[0x48];
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound name)
    const HUDModeInitParams& QCompassModesA();
}

// The base of the compass.  src: PC_PDB_2019 (class name); layout src: reasoned (two shaded objects at +F8 and +1A8)
class HUDCompassBase : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompassBase(const Scaleform::GFx::Value& parent, const char* path, const HUDModeInitParams& modes);

    BSGFxShaderFXTarget CompassBar;          // +F8
    BSGFxShaderFXTarget CompassBackground;   // +1A8
    uint8_t pad258[0x310];
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0x18];
};
class ShowingLongSubtitleEvent;

// The compass.  src: PC_PDB_2019 (class name and field names)
class HUDCompass : public HUDCompassBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompass(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDCompass();

    BSTValueEventSink<ShowingLongSubtitleEvent> ShowingLongSubtitle;   // +568
    bool TestWhetherSitWaitIsVisible;                                  // +580
};

// Builds the compass with its HUD modes: the bar shaded for the HUD and the background with a vertical gradient,
// both kept with the compass's shaded objects.
// src: PC_PDB_2019 0x140a1c990
HUDCompass::HUDCompass(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDCompassBase(arFlashObject, apMemberName, nsHUDModes::QCompassModesA())
{
    float alpha = DAT_142c48d60;
    TestWhetherSitWaitIsVisible = false;
    CompassBar.CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    ShaderFXObjectsA.push_back(&CompassBar);
    CompassBackground.EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    CompassBackground.EnableVerticalGradient();
    ShaderFXObjectsA.push_back(&CompassBackground);
}
}   // namespace f4m_140a1c990

// @f4 0x140a1d1d0
// BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArrayHeapAllocator>,BSGFxDisplayObject::DisplayObjectInit>   bsgfxdisplayobject.h:72
namespace f4m_140a1d1e0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();

    // Makes a child display object from the init data and adds it to the array; returns the child.
    // src: PC_PDB_2019 (bound name)
    template <class Array, class Init>
    typename Array::value_type::element_type& AddChild(Array& children, const Init& init);
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;

    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = Allocator::capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(Allocator::data)[index]) T(item);
        }
        return index;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// One marker on the compass.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
class HUDCompassMarker : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompassMarker(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

    uint8_t padB0[0x68];
};

// src: PC_PDB_2019 0x140a1d1e0
template <>
HUDCompassMarker& BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<HUDCompassMarker> >, BSGFxDisplayObject::DisplayObjectInit>(
    BSTArray<std::unique_ptr<HUDCompassMarker> >& children, const BSGFxDisplayObject::DisplayObjectInit& init)
{
    children.Add(new HUDCompassMarker(*this, init));
    return *children[children.size - 1];
}
}   // namespace f4m_140a1d1e0

// @f4 0x140a1e430
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >   bstglobalevent.h:112
namespace f4m_140a1e440 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingLongSubtitleEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >* DAT_145a60a40;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a60a40 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a1e440

// @f4 0x140a1e4e0
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::EventSource<ShowingLongSubtitleEvent>   bstglobalevent.h:112
namespace f4m_140a1e4f0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingLongSubtitleEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>* DAT_145a60a38;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ShowingLongSubtitleEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingLongSubtitleEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a60a38 = static_cast<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a1e4f0

// @f4 0x142a789e0
// `dynamic initializer for 'bShowCompass''   hudcompass.cpp:37
namespace f4m_142a789f0 {
// src: PC_PDB_2019 0x142a789f0: bShowCompass. One definition, two functions: its dynamic initializer 0x142a789f0 and its atexit
// destructor 0x142bc8280.
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);
}   // namespace f4m_142a789f0

// @f4 0x142bc8270
// `dynamic atexit destructor for 'bShowCompass''
namespace f4m_142bc8280 {
// src: PC_PDB_2019 0x142a789f0: bShowCompass. One definition, two functions: its dynamic initializer 0x142a789f0 and its atexit
// destructor 0x142bc8280.
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);
}   // namespace f4m_142bc8280
