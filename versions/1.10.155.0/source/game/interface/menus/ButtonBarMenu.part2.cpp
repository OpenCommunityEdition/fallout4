#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <type_traits>
#include <new>
#include "Setting.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140b05140
// ButtonHintData::SetButtonIcons   buttonbarmenu.cpp:322
namespace f4m_140b05150 {
namespace Scaleform { namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };
    enum ValueType : unsigned { VT_Undefined = 0, VT_String = 6 };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    union { void* Object; const char* String; } Data;
    uint64_t DataAux;
    bool IsManagedValue() const { return (static_cast<unsigned char>(Type >> 6) & 1) != 0; }
public:
    Value(const char* text) : pObjectInterface(nullptr), Type(VT_String) { Data.String = text; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, Data.Object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }
};
}}
class BSFixedStringCS {
    const char* data;
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs);
    const char* QString() const;
};
class BSGFxObject {
    char ObjectState[0x38];
public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned argc);
};
class ButtonHintData : public BSGFxObject {
    BSFixedStringCS pcKey;
    BSFixedStringCS buttonText;
    BSFixedStringCS xenonButton;
    BSFixedStringCS psnButton;
public:
    void SetButtonIcons(const BSFixedStringCS& pc, const BSFixedStringCS& psn, const BSFixedStringCS& xenon);
};

// src: reasoned from the registered method and the SetButtons movie call
void ButtonHintData::SetButtonIcons(const BSFixedStringCS& pc, const BSFixedStringCS& psn, const BSFixedStringCS& xenon)
{
    pcKey = pc;
    psnButton = psn;
    xenonButton = xenon;
    Scaleform::GFx::Value buttons[] = {pc.QString(), psn.QString(), xenon.QString()};
    Invoke("SetButtons", nullptr, buttons, 3);
}
}   // namespace f4m_140b05150

// @f4 0x140b053d0
// ButtonHintDataWithClone::CreateClone   buttonbarmenu.cpp:238
namespace f4m_140b053e0 {
class BSFixedStringCS {
public:
    const char* QString() const;
    unsigned int QLength() const;

    const char* pData;
};

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Int = 0x04,
        VT_String = 0x06,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        int iVal;
        const char* pString;
        void* pData;
        uint64_t uVal;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

    bool IsManagedValue() const {
        return (Type & VT_ManagedBit) != 0;
    }

    Value() : pObjectInterface(0), Type(VT_Null) {
        mValue.uVal = 0;
    }

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) {
        mValue.pString = ps;
    }

    Value(int v) : pObjectInterface(0), Type(VT_Int) {
        mValue.iVal = v;
    }

    Value(const Value& src)
        : pObjectInterface(0), Type(src.Type) {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    __forceinline ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

} // namespace GFx
} // namespace Scaleform

class BSGFxFunctionBase;

extern "C" {
    void BSTArray_dtor(void* apArray);
}

class BSGFxObject : public Scaleform::GFx::Value {
public:
    BSGFxObject();
    __forceinline ~BSGFxObject() {
        BSTArray_dtor(&functionsAlloc);
    }
    bool Invoke(const char* apMemberName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
    void SetMemberString(const char* apMemberName, const char* apValue);
    void SetMemberBool(const char* apMemberName, bool abValue);

    BSTArrayHeapAllocator functionsAlloc;
    BSTArrayBase functionsBase;
};

extern "C" {
    void GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, BSGFxObject* apResult, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
}

class ButtonHintData {
public:
    uint8_t pad00[0x38];
    BSFixedStringCS str38;
    BSFixedStringCS str40;
    BSFixedStringCS str48;
    BSFixedStringCS str50;
    BSFixedStringCS str58;
    BSFixedStringCS str60;
    BSFixedStringCS str68;
    int val70;
    uint8_t pad74[0x14];
    BSFixedStringCS dynamicMovieClipName;
    bool hasSecondary;
    bool buttonDisabled;
    bool secondaryButtonDisabled;
    bool buttonVisible;
    bool buttonFlashing;
    uint8_t pad95[3];
};

class ButtonHintDataWithClone : public ButtonHintData {
public:
    ButtonHintData ClonedButton;

private:
    Scaleform::GFx::Value CreateClone(Scaleform::GFx::Movie& arParentMovie);
};

// src: PC_PDB_2019 0x140b053e0
Scaleform::GFx::Value ButtonHintDataWithClone::CreateClone(Scaleform::GFx::Movie& arParentMovie) {
    BSGFxObject gfxNewValue;

    Scaleform::GFx::Value gfxParamsA[6] = {
        Scaleform::GFx::Value(str40.QString()),
        Scaleform::GFx::Value(str38.QString()),
        Scaleform::GFx::Value(str50.QString()),
        Scaleform::GFx::Value(str48.QString()),
        Scaleform::GFx::Value(val70),
        Scaleform::GFx::Value()
    };

    GFx_Movie_CreateObject(&arParentMovie, &gfxNewValue, "Shared.AS3.BSButtonHintData", gfxParamsA, 6);

    if (hasSecondary) {
        Scaleform::GFx::Value gfxSecondaryParamsA[3] = {
            Scaleform::GFx::Value(str58.QString()),
            Scaleform::GFx::Value(str68.QString()),
            Scaleform::GFx::Value(str60.QString())
        };
        gfxNewValue.Invoke("SetSecondaryButtons", 0, gfxSecondaryParamsA, 3);
        gfxNewValue.SetMemberBool("SecondaryButtonDisabled", secondaryButtonDisabled);
    }

    if (dynamicMovieClipName.QLength()) {
        gfxNewValue.SetMemberString("DynamicMovieClipName", dynamicMovieClipName.QString());
    }

    gfxNewValue.SetMemberBool("ButtonDisabled", buttonDisabled);
    gfxNewValue.SetMemberBool("ButtonVisible", buttonVisible);
    gfxNewValue.SetMemberBool("ButtonFlashing", buttonFlashing);

    return gfxNewValue;
}
}   // namespace f4m_140b053e0

