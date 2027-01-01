#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <utility>

// @f4 0x140af9a70
// BarterMenuTentativeInventoryUIInterface::RemoveEntry   bartermenu.cpp:234
namespace f4m_140af9a80 {
class BGSInventoryItem;
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};
extern BGSInventoryInterface* DAT_1458d4980;

// Member names below are inferred from their uses.
template <uint32_t Bytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocalFlag;
    void* heapData; // Shares storage with the inline elements.
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : current(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    void Remove(unsigned int index, unsigned int count);
    iterator IteratorAt(unsigned int index) {
        if (!size) return iterator(0);
        return iterator(GetData() + index);
    }
    unsigned int IndexOf(iterator it) const
    {
        return static_cast<unsigned int>(it.current - GetData());
    }
    iterator RemoveAt(iterator position)
    {
        unsigned int index = IndexOf(position);
        Remove(index, 1);
        return IteratorAt(index);
    }
    template <class Functor>
    void ConditionalRemove(const Functor& predicate, bool fast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end() && result == BSContainer::Continue) {
            bool erase;
            result = predicate(*it, erase);
            if (erase) {
                if (fast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
    iterator RemoveFast(iterator);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class InventoryUserUIInterfaceEntry {
public:
    void RemoveStackID(unsigned int);
    unsigned int hInvHandle;  // InventoryInterface::Handle
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

// Layout and names from PC_PDB_2019 (BSTEventSource<...>, 0x58 bytes).
struct InvInterfaceStateChangeEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource {
protected:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
protected:
    unsigned int hInventoryRef;  // BSPointerHandle<TESObjectREFR>
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;
};

class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
public:
    bool RemoveEntry(const BGSInventoryItem& arItem, unsigned int aStackID);
};

// Name is ours: the original is an anonymous lambda in BarterMenu.cpp.
struct RemoveMatchingStack {
    const BGSInventoryItem& item;
    const unsigned int& stackID;
    bool& removed;

    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry& entry, bool& erase) const
    {
        erase = false;
        if (DAT_1458d4980->RequestInventoryItem(entry.hInvHandle) == &item) {
            entry.RemoveStackID(stackID);
            removed = true;
            erase = entry.usStackIndexA.size == 0;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140af9a80
bool BarterMenuTentativeInventoryUIInterface::RemoveEntry(const BGSInventoryItem& arItem, unsigned int aStackID)
{
    bool removed = false;
    RemoveMatchingStack predicate = { arItem, aStackID, removed };
    StackedEntriesA.ConditionalRemove(predicate, false);
    return removed;
}
}   // namespace f4m_140af9a80

// @f4 0x140af9b60
// BarterMenu::BarterMenu   bartermenu.cpp:252
namespace f4m_140af9b70 {
// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QBarterMenu();
}


namespace Scaleform {
// A counted pointer of Scaleform.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* pObject;
};
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie scales to the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ScaleModeType {
        SM_NoScale = 0,
        SM_ShowAll = 1,
    };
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

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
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

class UIMessage;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    uint8_t pad48[0x10];
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[0x14];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and bases)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>,
    public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenuBase(const char* apMenuName);
    uint8_t padF0[0x340];
};


// A counter the container menu raises when it opens.  src: reasoned
struct ContainerMenuCounters {
    uint8_t pad000[0x1b0];
    unsigned int uiContainerMenusOpened;         // +1B0
};
extern ContainerMenuCounters* ImageSpaceManager_pInstance;
// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The empty entry that ends every hash map's chains.  src: PC_PDB_2019 (deadbeef); use src: modding community
// (CommonLibF4: the sentinel)
extern void* DAT_14377c8b8;

class ItemBarterData;
// A hash map of the bartered items.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct BarteredItemsHashMap {
    struct Entry;
    BarteredItemsHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_14377c8b8), entries(0) {}

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

// The handle of a game object.  src: PC_PDB_2019 (class name BSPointerHandle)
struct ObjectHandle {
    ObjectHandle() : handle(0) {}
    uint32_t handle;
};

// The menus' view of an inventory.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryUserUIInterface();
    uint8_t pad00[0x80];
};
// The view of an inventory with the items being traded.  src: PC_PDB_2019 (class name)
class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
};

// The barter menu.  src: PC_PDB_2019 (class name and field names)
class BarterMenu : public ContainerMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    BarterMenu(const UIMessage& arMessage);
    virtual ~BarterMenu();

    BarteredItemsHashMap BarteredItems;                              // +430
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferInfo_mc;       // +460
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferBackground_mc; // +468
    ObjectHandle hVendorChestRef;                                    // +470
    ObjectHandle hVendorActor;                                       // +474
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;      // +478
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;   // +4F8
    bool ConfirmingTrade;                                            // +578
};

// Builds the barter menu: the caps transfer panel and its shaded background, both kept with the menu's shaded
// objects, and counts the opening.
// src: PC_PDB_2019 0x140af9b70
BarterMenu::BarterMenu(const UIMessage&)
    : ContainerMenuBase(InterfaceStrings::QBarterMenu().QString()), ConfirmingTrade(false)
{
    BSGFxShaderFXTarget& menu = *filterHolder;
    BSGFxObject::make_unique_ptr(pCapsTransferBackground_mc, menu, "Menu_mc.CapsTransferInfo_mc.Background_mc");
    pCapsTransferBackground_mc->EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    shaderFXObjects.push_back(pCapsTransferBackground_mc.get());
    BSGFxObject::make_unique_ptr(pCapsTransferInfo_mc, menu, "Menu_mc.CapsTransferInfo_mc");
    pCapsTransferInfo_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(pCapsTransferInfo_mc.get());
    ++ImageSpaceManager_pInstance->uiContainerMenusOpened;
}
}   // namespace f4m_140af9b70

