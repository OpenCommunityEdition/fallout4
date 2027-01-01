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

// @f4 0x140b05260
// ButtonHintDataWithClone::ButtonHintDataWithClone   buttonbarmenu.cpp:232
namespace f4m_140b05270 {
namespace Scaleform {
namespace GFx {
class Movie;
class FunctionHandler {
public:
    struct Params;
};

class Value {
public:
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

private:
    enum ValueType { VT_Undefined = 0, VTC_ManagedBit = 1 << 6 };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text);
    ~BSFixedStringCS();

private:
    const char* data;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
public:
    template <class Owner>
    void AddFunction(Owner& owner, void (Owner::*callback)(const Scaleform::GFx::FunctionHandler::Params&),
                     const BSFixedStringCS& name);
    template <class Owner>
    void AddFunction(Owner& owner, void (Owner::*callback)(const Scaleform::GFx::FunctionHandler::Params&),
                     const BSFixedStringCS& name, const Scaleform::GFx::Value& target);

private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase>> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {};

class ButtonHintData : public BSGFxObject {
public:
    explicit ButtonHintData(const Scaleform::GFx::Value& object);
    ~ButtonHintData();

private:
    BSFixedStringCS pcKey;
    BSFixedStringCS buttonText;
    BSFixedStringCS xenonButton;
    BSFixedStringCS psnButton;
    BSFixedStringCS secondaryPCKey;
    BSFixedStringCS secondaryXenonButton;
    BSFixedStringCS secondaryPSNButton;
    unsigned int justification;
    BSFixedStringCS buttonDisplayText;
    BSFixedStringCS secondaryButtonDisplayText;
    BSFixedStringCS dynamicMovieClipName;
    bool hasSecondaryButton;
    bool buttonDisabled;
    bool secondaryButtonDisabled;
    bool buttonVisible;
    bool buttonFlashing;
};

class ButtonHintDataWithClone : public ButtonHintData {
public:
    ButtonHintDataWithClone(const Scaleform::GFx::Value& object, Scaleform::GFx::Movie& movie);

private:
    Scaleform::GFx::Value CreateClone(Scaleform::GFx::Movie& movie);
    void onAnnounceDataChange(const Scaleform::GFx::FunctionHandler::Params& params);
    void ButtonHintDataWithClone_onTextClick(const Scaleform::GFx::FunctionHandler::Params& params);

    ButtonHintData clone;
};

// src: PC_PDB_2019 0x140b05270
ButtonHintDataWithClone::ButtonHintDataWithClone(const Scaleform::GFx::Value& object, Scaleform::GFx::Movie& movie)
    : ButtonHintData(object), clone(CreateClone(movie)) {
    AddFunction(*this, &ButtonHintDataWithClone::onAnnounceDataChange, BSFixedStringCS("onAnnounceDataChange"));
    AddFunction(*this, &ButtonHintDataWithClone::ButtonHintDataWithClone_onTextClick, BSFixedStringCS("onTextClick"), clone);
}
}   // namespace f4m_140b05270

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

// @f4 0x140b05c80
// ButtonBarMenu::~ButtonBarMenu   buttonbarmenu.cpp:84
namespace f4m_140b05c90 {
class BSFixedString {
public:
    ~BSFixedString();
private:
    const char* entry;
};
class BSFixedStringCS {
public:
    ~BSFixedStringCS();
private:
    const char* entry;
};

class ButtonBarMenuUpdateEvent;
class SaveLoadMessageStringEvent;

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
template <class Event> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};
namespace BSTGlobalEvent {
template <class Event> class EventSource {
public:
    char globalSourceState[0x10];
    BSTEventSource<Event> source;
};
}
extern BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>* DAT_145a67030;
extern BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>* DAT_145a64380;

template <class Value> class OptionalEventValue {
public:
    ~OptionalEventValue() {
        if (engaged) {
            reinterpret_cast<Value*>(&storage)->~Value();
            engaged = false;
        }
    }

private:
    typename std::aligned_storage<sizeof(Value), std::alignment_of<Value>::value>::type storage;
    bool engaged;
};
struct SaveLoadMessageValue {
    BSFixedStringCS messageId;
    BSFixedString message;
};
template <class Event> class BSTValueEventSink;
template <> class BSTValueEventSink<SaveLoadMessageStringEvent> : public BSTEventSink<SaveLoadMessageStringEvent> {
public:
    virtual ~BSTValueEventSink() {
        if (DAT_145a64380)
            DAT_145a64380->source.UnregisterSink(this);
    }

private:
    OptionalEventValue<SaveLoadMessageValue> value;
    bool changed;
    BSSpinLock lock;
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned*);
};
class ButtonHintDataVector {
public:
    ~ButtonHintDataVector();
    static void operator delete(void* address) { MemoryManager::GetSingleton()->Deallocate(address, false); }
};
class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
private:
    unsigned refCount;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
private:
    bool inputEnabled;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {};
class GameMenuBase : public IMenu {
protected:
    virtual ~GameMenuBase();
private:
    char menuState[0xc0];
};
class ButtonBarMenu : public GameMenuBase, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    virtual ~ButtonBarMenu();

private:
    std::unique_ptr<ButtonHintDataVector> hints;
    std::unique_ptr<BSGFxShaderFXTarget> messageHolder;
    std::unique_ptr<BSGFxDisplayObject> messageText;
    BSTValueEventSink<SaveLoadMessageStringEvent> messageSink;
};

// src: PC_PDB_2019 0x140b05c90
ButtonBarMenu::~ButtonBarMenu() {
    if (DAT_145a67030)
        DAT_145a67030->source.UnregisterSink(this);
}
}   // namespace f4m_140b05c90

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