// @f4 0x140b05730
// ButtonHintDataVector::SetSourceButtons   buttonbarmenu.cpp:351
namespace f4m_140b05740 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform
{
namespace GFx
{
class Movie;

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* apValue, void* apData);
        void ObjectRelease(Value* apValue, void* apData);
    };

    enum ValueType
    {
        TypeUndefined = 0,
        ManagedFlag = 0x40
    };

    union ValueUnion
    {
        void* pData;
    };

    Value(const Value& arSource)
        : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue())
        {
            pObjectInterface = arSource.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = TypeUndefined;
    }
    const Value& operator=(const Value& arSource);

    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void Reset()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = TypeUndefined;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
    void Clear(bool abFreeMemory);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    template <class U>
    uint32_t Add(U aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

class BSGFxFunctionBase
{
public:
    virtual ~BSGFxFunctionBase();
};

// Owns the function objects bound to a Flash object (layout from the BSGFxObject constructor).
class UsesBSGFXFunctionHandler
{
public:
    BSTArray<std::unique_ptr<BSGFxFunctionBase> > FunctionsA;   // name is a guess
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);
    unsigned int GetMemberUInt(const char* apName) const;
    Scaleform::GFx::Value GetElement(unsigned int auiIndex);
    Scaleform::GFx::Movie& GetParentMovie();
    void ClearElements();
    void PushBack(const Scaleform::GFx::Value& arValue);
};

class ButtonHintData : public BSGFxObject
{
public:
    ButtonHintData(const Scaleform::GFx::Value& arValue);
    ~ButtonHintData();

    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
};

class ButtonHintDataWithClone : public ButtonHintData
{
public:
    ButtonHintDataWithClone(const Scaleform::GFx::Value& arSourceButton, Scaleform::GFx::Movie& arMovie);

    ButtonHintData ClonedButton;   // built from CreateClone in the constructor; name is a guess
};

class ButtonHintDataVector : public BSGFxObject
{
public:
    void SetSourceButtons(const Scaleform::GFx::Value& arSourceButtons);
    void ClearSourceButtons()
    {
        SourceButtons.Reset();
        LocalButtonA.Clear(false);
        ClearElements();
    }

    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone> > LocalButtonA;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 0x140b05740
void ButtonHintDataVector::SetSourceButtons(const Scaleform::GFx::Value& arSourceButtons)
{
    ClearSourceButtons();
    SourceButtons = arSourceButtons;
    unsigned int uiCount = BSGFxObject(arSourceButtons).GetMemberUInt("length");
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        LocalButtonA.Add(new ButtonHintDataWithClone(BSGFxObject(arSourceButtons).GetElement(i), GetParentMovie()));
        Scaleform::GFx::Value gfxClonedButton(LocalButtonA[i]->ClonedButton);
        PushBack(gfxClonedButton);
    }
}
}   // namespace f4m_140b05740

// @f4 0x140b06070
// ButtonBarMenu::AdvanceMovie   buttonbarmenu.cpp:145
namespace f4m_140b06080 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies.  src: PC_PDB_2019 (class name)
class Value;
// A Scaleform movie.  src: PC_PDB_2019 (class name); virtual order src: reasoned (only the slot this file calls is
// known)
class Movie {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    // Collects the movie's garbage.  src: reasoned (the menu's QueueCollectGarbage flag)
    virtual void ForceCollectGarbage(unsigned int flags);
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;
    const char* data;
};

// The engine's shared string that keeps case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    const char* QString() const;
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QWorkshopMenu();
}

// The menu system.  src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 (bound name)
    bool IsMenuVisible(const BSFixedString& menu);
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;
// The menu system.  src: reasoned
inline UI* GetUI() { return DAT_1458d0898; }

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    bool HasMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type) const;
};
// The message queue singleton.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;
// The message queue.  src: reasoned
inline UIMessageQueue* GetMessageQueue() { return DAT_1458d0ac8; }

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result);
    uint8_t value[0x20];
};