// @f4 0x140af9d40
// BarterMenu::~BarterMenu   bartermenu.cpp:265
namespace f4m_140af9d50 {
class SWFToCodeFunctionHandler {
    unsigned int refs;
public:
    virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
    bool inputEnabled;
public:
    virtual ~BSInputEventUser();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
    char menuState[0x50];
};
class GameMenuBase : public IMenu {
    char gameMenuState[0x70];
};
struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>,
                          public BSTEventSink<MenuOpenCloseEvent> {
    char containerMenuState[0x340];
public:
    virtual ~ContainerMenuBase();
};

extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern void BSTArray_Clear(void* self, bool abFreeMemory);
struct StackedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    ~StackedEntryArray() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};
template<class Event> struct BSTEventSource {
    char eventState[0x58];
    ~BSTEventSource();
};
struct InventoryUserUIInterface : BSTEventSource<InvInterfaceStateChangeEvent> {
    unsigned hInventoryRef;
    StackedEntryArray StackedEntriesA;
    bool bEntriesInvalid;
};
struct BarterMenuTentativeInventoryUIInterface : InventoryUserUIInterface {};

struct BarterTableBase;
extern void BSTScatterTableBase_dtor(BarterTableBase*);
struct BarterTableBase {
    char tableState[0x28];
    ~BarterTableBase() { BSTScatterTableBase_dtor(this); }
};
struct BarterTable {
    void* mapState;
    BarterTableBase table;
};
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};
class BarterMenu : public ContainerMenuBase {
    BarterTable BarteredItems;
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferInfo_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferBackground_mc;
    unsigned hVendorChestRef, hVendorActor;
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv, ContainerTentativeInv;
    bool ConfirmingTrade;
public:
    virtual ~BarterMenu();
};
class ImageSpaceManager {
public:
    char effectState[0x1b0];
    unsigned ForceNoBokehDepthOfField;
};
class TESDataHandler;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern TESDataHandler* DAT_1458cf080;
extern void BarterMenu_ClearTradingData(BarterMenu* self);
extern void TESDataHandler_ClearBarterContainer(TESDataHandler* self);

// src: PC_PDB_2019 0x140af9d50
BarterMenu::~BarterMenu() {
    --ImageSpaceManager_pInstance->ForceNoBokehDepthOfField;
    BarterMenu_ClearTradingData(this);
    TESDataHandler_ClearBarterContainer(DAT_1458cf080);
}
}   // namespace f4m_140af9d50

// @f4 0x140af9e60
// BarterMenu::OpenBarterMenu   bartermenu.cpp:932
namespace f4m_140af9e70 {
enum UI_MESSAGE_TYPE {
    kShow = 1
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menu);
};

class UIMessageQueue {
public:
    bool HasMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type) const;

    template <class Message>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<Message>& message);
};

namespace InterfaceStrings {
const BSFixedString& QBarterMenu();
}

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned etMemContextS;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* storage, bool aligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    unsigned previous;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();

    void StopCurrentDialogue(bool force)
    {
        virtualFunctions->stopCurrentDialogue(this, force);
    }

private:
    struct VirtualFunctions {
        void (*precedingVirtuals[97])();
        void (*stopCurrentDialogue)(Actor*, bool);
    };

    const VirtualFunctions* virtualFunctions;
};

class UIMessage {
public:
    virtual ~UIMessage();

    static void operator delete(void* storage)
    {
        MemoryManager::GetSingleton().Deallocate(storage, false);
    }

protected:
    UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {};

class OpenBarterMenuMessage : public IUIMessageData {
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    explicit OpenBarterMenuMessage(Actor& vendor) : vendorHandle(vendor.GetActorHandle()) {}

private:
    BSPointerHandle<Actor> vendorHandle;
};

class BarterMenu {
public:
    static void OpenBarterMenu(Actor& vendor);
};

// src: PC_PDB_2019 0x140af9e70
void BarterMenu::OpenBarterMenu(Actor& vendor)
{
    UIMessageQueue* queue = DAT_1458d0ac8;
    if (queue->HasMessage(InterfaceStrings::QBarterMenu(), kShow))
        return;

    UI* ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QBarterMenu()))
        return;

    const unsigned interfaceContext = 0x42;
    AutoMemContext context(interfaceContext);
    vendor.StopCurrentDialogue(false);
    std::unique_ptr<OpenBarterMenuMessage> message(new OpenBarterMenuMessage(vendor));
    queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QBarterMenu(), kShow, message);
}
}   // namespace f4m_140af9e70

// @f4 0x140afa970
// BarterMenu::ProcessMessage   bartermenu.cpp:275
#pragma push_macro("SF_INLINE")
namespace f4m_140afa980 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_InventoryUpdate = 7,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A message that carries a string.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* string;              // +18
    BSFixedString fixedString;     // +20
    union {
        unsigned int u;
        bool b;
        float f;
        void* p;
    } data;                        // +28
};

// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};

// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
public:
    BSPointerHandle(const BSPointerHandle& other) { iHandle = other.iHandle; }
};

// A reference-counted object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