// @f4 0x140b06bf0
// BSGFxObject::make_unique_ptr<BSGFxDisplayObject,BSGFxShaderFXTarget,char const [10]>   bsgfxobject.h:91
namespace f4m_140b06c00 {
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
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& first, B& second);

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
    // src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value, const char* name);
    virtual ~BSGFxDisplayObject();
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

// src: PC_PDB_2019 0x140b06c00
template <>
void BSGFxObject::make_unique_ptr<BSGFxDisplayObject, BSGFxShaderFXTarget, char[10]>(std::unique_ptr<BSGFxDisplayObject>& pointer,
                                                                                   BSGFxShaderFXTarget& first, char (&second)[10])
{
    pointer = std::unique_ptr<BSGFxDisplayObject>(new BSGFxDisplayObject(first, second));
}
}   // namespace f4m_140b06c00

// @f4 0x140b06d90
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value>   bsgfxobject.h:85
namespace f4m_140b06da0 {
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

// src: PC_PDB_2019 0x140b06da0
template <>
void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value>(std::unique_ptr<BSGFxShaderFXTarget>& pointer,
                                                                            Scaleform::GFx::Value& argument)
{
    pointer = std::unique_ptr<BSGFxShaderFXTarget>(new BSGFxShaderFXTarget(argument));
}
}   // namespace f4m_140b06da0

// @f4 0x140b06e40
// BSGFxObject::make_unique_ptr<ButtonHintDataVector,Scaleform::GFx::Movie>   bsgfxobject.h:85
namespace f4m_140b06e50 {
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

// The button hints of a menu.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
class ButtonHintDataVector {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // src: PC_PDB_2019 (bound names)
    ButtonHintDataVector(Scaleform::GFx::Movie& movie);
    ~ButtonHintDataVector();

    uint64_t data[14];
};

// src: PC_PDB_2019 0x140b06e50
template <>
void BSGFxObject::make_unique_ptr<ButtonHintDataVector, Scaleform::GFx::Movie>(std::unique_ptr<ButtonHintDataVector>& pointer,
                                                                             Scaleform::GFx::Movie& argument)
{
    pointer = std::unique_ptr<ButtonHintDataVector>(new ButtonHintDataVector(argument));
}
}   // namespace f4m_140b06e50

// @f4 0x140b071f0
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::EventSource<ButtonBarMenuUpdateEvent>   bstglobalevent.h:112
namespace f4m_140b07200 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ButtonBarMenuUpdateEvent;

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

extern BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>* DAT_145a67030;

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
    class EventSource<ButtonBarMenuUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ButtonBarMenuUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a67030 = static_cast<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140b07200

// @f4 0x140b075a0
// BSTValueEventSink<SaveLoadMessageStringEvent>::~BSTValueEventSink<SaveLoadMessageStringEvent>   bstvalueevent.h:201
namespace f4m_140b075b0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<SaveLoadMessageStringEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of SaveLoadMessageStringEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>* DAT_145a64380;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<SaveLoadMessageStringEvent>::~BSTValueEventSink()
{
    if (DAT_145a64380) {
        DAT_145a64380->source.BSTEventSource_UnregisterSink(this);
    }
}
}   // namespace f4m_140b075b0

// @f4 0x140b07c80
// BSTValueEventSink<SaveLoadMessageStringEvent>::`scalar deleting destructor'
namespace f4m_140b07c90 {
// src: PC_PDB_2019 0x140b07c90
// Game/Interface/Menus/ButtonBarMenu.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pString;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// From BSTValueEventSource<SaveLoadMessageStringEvent>::SetValue(const SaveLoadMessageStringData&) (0x140a627d0):
// a case-sensitive string, then a string.  Member names are reasoned.
struct SaveLoadMessageStringData
{
    BSFixedStringCS strMessage;
    BSFixedString strName;
};

class SaveLoadMessageStringEvent
{
public:
    typedef SaveLoadMessageStringData ValueType;
};

// BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>* DAT_145a64380;

template <>
inline BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>* BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>::GetInstance()
{
    return DAT_145a64380;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<SaveLoadMessageStringEvent>::`scalar deleting destructor'
void* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<SaveLoadMessageStringEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<SaveLoadMessageStringEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140b07c90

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

// @f4 0x140b08250
// TMenuFactory<ButtonBarMenu,&g_pButtonBarMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140b08260 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class ButtonBarMenu : public IMenu {
public:
    // ButtonBarMenu::ButtonBarMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ButtonBarMenu* ButtonBarMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pButtonBarMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ButtonBarMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ButtonBarMenu, &g_pButtonBarMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x138);  // sizeof(ButtonBarMenu)
    if (memory) {
        return static_cast<ButtonBarMenu*>(memory)->ButtonBarMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_140b08260

// @f4 0x140b08a50
// BSTValueEventSink<SaveLoadMessageStringEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140b08a60 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional& operator=(BSTOptional& other) { return BSTOptional_op_assign(other); }

    // BSTOptional<SaveLoadMessageStringData>::operator=  // src: modding community (Buffout 4 PDB)
    BSTOptional& BSTOptional_op_assign(BSTOptional& other);

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;

// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    void OnEventReceived(BSTOptional<typename BSTValueEventValue<Event>::Type>& value);

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Keeps the value that came with an event and notes that one came.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSink<SaveLoadMessageStringEvent>::OnEventReceived(BSTOptional<SaveLoadMessageStringData>& value)
{
    BSAutoLock locker(dataLock);
    eventData.optionalValue = value;
    eventData.eventReceived = true;
}
}   // namespace f4m_140b08a60