// A display object of a movie.  src: PC_PDB_2019 (class name)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    // src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
};

// Changes a display object's properties as one update.  src: PC_PDB_2019 (class name); layout src: reasoned (0x1D0
// bytes)
class BSGFxDisplayObjectScopedUpdate {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& object);
    ~BSGFxDisplayObjectScopedUpdate();
    void SetVisible(bool visible);
    uint8_t pad00[0x1d0];
};

// A value that may be missing.  src: PC_PDB_2019 (class name)
template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& other) : bHasValue(false)
    {
        if (other.bHasValue) {
            new (storage) T(other.Value());
            bHasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (bHasValue) {
            Value().~T();
        }
    }
    bool HasValue() const { return bHasValue; }
    T& Value() { return *reinterpret_cast<T*>(storage); }
    const T& Value() const { return *reinterpret_cast<const T*>(storage); }

    union {
        uint64_t align;
        char storage[sizeof(T)];
    };
    bool bHasValue;
};

// The save and load message and the sound it plays.  src: PC_PDB_2019 (struct name); layout src: reasoned (a
// case-sensitive string and a string)
struct SaveLoadMessageStringEvent {
    BSFixedStringCS message;
    BSFixedString sound;
};

// A sink that keeps the last value sent to it.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTValueEventSink {
public:
    // The last value and whether it changed since it was read.  src: reasoned
    struct Snapshot {
        explicit Snapshot(const BSTOptional<T>& value) : value(value) {}
        BSTOptional<T> value;
        bool changed;
    };

    virtual ~BSTValueEventSink();
    __forceinline Snapshot TakeValue()
    {
        BSAutoLock<BSSpinLock> locker(lock);
        Snapshot result(optionalValue);
        result.changed = changed;
        changed = false;
        return result;
    }

    BSTOptional<T> optionalValue;   // +08
    bool changed;                   // +20
    uint32_t pad24;
    BSSpinLock lock;                // +28
};

// A menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the movie at +40)
class IMenu {
public:
    virtual ~IMenu();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float interval, unsigned __int64 currentTime);
    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;   // +40
    uint8_t pad48[0x98];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
};

struct ButtonBarMenuUpdateEvent;
class ButtonHintDataVector;

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The button bar at the bottom of the screen.  src: PC_PDB_2019 (class name and layout)
class ButtonBarMenu : public GameMenuBase, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    std::unique_ptr<ButtonHintDataVector> spButtonHintDataVector;          // +E8
    std::unique_ptr<BSGFxShaderFXTarget> spMessageHolder_mc;               // +F0
    std::unique_ptr<BSGFxDisplayObject> spMessage_tf;                      // +F8
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;         // +100
    bool QueueCollectGarbage;                                              // +130
};


// Shows the new save or load message (and plays its sound) when it changed, hides the message when it was cleared,
// keeps it hidden while the workshop menu is open or opening, then advances the movie and collects its garbage.
// src: PC_PDB_2019 0x140b06080
void ButtonBarMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    BSGFxShaderFXTarget* holder = spMessageHolder_mc.get();
    BSTValueEventSink<SaveLoadMessageStringEvent>::Snapshot snapshot = SaveLoadMessage.TakeValue();
    if (snapshot.changed) {
        if (snapshot.value.HasValue()) {
            holder->Invoke("SetIsDirty", 0);
            const char* message = snapshot.value.Value().message.QString();
            spMessage_tf->SetText(message);
            const char* sound = snapshot.value.Value().sound.QString();
            if (sound && *sound) {
                UIUtils::PlayMenuSound(snapshot.value.Value().sound.QString());
            }
        } else {
            BSGFxDisplayObjectScopedUpdate(*holder).SetVisible(false);
            holder->Invoke("SetIsDirty", 0);
            spMessage_tf->SetText(0);
        }
    }
    if (snapshot.value.HasValue()) {
        bool visible = !GetUI()->IsMenuVisible(InterfaceStrings::QWorkshopMenu())
            && !GetMessageQueue()->HasMessage(InterfaceStrings::QWorkshopMenu(), kMessage_Show);
        BSGFxDisplayObjectScopedUpdate(*holder).SetVisible(visible);
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    if (QueueCollectGarbage) {
        uiMovie->ForceCollectGarbage(2);
        QueueCollectGarbage = false;
    }
}
}   // namespace f4m_140b06080

// @f4 0x140b08170
// BSTValueEventSink<SaveLoadMessageStringEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140b08180 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& a_other);
    ~BSFixedStringCS();

    void* data;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

struct SaveLoadMessageStringData {
    BSFixedStringCS MessageString;
    BSFixedString SoundIDString;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[16];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x10
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class SaveLoadMessageStringEvent : public BSTValueEvent<SaveLoadMessageStringData> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<SaveLoadMessageStringData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x18
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x28
};

// src: PC_PDB_2019 0x140b08180
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData
BSTValueEventSink<SaveLoadMessageStringEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140b08180