// A reference-counted object that handles can point to; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 (bound names)
    const char* GetDisplayFullName();
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSLocation;
class BGSKeyword;

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    NiPointer& operator=(const NiPointer& other)
    {
        if (pObject != other.pObject) {
            if (other.pObject) {
                other.pObject->IncRefCount();
            }
            if (pObject) {
                pObject->DecRefCount();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (pObject) {
                pObject->DecRefCount();
            }
            pObject = other.pObject;
            other.pObject = 0;
        }
        return *this;
    }
    NiPointer(NiPointer&& other) : pObject(other.pObject) { other.pObject = 0; }
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    T* pObject;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class HandleManager;
class Actor;

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound names)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class TESBoundObject;
class TESNPC;
class AIProcess;

// A faction, with its vendor data.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESFaction {
public:
    uint8_t pad00[0xd0];
    TESObjectREFR* merchantContainer;   // +D0  src: modding community (CommonLibF4 vendorData)
};

// A placed actor.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound names)
    TESNPC* GetNPC() const;
    void CalculateCurrentVendorFaction();

    uint8_t pad30[0x2d0];
    AIProcess* currentProcess;   // +300
    uint8_t pad308[0x28];
    TESFaction* vendorFaction;   // +330
};

// src: PC_PDB_2019 (class names and bound names)
class TESNPC {
public:
    const char* GetShortName() const;
};
class AIProcess {
public:
    unsigned short GetAll3DUpdateFlags() const;
    void Update3dModel(Actor* actor, bool resetGraph);
};

// The player and their handle.  src: reasoned
extern Actor* pPlayer_f;
extern BSPointerHandle<TESObjectREFR> hPlayer;
// The empty actor handle.  src: reasoned
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> CreateBarterContainer(TESObjectREFR* vendor);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The game's rules.  src: PC_PDB_2019 (namespace name)
namespace GamePlayFormulas {
    // src: PC_PDB_2019 (bound names)
    void SetBarterRef(BSPointerHandle<Actor> actor);
    void SetBarterSelling(bool selling);
}

// Doors and containers that open and close.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    // How far open a reference is.  src: PC_PDB_2019 (enum name)
    enum OPEN_STATE {
        kOpen = 1,  // src: reasoned
    };
    // src: PC_PDB_2019 (bound names)
    static OPEN_STATE GetOpenState(const TESObjectREFR* ref);
    static void HandleActivate(TESObjectREFR* ref, TESObjectREFR* activator);
};

// src: PC_PDB_2019 (bound names)
template <class T, class Allocator>
class BSTArray;
template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& array, const T& item);
template <class T, class Allocator>
unsigned int SortedInsert(BSTArray<T, Allocator>& array, const T& item);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase base;
};

// The data of an inventory update message.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 InventoryUpdateData)
class InventoryUpdateData : public IUIMessageData {
public:
    BSPointerHandle<TESObjectREFR> inventoryRef;   // +18
    uint32_t pad1C;
    const TESBoundObject* baseObj;                // +20
};

// The data of a message that names a reference.  src: reasoned
class RefHandleUIData : public IUIMessageData {
public:
    BSPointerHandle<Actor> refHandle;   // +18
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    virtual void AdvanceMovie(float timeDelta, uint64_t time);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The menus that show two inventories.  src: PC_PDB_2019 (class name); virtual names src: PC_PDB_2019 (the
// BarterMenu vtable), the unnamed slots are placeholders
class ContainerMenuBase : public IMenu {
public:
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int index, unsigned int count, bool fromContainer);
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual int GetItemValue(int index, bool fromContainer);
    virtual const void* GetInventoryItemByListIndex(bool fromContainer, unsigned int index);
    virtual void PopulateMenuObj();
    virtual void SetMenuSuppressed(bool suppressed);
    virtual void UpdateEncumbranceAndCaps(bool fromContainer, int value);
    virtual void VirtualSlot31();
    virtual void UpdateList(bool fromContainer);
protected:
    // src: PC_PDB_2019 (bound name)
    void SetContainerRef(BSPointerHandle<TESObjectREFR> ref);

    uint8_t pad40[0x3a0];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> playerNewItems;      // +3E0  src: reasoned
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> containerNewItems;   // +3F8  src: reasoned
    uint8_t pad410[0x18];
    BSPointerHandle<TESObjectREFR> containerRef;   // +428  src: reasoned
    uint8_t pad42C;
    bool bMenuSuppressed;                          // +42D  src: reasoned
};

// The trading menu.  src: PC_PDB_2019 (class name and layout)
class BarterMenu : public ContainerMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
private:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetInvestableCaps() const;

    uint8_t pad430[0x40];
    BSPointerHandle<TESObjectREFR> hVendorChestRef;   // +470
    BSPointerHandle<Actor> hVendorActor;               // +474
};

// Handles a message to the trading menu: opening it (the trader, their name, the container the trade uses, the
// lists), closing it (the container is closed again), and inventory updates (new items are marked, or the lists
// are rebuilt).
// src: PC_PDB_2019 0x140afa980
UI_MESSAGE_RESULTS BarterMenu::ProcessMessage(UIMessage& message)
{
    MemoryContextScope context(0x42);
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (message.type) {
    default:
        if (!bMenuSuppressed) {
            result = IMenu::ProcessMessage(message);
        }
        break;
    case kMessage_InventoryUpdate:
        if (message.QData()) {
            InventoryUpdateData* data = static_cast<InventoryUpdateData*>(message.QData());
            unsigned int handle = data->inventoryRef.iHandle;
            if (handle == hPlayer.iHandle || handle == containerRef.iHandle) {
                TESBoundObject* item = const_cast<TESBoundObject*>(data->baseObj);
                if (item) {
                    if (handle == hPlayer.iHandle && !IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(playerNewItems, static_cast<const TESBoundObject*>(item))) {
                        SortedInsert<const TESBoundObject*, BSTArrayHeapAllocator>(playerNewItems, static_cast<const TESBoundObject*>(item));
                    } else if (handle == containerRef.iHandle && !IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(containerNewItems, static_cast<const TESBoundObject*>(item))) {
                        SortedInsert<const TESBoundObject*, BSTArrayHeapAllocator>(containerNewItems, static_cast<const TESBoundObject*>(item));
                    }
                } else {
                    UpdateList(handle == containerRef.iHandle);
                    menuObj.Invoke("InvalidateLists", 0, 0, 0);
                    if (data->inventoryRef.iHandle == hPlayer.iHandle) {
                        AIProcess* process = pPlayer_f->currentProcess;
                        if (process->GetAll3DUpdateFlags()) {
                            pPlayer_f->currentProcess->Update3dModel(pPlayer_f, true);
                        }
                    }
                }
            }
        }
        break;
    case kMessage_Hide: {
        GamePlayFormulas::SetBarterRef(BSUntypedPointerHandle_hNull);
        GamePlayFormulas::SetBarterSelling(false);
        NiPointer<TESObjectREFR> spcontainerRef;
        {
            NiPointer<TESObjectREFR> found;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                static_cast<const BSPointerHandle<TESObjectREFR>&>(containerRef), found);
            spcontainerRef = static_cast<NiPointer<TESObjectREFR>&&>(found);
        }
        if (spcontainerRef.pObject) {
            if (BGSOpenCloseForm::GetOpenState(spcontainerRef.pObject) == BGSOpenCloseForm::kOpen) {
                BGSOpenCloseForm::HandleActivate(spcontainerRef.pObject, pPlayer_f);
            }
        }
        break;
    }
    case kMessage_Show: {
        hVendorActor = static_cast<RefHandleUIData*>(message.QData())->refHandle;
        GamePlayFormulas::SetBarterRef(hVendorActor);
        NiPointer<Actor> spvendorActor;
        {
            NiPointer<Actor> found;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hVendorActor, found);
            spvendorActor = static_cast<NiPointer<Actor>&&>(found);
        }
        const char* name;
        TESNPC* npc;
        if (!spvendorActor.pObject || !(npc = spvendorActor.pObject->GetNPC()) || !(name = npc->GetShortName()) || !*name) {
            name = spvendorActor.pObject->GetDisplayFullName();
        }
        {
            Scaleform::GFx::Value params[2] = { Scaleform::GFx::Value(name), Scaleform::GFx::Value(0u) };
            menuObj.Invoke("SetContainerInfo", 0, params, 2);
            hVendorChestRef.iHandle = hVendorActor.iHandle;
            spvendorActor.pObject->CalculateCurrentVendorFaction();
            if (spvendorActor.pObject->vendorFaction && spvendorActor.pObject->vendorFaction->merchantContainer) {
                hVendorChestRef = spvendorActor.pObject->vendorFaction->merchantContainer->GetHandle();
            }
            BSPointerHandle<TESObjectREFR> hbarterContainer = DAT_1458cf080->CreateBarterContainer(spvendorActor.pObject);
            SetContainerRef(hbarterContainer);
            UpdateList(false);
            UpdateList(true);
            menuObj.Invoke("InvalidateLists", 0, 0, 0);
            Scaleform::GFx::Value containerList(false);
            menuObj.Invoke("SwitchToContainerList", 0, &containerList, 1);
            Scaleform::GFx::Value canInvest(GetInvestableCaps() != 0);
            menuObj.SetMember("canInvest", canInvest);
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_140afa980
#pragma pop_macro("SF_INLINE")

// @f4 0x140afbec0
// BarterMenu::UpdateEncumbranceAndCaps   bartermenu.cpp:1056
namespace f4m_140afbed0 {
class TESForm;
class TESObjectREFR;
class BarterMenu;

extern void Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj) throw();
extern bool Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj) throw();

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *pData;
    int iValue;
    unsigned uiValue;
    bool bValue;
  };
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), Type(0) {}
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
  void ReleaseManagedValue() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, pData);
    pObjectInterface = 0;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = 0;
  }
  Value(int v) : pObjectInterface(0), Type(3) { iValue = v; }
  Value(unsigned v) : pObjectInterface(0), Type(4) { uiValue = v; }
  Value(bool v) : pObjectInterface(0), Type(2) { bValue = v; }
  bool Invoke(const char *name, const Value *args, unsigned __int64 n) {
    return Value_ObjectInterface_Invoke(pObjectInterface, pData, 0, name,
                         const_cast<Value *>(args), n, IsDisplayObject());
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned int GetGoldAmount() const throw();
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};

template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  T *operator->() const { return ptr; }
};

extern PlayerCharacter *pPlayer_f;
extern TESObjectREFR *TESDataHandler_spBarterContainer;

class ContainerMenuBase {
protected:
  char menuBase[0x18];
  Value menuObj;
  char inventory[0x430 - 0x40];
  virtual void UpdateEncumbranceAndCaps(bool abInContainer,
                                        int aCapsDifferential);
};

struct BarterMap {
  void *mapState;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};

class BarterMenu : public ContainerMenuBase {
  BarterMap BarteredItems;
  int GetCapsOwedByPlayer() const;

protected:
  virtual void UpdateEncumbranceAndCaps(bool abInContainer,
                                        int aCapsDifferential);
};

// src: PC_PDB_2019 0x140afbed0
void BarterMenu::UpdateEncumbranceAndCaps(bool abInContainer,
                                          int aCapsDifferential) {
  int capsOwed = GetCapsOwedByPlayer();
  ContainerMenuBase::UpdateEncumbranceAndCaps(abInContainer,
                                              abInContainer ? capsOwed : -capsOwed);
  bool bHasBarteredItems = !BarteredItems.empty();
  NiPointer<TESObjectREFR> spvendorContainer(TESDataHandler_spBarterContainer);
  Value params[4] = {Value(capsOwed), Value(pPlayer_f->GetGoldAmount()),
                     Value(spvendorContainer->GetGoldAmount()),
                     Value(bHasBarteredItems)};
  menuObj.Invoke("UpdateTransferCaps", params, 4);
}
}   // namespace f4m_140afbed0

// @f4 0x140afc440
// BarterMenu::GetInvestableCaps   bartermenu.cpp:1017
namespace f4m_140afc450 {
// src: PC_PDB_2019 0x140afc450 (function name, the locals spvendorContainer, spvendorActor, vendorInstance and maxCaps)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template argument names and the layouts
// of the stand-in types; untouched ranges are gaps named by their offset)

class TBO_InstanceData;

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor and the converting constructor with their parameter ahThat)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    template <class Other>
    BSPointerHandle(const BSPointerHandle<Other, Handle>& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (the Actor and TESObjectREFR instances)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (struct, member, DecRef)
struct BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Release with its parameter apPtr)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the typedefs PolicyType and ObjectType, member, the destructor and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef RefCountPolicy<T> PolicyType;
    typedef T ObjectType;

    ~BSTSmartPointer() { PolicyType::Release(pPtr); }

    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (class, base, the destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 0x14009bae0; src: PDB 1.10.155 (class, base)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    unsigned int GetExtraInvestedGold() const;
};

// src: PC_PDB_2019 0x140411410, 0x1403fa8d0 (GetHandle, GetGoldAmount); src: PDB 1.10.155 (class, the first two bases, the
// destructor, QExtra, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    unsigned int GetGoldAmount() const;
    ExtraDataList& QExtra() { return *spExtraList; }

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xd0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    unsigned char unknown108[0x8];
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor); src: PDB 1.10.155 (class, members)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PC_PDB_2019 0x140560d00 (HandleEntryPoint); src: PDB 1.10.155 (class, enumeration, the enumerator for investing in a vendor)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        INVEST_IN_VENDOR = 0x81
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// src: PDB 1.10.155 (class, the destructor; its members up to the barter menu's are one gap)
class ContainerMenuBase
{
public:
    virtual ~ContainerMenuBase();

    unsigned char unknown008[0x428];
};

// src: PC_PDB_2019 0x140afc450, 0x140afc610 (GetInvestableCaps, GetVendorContainer); src: PDB 1.10.155 (class, base, members)
class BarterMenu : public ContainerMenuBase
{
private:
    unsigned int GetInvestableCaps() const;
    BSPointerHandle<TESObjectREFR> GetVendorContainer() const;

    unsigned char unknown430[0x40];
    BSPointerHandle<TESObjectREFR> hVendorChestRef;  // 470
    BSPointerHandle<Actor> hVendorActor;             // 474
    unsigned char unknown478[0x108];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_f;

// src: PC_PDB_2019 0x140afc450
unsigned int BarterMenu::GetInvestableCaps() const
{
    unsigned int uiInvestable = 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spvendorActor(hVendorActor);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spvendorContainer(GetVendorContainer());
    if (spvendorActor && spvendorContainer)
    {
        float maxCaps = 0.0f;
        BGSObjectInstance vendorInstance(spvendorActor, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::INVEST_IN_VENDOR, pPlayer_f, &vendorInstance, &maxCaps);

        // what the vendor already holds from the player's investments comes off the perk's total
        const float fRemaining = maxCaps - spvendorContainer->QExtra().GetExtraInvestedGold();

        // the player can invest it only with that many caps at hand
        if (fRemaining > 0.0f && pPlayer_f->GetGoldAmount() >= fRemaining)
            uiInvestable = static_cast<unsigned int>(fRemaining);
    }
    return uiInvestable;
}

// src: PC_PDB_2019 0x140afc610 (the local spchest)
// @f4-second-body 0x140afc610
BSPointerHandle<TESObjectREFR> BarterMenu::GetVendorContainer() const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spchest(hVendorChestRef);
    return spchest ? spchest->GetHandle() : BSPointerHandle<TESObjectREFR>(hVendorActor);
}
}   // namespace f4m_140afc450

// @f4 0x140afc690
// BarterMenu::UpdateBarterPropertiesOnList   bartermenu.cpp:1154
namespace f4m_140afc6a0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.boolean = value; }
    Value(int value) : pObjectInterface(nullptr), Type(VT_Int) { mValue.sint = value; }
    Value(unsigned int value) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.uint = value; }

    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.object, name, value, IsDisplayObject());
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.object, name, value, IsDisplayObject());
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.object, result, name, args, count, IsDisplayObject());
    }

    bool IsUndefinedOrNull() const { return (Type & VTC_TypeMask) <= VT_Null; }

private:
    enum ValueType : unsigned int {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* value, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool Invoke(void* object, Value* result, const char* name, const Value* args, uint64_t count,
                    bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool boolean;
        int sint;
        unsigned int uint;
        void* object;
    } mValue;
    uint64_t DataAux;
};
}
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace InventoryInterface {
class Handle {
public:
    bool operator==(const Handle& other) const { return id == other.id; }
    operator unsigned int() const { return id; }

private:
    unsigned int id;
};
}

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* entry = nullptr) : entry(entry) {}
    bool operator==(const BSTArrayConstIterator& other) const { return entry == other.entry; }
    bool operator!=(const BSTArrayConstIterator& other) const { return !(*this == other); }
    const T& operator*() const { return *entry; }

    BSTArrayConstIterator& operator++()
    {
        ++entry;
        return *this;
    }

private:
    const T* entry;
};

class InventoryUserUIInterfaceEntry {
    class StackIndexArray {
    public:
        BSTArrayConstIterator<uint16_t> begin() const
        {
            const uint16_t* first;
            if (items.size == 0)
                first = nullptr;
            else
                first = GetData();
            return BSTArrayConstIterator<uint16_t>(first);
        }

        BSTArrayConstIterator<uint16_t> end() const
        {
            const uint16_t* last;
            if (items.size == 0)
                last = nullptr;
            else
                last = GetData() + items.size;
            return BSTArrayConstIterator<uint16_t>(last);
        }

    private:
        const uint16_t* GetData() const
        {
            return (capacity & 0x80000000u) != 0 ? inlineData : heapData;
        }

        unsigned int capacity;
        union {
            uint16_t inlineData[4];
            const uint16_t* heapData;
        };
        BSTArrayBase items;
    };

public:
    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
};

extern "C" const InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

class InventoryUIEntryStorage {
public:
    unsigned int size() const { return items.size; }

protected:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

class InventoryUserUIInterfaceEntryArray : public InventoryUIEntryStorage {
public:
    const InventoryUserUIInterfaceEntry& operator[](int index) const
    {
        if (updating || index < 0 || static_cast<unsigned int>(index) >= size())
            return InventoryUserUIInterface_INVALID_ENTRY;
        return static_cast<const InventoryUserUIInterfaceEntry*>(allocator.data)[static_cast<unsigned int>(index)];
    }

private:
    bool updating;
};

class InventoryUserUIInterface {
public:
    unsigned char interfaceState[0x60];
    InventoryUserUIInterfaceEntryArray entries;
};

class BarterMenu {
    struct ItemBarterData {
        struct StackQuantityEntry {
            unsigned int stackID;
            int quantity;
            const StackQuantityEntry* next;
        };

        bool GetAt(const unsigned int& stackID, int& quantity) const
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, stackID, 0);
            const StackQuantityEntry* entry = FindEntry(hash, stackID);
            if (entry)
                quantity = entry->quantity;
            return entry != nullptr;
        }

        const StackQuantityEntry* FindEntry(unsigned int hash, const unsigned int& stackID) const
        {
            const StackQuantityEntry* result = nullptr;
            if (table) {
                const StackQuantityEntry* entry = table + (hash & (capacity - 1));
                if (entry && entry->next) {
                    do {
                        if (entry->stackID == stackID) {
                            result = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != terminator);
                }
            }
            return result;
        }

        unsigned char barterState[0xC];
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        const StackQuantityEntry* terminator;
        unsigned char allocatorState[8];
        const StackQuantityEntry* table;
    };

    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle& handle, const ItemBarterData* barterData);

    unsigned char menuState[0x20];
    Scaleform::GFx::Value menuObj;
    unsigned char containerMenuState[0x160];
    InventoryUserUIInterface playerInventory;
    InventoryUserUIInterface containerInventory;
};

// src: PC_PDB_2019 0x140afc6a0
void BarterMenu::UpdateBarterPropertiesOnList(const InventoryInterface::Handle& handle,
                                            const ItemBarterData* barterData)
{
    using Scaleform::GFx::Value;
    Value containerListArray;
    Value playerListArray;
    menuObj.GetMember("containerListArray", &containerListArray);
    menuObj.GetMember("playerListArray", &playerListArray);

    const unsigned int containerSize = containerInventory.entries.size();
    for (unsigned int i = 0; i < containerSize; ++i) {
        const InventoryUserUIInterfaceEntry& entry = containerInventory.entries[i];
        if (entry.hInvHandle == handle) {
            int barterCount = 0;
            Value itemObj;
            for (unsigned int stackID : entry.usStackIndexA) {
                int quantity = 0;
                barterData->GetAt(stackID, quantity);
                if (itemObj.IsUndefinedOrNull()) {
                    Value args[] = {false, static_cast<unsigned int>(entry.hInvHandle), stackID};
                    menuObj.Invoke("GetItemObject", &itemObj, args, 3);
                }
                barterCount += quantity;
            }
            if (!itemObj.IsUndefinedOrNull())
                itemObj.SetMember("barterCount", barterCount);
        }
    }

    const unsigned int playerSize = playerInventory.entries.size();
    for (unsigned int i = 0; i < playerSize; ++i) {
        const InventoryUserUIInterfaceEntry& entry = playerInventory.entries[i];
        if (entry.hInvHandle == handle) {
            int barterCount = 0;
            Value itemObj;
            for (unsigned int stackID : entry.usStackIndexA) {
                int quantity = 0;
                barterData->GetAt(stackID, quantity);
                if (itemObj.IsUndefinedOrNull()) {
                    Value args[] = {true, static_cast<unsigned int>(entry.hInvHandle), stackID};
                    menuObj.Invoke("GetItemObject", &itemObj, args, 3);
                }
                barterCount -= quantity;
            }
            if (!itemObj.IsUndefinedOrNull())
                itemObj.SetMember("barterCount", barterCount);
        }
    }
}
}   // namespace f4m_140afc6a0

// @f4 0x140afe620
// <lambda_b0379038355059498a6c3c9008eeed6b>::operator()   bartermenu.cpp:1083
namespace f4m_140afe630 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& a_crc, unsigned int a_val, unsigned int a_len);
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_ManagedBit = 1 << 6,
        VT_TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        void ObjectAddRef(Value* pval, void* pobj);
        void ObjectRelease(Value* pval, void* pobj);
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        const char* pString;
        void* pData;
    };

    __forceinline Value() : pObjectInterface(0), Type(VT_Undefined) {}

    __forceinline Value(int v) : pObjectInterface(0), Type(VT_Int)
    {
        mValue.IValue = v;
    }

    __forceinline Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt)
    {
        mValue.UIValue = v;
    }

    __forceinline Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        mDataAux = src.mDataAux;
        if (src.IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    __forceinline ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const
    {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const
    {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 mDataAux;
};
}
}

void GFx_Movie_CreateObject(void* pMovieView, Scaleform::GFx::Value* pVal, unsigned int a2, unsigned int a3, unsigned int a4);
unsigned int* TESObjectREFR_GetHandle(void* player, unsigned int* outHandle);  // TESObjectREFR::GetHandle
void BGSInventoryItem_ForEachStack_2(const void* item, const void* wrap);

struct BarterEntryArg {
    unsigned int m_handleId;
    unsigned int m_pad04;
    unsigned int m_flags;
    unsigned int m_pad0c;
    const unsigned short* m_stackIds;
    unsigned int m_stackCount;
};

struct BarterData;

struct BarterMapEntry {
    unsigned int key;
    unsigned int pad04;
    BarterData* value;
    BarterMapEntry* next;
};

class BGSInventoryItem;

class BGSInventoryItem {
public:
    unsigned char pad00[0x08];
    void* stacks;

    template <class Func>
    __forceinline void ForEachStack(const BarterEntryArg* arEntry, const Func& func) const
    {
        unsigned int stackIdx = 0;
        unsigned int count = 0;
        struct LambdaWrap {
            const BarterEntryArg* entry;
            unsigned int* pIdx;
            unsigned int* pCount;
            const Func* pFunc;
        };
        LambdaWrap wrap;
        wrap.entry = arEntry;
        wrap.pIdx = &stackIdx;
        wrap.pCount = &count;
        wrap.pFunc = &func;
        BGSInventoryItem_ForEachStack_2(this, &wrap);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& a_handleId) const;
};

extern BGSInventoryInterface* DAT_1458d4980;
extern void* pPlayer_f;

class BarterMenu {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void PopulateItemObject(unsigned int* a_hash, const BarterEntryArg* a_entry, Scaleform::GFx::Value& a_obj);

    __forceinline BarterMapEntry* GetBucketEntry(unsigned int a_hash) const
    {
        return entries ? &entries[(bucketCapacity - 1) & a_hash] : 0;
    }

    struct FindRes { BarterMapEntry* entry; bool ok; };
    __forceinline void FindEntry(const unsigned int& a_key, unsigned int a_hash, FindRes& out) const
    {
        BarterMapEntry* found = 0;
        if (entries) {
            BarterMapEntry* entry = GetBucketEntry(a_hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        out.entry = found; out.ok = (found != 0);
    }

    unsigned char pad08[0x38];
    void* movieView;
    unsigned char pad48[0x3e0];
    unsigned int unk428;
    unsigned int unk42c;
    unsigned char unk430[0x0c];
    unsigned int bucketCapacity;
    unsigned char unk440[0x08];
    BarterMapEntry* sentinel;
    void* unk450;
    BarterMapEntry* entries;
};

struct lambda_b0379038355059498a6c3c9008eeed6b {
    BarterMenu* menu;
    unsigned int* pIndex;
    Scaleform::GFx::Value* pArray;

    int operator()(const BarterEntryArg* arEntry);
};

struct StackClosure {
    BarterData** ppData;
    int* pQuantity;
};

// src: PC_PDB_2019 0x140afe630
int lambda_b0379038355059498a6c3c9008eeed6b::operator()(const BarterEntryArg* arEntry)
{
    Scaleform::GFx::Value newItemObj;
    GFx_Movie_CreateObject(menu->movieView, &newItemObj, 0, 0, 0);

    BarterMenu::FindRes foundRes;
    BarterData* pbarterData;
    {
        unsigned int hash;
        menu->PopulateItemObject(TESObjectREFR_GetHandle(pPlayer_f, &hash), arEntry, newItemObj);
        pbarterData = 0;
        BarterMenu* m = menu;
        BSCRC32::GenerateCRC(hash, arEntry->m_handleId, 0);
        m->FindEntry(arEntry->m_handleId, hash, foundRes);
    }

    if (foundRes.ok) {
        pbarterData = foundRes.entry->value;
        int barterQuantity = 0;

        {
            StackClosure stackClosure;
            stackClosure.ppData = &pbarterData;
            stackClosure.pQuantity = &barterQuantity;

            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry->m_handleId);
            if (item) {
                item->ForEachStack(arEntry, stackClosure);
            }
        }

        const int iBarterCount = barterQuantity;
        newItemObj.SetMember("count", Scaleform::GFx::Value(0U));
        newItemObj.SetMember("barterCount", Scaleform::GFx::Value(iBarterCount));
    }

    unsigned int idx = (*pIndex)++;
    Scaleform::GFx::Value spliceParams[3] = {
        Scaleform::GFx::Value(idx),
        Scaleform::GFx::Value(0U),
        newItemObj
    };
    pArray->Invoke("splice", 0, spliceParams, 3);

    return 1;
}
}   // namespace f4m_140afe630

// @f4 0x140afe930
// <lambda_e3a3b7fb450c0a4a5cb98936a8852882>::operator()   bartermenu.cpp:1117
namespace f4m_140afe940 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& a_crc, unsigned int a_val, unsigned int a_len);
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_ManagedBit = 1 << 6,
        VT_TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        void ObjectAddRef(Value* pval, void* pobj);
        void ObjectRelease(Value* pval, void* pobj);
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        const char* pString;
        void* pData;
    };

    __forceinline Value() : pObjectInterface(0), Type(VT_Undefined) {}

    __forceinline Value(int v) : pObjectInterface(0), Type(VT_Int)
    {
        mValue.IValue = v;
    }

    __forceinline Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt)
    {
        mValue.UIValue = v;
    }

    __forceinline Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        mDataAux = src.mDataAux;
        if (src.IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    __forceinline ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const
    {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const
    {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 mDataAux;
};
}
}

void GFx_Movie_CreateObject(void* pMovieView, Scaleform::GFx::Value* pVal, unsigned int a2, unsigned int a3, unsigned int a4);

struct BarterEntryArg {
    unsigned int m_handleId;
    unsigned int m_pad04;
    unsigned int m_flags;
    unsigned int m_pad0c;
    const unsigned short* m_stackIds;
    unsigned int m_stackCount;
};

struct BarterData;

struct BarterMapEntry {
    unsigned int key;
    unsigned int pad04;
    BarterData* value;
    BarterMapEntry* next;
};

class BGSInventoryItem;
void BGSInventoryItem_ForEachStack_3(const BGSInventoryItem* item, const void* wrap);

class BGSInventoryItem {
public:
    unsigned char pad00[0x08];
    void* stacks;

    template <class Func>
    __forceinline void ForEachStack(const BarterEntryArg* arEntry, const Func& func) const
    {
        unsigned int stackIdx = 0;
        unsigned int count = 0;
        struct LambdaWrap {
            const BarterEntryArg* entry;
            unsigned int* pIdx;
            unsigned int* pCount;
            const Func* pFunc;
        };
        LambdaWrap wrap;
        wrap.entry = arEntry;
        wrap.pIdx = &stackIdx;
        wrap.pCount = &count;
        wrap.pFunc = &func;
        BGSInventoryItem_ForEachStack_3(this, &wrap);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& a_handleId) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

class BarterMenu {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void PopulateItemObject(unsigned int& a_hash, const BarterEntryArg* a_entry, Scaleform::GFx::Value& a_obj);

    __forceinline BarterMapEntry* GetBucketEntry(unsigned int a_hash) const
    {
        return entries ? &entries[(bucketCapacity - 1) & a_hash] : 0;
    }

    struct FindRes { BarterMapEntry* entry; bool ok; };
    __forceinline void FindEntry(const unsigned int& a_key, unsigned int a_hash, FindRes& out) const
    {
        BarterMapEntry* found = 0;
        if (entries) {
            BarterMapEntry* entry = GetBucketEntry(a_hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        out.entry = found; out.ok = (found != 0);
    }

    unsigned char pad08[0x38];
    void* movieView;
    unsigned char pad48[0x3e0];
    unsigned int unk428;
    unsigned int unk42c;
    unsigned char unk430[0x0c];
    unsigned int bucketCapacity;
    unsigned char unk440[0x08];
    BarterMapEntry* sentinel;
    void* unk450;
    BarterMapEntry* entries;
};

struct BarterListClosure {
    BarterMenu* menu;
    unsigned int* pIndex;
    Scaleform::GFx::Value* pArray;

    bool Call(const BarterEntryArg* arEntry);
};

struct StackClosure {
    BarterData** ppData;
    int* pQuantity;
};

// src: PC_PDB_2019 0x140afe940
int lambda_e3a3b7fb_op_call(BarterListClosure* closure, const BarterEntryArg* arEntry)
{
    Scaleform::GFx::Value newItemObj;
    GFx_Movie_CreateObject(closure->menu->movieView, &newItemObj, 0, 0, 0);

    BarterMenu::FindRes foundRes;
    BarterData* pbarterData;
    {
        unsigned int crc = closure->menu->unk428;
        closure->menu->PopulateItemObject(crc, arEntry, newItemObj);
        pbarterData = 0;
        BarterMenu* menu = closure->menu;
        BSCRC32::GenerateCRC(crc, arEntry->m_handleId, 0);
        menu->FindEntry(arEntry->m_handleId, crc, foundRes);
    }

    if (foundRes.ok) {
        pbarterData = foundRes.entry->value;
        int barterQuantity = 0;

        {
            StackClosure stackClosure;
            stackClosure.ppData = &pbarterData;
            stackClosure.pQuantity = &barterQuantity;

            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry->m_handleId);
            if (item) {
                item->ForEachStack(arEntry, stackClosure);
            }
        }

        int negBarter = -barterQuantity;
        newItemObj.SetMember("count", Scaleform::GFx::Value(0U));
        newItemObj.SetMember("barterCount", Scaleform::GFx::Value(negBarter));
    }

    unsigned int idx = (*closure->pIndex)++;
    Scaleform::GFx::Value spliceParams[3] = {
        Scaleform::GFx::Value(idx),
        Scaleform::GFx::Value(0U),
        newItemObj
    };
    closure->pArray->Invoke("splice", 0, spliceParams, 3);

    return 1;
}
}   // namespace f4m_140afe940
