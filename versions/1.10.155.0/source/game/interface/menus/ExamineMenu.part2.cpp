#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <limits.h>
#include "NiExtraData.h"
#include <stdint.h>
#include <string.h>
#include "BaseFormComponent.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"

// @f4 0x140b176b0
// ExamineMenu::ExamineMenu   examinemenu.cpp:531
namespace f4m_140b176c0 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    Value() : pObjectInterface(0), Type(0) {}

    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
} }

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    void* pMovieRoot;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class WorkbenchMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    enum HighlightMode { HIGHLIGHT_NONE = 0 };
    WorkbenchMenuBase(HighlightMode aeHighlightMode);
    char pad20[0x340 - 0x20];
};

extern char DAT_1438cc980[];             // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;       // uiinitFence

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_FUN_141b10fd0();
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

class TESBoundObject;
class NiAVObject;
class BGSKeyword;
class BGSComponent;

class ExtraDataList
{
public:
    ExtraDataList();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*);
    volatile long iRefCount;
    char pad04[0x24];
};

template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    T* pPtr;
};

class InventoryUserUIInterface
{
public:
    InventoryUserUIInterface();
    char pad[0x80];
};

// InventoryInterface::Handle (its constructor InventoryInterface_Handle_ctor is not in the symbol map)
class Handle_FUN_1401a34b0
{
public:
    Handle_FUN_1401a34b0(const Handle_FUN_1401a34b0& arHandle);
    unsigned int uiID;
};

extern const Handle_FUN_1401a34b0 InventoryInterface_Handle_INVALID_HANDLE;     // invalid inventory handle
extern char DAT_1436cdad4[];                              // deadbeef sentinel

class BGSInventoryItem
{
public:
    BGSInventoryItem(TESBoundObject* apObject, ExtraDataList* apExtra, unsigned int auiCount);
    TESBoundObject* pObject;
    void* pStackData;
};

template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(DAT_1436cdad4), pEntries(0) {}
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;        // 0x0c
    uint32_t uiFree;        // 0x10
    uint32_t uiLastFree;    // 0x14
    void* pSentinel;        // 0x18
    uint64_t pad20;
    void* pEntries;         // 0x28
};

template <class A, class B> struct BSTTuple { A first; B second; };

class BSInputEnableLayer;

class UIMessage;

class ExamineMenu : public WorkbenchMenuBase
{
public:
    class ComponentBuilderFunctor
    {
    public:
        ComponentBuilderFunctor() : uiCount(0) {}
        BSTArray<BGSComponent*> Components;     // 0x00
        void* pOwner;                           // 0x18
        uint32_t uiCount;                       // 0x20
    };

    enum INSPECT_MODE_STATE { INSPECT_MODE_NONE = 0 };

    ExamineMenu(const UIMessage&);
    virtual ~ExamineMenu();

private:
    void SetUpExamineMenu();

    ComponentBuilderFunctor ComponentFunctor;                       // 0x340
    INSPECT_MODE_STATE eInspectModeState;                           // 0x368
    unsigned int InventorySource;                                   // 0x36c
    InventoryUserUIInterface InvInterface;                          // 0x370
    Handle_FUN_1401a34b0 hModItem;                                  // 0x3f0
    unsigned int ModStack;                                          // 0x3f4
    BSTHashMap<unsigned int, unsigned int> ScrappableItemsMap;      // 0x3f8
    BSTArray<BSTTuple<TESBoundObject*, unsigned int> > ScrappingArrayA;   // 0x428
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;      // 0x440
    BSTSmartPointer<ExtraDataList> spExtraDataList;                 // 0x458
    unsigned int uiSlotObjectIndex;                                 // 0x460
    Scaleform::GFx::Value ButtonAnimBase;                           // 0x468
    Scaleform::GFx::Value ItemList;                                 // 0x488
    Scaleform::GFx::Value ItemNameTextField;                        // 0x4a8
    Scaleform::GFx::Value ItemInfoList;                             // 0x4c8
    Scaleform::GFx::Value ModChoiceList;                            // 0x4e8
    Scaleform::GFx::Value ModSlotList;                              // 0x508
    Scaleform::GFx::Value CurrentModsList;                          // 0x528
    BGSInventoryItem ModdedInventoryItem;                           // 0x548
    bool bQueueItemHighlight;                                       // 0x558
    float ZoomDistance;                                             // 0x55c
    float LastFrameDelta;                                           // 0x560
    float MenuCursorLeftPct;
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
    BSTArray<BGSComponent*> QueuedSoundArray;                       // 0x578
    void* hattachPointSource3D;                                     // 0x590
    const void* pNullMod;                                           // 0x598
    Scaleform::GFx::Value RequirementsList;                         // 0x5a0
    Scaleform::GFx::Value ItemSelectList;                           // 0x5c0
    const BGSKeyword* pKeyword;                                     // 0x5e0
    bool bQueueChangeCameraPosition;                                // 0x5e8
    bool bReturnToInspect;
    bool bHighlightStoredItem;
    bool bTextEntry;
    bool bVirtualKeyboardPendingEvt;
    bool InspectMode;
    bool InspectingSingleItem;
    bool InspectingFeaturedItem;
    bool ShowFeaturedItemMessage;                                   // 0x5f0
    char renameItemTo[260];                                         // 0x5f1
    char renameItemCancelState[260];                                // 0x6f5
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;               // 0x800
};

// src: PC_PDB_2019 0x140b176c0
ExamineMenu::ExamineMenu(const UIMessage&)
    : WorkbenchMenuBase(HIGHLIGHT_NONE),
      eInspectModeState(INSPECT_MODE_NONE),
      InventorySource(0),
      hModItem(InventoryInterface_Handle_INVALID_HANDLE),
      ModStack(0),
      spExtraDataList(new ExtraDataList),
      uiSlotObjectIndex(0),
      ModdedInventoryItem(0, spExtraDataList.pPtr, 1),
      bQueueItemHighlight(false),
      ZoomDistance(0.0f),
      LastFrameDelta(0.0f),
      hattachPointSource3D(0),
      pNullMod(0),
      bQueueChangeCameraPosition(false),
      bReturnToInspect(false),
      bHighlightStoredItem(false),
      bTextEntry(false),
      bVirtualKeyboardPendingEvt(false),
      InspectMode(false),
      InspectingSingleItem(false),
      InspectingFeaturedItem(false),
      ShowFeaturedItemMessage(true)
{
    SetUpExamineMenu();
}
}   // namespace f4m_140b176c0

// @f4 0x140b178d0
// ExamineMenu::ExamineMenu   examinemenu.cpp:504
namespace f4m_140b178e0 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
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
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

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
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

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
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The handle of a game object, without its type.  src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// A counted pointer of the engine's scene objects.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object) {}
    T* object;
};
class NiNode;

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    // src: PC_PDB_2019 (bound name)
    const BSTSmartPointer& operator=(T* object);
    T* ptr;
};

// The extra data of a form or reference.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    ExtraDataList();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    long refCount;           // +00  src: reasoned (the count the smart pointer raises)
    uint8_t pad04[0x24];
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};

// The 3D models of a menu's items.  src: PC_PDB_2019 (class name); alignment src: reasoned (its offset +110)
class __declspec(align(16)) Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    Inventory3DManager();
    uint8_t pad000[0x140];
};
class TESContainer;
// A list of the items in a container.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryList(const TESContainer* container, BSPointerHandle<TESObjectREFR> owner);
    uint8_t pad00[0x80];
};
class TESForm;

// The controller rumble.  src: PC_PDB_2019 (namespace name)
namespace Rumble {
    // Pauses the rumble while it lives.  src: PC_PDB_2019 (class name)
    class AutoRumblePause {
    public:
        // src: PC_PDB_2019 (bound name)
        AutoRumblePause();
        uint8_t pad00;
    };
}

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_Gameplay = 1,
        kContext_Console = 2,
        kContext_Menu = 3,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}
// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QInspectMode();
}
// The messages to the HUD.  src: PC_PDB_2019 (namespace name)
namespace SendHUDMessage {
    // src: PC_PDB_2019 (bound name)
    void ClearMessages();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// The VATS screen effect.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void Disable(bool immediate);
};
// Whether the VATS screen effect is on.  src: reasoned
extern bool VatsEffectControl_bEffectEnabled;
// Flags the crafting menus clear when one opens.  src: reasoned
extern bool DAT_145a690d0;
extern bool TextureManagerDoDetachedDegrades;

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // What the menu highlights.  src: PC_PDB_2019 (enum name)
    enum HighlightMode {
    };
    // One mod choice.  src: PC_PDB_2019 (class name)
    class ModChoiceData;

    // src: PC_PDB_2019 (bound name)
    WorkbenchMenuBase(HighlightMode aeHighlightMode);
    virtual ~WorkbenchMenuBase();

    NiPointer<TESObjectREFR> spSharedContainerRef;                                // +E0
    NiPointer<TESObjectREFR> spWorkbenchContainerRef;                             // +E8
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // +F0
    Inventory3DManager _3DModelManager;                                           // +110
    BGSInventoryList OptimizedAutoBuildInv;                                       // +250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;                // +2D0
    unsigned int uiModChoiceIndex;                                                // +2E8
    unsigned int uiLastModChoiceIndex;                                            // +2EC
    bool bRepairing;                                                              // +2F0
    bool bQueueHide;                                                              // +2F1
    bool bHiding;                                                                 // +2F2
    bool VATSWasEnabled;                                                          // +2F3
    NiPointer<TESObjectREFR> spWorkbenchRef;                                      // +2F8
    BSTSmartPointer<ExtraDataList> spRecipeExtraDataList;                         // +300
    NiPointer<NiNode> spdbItem3DGeometry;                                         // +308
    BSTArray<TESForm*, BSTArrayHeapAllocator> QueuedCraftingComponentsA;          // +310
    uint64_t uiSoundTimer;                                                        // +328
    HighlightMode eHighlightMode;                                                 // +330
    Rumble::AutoRumblePause AutoRumblePause;                                      // +334
    bool bInitialized;                                                            // +335
    bool bSoundsQueued;                                                           // +336
};


class TESBoundObject;
class NiAVObject;
class BGSKeyword;
class BGSComponent;

// One item of an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryItem(TESBoundObject* object, ExtraDataList* extraData, unsigned int count);
    uint8_t pad00[0x10];
};

// The menus' view of an inventory.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryUserUIInterface();
    uint8_t pad00[0x80];
};

// The menus' inventory handles.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    class Handle;
}
// InventoryInterface::Handle::Handle  // src: PC_PDB_2019 0x1401a34b0
void InventoryInterface_Handle_ctor(InventoryInterface::Handle* handle, const unsigned int& id);
namespace InventoryInterface {
    // A handle to one item of an inventory.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Handle {
    public:
        explicit Handle(const unsigned int& id) { InventoryInterface_Handle_ctor(this, id); }
        unsigned int id;
    };
}
// The empty item handle.  src: reasoned
extern const unsigned int InventoryInterface_Handle_INVALID_HANDLE;

// The empty entry that ends every hash map's chains.  src: PC_PDB_2019 (deadbeef); use src: modding community
// (CommonLibF4: the sentinel)
extern void* DAT_1436cdad4;
// A hash map of numbers.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct ScrappableItemsHashMap {
    struct Entry;
    ScrappableItemsHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_1436cdad4), entries(0) {}

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

// A counted pointer that counts the object at +0.  src: PC_PDB_2019 (class name BSTSmartPointer)
class ExtraDataListPointer {
public:
    explicit ExtraDataListPointer(ExtraDataList* object) : ptr(object)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ExtraDataList* ptr;
};

// A loaded model.  src: PC_PDB_2019 (class name BSResource::RHandleType); layout src: reasoned
class ModelHandle {
public:
    ModelHandle() : entry(0) {}
    void* entry;
};
// A mod.  src: PC_PDB_2019 (namespace names)
namespace BGSMod {
    namespace Attachment {
        class Mod;
    }
}
class BSInputEnableLayer;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode);
    virtual ~ExamineMenu();

private:
    // src: PC_PDB_2019 (bound name)
    void SetUpExamineMenu();

public:
    // Gathers the components of the items.  src: PC_PDB_2019 (class name); layout src: reasoned
    class ComponentBuilderFunctor {
    public:
        ComponentBuilderFunctor() : count(0) {}
        BSTArray<BGSComponent*, BSTArrayHeapAllocator> components;   // +00
        uint64_t pad18;
        unsigned int count;                                           // +20
    };
    // Where the inspect mode is.  src: PC_PDB_2019 (enum name)
    enum INSPECT_MODE_STATE {
        kInspect_Off = 0,
    };

    ComponentBuilderFunctor ComponentFunctor;                       // +340
    INSPECT_MODE_STATE eInspectModeState;                           // +368
    unsigned int InventorySource;                                   // +36C
    InventoryUserUIInterface InvInterface;                          // +370
    InventoryInterface::Handle hModItem;                            // +3F0
    unsigned int ModStack;                                          // +3F4
    ScrappableItemsHashMap ScrappableItemsMap;                      // +3F8
    BSTArray<void*, BSTArrayHeapAllocator> ScrappingArrayA;         // +428
    BSTArray<void*, BSTArrayHeapAllocator> SlotObjects;             // +440
    ExtraDataListPointer spExtraDataList;                           // +458
    unsigned int uiSlotObjectIndex;                                 // +460
    Scaleform::GFx::Value ButtonAnimBase;                           // +468
    Scaleform::GFx::Value ItemList;                                 // +488
    Scaleform::GFx::Value ItemNameTextField;                        // +4A8
    Scaleform::GFx::Value ItemInfoList;                             // +4C8
    Scaleform::GFx::Value ModChoiceList;                            // +4E8
    Scaleform::GFx::Value ModSlotList;                              // +508
    Scaleform::GFx::Value CurrentModsList;                          // +528
    BGSInventoryItem ModdedInventoryItem;                           // +548
    bool bQueueItemHighlight;                                       // +558
    float ZoomDistance;                                             // +55C
    float LastFrameDelta;                                           // +560
    float MenuCursorLeftPct;                                        // +564
    float MenuCursorRightPct;                                       // +568
    float MenuCursorTopPct;                                         // +56C
    float MenuCursorBottomPct;                                      // +570
    BSTArray<BGSComponent*, BSTArrayHeapAllocator> QueuedSoundArray;  // +578
    ModelHandle hattachPointSource3D;                               // +590
    const BGSMod::Attachment::Mod* pNullMod;                        // +598
    Scaleform::GFx::Value RequirementsList;                         // +5A0
    Scaleform::GFx::Value ItemSelectList;                           // +5C0
    const BGSKeyword* pKeyword;                                     // +5E0
    bool bQueueChangeCameraPosition;                                // +5E8
    bool bReturnToInspect;                                          // +5E9
    bool bHighlightStoredItem;                                      // +5EA
    bool bTextEntry;                                                // +5EB
    bool bVirtualKeyboardPendingEvt;                                // +5EC
    bool InspectMode;                                               // +5ED
    bool InspectingSingleItem;                                      // +5EE
    bool InspectingFeaturedItem;                                    // +5EF
    bool ShowFeaturedItemMessage;                                   // +5F0
    char renameItemTo[260];                                         // +5F1
    char renameItemCancelState[260];                                // +6F5
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;               // +800
};

// Builds the examine menu on the crafting menu base: its lists, item, values and flags, then sets it up.
// src: PC_PDB_2019 0x140b178e0
ExamineMenu::ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode)
    : WorkbenchMenuBase(aeHighlightMode), eInspectModeState(kInspect_Off), InventorySource(0), hModItem(InventoryInterface_Handle_INVALID_HANDLE),
      ModStack(0), spExtraDataList(new ExtraDataList()), uiSlotObjectIndex(0),
      ModdedInventoryItem(0, spExtraDataList.ptr, 1), bQueueItemHighlight(false), ZoomDistance(0.0f),
      LastFrameDelta(0.0f), pNullMod(0), bQueueChangeCameraPosition(false), bReturnToInspect(false),
      bHighlightStoredItem(false), bTextEntry(false), bVirtualKeyboardPendingEvt(false), InspectMode(false),
      InspectingSingleItem(false), InspectingFeaturedItem(false), ShowFeaturedItemMessage(true)
{
    SetUpExamineMenu();
}
}   // namespace f4m_140b178e0

// @f4 0x140b17af0
// ExamineMenu::~ExamineMenu   examinemenu.cpp:584
namespace f4m_140b17b00 {
class BSFixedString;
class UI {
public:
  bool GetMenuOpen(const BSFixedString &);
};
class BSFixedString;
class MenuCursor;
class BGSInventoryInterface;
class ControlMap;
class PipboyManager;
class PlayerCharacter;
class BSInputDeviceManager;
class BSKeyboardDevice;
struct BSKeyboardDeviceVirtuals {
  void *slots0[8];
  void (*Unk08)(BSKeyboardDevice *, bool);
};
class BSKeyboardDevice {
public:
  BSKeyboardDeviceVirtuals *pVirtuals;
  void Unk08(bool abValue) { pVirtuals->Unk08(this, abValue); }
};
class BSInputEnableLayer;
extern UI *DAT_1458d0898;
extern MenuCursor *DAT_145a67210;
extern BGSInventoryInterface *DAT_1458d4980;
struct InputState {
  char controls[0x251];
  bool active;
};
extern InputState *DAT_1459da218;
extern BSInputDeviceManager *DAT_145a5f668;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern bool Main_bGameSystemsShouldUpdate;
extern PipboyManager *DAT_1459d9dd0;
extern PlayerCharacter *pPlayer;
extern ControlMap *DAT_1459da210;
extern BSFixedString const &InterfaceStrings_QPipboyMenu();
class InventoryUserUIInterface;
extern void InventoryUserUIInterface_QueueListUpdate(InventoryUserUIInterface *);
extern void MenuCursor_SetCursorConstraints(MenuCursor *, float, float, float, float);
extern void BGSInventoryInterface_SetPlayerHasTakenStack(BGSInventoryInterface *, const unsigned &, unsigned);
extern BSKeyboardDevice *BSInputDeviceManager_QGamepad(BSInputDeviceManager *);
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(void *, void *, bool);
extern void PipboyManager_RaisePipboy(PipboyManager *);
extern void PlayerCharacter_UpdatePipboyRadNeedle(PlayerCharacter *);
extern void ExamineConfirmMenu_SetConfirmCallback(void *);
extern void ControlMap_SetTextEntryMode(ControlMap *, bool);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);
extern void BSResource_EntryQueue_Push(void *, void *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void ExtraDataList_dtor(void *);
extern void BSTScatterTableBase_dtor(void *);
extern void InventoryInterface_Handle_dtor(void *);
extern void BSTArray_Clear(void *, bool);
extern void BSTEventSource_dtor(void *);

inline void FreeMemory(void *memory) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(DAT_1438cc980, memory, false);
}
struct InputLayerPointer {
  BSInputEnableLayer *ptr;
  void clear() {
    BSInputEnableLayer *old = ptr;
    if (old) {
      ptr = 0;
      if (!BSInputEnableLayer_DecRef(old))
        FreeMemory(old);
    }
  }
  ~InputLayerPointer() {
    BSInputEnableLayer *old = ptr;
    if (old && !BSInputEnableLayer_DecRef(old))
      FreeMemory(old);
  }
};
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *object;
  unsigned __int64 DataAux;
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
template <class T> struct MenuArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~MenuArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct InventoryEntries {
  BSTArrayHeapAllocator storage;
  BSTArrayBase elements;
  ~InventoryEntries() {
    BSTArray_Clear(this, true);
    BSTArrayBase_dtor(&elements);
    BSTArrayHeapAllocator_dtor(&storage);
  }
};
struct ChangeEvents {
  char state[0x60];
  ~ChangeEvents() { BSTEventSource_dtor(this); }
};
class InventoryUserUIInterface {
  ChangeEvents events;
  InventoryEntries entries;
  unsigned char state[8];
};
struct ModItemHandle {
  unsigned id;
  ~ModItemHandle() { InventoryInterface_Handle_dtor(this); }
};
struct ScrapMap {
  char policy[8], table[40];
  ~ScrapMap() { BSTScatterTableBase_dtor(table); }
};
class BGSInventoryItem {
  char state[16];

public:
  ~BGSInventoryItem();
};
struct ExtraDataList {
  long refCount;
};
struct ExtraListPtr {
  ExtraDataList *ptr;
  ~ExtraListPtr() {
    ExtraDataList *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount)) {
      ExtraDataList_dtor(old);
      FreeMemory(old);
    }
  }
};
struct ModelEntry;
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
class SWFToCodeFunctionHandler {
public:
  virtual ~SWFToCodeFunctionHandler();
  void *movie;
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
};
class WorkbenchMenuBase : public SWFToCodeFunctionHandler,
                          public BSInputEventUser {
public:
  char menuState[0x120 - 0x18];
  unsigned char menuFlags;
  char workbenchState[0x340 - 0x121];
  virtual ~WorkbenchMenuBase();
};
class ExamineMenu : public WorkbenchMenuBase {
public:
  MenuArray<void *> componentItems;
  char componentState[0x370 - 0x358];
  InventoryUserUIInterface InvInterface;
  ModItemHandle hModItem;
  unsigned ModStack;
  ScrapMap ScrappableItemsMap;
  MenuArray<void *> ScrappingArrayA, SlotObjects;
  ExtraListPtr spExtraDataList;
  unsigned uiSlotObjectIndex;
  Scaleform::GFx::Value ButtonAnimBase, ItemList, ItemNameTextField,
      ItemInfoList, ModChoiceList, ModSlotList, CurrentModsList;
  BGSInventoryItem ModdedInventoryItem;
  bool bQueueItemHighlight;
  float ZoomDistance, LastFrameDelta, MenuCursorLeftPct, MenuCursorRightPct,
      MenuCursorTopPct, MenuCursorBottomPct;
  MenuArray<void *> QueuedSoundArray;
  ModelHandle hattachPointSource3D;
  void *pNullMod;
  Scaleform::GFx::Value RequirementsList, ItemSelectList;
  void *pKeyword;
  bool bQueueChangeCameraPosition, bReturnToInspect, bHighlightStoredItem,
      bTextEntry, bVirtualKeyboardPendingEvt, InspectMode, InspectingSingleItem,
      InspectingFeaturedItem, ShowFeaturedItemMessage;
  char renameItemTo[260], renameItemCancelState[260];
  InputLayerPointer spInputLayer;
  virtual ~ExamineMenu();
};
// src: PC_PDB_2019 0x140b17b00
ExamineMenu::~ExamineMenu() {
  UI *ui = DAT_1458d0898;
  if (ui->GetMenuOpen(InterfaceStrings_QPipboyMenu()))
    InventoryUserUIInterface_QueueListUpdate(&InvInterface);
  menuFlags &= ~0x20;
  MenuCursor_SetCursorConstraints(DAT_145a67210, MenuCursorLeftPct, MenuCursorRightPct,
                MenuCursorTopPct, MenuCursorBottomPct);
  if (InspectingFeaturedItem)
    BGSInventoryInterface_SetPlayerHasTakenStack(DAT_1458d4980, hModItem.id, ModStack);
  DAT_1459da218->active = false;
  BSInputDeviceManager_QGamepad(DAT_145a5f668)->Unk08(true);
  spInputLayer.clear();
  ZoomDistance = 0.0f;
  if (Main_bGameSystemsShouldUpdate && DAT_1459d9dd0)
    PipboyManager_RaisePipboy(DAT_1459d9dd0);
  PlayerCharacter_UpdatePipboyRadNeedle(pPlayer);
  ExamineConfirmMenu_SetConfirmCallback(0);
  if (bTextEntry)
    ControlMap_SetTextEntryMode(DAT_1459da210, false);
}
}   // namespace f4m_140b17b00

// @f4 0x140b17fd0
// ExamineMenu::AdvanceMovie   examinemenu.cpp:3688
namespace f4m_140b17fe0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QExamineConfirmMenu();
}

// The menu system.  src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetMenuOpen(const BSFixedString& menu);
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;
// The menu system.  src: reasoned
inline UI* GetUI() { return DAT_1458d0898; }

// How an actor sits or sleeps.  src: PC_PDB_2019 (enum name)
enum SIT_SLEEP_STATE {
    kSitSleep_IsSitting = 3,   // src: reasoned
};

// An actor's movement and stance state.  src: PC_PDB_2019 (class name and the virtual order up to slot 36)
class ActorState {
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
    // src: PC_PDB_2019 (vtable entry name)
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

// The parts of an actor before its state.  src: reasoned (the actor state at +128)
class ActorHead {
public:
    virtual ~ActorHead();
    uint8_t pad08[0x120];
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor : public ActorHead, public ActorState {
};
// The player.  src: reasoned
extern Actor* pPlayer;

// The confirmation box of the examine menu.  src: PC_PDB_2019 (class name)
class ExamineConfirmMenu {
public:
    // What runs when the box is confirmed.  src: PC_PDB_2019 (class name); virtual order src: reasoned
    class ICallback {
    public:
        virtual ~ICallback();
        virtual void Run();
    };
    // src: PC_PDB_2019 (bound names)
    static bool QLastResult();
    static void SetConfirmCallback(ICallback* callback);
};
// The waiting callback and whether the box was just opened.  src: reasoned
extern ExamineConfirmMenu::ICallback* ExamineConfirmMenu_pConfirmCallback;
extern bool ExamineConfirmMenu_ConfirmDebounce;
// The menus' cursor state.  src: reasoned
extern int ImageSpaceEffectTemporalAA_MaskS;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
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

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the filter holder at +88)
class GameMenuBase : public IMenu {
public:
    uint8_t pad40[0x48];
    BSGFxShaderFXTarget* filterHolder;   // +88
    uint8_t pad90[0x50];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public GameMenuBase {
public:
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
    virtual void VirtualSlot51();
    // src: PC_PDB_2019 (vtable entry name)
    virtual bool GetCurrent3DLoaded();
    virtual void VirtualSlot53();
    // src: PC_PDB_2019 (vtable entry name)
    virtual const char* GetMenuName();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void UpdateModSlotList();
    virtual void VirtualSlot63();
    // src: PC_PDB_2019 (bound name)
    void ShutdownMenu();

    uint8_t padE0[0x211];
    bool unknown2F1;                             // +2F1
    bool unknown2F2;                             // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // The examine menu's movie root.  src: PC_PDB_2019 (class name)
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        void OnAdvanceMovie();
    };

    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    uint8_t pad340[0x218];
    bool bQueueItemHighlight;                    // +558
    uint8_t pad559[7];
    float LastFrameDelta;                        // +560
    uint8_t pad564[0x88];
    bool bVirtualKeyboardPendingEvt;             // +5EC
};

// Advances the examine menu: ends text editing when the keyboard is pending, advances the movie, runs the queued
// actions once the item's 3D is loaded, closes the menu when the player sits down, and runs the confirmation box's
// callback once the box has closed.
// src: PC_PDB_2019 0x140b17fe0
void ExamineMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (bVirtualKeyboardPendingEvt) {
        menuObj.Invoke("AbortTextEditing");
        bVirtualKeyboardPendingEvt = false;
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    if (filterHolder) {
        static_cast<FXExamineMenu*>(filterHolder)->OnAdvanceMovie();
    }
    if (bQueueItemHighlight && GetCurrent3DLoaded()) {
        UpdateModSlotList();
        menuObj.Invoke("ExecuteQueuedActions");
    }
    if (unknown2F1 && pPlayer->DoGetSitSleepState() == kSitSleep_IsSitting) {
        ShutdownMenu();
        unknown2F1 = false;
        unknown2F2 = true;
        BSFixedString menuName(GetMenuName());
        DAT_1458d0ac8->AddMessage(menuName, kMessage_Hide);
    }
    bool justOpened = ExamineConfirmMenu_ConfirmDebounce;
    ExamineConfirmMenu_ConfirmDebounce = false;
    if (!justOpened && ExamineConfirmMenu_pConfirmCallback && !GetUI()->GetMenuOpen(InterfaceStrings::QExamineConfirmMenu())) {
        if (ExamineConfirmMenu::QLastResult()) {
            ExamineConfirmMenu_pConfirmCallback->Run();
        }
        ExamineConfirmMenu::SetConfirmCallback(0);
    }
    ImageSpaceEffectTemporalAA_MaskS = 4;
    LastFrameDelta = afTimeDelta;
}
}   // namespace f4m_140b17fe0

// @f4 0x140b195c0
// ExamineMenu::UpdateRequiredPartsList   examinemenu.cpp:2378
namespace f4m_140b195d0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        unsigned int GetArraySize(void* data) const;
        bool PushBack(void* data, const Value& value);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* value);
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void GFx_Movie_CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

// The text shown when a modification needs no parts.  src: reasoned
extern const char* DAT_143732c20;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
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
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;               // +20
    Scaleform::GFx::Movie* uiMovie;              // +40
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        uint8_t pad00[0x38];
    };

    // The selected modification, if any.  src: reasoned
    virtual ModChoiceData* GetCurrentModChoiceData();

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound names)
    void UpdateRequiredPartsList();
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value& entryList);

    uint8_t pad2F0[0x2b0];
    Scaleform::GFx::Value RequirementsList;      // +5A0  src: PC_PDB_2019 (field name)
};

// Fills the list of parts the selected modification needs; when it needs none, the list shows one line of text
// instead. The list is sorted by its text.
// src: PC_PDB_2019 0x140b195d0
void ExamineMenu::UpdateRequiredPartsList()
{
    Scaleform::GFx::Value tmpArray;
    uiMovie->CreateArray(&tmpArray);
    if (GetCurrentModChoiceData()) {
        CreateAutoBuildArray(tmpArray);
        if (tmpArray.GetArraySize() == 0) {
            Scaleform::GFx::Value itemInfo;
            uiMovie->GFx_Movie_CreateObject(&itemInfo, 0, 0, 0);
            Scaleform::GFx::Value tmpVal(DAT_143732c20);
            itemInfo.SetMember("text", tmpVal);
            itemInfo.SetMember("isPerk", Scaleform::GFx::Value(true));
            itemInfo.SetMember("hasPerk", Scaleform::GFx::Value(true));
            tmpArray.PushBack(itemInfo);
        }
    }
    RequirementsList.SetMember("sort", Scaleform::GFx::Value("text"));
    RequirementsList.SetMember("entryList", tmpArray);
}
}   // namespace f4m_140b195d0

// @f4 0x140b19a80
// ExamineMenu::ShowInspectMenu   examinemenu.cpp:1410
namespace f4m_140b19a90 {
// src: PC_PDB_2019 0x140b19a90

struct Source_140b19a90 {
    uint32_t formId;
};

struct Local_140b19a90 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Global_140b19a90 {
    uint8_t unk00[0x1bc];
    uint32_t id;
    uint32_t value;
};

struct Object_140b19a90 {
    uint32_t unk00;
    uint32_t formId;
    uint32_t handle;
    uint8_t unk0c[0xc];
    uint32_t value;
    uint8_t flag1;
    uint8_t flag2;
    uint8_t flag3;
    uint8_t flag4;
};

extern void* DAT_1458d0898;
extern Global_140b19a90* DAT_1459d9dd0;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern __declspec(thread) uint32_t etMemContextS;

void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen(void* manager, void* handle);
void* InventoryInterface_Handle_ctor_2(Local_140b19a90* local, void* params);
void InventoryInterface_Handle_op_assign(uint32_t* dest, void* src);
void InventoryInterface_Handle_dtor(void* item);
void PipboyManager_LowerPipboy(void* global, int value);
void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
Object_140b19a90* WorkbenchMenuBase_InitParams_ctor(void* memory);
void* InterfaceStrings_QExamineMenu();
void BSUIMessageData_SendUIPtrMessage(void* context, int flags, Object_140b19a90* object);

struct Scope_140b19a90 {
    uint32_t saved;
    explicit Scope_140b19a90(uint32_t c) { saved = etMemContextS; etMemContextS = c; }
    ~Scope_140b19a90() { etMemContextS = saved; }
};

void ExamineMenu_ShowInspectMenu(Source_140b19a90* source, void* params, uint32_t value,
                   uint8_t flag, uint8_t extra1, uint8_t extra2)
{
    Scope_140b19a90 scope(0x42);
    void* manager = DAT_1458d0898;
    void* handle = InterfaceStrings_QPipboyMenu();
    if (UI_GetMenuOpen(manager, handle)) {
        Global_140b19a90* global = DAT_1459d9dd0;
        Local_140b19a90 local;
        void* item = InventoryInterface_Handle_ctor_2(&local, params);
        InventoryInterface_Handle_op_assign(&global->id, item);
        global->value = value;
        InventoryInterface_Handle_dtor(item);
        PipboyManager_LowerPipboy(DAT_1459d9dd0, 3);
    } else {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = DAT_1438cc980.Allocate(0x28, 0, false);
        Object_140b19a90* object = memory ? WorkbenchMenuBase_InitParams_ctor(memory) : 0;
        object->formId = source->formId;
        InventoryInterface_Handle_op_assign((uint32_t*)&object->handle, params);
        object->flag3 = extra1;
        object->value = value;
        object->flag1 = 1;
        object->flag2 = flag;
        object->flag4 = extra2;
        void* context = InterfaceStrings_QExamineMenu();
        BSUIMessageData_SendUIPtrMessage(context, 1, object);
    }
}
}   // namespace f4m_140b19a90

// @f4 0x140b1a7a0
// ExamineMenu::ProcessMessage   examinemenu.cpp:4364
namespace f4m_140b1a7b0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        const char* pString;
        void* pData;
    } mValue;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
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

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer;

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        // src: PC_PDB_2019 (bound name)
        Handle& operator=(const unsigned int& id);
        unsigned int id;
    };
}
// The id of no item.  src: reasoned
extern const unsigned int InventoryInterface_Handle_INVALID_HANDLE;

// What the examine menu is opened on.  src: reasoned (the fields the menu reads)
struct ExamineMenuInitData {
    uint32_t unknown00;
    BSPointerHandle<TESObjectREFR> inventorySource;   // +04
    unsigned int modItem;                             // +08
    uint8_t pad0C[0xc];
    unsigned int modStack;                            // +18
    bool inspectMode;                                 // +1C
    bool inspectingSingleItem;                        // +1D
    bool inspectingFeaturedItem;                      // +1E
    bool showFeaturedItemMessage;                     // +1F
};

// The examine menu's message data.  src: reasoned (the start data at +28)
class ExamineMenuMessageData : public IUIMessageData {
public:
    uint8_t pad18[0x10];
    ExamineMenuInitData* initData;               // +28
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20, the flags
// at +58)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0x18];
    unsigned int menuFlags;          // +58
    uint8_t pad5C[0x84];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned (two flags the examine menu
// reads)
class WorkbenchMenuBase : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    uint8_t padE0[0x211];
    bool unknown2F1;                             // +2F1
    bool unknown2F2;                             // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    uint8_t pad340[0x2c];
    BSPointerHandle<TESObjectREFR> InventorySource;   // +36C
    uint8_t pad370[0x80];
    InventoryInterface::Handle hModItem;              // +3F0
    unsigned int ModStack;                            // +3F4
    uint8_t pad3F8[0x1f5];
    bool InspectMode;                                 // +5ED
    bool InspectingSingleItem;                        // +5EE
    bool InspectingFeaturedItem;                      // +5EF
    bool ShowFeaturedItemMessage;                     // +5F0
};

// Handles a message to the examine menu: after the crafting base, opening the menu takes the container, the item and
// the menu's options from the start data (or the player when there is none) and tells the movie the game's language.
// src: PC_PDB_2019 0x140b1a7b0
UI_MESSAGE_RESULTS ExamineMenu::ProcessMessage(UIMessage& arMessage)
{
    MemoryContextScope context(0x42);
    WorkbenchMenuBase::ProcessMessage(arMessage);
    if (!unknown2F1 && !unknown2F2 && arMessage.eType == kMessage_Show) {
        IUIMessageData* messageData = arMessage.QData();
        ExamineMenuInitData* initData = messageData ? static_cast<ExamineMenuMessageData*>(messageData)->initData : 0;
        InventorySource = initData ? initData->inventorySource : pPlayer->GetHandle();
        InspectMode = initData ? initData->inspectMode : false;
        InspectingFeaturedItem = initData ? initData->inspectingFeaturedItem : false;
        InspectingSingleItem = initData ? initData->inspectingSingleItem : false;
        ShowFeaturedItemMessage = initData ? initData->showFeaturedItemMessage : false;
        if (InspectMode) {
            menuFlags |= 1;
        }
        if (initData) {
            hModItem = initData->modItem;
        } else {
            hModItem = InventoryInterface_Handle_INVALID_HANDLE;
        }
        ModStack = initData ? initData->modStack : 0;
        menuObj.SetMember("language", Scaleform::GFx::Value(sLanguage.uValue.str));
    }
    return kMessageResult_PassOn;
}
}   // namespace f4m_140b1a7b0

// @f4 0x140b1aa40
// ExamineMenu::HandleEvent   examinemenu.cpp:4471
namespace f4m_140b1aa50 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool GetBool() const { return mValue.BValue; }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// A 2D point.  src: PC_PDB_2019 (class name)
class NiPoint2 {
public:
    float x;
    float y;
};

// What became of an input event.  src: modding community (CommonLibF4 HANDLED_RESULT)
enum HANDLED_RESULT {
    kUnhandled = 0,
    kContinue = 1,
    kStop = 2,
};
// An input event.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class InputEvent {
public:
    virtual ~InputEvent();
    uint32_t device;                 // +08
    int32_t deviceID;                // +0C
    uint32_t eventType;              // +10
    uint32_t pad14;
    InputEvent* next;                // +18
    uint32_t timeCode;               // +20
    mutable HANDLED_RESULT handled;  // +24
};
// An input event with a user event name and a key code.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4)
class IDEvent : public InputEvent {
public:
    BSFixedString strUserEvent;      // +28
    uint32_t idCode;                 // +30
    uint32_t pad34;
};
// A thumbstick input.  src: PC_PDB_2019 (class name and field names)
class ThumbstickEvent : public IDEvent {
public:
    // The thumbsticks.  src: modding community (CommonLibF4 BS_BUTTON_CODE)
    enum {
        kLeftThumbstick = 0xb,
        kRightThumbstick = 0xc,
    };
    // The direction a thumbstick points.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum DIRECTION_VAL : uint32_t {
        kNone = 0,
    };
    float fXValue;                   // +38
    float fYValue;                   // +3C
    DIRECTION_VAL ePrevDir;          // +40
    DIRECTION_VAL eCurrDir;          // +44
};

// An object that takes input events.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // src: PC_PDB_2019 (overload name)
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    bool inputEventHandlingEnabled;
    uint8_t pad09[7];
};

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager : public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void Pan(const NiPoint2& arDelta);
    uint8_t pad10[0x130];
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0xd0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    Inventory3DManager _3DModelManager;              // +110
    uint8_t pad250[0xf0];
};

// The speed of the model pan.  src: reasoned
extern float DAT_14377d730;
// Set while the left thumbstick moves through the list instead of panning the item.  src: reasoned
extern void* ExamineConfirmMenu_pConfirmCallback;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t pad340[0x220];
    float LastFrameDelta;                            // +560
};

// Sends a new thumbstick direction to the movie (the right stick when the item cannot rotate, the left one when the
// list takes it), pans the item with the left stick otherwise, and passes the rest to the model when it can rotate.
// src: PC_PDB_2019 0x140b1aa50
void ExamineMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    Scaleform::GFx::Value allowRotate(false);
    menuObj.Invoke("AllowRotate", &allowRotate);
    if (apEvent->idCode == ThumbstickEvent::kRightThumbstick && apEvent->ePrevDir == ThumbstickEvent::kNone && apEvent->eCurrDir != ThumbstickEvent::kNone &&
        !allowRotate.GetBool()) {
        Scaleform::GFx::Value directionVal(apEvent->eCurrDir);
        menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
    } else if (apEvent->idCode == ThumbstickEvent::kLeftThumbstick) {
        if (ExamineConfirmMenu_pConfirmCallback) {
            if (apEvent->ePrevDir == ThumbstickEvent::kNone && apEvent->eCurrDir != ThumbstickEvent::kNone) {
                Scaleform::GFx::Value directionVal(apEvent->eCurrDir);
                menuObj.Invoke("onLeftThumbstickInput", 0, &directionVal, 1);
            }
        } else {
            NiPoint2 delta;
            delta.x = LastFrameDelta * apEvent->fXValue * DAT_14377d730;
            delta.y = LastFrameDelta * apEvent->fYValue * DAT_14377d730;
            _3DModelManager.Pan(delta);
            apEvent->handled = kStop;
        }
    } else if (allowRotate.GetBool()) {
        _3DModelManager.HandleEvent(apEvent);
    }
}
}   // namespace f4m_140b1aa50

// @f4 0x140b1ae50
// ExamineMenu::ShowCurrent3D   examinemenu.cpp:1434
namespace f4m_140b1ae60 {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Value_ObjectInterface_SetMember(ObjectInterface *, void *, const char *, const Value &,
                   bool);
void Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Int = 3,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value(const char *s) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = s;
  }
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool SetMember(const char *name, const Value &value) {
    return Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;
class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSString() {
    char *buffer = pString;
    if (buffer)
      MemoryManager::Instance().Deallocate(buffer, false);
  }
  unsigned Length() const {
    return sLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : sLen;
  }
};
class TESBoundObject : public TESForm {};
class TESObjectARMA;
struct ArmorAddon {
  unsigned short usIndex;
  TESObjectARMA *pArmorAddon;
};
struct ModelArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArmorAddon &operator[](unsigned i) const {
    return static_cast<ArmorAddon *>(data)[i];
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectARMO : public TESBoundObject {
public:
  struct InstanceData : TBO_InstanceData {
    char modifiers[0x56 - 0x10];
    unsigned short usIndex;
  };
  char armorFields[0x250 - 0x20];
  InstanceData data;
  ModelArray ModelArrayData;
};
class InstancePtr {
public:
  TESObjectARMO::InstanceData *ptr;
  InstancePtr() : ptr(0) {}
  ~InstancePtr() {
    TESObjectARMO::InstanceData *data = ptr;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  const ExtraDataList *GetExtraDataAt(unsigned) const;
};
struct ModelHandle {
  void *pEntry;
};
class Actor;
extern Actor *pPlayer;
extern int Actor_GetSex(const Actor *);
extern const char *TESObjectARMA_GetBipedModel(TESObjectARMA *, int);
class BGSObjectInstanceExtra;
extern void BGSObjectInstanceExtra_CreateBaseInstanceData(const BGSObjectInstanceExtra *,
                          const TESBoundObject *, InstancePtr &);
namespace BSModelDB {
struct ArgsType {
  unsigned eLODFadeMult, uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ArgsType()
      : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
        bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
        bCreateFadeNode(false), bLoadTextures(true) {}
};
} // namespace BSModelDB
extern void BSModelDB_Request(const char *, ModelHandle &,
                          const BSModelDB::ArgsType &, unsigned);
extern void *BSResource_RHandleType_op_assign(ModelHandle *, void *);
extern int BSsprintf(char *, size_t, const char *, ...);
class Inventory3DManager {
public:
  void QueueLoad3D(const BGSInventoryItem &, unsigned, TESForm *);
};
extern void UIUtils_SetText(Value &, const char *, bool, bool);
class TESDescription {};
class BGSMessage : public TESForm {
public:
  char nameData[0x10];
  TESDescription description;
};
class LegendaryMod : public TESForm {
public:
  char nameData[0x10];
  TESDescription description;
};
extern BGSMessage *BGSFeaturedItemMessage_GetFeaturedItemMessage(TESForm *);
extern LegendaryMod *ExtraDataList_GetLegendaryMod(const ExtraDataList *);
extern void TESDescription_GetDescription(const TESDescription *, BSString &, const TESForm *);
class ExamineMenu {
public:
  virtual void MenuSlot0();
  virtual void MenuSlot1();
  virtual void MenuSlot2();
  virtual void MenuSlot3();
  virtual void MenuSlot4();
  virtual void MenuSlot5();
  virtual void MenuSlot6();
  virtual void MenuSlot7();
  virtual void MenuSlot8();
  virtual void MenuSlot9();
  virtual void MenuSlot10();
  virtual void MenuSlot11();
  virtual void MenuSlot12();
  virtual void MenuSlot13();
  virtual void MenuSlot14();
  virtual void MenuSlot15();
  virtual void MenuSlot16();
  virtual void MenuSlot17();
  virtual void MenuSlot18();
  virtual void MenuSlot19();
  virtual void MenuSlot20();
  virtual void MenuSlot21();
  virtual void MenuSlot22();
  virtual void MenuSlot23();
  virtual void MenuSlot24();
  virtual void MenuSlot25();
  virtual void MenuSlot26();
  virtual void MenuSlot27();
  virtual void MenuSlot28();
  virtual void MenuSlot29();
  virtual TESBoundObject *GetSelectedObject();
  virtual void MenuSlot31();
  virtual void MenuSlot32();
  virtual void MenuSlot33();
  virtual void MenuSlot34();
  virtual void MenuSlot35();
  virtual void MenuSlot36();
  virtual void MenuSlot37();
  virtual const BGSObjectInstanceExtra *GetInstanceExtra();
  virtual void MenuSlot39();
  virtual void MenuSlot40();
  virtual void MenuSlot41();
  virtual void CreateModdedInventoryItem();
  virtual void MenuSlot43();
  virtual const char *GetItemName();
  char menuHeader[0x20 - 8];
  Value MenuObj;
  char inputData[0x110 - 0x40];
  Inventory3DManager _3DModelManager;
  char inventoryViews[0x4a8 - 0x111];
  Value ItemNameTextField;
  char modViews[0x548 - 0x4c8];
  BGSInventoryItem ModdedInventoryItem;
  bool bQueueItemHighlight;
  float ZoomDistance;
  char cameraData[0x590 - 0x560];
  ModelHandle hattachPointSource3D;
  char inspectState[0x5ef - 0x598];
  bool InspectingFeaturedItem, ShowFeaturedItemMessage;
  BGSInventoryItem *GetModdedItem() {
    if (!ModdedInventoryItem.pObject)
      CreateModdedInventoryItem();
    return ModdedInventoryItem.pObject ? &ModdedInventoryItem : 0;
  }

protected:
  virtual void ShowCurrent3D();
};
// src: PC_PDB_2019 0x140b1ae60
void ExamineMenu::ShowCurrent3D() {
  ZoomDistance = 0;
  BSResource_RHandleType_op_assign(&hattachPointSource3D, 0);
  BGSInventoryItem *item = GetModdedItem();
  if (item) {
    TESBoundObject *base = GetSelectedObject();
    if (base && base->cFormType == 0x1d) {
      TESObjectARMO *armor = static_cast<TESObjectARMO *>(base);
      InstancePtr spcurrentExtra;
      const BGSObjectInstanceExtra *extra = GetInstanceExtra();
      BGSInventoryItem *modded = GetModdedItem();
      if (extra && modded)
        BGSObjectInstanceExtra_CreateBaseInstanceData(extra, modded->pObject, spcurrentExtra);
      unsigned id = spcurrentExtra.ptr ? spcurrentExtra.ptr->usIndex
                                       : armor->data.usIndex;
      ModelArray *addons = &armor->ModelArrayData;
      if (addons && addons->size) {
        unsigned index = ~0u;
        for (unsigned i = 0; i < addons->size; ++i) {
          if ((*addons)[i].usIndex == id)
            index = i;
        }
        if (index == ~0u) {
          char assertBuf[260];
          unsigned formID = armor->iFormID;
          BSsprintf(
              assertBuf, sizeof(assertBuf),
              "No armor model index in '%s' (%08X) for addon index %u.",
              armor->GetFormEditorID(), formID, id);
          index = 0;
        }
        BSModelDB::ArgsType args;
        TESObjectARMA *addon = (*addons)[index].pArmorAddon;
        const char *model = TESObjectARMA_GetBipedModel(addon, Actor_GetSex(pPlayer));
        BSModelDB_Request(model, hattachPointSource3D, args, 1);
      }
    }
    _3DModelManager.QueueLoad3D(*item, 0, 0);
  }
  UIUtils_SetText(ItemNameTextField, GetItemName(), false, false);
  BSString description;

  const bool validItem = item && item->pObject;
  if (validItem) {
    if (InspectingFeaturedItem && ShowFeaturedItemMessage) {
      BGSMessage *message = BGSFeaturedItemMessage_GetFeaturedItemMessage(item->pObject);
      if (message)
        TESDescription_GetDescription(&message->description, description, 0);
    }
    if (!description.Length()) {
      LegendaryMod *mod = ExtraDataList_GetLegendaryMod(item->GetExtraDataAt(0));
      if (mod)
        TESDescription_GetDescription(&mod->description, description, 0);
    }
  }
  const char *text =
      validItem && description.pString ? description.pString : "";
  MenuObj.SetMember("legendaryItemDescription", text);
  bQueueItemHighlight = true;
}
}   // namespace f4m_140b1ae60

// @f4 0x140b1b7d0
// ExamineMenu::FindMiscItemComponents   examinemenu.cpp:1519
namespace f4m_140b1b7e0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
        bool RemoveElements(void* data, unsigned int index, int count);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }
    bool RemoveElements(unsigned int index = 0, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform


// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
    A first;
    B second;
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (namespace name)
namespace BGSTypedFormValuePair {
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
    // Calls the functor on each pair of the list.  src: PC_PDB_2019 (bound name)
    template <class F>
    void ForEachPair(const F& functor, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* list);
}

// A miscellaneous item.  src: PC_PDB_2019 (class name); layout src: reasoned (the components at +158)
class TESObjectMISC : public TESBoundObject {
public:
    uint8_t pad20[0x138];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* componentData;   // +158
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class BGSComponent;

// The 3D view of the inventory item.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void HighlightPart(unsigned int part);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad40[0xd0];
    Inventory3DManager _3DModelManager;      // +110
    uint8_t pad111[0x22f];
};

class ExamineMenu;

// The lambda that adds one component to the slot list, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_889f7d8b20ef4d2199d8513aac8e41c8_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value& entryList;
    BSContainer::ForEachResult operator()(const BSTTuple<BGSComponent*, unsigned char>& part)
    {
        return lambda_889f7d8b_op_call(part);
    }
    // _lambda_889f7d8b20ef4d2199d8513aac8e41c8_::operator()  // src: PC_PDB_2019 0x140b22b50
    BSContainer::ForEachResult lambda_889f7d8b_op_call(BSTTuple<BGSComponent*, unsigned char> part);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned char>, BSTArrayHeapAllocator> components;   // +00
        TESBoundObject* object;                                                                // +18
        unsigned int partCount;                                                                // +20

        // Starts a new collection for the object.  src: reasoned
        void Reset(TESBoundObject* newObject)
        {
            object = newObject;
            partCount = 0;
            components.clear();
        }
    };

protected:
    // src: PC_PDB_2019 (bound name)
    void FindMiscItemComponents(TESBoundObject* apObj);

public:
    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0x1a0];
    Scaleform::GFx::Value ModSlotList;                                 // +508
};

// The name of the list member of a Scaleform list ("entryList").  src: reasoned
extern const char DAT_142d1bcb0[];

// Fills the slot list with the components of a misc item: collects them from its recipe, highlights the last
// part on the 3D model and adds one list entry for each component.
// src: PC_PDB_2019 0x140b1b7e0
void ExamineMenu::FindMiscItemComponents(TESBoundObject* apObj)
{
    ComponentFunctor.Reset(apObj);
    TESObjectMISC* misc = static_cast<TESObjectMISC*>(apObj);
    if (misc->componentData) {
        BGSTypedFormValuePair::ForEachPair(ComponentFunctor, misc->componentData);
    }
    if (ComponentFunctor.components.size > 0) {
        _3DModelManager.HighlightPart(ComponentFunctor.components[ComponentFunctor.partCount - 1].second);
        Scaleform::GFx::Value entryList;
        if (ModSlotList.GetMember(DAT_142d1bcb0, &entryList)) {
            entryList.RemoveElements();
            _lambda_889f7d8b20ef4d2199d8513aac8e41c8_ lambda = { this, entryList };
            BSTTuple<BGSComponent*, unsigned char>* it = ComponentFunctor.components.begin();
            BSTTuple<BGSComponent*, unsigned char>* end = ComponentFunctor.components.end();
            for (; it != end; ++it) {
                if (lambda(*it) != BSContainer::kContinue) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140b1b7e0

// @f4 0x140b1c150
// ExamineMenu::NextItemPart   examinemenu.cpp:2117
namespace f4m_140b1c160 {
struct GFxValue;

struct GFxObjectInterface {
    void* unk00;
    void* movieRoot;
};

void Value_ObjectInterface_ObjectRelease(GFxObjectInterface* objectInterface, GFxValue* value, void* data);
bool Value_ObjectInterface_SetMember(GFxObjectInterface* objectInterface, void* data, const char* name, const GFxValue* value, bool isDisplayObject);

struct GFxValue {
    GFxValue(int number) : objectInterface(0), type(3) { data.number = number; }
    ~GFxValue()
    {
        if (IsManagedValue()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
        }
    }

    bool IsManagedValue() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
    bool SetMember(const char* name, const GFxValue& value)
    {
        return Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, IsDisplayObject());
    }

    GFxObjectInterface* objectInterface;
    uint32_t type;
    union {
        int number;
        void* object;
    } data;
};

struct ListEntry {
    void* item;
    uint8_t type;
};

struct EntryArray {
    ListEntry& operator[](uint32_t index) { return data[index]; }

    ListEntry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class ListMenu {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void UpdateSelection();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual bool CanNavigate();

    uint8_t unk08[0x110 - 0x8];
    uint8_t sounds[0x340 - 0x110];
    EntryArray entries;
    uint8_t unk358[8];
    uint32_t entryIndex;
    uint8_t unk364[4];
    uint32_t locked;
    uint8_t unk36C[0x450 - 0x36c];
    uint32_t itemCount;
    uint8_t unk454[0xc];
    uint32_t itemIndex;
    uint8_t unk464[0x508 - 0x464];
    GFxValue list;
};

void Inventory3DManager_HighlightPart(void* sounds, uint32_t type);
void UIUtils_PlayMenuSound(const char* sound);

void ExamineMenu_NextItemPart(ListMenu* menu)
{
    if (menu->locked == 0 && menu->CanNavigate()) {
        if (menu->entries.size) {
            if (--menu->entryIndex == 0) {
                menu->entryIndex = menu->entries.size;
            }
            Inventory3DManager_HighlightPart(menu->sounds, menu->entries[menu->entryIndex - 1].type);
            GFxValue index(menu->entryIndex - 1);
            menu->list.SetMember("selectedIndex", index);
        } else {
            if (!menu->itemCount) {
                return;
            }
            uint32_t selected = menu->itemIndex ? menu->itemIndex - 1 : menu->itemCount - 1;
            menu->itemIndex = selected;
            {
                GFxValue index(selected);
                menu->list.SetMember("selectedIndex", index);
            }
            menu->UpdateSelection();
        }
        UIUtils_PlayMenuSound("UIMenuFocus");
    }
}
}   // namespace f4m_140b1c160

// @f4 0x140b1c2f0
// ExamineMenu::PreviousItemPart   examinemenu.cpp:2088
namespace f4m_140b1c300 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        int IValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// Helpers of the menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* apSoundName);
}

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void HighlightPart(unsigned int auiPart);
    uint8_t pad00[0x140];
};

class NiAVObject;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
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
    // src: PC_PDB_2019 (slot name)
    virtual void HighlightWeaponPart();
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
    virtual void VirtualSlot51();
    // src: PC_PDB_2019 (slot name)
    virtual bool GetCurrent3DLoaded();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    uint8_t pad08[0x108];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    Inventory3DManager _3DModelManager;              // +110
    uint8_t pad250[0xf0];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // The parts of the item that can be highlighted, and the one highlighted.  src: PC_PDB_2019 (class name); layout
    // src: reasoned (the parts +0, their count +10, the index +20)
    struct ComponentBuilderFunctor {
        struct Part {
            NiAVObject* object;
            unsigned char partIndex;              // +08
        };
        Part* parts;                              // +00
        uint32_t partCapacity;
        uint32_t pad0C;
        uint32_t partCount;                       // +10
        uint8_t pad14[0xc];
        unsigned int uiCurrentPart;               // +20
        uint32_t pad24;
    };
    // The state of the inspect mode.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INSPECT_MODE_STATE {
        kInspectNone = 0,
    };

    // src: PC_PDB_2019 (bound name)
    virtual void PreviousItemPart();

    ComponentBuilderFunctor ComponentFunctor;        // +340
    INSPECT_MODE_STATE eInspectModeState;            // +368
    uint8_t pad36c[0xd4];
    struct SlotObjectArray {
        void* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
    } SlotObjects;                                   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                  // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;               // +508
};

// Highlights the next part of the item in inspect mode, or else selects the next mod slot, wrapping around at the
// end.  src: PC_PDB_2019 0x140b1c300
void ExamineMenu::PreviousItemPart()
{
    if (eInspectModeState == kInspectNone && GetCurrent3DLoaded()) {
        if (ComponentFunctor.partCount) {
            ++ComponentFunctor.uiCurrentPart;
            if (ComponentFunctor.uiCurrentPart > ComponentFunctor.partCount) {
                ComponentFunctor.uiCurrentPart = 1;
            }
            _3DModelManager.HighlightPart(ComponentFunctor.parts[ComponentFunctor.uiCurrentPart - 1].partIndex);
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(int(ComponentFunctor.uiCurrentPart - 1)));
            UIUtils::PlayMenuSound("UIMenuFocus");
        } else if (SlotObjects.size) {
            uiSlotObjectIndex = uiSlotObjectIndex >= SlotObjects.size - 1 ? 0 : uiSlotObjectIndex + 1;
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(int(uiSlotObjectIndex)));
            HighlightWeaponPart();
            UIUtils::PlayMenuSound("UIMenuFocus");
        }
    }
}
}   // namespace f4m_140b1c300

// @f4 0x140b1c4a0
// ExamineMenu::AttachModToPreview   examinemenu.cpp:1915
#pragma push_macro("V")
namespace f4m_140b1c4b0 {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
bool Value_ObjectInterface_GetElement(ObjectInterface *self, void *data, unsigned int idx,
                   Value *value);
void Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Int = 3,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  int32_t GetInt() const { return mValue.IValue; }
  void ReleaseManagedValue() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool GetElement(uint32_t index, Value *value) const {
    return Value_ObjectInterface_GetElement(pObjectInterface, mValue.pData, index, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESBoundObject;
class BGSKeyword;
class NiAVObject;
class ExtraDataList;
class BSExtraData;
class Inventory3DManager;
class TESObjectREFR;

class BGSObjectInstanceExtra;
extern BGSObjectInstanceExtra *BGSObjectInstanceExtra_MakeCopy(const BSExtraData &arCopy);
extern void VatsEffectControl_ClearTargets();
extern void VatsEffectControl_Disable(bool abClearTargets);
extern void Inventory3DManager_StoreModelPosition(Inventory3DManager *self);

class BSPointerHandle {
public:
  BSPointerHandle(const BSPointerHandle &other) : iHandleID(other.iHandleID) {}
  uint32_t iHandleID;
};
extern BSPointerHandle BSUntypedPointerHandle_hNull;

class BGSInventoryItem {
public:
  struct Stack;

  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  TESBoundObject *pObject;
  void *pStackData;
};

extern bool BGSInventoryItem_FindAndWriteStackData(BGSInventoryItem *self,
                          BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc,
                          bool abManualMerge, BSPointerHandle ahListOwner);

// The write functor of this menu, its vtable set by hand.
extern const void *DAT_142d1c5f0[];
struct ApplyChangesFunctor {
  const void *const *vtable;
  bool bShouldSplitStacks;
  bool bTransferEquippedToSplitStack;
  BGSObjectInstanceExtra *pExtra;
  TESBoundObject *pObj;
  BGSInventoryItem *pItem;
  int8_t iRank;
  bool bA;
  bool bB;
  int8_t iSlot;
};

struct SlotObject {
  NiAVObject *pObject;
  const BGSKeyword *pKeyword;
};

struct ModEntry {
  BGSInventoryItem *pItem;
  uint8_t pad[0x30];
};

#define V(n) virtual void Unk_##n();
class ExamineMenu {
public:
  V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(0A) V(0B)
  V(0C) V(0D) V(0E) V(0F) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
  V(18) V(19) V(1A) V(1B) V(1C)
  virtual void RefreshAttachments();                       // 0xe8
  V(1E) V(1F) V(20) V(21) V(22) V(23) V(24)
  virtual const BSExtraData *GetModExtra();                // 0x128
  V(26) V(27) V(28) V(29)
  virtual void Unk_2A();                                   // 0x150
  virtual void Unk_2B();                                   // 0x158

protected:
  virtual void AttachModToPreview(bool abStoreModelPosition);
  bool GetCurrentModSelected();

public:
  uint8_t pad08[0x108];
  uint8_t Inventory3D[0x1c0];
  ModEntry *pEntries;     // 0x2d0
  uint32_t uiEntriesCap;
  uint32_t uiCapPad;
  uint32_t uiEntriesSize; // 0x2e0
  uint32_t uiPad;
  uint32_t uiSelectedIndex; // 0x2e8
  uint8_t pad2ec[0x440 - 0x2ec];
  SlotObject *pSlotObjects; // 0x440
  uint32_t uiSlotCap;
  uint32_t uiSlotPad;
  uint32_t uiSlotCount;     // 0x450
  uint8_t pad454[0x460 - 0x454];
  uint32_t uiSlotObjectIndex; // 0x460
  uint8_t pad464[0x4e8 - 0x464];
  Value ModChoiceList;      // 0x4e8
  uint8_t pad508[0x548 - 0x508];
  BGSInventoryItem ModdedInventoryItem; // 0x548
  bool bQueueItemHighlight; // 0x558
  uint8_t pad559[0x598 - 0x559];
  const void *pNullMod;     // 0x598
  uint8_t pad5a0[0x5e0 - 0x5a0];
  const BGSKeyword *pKeyword; // 0x5e0
  uint8_t pad5e8[2];
  bool bHighlightStoredItem;  // 0x5ea
};

// src: PC_PDB_2019 0x140b1c4b0
void ExamineMenu::AttachModToPreview(bool abStoreModelPosition) {
  VatsEffectControl_ClearTargets();
  VatsEffectControl_Disable(true);
  if (uiSlotObjectIndex < uiSlotCount) {
    pKeyword = pSlotObjects[uiSlotObjectIndex].pKeyword;
    bHighlightStoredItem = true;
  }
  if (abStoreModelPosition)
    Inventory3DManager_StoreModelPosition(reinterpret_cast<Inventory3DManager *>(Inventory3D));
  uint32_t count = uiEntriesSize;
  if (uiSelectedIndex >= count)
    uiSelectedIndex = 0;
  if (count != 0) {
    if (pNullMod == 0 && GetCurrentModSelected()) {
      Unk_2B();
    } else {
      BGSInventoryItem *element = pEntries[uiSelectedIndex].pItem;
      Unk_2A();
      BGSObjectInstanceExtra *addMod =
          GetModExtra() ? BGSObjectInstanceExtra_MakeCopy(*GetModExtra()) : 0;
      BGSInventoryItem::CheckStackIDFunctor comparefunc(0);
      Value entryList;
      Value selectedIndex;
      Value elementValue;
      Value rank;
      if (ModChoiceList.GetMember("entryList", &entryList) &&
          ModChoiceList.GetMember("selectedIndex", &selectedIndex) &&
          selectedIndex.GetInt() >= 0 &&
          entryList.GetElement(selectedIndex.GetInt(), &elementValue) &&
          elementValue.GetMember("rank", &rank)) {
        ApplyChangesFunctor functor;
        functor.vtable = DAT_142d1c5f0;
        functor.bShouldSplitStacks = true;
        functor.bTransferEquippedToSplitStack = false;
        functor.pExtra = addMod;
        functor.pObj = ModdedInventoryItem.pObject;
        functor.pItem = element;
        functor.iRank = static_cast<int8_t>(rank.GetInt());
        functor.bA = false;
        functor.bB = false;
        functor.iSlot = -2;
        BGSInventoryItem_FindAndWriteStackData(&ModdedInventoryItem, comparefunc,
                      reinterpret_cast<BGSInventoryItem::StackDataWriteFunctor &>(functor),
                      false, BSUntypedPointerHandle_hNull);
      }
    }
    RefreshAttachments();
    bQueueItemHighlight = true;
  }
}
}   // namespace f4m_140b1c4b0
#pragma pop_macro("V")

// @f4 0x140b1c8b0
// ExamineMenu::GetObjectInstanceExtra   examinemenu.cpp:3679
namespace f4m_140b1c8c0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct InnerB1c8c0 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

extern InnerB1c8c0* BGSInventoryItem_GetExtraDataAt(void** pp, int idx);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);

struct ObjB1c8c0 {
    virtual void vfn00();
    // 0x150 / 8 = 42
    uint8_t unk08[0x540];
    void* ptr548;
};

struct ObjB1c8c0VT {
    void* v[42];
    void (*vfn150)(ObjB1c8c0VT* self);
    void* ptr548;
};

// Wait: use proper virtual functions!
struct BaseB1c8c0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41();
    virtual void vfn150();
    uint8_t unk08[0x540];
    void* ptr548;
};

// src: PC_PDB_2019 0x140b1c8c0
void* fn_140b1c8c0(BaseB1c8c0* self) {
    if (!self->ptr548) {
        self->vfn150();
    }
    void** pp = self->ptr548 ? &self->ptr548 : 0;
    if (pp) {
        InnerB1c8c0* inner = BGSInventoryItem_GetExtraDataAt(pp, 0);
        if (inner) {
            ScopedReadLock guard(&inner->lock20);
            return BaseExtraList_GetExtraData(inner->sub8, 0x35);
        }
    }
    return 0;
}
}   // namespace f4m_140b1c8c0

// @f4 0x140b1c9e0
// ExamineMenu::HighlightWeaponPart   examinemenu.cpp:1972
namespace f4m_140b1c9f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b1c9f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, and the data.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    };

    enum ValueType {
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    bool GetBool() const { return BValue; }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    };
    uint64_t DataAux;
};

}
}

class NiNode;
class NiRTTI;

// The reference count of the Ni classes.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// The base of the scene graph objects.  src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObject {
};

// A smart pointer to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// A BSTArray<NiPointer<NiAVObject> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140b1c9f0ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const NiPointer<NiAVObject>& arItem)
    {
        Unknown140b1c9f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPointer<NiAVObject>));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(arItem);
        }
    }
};

// The parts that were not reparented.
extern Unknown140b1c9f0ObjectArray VatsEffectControl_EffectOccluders;

class BGSKeyword;

// One slot object: the 3D and its attach point keyword.  src: PC_PDB_2019 BSTTuple<NiAVObject*,BGSKeyword const*>
struct Unknown140b1c9f0SlotObject {
    NiAVObject* first;
    const BGSKeyword* second;
};

// src: PC_PDB_2019 (BSTArray layout)
struct Unknown140b1c9f0SlotArray {
    Unknown140b1c9f0SlotObject& operator[](uint32_t index) { return static_cast<Unknown140b1c9f0SlotObject*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: f4decomp_symbols.json (BSShaderProperty::SetFlagRecurse)
class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kVATSTargetDrawAll = 0x3b,
        kVATSTarget = 0x40
    };

    static bool SetFlagRecurse(NiAVObject* apObject, EShaderPropertyFlag aeFlag, bool abSet, bool abRecurse, EShaderPropertyFlag aeExtraFlag);
};

// The VATS highlights.  src: f4decomp_symbols.json
class VatsEffectControl {
public:
    static void ClearTargets();
    static void Disable(bool abImmediate);
};

// src: PC_PDB_2019 Inventory3DManager
class Inventory3DManager {
public:
    void CenterOnBoundCenter();

    uint64_t unk00;
};

class TESObjectREFR;

// The menu that inspects an item.  src: PC_PDB_2019 ExamineMenu
class ExamineMenu {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual NiAVObject* Unk198();

protected:
    virtual void HighlightWeaponPart();

    void RecursiveWeaponTree(NiNode* apNode);
    void RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin);

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    Scaleform::GFx::Value MenuObj;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    Inventory3DManager _3DModelManager;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    NiPointer<TESObjectREFR> spWorkbenchRef;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    Unknown140b1c9f0SlotArray SlotObjects;
    uint64_t spExtraDataList;
    uint32_t uiSlotObjectIndex;
};

// Highlights the selected weapon part in the inspected 3D, when the menu asks for it.
// src: PC_PDB_2019 0x140b1c9f0
void ExamineMenu::HighlightWeaponPart()
{
    if (spWorkbenchRef.m_pObject) {
        Scaleform::GFx::Value shouldHighlight;
        if (MenuObj.GetMember("shouldHighlight", &shouldHighlight) && shouldHighlight.IsBool() && shouldHighlight.GetBool()) {
            BSShaderProperty::SetFlagRecurse(Unk198(), BSShaderProperty::kVATSTargetDrawAll, true, true, BSShaderProperty::kVATSTarget);
            VatsEffectControl::ClearTargets();
            VatsEffectControl::Disable(true);
            NiNode* pSelected;
            if (SlotObjects.base.size && uiSlotObjectIndex < SlotObjects.base.size) {
                pSelected = SlotObjects[uiSlotObjectIndex].first->IsNode();
            } else {
                pSelected = nullptr;
            }
            for (uint32_t i = 0; i < SlotObjects.base.size; ++i) {
                NiNode* pNode = SlotObjects[i].first->IsNode();
                if (pNode && pNode == pSelected) {
                    RecursiveWeaponTree(pSelected);
                } else {
                    VatsEffectControl_EffectOccluders.Add(NiPointer<NiAVObject>(SlotObjects[i].first));
                    RecursiveWeaponTreeReparentedOnly(pNode, pSelected, false);
                }
            }
            RecursiveWeaponTreeReparentedOnly(Unk198()->IsNode(), pSelected, false);
        }
        _3DModelManager.CenterOnBoundCenter();
    }
}
}   // namespace f4m_140b1c9f0

// @f4 0x140b1ce40
// ExamineMenu::RecursiveWeaponTreeReparentedOnly   examinemenu.cpp:2048
namespace f4m_140b1ce50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b1ce50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine heap.  src: f4decomp_symbols.json (MemoryManager)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apState);

class NiNode;
class NiRTTI;

// The reference count of the Ni classes.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// The base of the scene graph objects.  src: PC_PDB_2019 NiObject, RTTI (vtable order)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// The extra data that names the node a part was moved to.
class Unknown140b1ce50ParentExtra : public NiExtraData {
public:
    uint64_t unk18;
    NiNode* pParent;
};

// A named scene graph object.  src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

// A scene graph object with a transform.  src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
};

// A smart pointer to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// An array of children.  src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> >
class Unknown140b1ce50ChildArray {
public:
    virtual ~Unknown140b1ce50ChildArray();

    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A scene graph node.  src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
public:
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    Unknown140b1ce50ChildArray m_kChildren;
};

// A BSTArray<NiPointer<NiAVObject> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140b1ce50ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const NiPointer<NiAVObject>& arItem)
    {
        Unknown140b1ce50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPointer<NiAVObject>));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(arItem);
        }
    }
};

// The highlight of one object in VATS.  src: PC_PDB_2019 VatsEffectTarget
class VatsEffectTarget {
public:
    explicit VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apBlock)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(apBlock, false);
    }

    uint32_t uiRefCount;
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
};

// A BSTSmartPointer<VatsEffectTarget>.  src: PC_PDB_2019 BSTSmartPointer
class Unknown140b1ce50TargetPtr {
public:
    explicit Unknown140b1ce50TargetPtr(VatsEffectTarget* apObject) : pObject(apObject)
    {
        if (pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }
    ~Unknown140b1ce50TargetPtr()
    {
        VatsEffectTarget* pTarget = pObject;
        if (pTarget && _InterlockedDecrement(reinterpret_cast<long*>(&pTarget->uiRefCount)) == 0) {
            delete pTarget;
        }
    }

    VatsEffectTarget* pObject;
};

// The VATS highlights.  src: f4decomp_symbols.json
class VatsEffectControl {
public:
    // VatsEffectControl::AddTarget.  src: f4decomp_symbols.json
    static void VatsEffectControl_AddTarget(const Unknown140b1ce50TargetPtr& arTarget);
};

// The extra data key of a reparented part, and the parts that were not reparented.
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern Unknown140b1ce50ObjectArray VatsEffectControl_EffectOccluders;

// The menu that inspects an item.  src: PC_PDB_2019 ExamineMenu
class ExamineMenu {
protected:
    void RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin);
};

// src: PC_PDB_2019 0x140b1ce50
void ExamineMenu::RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin)
{
    for (uint32_t i = 0; i < apNode->m_kChildren.m_usSize; ++i) {
        bool bFound = aFoundOrigin;
        NiAVObject* pChild = apNode->m_kChildren.m_pBase[i];
        if (pChild) {
            NiNode* pChildNode = pChild->IsNode();
            Unknown140b1ce50ParentExtra* pExtra = static_cast<Unknown140b1ce50ParentExtra*>(pChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS));
            if (pExtra && pExtra->pParent == apDesiredParent) {
                bFound = true;
            }
            bool bIsPart = pChildNode && strlen(pChildNode->m_kName.QString()) > 2 && pChildNode->m_kName.QString()[0] == 'P'
                && pChildNode->m_kName.QString()[1] == '-';
            if (bFound) {
                Unknown140b1ce50TargetPtr sptarget(new VatsEffectTarget(pChild));
                VatsEffectControl::VatsEffectControl_AddTarget(sptarget);
                return;
            }
            if (!pChildNode) {
                VatsEffectControl_EffectOccluders.Add(NiPointer<NiAVObject>(pChild));
            } else if (!bIsPart) {
                RecursiveWeaponTreeReparentedOnly(pChildNode, apDesiredParent, false);
            }
        }
    }
}
}   // namespace f4m_140b1ce50

// @f4 0x140b1de00
// ExamineMenu::ItemSelect   examinemenu.cpp:2896
namespace f4m_140b1de10 {
// src: PC_PDB_2019 0x140b1de10 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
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
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                // src: PDB 1.10.155 (class ArrVisitor: the virtual destructor and the visit of one element)
                class ArrVisitor
                {
                public:
                    virtual ~ArrVisitor() {}
                    virtual void Visit(unsigned int auiIndex, const Value& arValue) = 0;
                };

                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                bool GetElement(void* apData, unsigned int auiIndex, Value* apValue) const;
                void VisitElements(void* apData, ArrVisitor* apVisitor, unsigned int auiIndex, int aiCount) const;
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_DisplayObject = 0x0a
            };

            // our own name for the library's public alias of the element visitor class
            typedef ObjectInterface::ArrVisitor ElementVisitor;

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            Value(const Value& arSource) : pObjectInterface(0), Type(arSource.Type)
            {
                mValue = arSource.mValue;
                DataAux = arSource.DataAux;
                if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline long GetInt() const { return mValue.IValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }

            __forceinline void SetUInt(unsigned long auiValue)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiValue;
            }

            __forceinline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

            __forceinline bool GetElement(unsigned int auiIndex, Value* apValue) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIndex, apValue);
            }

            __forceinline void VisitElements(ElementVisitor* apVisitor, unsigned int auiIndex, int aiCount = -1) const
            {
                return pObjectInterface->VisitElements(mValue.pData, apVisitor, auiIndex, aiCount);
            }

            __forceinline void VisitElements(ElementVisitor* apVisitor) const { VisitElements(apVisitor, 0); }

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

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PC_PDB_2019 0x140152c90 (GetFormByNumericID); src: PDB 1.10.155 (base; the size, 0x20). A private stand-in: the shared
// TESForm header declares no static member yet.
class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    uint8_t unknown070[0x70];
};

// src: PC_PDB_2019 0x140beafb0 (PlayCraftingUseSound); src: PDB 1.10.155 (base; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    void PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound);

    uint8_t unknown0E0[0x260];
};

// src: PC_PDB_2019 0x140b1de10; src: PDB 1.10.155 (base, members; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams);

public:
    uint8_t unknown340[0x260];
    Scaleform::GFx::Value RequirementsList;  // 5A0
    Scaleform::GFx::Value ItemSelectList;  // 5C0
    uint8_t unknown5E0[0x230];
};

namespace
{
    // src: PC_PDB_2019 0x140b2ebb0 (the constructor); src: PDB 1.10.155 (base, members, the visit; the size, 0x50)
    class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ElementVisitor
    {
    public:
        ComponentCountVerifyFunc(Scaleform::GFx::Value& aCategoryList, Scaleform::GFx::Value& aComponentsEntryList);

        virtual void Visit(unsigned int, const Scaleform::GFx::Value&);

        unsigned int uiComponentSatisfiedCount;
        Scaleform::GFx::Value CategoryList;
        Scaleform::GFx::Value ComponentsEntryList;
    };

    // src: PC_PDB_2019 0x140b2f010, 0x140b2f6f0 (the constructor and the destructor); src: PDB 1.10.155 (base, members, the visit; the size, 0x58)
    class RemoveUsedCountFunc : public Scaleform::GFx::Value::ElementVisitor
    {
    public:
        RemoveUsedCountFunc(Scaleform::GFx::Value& arCategoryObject, Scaleform::GFx::Value& aEntryList, unsigned int auiFormID,
                            unsigned int auiCurrentlyProvided, int aiFilter)
            : CategoryObj(arCategoryObject), EntryList(aEntryList), uiFormID(auiFormID), uiCurrentlyProvided(auiCurrentlyProvided),
              iFilter(aiFilter)
        {
        }

        virtual void Visit(unsigned int, const Scaleform::GFx::Value&);

        Scaleform::GFx::Value CategoryObj;
        Scaleform::GFx::Value EntryList;
        unsigned int uiFormID;
        unsigned int uiCurrentlyProvided;
        int iFilter;
    };
}

void ExamineMenu::ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    Scaleform::GFx::Value entryList(arParams.pArgs[0]);
    Scaleform::GFx::Value selectedIndex(arParams.pArgs[1]);
    Scaleform::GFx::Value categoryList(arParams.pArgs[2]);
    Scaleform::GFx::Value categoryIndex(arParams.pArgs[3]);
    Scaleform::GFx::Value filter(arParams.pArgs[4]);

    Scaleform::GFx::Value selectedItem, categoryObj, formID;
    entryList.GetElement(selectedIndex.GetUInt(), &selectedItem);
    categoryList.GetElement(categoryIndex.GetUInt(), &categoryObj);

    Scaleform::GFx::Value invCount, usedCount, componentCountA, providedComponents;
    Scaleform::GFx::Value componentCount, requiredCount;

    Scaleform::GFx::Value requirementsEntryList1;
    RequirementsList.GetMember("entryList", &requirementsEntryList1);
    ComponentCountVerifyFunc componentCountVerify1(categoryList, requirementsEntryList1);
    entryList.VisitElements(&componentCountVerify1);

    if (selectedItem.GetMember("invCount", &invCount) && selectedItem.GetMember("usedCount", &usedCount) &&
        selectedItem.GetMember("componentCountA", &componentCountA) && categoryObj.GetMember("accountedFor", &componentCount) &&
        categoryObj.GetMember("requiredCount", &requiredCount) && componentCountA.GetElement(categoryIndex.GetUInt(), &providedComponents) &&
        categoryObj.GetMember("componentFormID", &formID))
    {
        if (invCount.GetUInt() > 0)
        {
            if (componentCount.GetUInt() >= requiredCount.GetUInt())
            {
                RemoveUsedCountFunc removeUsedCount(categoryObj, entryList, formID.GetUInt(), providedComponents.GetUInt() * usedCount.GetUInt(),
                                                    filter.GetInt());
                entryList.VisitElements(&removeUsedCount);

                invCount.SetUInt(invCount.GetUInt() + usedCount.GetUInt() - 1);
                usedCount.SetUInt(1);
            }
            else
            {
                invCount.SetUInt(invCount.GetUInt() - 1);
                usedCount.SetUInt(usedCount.GetUInt() + 1);
            }

            const unsigned int uiProvided = providedComponents.GetUInt();
            componentCount.SetUInt(componentCount.GetUInt() + uiProvided);
            selectedItem.SetMember("usedCount", usedCount);
            selectedItem.SetMember("invCount", invCount);
            categoryObj.SetMember("accountedFor", componentCount);
            TESForm* pComponentForm = TESForm::GetFormByNumericID(formID.GetUInt());
            PlayCraftingUseSound(pComponentForm, false);
        }
    }

    Scaleform::GFx::Value requirementsEntryList;
    RequirementsList.GetMember("entryList", &requirementsEntryList);
    ComponentCountVerifyFunc componentCountVerify(categoryList, requirementsEntryList);
    entryList.VisitElements(&componentCountVerify);

    ItemSelectList.Invoke("RefreshList");
}
}   // namespace f4m_140b1de10

// @f4 0x140b1edb0
// ExamineMenu::UpdateItemCard   examinemenu.cpp:3546
namespace f4m_140b1edc0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsNull() const { return (Type & 0x8F) == 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class TESBoundObject;

class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t auiFlags);

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            pPtr->DeleteThis(1);
    }

    T* pPtr;
};

template <class T>
class BSTInstanceDataPointer {
public:
    BSTInstanceDataPointer() : pPtr(0) {}
    ~BSTInstanceDataPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }

    T* pPtr;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& aHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

template <class T, uint32_t N>
class BSTSmallArray {
public:
    const T* QBuffer() const
    {
        if (uiLocal & 0x80000000)
            return (const T*)&Buffer;
        return Buffer.pData;
    }
    const T& operator[](uint32_t i) const { return QBuffer()[i]; }

    uint32_t uiLocal;
    union {
        T* pData;
        T Local[N];
    } Buffer;
    uint32_t uiSize;
};

struct InventoryUserUIInterfaceEntry {
    uint32_t HandleID;
    BSTSmallArray<uint16_t, 4> StackIndex;
};

extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

template <class A, class B>
struct BSTTuple {
    BSTTuple(A a, B b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void push_back(const T& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
        {
            T* p = (T*)data + index;
            if (p)
                new (p) T(item);
        }
    }

    static void BSTArrayBase_ctor(BSTArrayBase* apArray);
    static void BSTArrayBase_dtor(BSTArrayBase* apArray);
};

namespace InventoryUserUIUtils {
void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& arInfoObj, const BGSInventoryItem& arItem, uint32_t auiStackIndex, BSScrapArray<BSTTuple<const BGSInventoryItem*, uint32_t> >& arComparisonItems, bool abForceUpdate);
}

void BGSObjectInstanceExtra_CreateBaseInstanceData(const void* apObject, TESBoundObject* apBase, void* apOut);

class ExamineMenu {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual const void* GetCurrentObjectExtra();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void UpdateModdedInventoryItem();

protected:
    virtual void UpdateItemCard(bool abCompare);

    int GetSelectedIndex() const;
    bool GetCurrentModSelected();
    void GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData>& arspData);

    const BGSInventoryItem* GetModdedInventoryItem()
    {
        if (!ModdedInventoryItem.pObject)
            UpdateModdedInventoryItem();
        return ModdedInventoryItem.pObject ? &ModdedInventoryItem : 0;
    }

public:
    char pad08[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad40[0x2f8 - 0x40];
    void* pCompareItem;
    char pad300[0x3d0 - 0x300];
    InventoryUserUIInterfaceEntry* pEntries;
    uint32_t uiCapacity;
    uint32_t uiPad3dc;
    uint32_t uiEntryCount;
    uint32_t uiPad3e4;
    bool bEntriesLocked;
    char pad3e9[0x4c8 - 0x3e9];
    Scaleform::GFx::Value ItemInfoList;
    char pad4e8[0x548 - 0x4e8];
    BGSInventoryItem ModdedInventoryItem;
};

void ExamineMenu::UpdateItemCard(bool abCompare)
{
    bool bCompare = abCompare;
    if (!pCompareItem)
        bCompare = false;
    Scaleform::GFx::Value infoObj;
    ItemInfoList.GetMember("InfoObj", &infoObj);
    int iIndex = GetSelectedIndex();
    const InventoryUserUIInterfaceEntry* pEntry;
    if (!bEntriesLocked && iIndex >= 0 && (uint32_t)iIndex < uiEntryCount)
        pEntry = &pEntries[(uint32_t)iIndex];
    else
        pEntry = &InventoryUserUIInterface_INVALID_ENTRY;
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(pEntry->HandleID);
    bool bModSelected = GetCurrentModSelected();
    BSTInstanceDataPointer<TBO_InstanceData> spcurrentExtra;
    const void* pExtra = GetCurrentObjectExtra();
    const BGSInventoryItem* pModded = GetModdedInventoryItem();
    if (pExtra && pModded)
        BGSObjectInstanceExtra_CreateBaseInstanceData(pExtra, pModded->pObject, &spcurrentExtra);
    BSTSmartPointer<TBO_InstanceData> spinitialExtra;
    GetInitialInstanceData(spinitialExtra);
    const BGSInventoryItem* pCurrent = GetModdedInventoryItem();
    if (!infoObj.IsNull() && pCurrent && pItem)
    {
        BSScrapArray<BSTTuple<const BGSInventoryItem*, uint32_t> > comparisonItems;
        if (bCompare && !bModSelected)
            comparisonItems.push_back(BSTTuple<const BGSInventoryItem*, uint32_t>(pItem, pEntry->StackIndex[0]));
        else
            comparisonItems.push_back(BSTTuple<const BGSInventoryItem*, uint32_t>(pCurrent, 0));
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, *GetModdedInventoryItem(), 0, comparisonItems, true);
    }
    MenuObj.Invoke("RefreshItemCard");
}
}   // namespace f4m_140b1edc0

// @f4 0x140b20100
// ExamineMenu::UpdateModSlotList   examinemenu.cpp:2407
namespace f4m_140b20110 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The kinds of forms.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kMISC = 0x23,
    kWEAP = 0x2b,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    // Empties the array and keeps its block.  src: reasoned
    void reset()
    {
        if (data) {
            size = 0;
        }
    }
};

class NiAVObject;
class BGSKeyword;
class BGSComponent;

// A form and a count.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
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

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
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
    // src: PC_PDB_2019 (vtable entry names)
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* object, Scaleform::GFx::Value& list);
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

    uint8_t pad40[0x300];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (an array first)
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned int> > components;
        uint8_t pad18[0x10];
    };

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void UpdateModSlotList();
    void FindMiscItemComponents(TESBoundObject* object);

public:

    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0xd8];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                                    // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;                                 // +508
    Scaleform::GFx::Value CurrentModsList;                             // +528
    uint8_t pad548[0x10];
    bool bQueueItemHighlight;                                          // +558
    uint8_t pad559[0x94];
    bool InspectMode;                                                  // +5ED
};

// The names the slot lists use (selectedIndex, RequestUpdate, RepositionCurrentModsList).  src: reasoned
extern const char DAT_142d1b7e0[];
extern const char DAT_142d1cc70[];
extern const char DAT_142d1cc80[];

// Rebuilds the list of modification slots of the examined item: the components of a misc item, or the mods of a
// weapon or armor in the slot list (the current mods list in inspect mode), keeping the selection on the chosen
// slot.
// src: PC_PDB_2019 0x140b20110
void ExamineMenu::UpdateModSlotList()
{
    TESBoundObject* object = GetCurrentObj();
    if (object) {
        ComponentFunctor.components.clear();
        SlotObjects.reset();
        unsigned char type = object->formType;
        if (type == kMISC) {
            FindMiscItemComponents(object);
        } else if (type == kWEAP || type == kARMO) {
            Scaleform::GFx::Value* list = InspectMode ? &CurrentModsList : &ModSlotList;
            FindWeaponMods(object, *list);
            Scaleform::GFx::Value weapIndex;
            Scaleform::GFx::Value currentSlotObjectIndex(uiSlotObjectIndex);
            if (list->GetMember(DAT_142d1b7e0, &weapIndex) && weapIndex.IsInt() && weapIndex.GetInt() == -1) {
                currentSlotObjectIndex = Scaleform::GFx::Value(0u);
                list->SetMember(DAT_142d1b7e0, currentSlotObjectIndex);
            }
            list->Invoke(DAT_142d1cc70, 0, &currentSlotObjectIndex, 1);
            if (InspectMode) {
                menuObj.Invoke(DAT_142d1cc80);
            }
        }
        if (uiSlotObjectIndex > SlotObjects.size) {
            uiSlotObjectIndex = 0;
        }
        VirtualSlot40();
        bQueueItemHighlight = false;
    }
}
}   // namespace f4m_140b20110

// @f4 0x140b20fd0
// ExamineMenu::GetCurrentModSelected   examinemenu.cpp:3748
namespace f4m_140b20fe0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool GetElement(void* data, unsigned int index, Value* value) const;
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool GetBool() const { return mValue.BValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x4e0];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    bool GetCurrentModSelected();

public:
    Scaleform::GFx::Value ModChoiceList;      // +4E8  src: PC_PDB_2019 (field name)
};

// Whether the modification selected in the list is the one the item has now.
// src: PC_PDB_2019 0x140b20fe0
bool ExamineMenu::GetCurrentModSelected()
{
    bool result = false;
    Scaleform::GFx::Value selectedIndex;
    Scaleform::GFx::Value entryList;
    Scaleform::GFx::Value selectedObj;
    Scaleform::GFx::Value currentMod;
    if (ModChoiceList.IsDisplayObject() && ModChoiceList.GetMember("selectedIndex", &selectedIndex) &&
        ModChoiceList.GetMember("entryList", &entryList) && !entryList.IsUndefined() &&
        entryList.GetElement(selectedIndex.GetUInt(), &selectedObj) && !selectedObj.IsUndefined() &&
        selectedObj.GetMember("currentMod", &currentMod) && currentMod.GetBool() == true) {
        result = true;
    }
    return result;
}
}   // namespace f4m_140b20fe0

// @f4 0x140b213b0
// ExamineMenu::ShouldShowModSlot   examinemenu.cpp:4227
namespace f4m_140b213c0 {
// A reference-counted object; the low 10 bits of the count are references from handles.  src: PC_PDB_2019 (class
// name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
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

// A record of the game's data.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }
    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
    T* ptr;
};

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 0x141b10d50 (called by placeholder: BSTArray.h does not declare
// it)
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
    uint32_t itemSize);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t count)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (static_cast<T*>(data) + index) T(value);
        }
    }
};

class BGSKeyword;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;
    // src: PC_PDB_2019 (bound name)
    const Stack* GetStackAt(unsigned int index) const;
};

// The interface helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    bool ShouldShowModSlot(const BGSKeyword* keyword, const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack,
        const BSScrapArray<NiPointer<TESObjectREFR> >& containers);
}

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0xd8];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    NiPointer<TESObjectREFR> spSharedContainerRef;    // +E0
    uint8_t padE8[0x258];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual bool ShouldShowModSlot(const BGSKeyword* apKeyword);
    int GetSelectedIndex() const;

public:
    uint8_t pad340[0x30];
    InventoryUserUIInterface InvInterface;            // +370  src: PC_PDB_2019 (field name)
};

// Whether the mod slot of a keyword is shown for the selected item, given the shared container.
// src: PC_PDB_2019 0x140b213c0
bool ExamineMenu::ShouldShowModSlot(const BGSKeyword* apKeyword)
{
    const InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry.handle);
    const BGSInventoryItem::Stack* stack = item ? item->GetStackAt(entry.GetFirstStack()) : 0;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.PushBack(spSharedContainerRef);
    return UIUtils::ShouldShowModSlot(apKeyword, item, stack, containerToEvalA);
}
}   // namespace f4m_140b213c0

// @f4 0x140b21650
// ExamineMenu::FillPerkArrayForRecipe   examinemenu.cpp:4568
namespace f4m_140b21660 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool PushBack(void* data, const Value& value);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 0x01) != 0; }

    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetString(const char* text)
    {
        ChangeType(VT_String);
        mValue.pString = text;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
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

}  // namespace GFx
}  // namespace Scaleform

// Scaleform::GFx::Movie::CreateObject
void GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
    const Scaleform::GFx::Value* args, unsigned int argCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;

    const_iterator begin() const
    {
        const T* item = 0;
        if (size)
            item = static_cast<const T*>(this->data);
        return item;
    }
    const_iterator end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
};

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual const char* GetFullName() const;
};

class BGSPerk : public TESForm, public TESFullName {
};

class PipboyPerksData {
public:
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& lowestPerkInChain, unsigned int& highestPlayerPerkRank,
        unsigned int& maxPerkRank);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        void* pMod;
        const void* pRecipe;
        void* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::Movie* pMovie;
};

class ExamineMenu : public WorkbenchMenuBase {
protected:
    void FillPerkArrayForRecipe(const ModChoiceData& arData, Scaleform::GFx::Value& arArrayToFill);
};

// src: PC_PDB_2019 0x140b21660
void ExamineMenu::FillPerkArrayForRecipe(const ModChoiceData& arData, Scaleform::GFx::Value& arArrayToFill)
{
    for (auto perk = arData.RequiredPerksA.begin(), end = arData.RequiredPerksA.end(); perk != end; ++perk) {
        Scaleform::GFx::Value perkInfo;
        GFx_Movie_CreateObject(pMovie, &perkInfo, 0, 0, 0);

        Scaleform::GFx::Value tmpVal;
        tmpVal.SetString(perk->first->GetFullName());
        perkInfo.SetMember("perkName", tmpVal);

        unsigned int uihighestPlayerPerkRank = 0;
        unsigned int uimaxPerkRank = 0;
        const BGSPerk* plowestPerkInChain = 0;
        PipboyPerksData::GetPerkRankInfo(perk->first, plowestPerkInChain, uihighestPlayerPerkRank, uimaxPerkRank);

        perkInfo.SetMember("perkLocked", uihighestPlayerPerkRank < perk->second);
        perkInfo.SetMember("perkID", perk->first->formID);
        perkInfo.SetMember("perkRank", perk->second);
        arArrayToFill.PushBack(perkInfo);
        tmpVal.SetUndefined();
    }
}
}   // namespace f4m_140b21660

// @f4 0x140b21c60
// ExamineMenu::FXExamineMenu::FXExamineMenu   examinemenu.cpp:1246
namespace f4m_140b21c70 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad28[0x28];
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

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const T& item)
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
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// A source of one event, registered by the site under its address.  src: PC_PDB_2019 (bound name)
class EventSource_140b2ea10 {
public:
    // EventSource_140b2ea10::EventSource_140b2ea10  // src: PC_PDB_2019 0x140b2ea10
    EventSource_140b2ea10();
    void* unk00;  // src: reasoned (the member is 8-byte aligned)
    uint8_t pad08[0x50];
};

// The alpha of a shaded background (1.0).  src: reasoned
extern const float DAT_142c48d60;
// A movie path.  src: reasoned
extern const char DAT_142d1c9f0[];
// "InventoryBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1c9b8[];
// "PerkPanel0_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1c9d0[];
// "PerkPanel1_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1c9e0[];
// "ItemName_tf"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca28[];
// "LegendaryItemDescription_tf"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca38[];
// "InventoryBracketBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca58[];
// "ModSlotBracketBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca70[];
// "ModBracketBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca88[];
// "ItemCardList_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1caa0[];
// "CurrentModsBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1cab0[];
// "visible"  src: reasoned (the movie clip name)
extern const char DAT_142d15540[];


namespace ExamineMenu {
    // The examine menu's movie root.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor's stores)
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        // The menu's item list part.  src: PC_PDB_2019 (class name)
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            // ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu  // src: PC_PDB_2019 0x140b225b0
            FXExamineSubMenu(const Scaleform::GFx::Value& value);
            uint8_t padB0[0xb0];
        };

        // A zeroed record.  src: reasoned (two dwords and a byte, stored as a qword and a byte)
        struct Slot {
            Slot() : first(0), second(0), set(false) {}
            uint32_t first;
            uint32_t second;
            bool set;
        };

        FXExamineMenu(const Scaleform::GFx::Value& value);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        FXExamineSubMenu inventoryBase;          // +0B0
        BSGFxShaderFXTarget perkPanel0;          // +210
        BSGFxShaderFXTarget perkPanel1;          // +2C0
        BSGFxShaderFXTarget perkPanelPath;       // +370
        BSGFxShaderFXTarget itemName;            // +420
        BSGFxShaderFXTarget legendaryItemDescription;  // +4D0
        BSGFxShaderFXTarget inventoryBracketBase;      // +580
        BSGFxShaderFXTarget modSlotBracketBase;        // +630
        BSGFxShaderFXTarget modBracketBase;            // +6E0
        BSGFxShaderFXTarget itemCardList;              // +790
        BSGFxShaderFXTarget currentModsBase;           // +840
        Slot slots[3];                                  // +8F0
        EventSource_140b2ea10 events;                  // +918
    };
}

// Builds the menu's movie parts from the movie's named clips, then registers them for the shader effects.
// src: PC_PDB_2019 0x140b21c70
ExamineMenu::FXExamineMenu::FXExamineMenu(const Scaleform::GFx::Value& value)
    : BSGFxShaderFXTarget(value),
      inventoryBase(*GetChildElement(this, GFxValue(), DAT_142d1c9b8)),
      perkPanel0(*GetChildElement(this, GFxValue(), DAT_142d1c9d0)),
      perkPanel1(*GetChildElement(this, GFxValue(), DAT_142d1c9e0)),
      perkPanelPath(GetMemberObjectByPath(DAT_142d1c9f0)),
      itemName(*GetChildElement(this, GFxValue(), DAT_142d1ca28)),
      legendaryItemDescription(*GetChildElement(this, GFxValue(), DAT_142d1ca38)),
      inventoryBracketBase(*GetChildElement(this, GFxValue(), DAT_142d1ca58)),
      modSlotBracketBase(*GetChildElement(this, GFxValue(), DAT_142d1ca70)),
      modBracketBase(*GetChildElement(this, GFxValue(), DAT_142d1ca88)),
      itemCardList(*GetChildElement(this, GFxValue(), DAT_142d1caa0)),
      currentModsBase(*GetChildElement(this, GFxValue(), DAT_142d1cab0))
{
    BSGFxShaderFXTarget* sub = &inventoryBase;
    shaderFXObjects.Add(sub);
    const float alpha = DAT_142c48d60;
    perkPanel0.EnableShadedBackground(kBackgroundColorStandard, alpha);
    perkPanel1.EnableShadedBackground(kBackgroundColorStandard, alpha);
    perkPanelPath.EnableShadedBackground(kBackgroundColorStandard, alpha);
    shaderFXObjects.Add(&perkPanel0);
    shaderFXObjects.Add(&perkPanel1);
    shaderFXObjects.Add(&perkPanelPath);
    shaderFXObjects.Add(&itemName);
    shaderFXObjects.Add(&legendaryItemDescription);
    shaderFXObjects.Add(&inventoryBracketBase);
    shaderFXObjects.Add(&modSlotBracketBase);
    shaderFXObjects.Add(&modBracketBase);
    shaderFXObjects.Add(&itemCardList);
    shaderFXObjects.Add(&currentModsBase);
    perkPanelPath.SetMemberBool(DAT_142d15540, false);
}
}   // namespace f4m_140b21c70

// @f4 0x140b22460
// ExamineMenu::FXExamineMenu::ShowFeaturedItemVaultBoy   examinemenu.cpp:1301
namespace f4m_140b22470 {
class BSFixedStringCS {
    const char* data;

public:
    const char* QString() const;
};

namespace Scaleform {
namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_String = 6 };

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        void* object;
        const char* string;
    } data;
    uint64_t dataAux;

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
    }

public:
    explicit Value(const char* text) : objectInterface(nullptr), type(VT_String)
    {
        data.string = text;
    }

    ~Value()
    {
        ReleaseManagedValue();
        type = VT_Undefined;
    }
};
}
}

class BSGFxObject {
    unsigned char objectState[0x38];

public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result,
                const Scaleform::GFx::Value* args, unsigned argc);

    template <class T> void InvokeT(const char* method, T value)
    {
        Scaleform::GFx::Value arg(value);
        Invoke(method, nullptr, &arg, 1);
    }
};

template <class T> class BSTOptional {
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;

    T& GetValue() { return *reinterpret_cast<T*>(&storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(&storage); }
    bool IsEqual(const T& value) const { return hasValue && value == GetValue(); }

public:
    BSTOptional& operator=(const T& value)
    {
        if (hasValue) {
            GetValue() = value;
        } else {
            new (&storage) T(value);
            hasValue = true;
        }
        return *this;
    }

    bool SetValueIfDifferent(const T& value)
    {
        const bool different = !IsEqual(value);
        if (different)
            *this = value;
        return different;
    }
};

class ShowingFeaturedItemVaultBoyEvent {
public:
    typedef bool ValueType;
};

template <class Event> class BSTValueEventSource {
    BSTOptional<typename Event::ValueType> currentValue;
    BSSpinLock lock;

public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(const typename Event::ValueType& value)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool different = currentValue.SetValueIfDifferent(value);
        if (different)
            BroadcastEvent();
        return different;
    }
};

extern SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime;

class ExamineMenu {
public:
    class FXExamineMenu {
        struct FeaturedItemTimer {
            float remainingSeconds;
            float initialSeconds;
            bool active;
        };

        unsigned char menuState[0x378];
        BSGFxObject featuredItemVaultBoy;
        unsigned char examineState[0x540];
        FeaturedItemTimer waitTimer;
        FeaturedItemTimer displayTimer;
        FeaturedItemTimer unloadTimer;
        BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent> showingFeaturedItemVaultBoy;

    public:
        void ShowFeaturedItemVaultBoy(const BSFixedStringCS& swfPath);
    };
};

// src: PC_PDB_2019 0x140b22470
void ExamineMenu::FXExamineMenu::ShowFeaturedItemVaultBoy(const BSFixedStringCS& swfPath)
{
    showingFeaturedItemVaultBoy.SetValueIfDifferent(true);

    const float seconds = iFeaturedItemVaultboyWaitTime.uValue.u * 0.001f;
    waitTimer.active = true;
    waitTimer.remainingSeconds = seconds;
    waitTimer.initialSeconds = seconds;

    featuredItemVaultBoy.InvokeT("SWFLoad", swfPath.QString());
}
}   // namespace f4m_140b22470

// @f4 0x140b225a0
// ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu   examinemenu.cpp:1310
namespace f4m_140b225b0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad28[0x28];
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

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const T& item)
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
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// A source of one event, registered by the site under its address.  src: PC_PDB_2019 (bound name)
class EventSource_140b2ea10 {
public:
    // EventSource_140b2ea10::EventSource_140b2ea10  // src: PC_PDB_2019 0x140b2ea10
    EventSource_140b2ea10();
    void* unk00;  // src: reasoned (the member is 8-byte aligned)
    uint8_t pad08[0x50];
};

// The alpha of a shaded background (1.0).  src: reasoned
extern const float DAT_142c48d60;
// "Brackets_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1cac8[];

namespace ExamineMenu {
    // The examine menu's movie root.  src: PC_PDB_2019 (class name)
    class FXExamineMenu {
    public:
        // The menu's item list part.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor's stores)
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            FXExamineSubMenu(const Scaleform::GFx::Value& value);
            BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

            BSGFxShaderFXTarget brackets;  // +0B0
        };
    };
}

// Builds the brackets from the movie's clip and registers them for the shader effects.  src: PC_PDB_2019 0x140b225b0
ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu(const Scaleform::GFx::Value& value)
    : BSGFxShaderFXTarget(value),
      brackets(*GetChildElement(this, GFxValue(), DAT_142d1cac8))
{
    brackets.EnableShadedBackground(kBackgroundColorStandard, DAT_142c48d60);
    shaderFXObjects.Add(&brackets);
}
}   // namespace f4m_140b225b0

// @f4 0x140b22b40
// <lambda_889f7d8b20ef4d2199d8513aac8e41c8>::operator()   examinemenu.cpp:1535
namespace f4m_140b22b50 {
namespace Scaleform
{
	namespace GFx
	{
		class Value;

		class ObjectInterface
		{
		public:
			void Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);                                          // ObjectRelease
			bool Value_ObjectInterface_SetMember(void* a_data, const char* a_name, const Value& a_value, bool a_isDObj);  // SetMember
			bool Value_ObjectInterface_PushBack(void* a_data, const Value& a_value);                                    // PushBack
		};

		class Value
		{
		public:
			enum ValueType
			{
				VT_String = 6,
				VT_DisplayObject = 10,
				VTC_ManagedBit = 0x40,
				VTC_TypeMask = 0x8F
			};

			Value() : pObjectInterface(0), Type(0) {}
			Value(const char* a_string) : pObjectInterface(0), Type(VT_String) { mValue.pString = a_string; }
			~Value()
			{
				if (IsManagedValue())
					ReleaseManagedValue();
			}

			bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
			bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
			void ReleaseManagedValue() { pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

			bool SetMember(const char* a_name, const Value& a_value)
			{
				return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, a_name, a_value, IsDisplayObject());
			}
			bool PushBack(const Value& a_value) { return pObjectInterface->Value_ObjectInterface_PushBack(mValue.pData, a_value); }

			ObjectInterface* pObjectInterface;  // 00
			uint32_t         Type;              // 08
			union
			{
				const char* pString;
				void*       pData;
			} mValue;                           // 10
			uint64_t         DataAux;           // 18
		};

		class Movie
		{
		public:
			void GFx_Movie_CreateObject(Value* a_value, const char* a_className, const Value* a_args, uint32_t a_numArgs);  // CreateObject
		};
	}
}

using Scaleform::GFx::Value;

class ITextSource
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual const char* GetText();  // 40
};

struct TextOwner
{
	uint8_t     unk00[0x68];
	ITextSource text;  // 68
};

struct TextEntry
{
	TextOwner* owner;  // 00
};

struct MenuHolder
{
	uint8_t                    unk00[0x40];
	Scaleform::GFx::Movie*     movie;  // 40
};

// src: string "text" - visitor that appends one { text } object per entry to a Scaleform array.
struct TextArrayBuilder
{
	uint32_t lambda_889f7d8b_op_call(TextEntry* a_entry);

	MenuHolder* menu;   // 00
	Value*      array;  // 08
};

uint32_t TextArrayBuilder::lambda_889f7d8b_op_call(TextEntry* a_entry)
{
	Value object;
	menu->movie->GFx_Movie_CreateObject(&object, 0, 0, 0);
	{
		Value text(a_entry->owner->text.GetText());
		object.SetMember("text", text);
	}
	array->PushBack(object);
	return 1;
}
}   // namespace f4m_140b22b50

// @f4 0x140b2eba0
// `anonymous namespace'::ComponentCountVerifyFunc::ComponentCountVerifyFunc   examinemenu.cpp:2786
namespace f4m_140b2ebb0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask   = VTC_ConvertBit | 0x0F
            };

            enum ValueType
            {
                VT_Undefined     = 0x00,
                VT_Null          = 0x01,
                VT_Boolean       = 0x02,
                VT_Int           = 0x03,
                VT_UInt          = 0x04,
                VT_Number        = 0x05,
                VT_String        = 0x06,
                VT_StringW       = 0x07,
                VT_Object        = 0x08,
                VT_Array         = 0x09,
                VT_DisplayObject = 0x0A
            };

            union ValueUnion
            {
                int32_t IValue;
                uint32_t UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apVal, void* apObj);
                void ObjectRelease(Value* apVal, void* apObj);
                bool SetMember(void* apData, const char* apName, const Value& arVal, bool abIsDobj);
                uint32_t GetArraySize(void* apData) const;
                bool GetElement(void* apData, uint32_t auiIdx, Value* apVal) const;
                bool SetElement(void* apData, uint32_t auiIdx, const Value& arVal);
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            Value(const Value& arSrc) : pObjectInterface(0), Type(arSrc.Type)
            {
                mValue = arSrc.mValue;
                DataAux = arSrc.DataAux;
                if (arSrc.IsManagedValue())
                {
                    AcquireManagedValue(arSrc);
                }
            }

            ~Value()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                Type = VT_Undefined;
            }

            ValueType GetType() const
            {
                return static_cast<ValueType>(Type & VTC_TypeMask);
            }

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            bool IsDisplayObject() const
            {
                return GetType() == VT_DisplayObject;
            }

            void ChangeType(ValueType aeType)
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                Type = aeType;
            }

            void SetUInt(uint32_t auiVal)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiVal;
            }

            uint32_t GetArraySize() const
            {
                return pObjectInterface->GetArraySize(mValue.pData);
            }

            bool GetElement(uint32_t auiIdx, Value* apVal) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIdx, apVal);
            }

            bool SetElement(uint32_t auiIdx, const Value& arVal)
            {
                return pObjectInterface->SetElement(mValue.pData, auiIdx, arVal);
            }

            bool SetMember(const char* apName, const Value& arVal)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arVal, IsDisplayObject());
            }

        private:
            void AcquireManagedValue(const Value& arSrc)
            {
                pObjectInterface = arSrc.pObjectInterface;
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
        };
    }
}

namespace
{
    class ComponentCountVerifyFunc
    {
    public:
        virtual ~ComponentCountVerifyFunc();

        ComponentCountVerifyFunc(
            Scaleform::GFx::Value& aCategoryList,
            Scaleform::GFx::Value& aComponentsEntryList);

        uint32_t uiMatchCount;
        Scaleform::GFx::Value CategoryList;
        Scaleform::GFx::Value ComponentsEntryList;
    };

    // src: PC_PDB_2019 0x140b2ebb0
    ComponentCountVerifyFunc::ComponentCountVerifyFunc(
        Scaleform::GFx::Value& aCategoryList,
        Scaleform::GFx::Value& aComponentsEntryList)
        : uiMatchCount(0),
          CategoryList(aCategoryList),
          ComponentsEntryList(aComponentsEntryList)
    {
        for (uint32_t i = 0; i < CategoryList.GetArraySize(); ++i)
        {
            Scaleform::GFx::Value accountedFor;
            Scaleform::GFx::Value currComponent;
            CategoryList.GetElement(i, &currComponent);
            accountedFor.SetUInt(0);
            currComponent.SetMember("accountedFor", accountedFor);
            CategoryList.SetElement(i, currComponent);
            Scaleform::GFx::Value currObj;
            ComponentsEntryList.GetElement(i, &currObj);
            currObj.SetMember("accountedFor", accountedFor);
        }
    }
}
}   // namespace f4m_140b2ebb0

// @f4 0x140b2f000
// `anonymous namespace'::RemoveUsedCountFunc::RemoveUsedCountFunc   examinemenu.cpp:2849
namespace f4m_140b2f010 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        class ArrVisitor {
        public:
            virtual ~ArrVisitor();
            virtual void Visit(unsigned int index, const Value& value) = 0;
        };

        void ObjectAddRef(Value* value, void* object);
    };

    enum ValueType { VTC_ManagedBit = 0x40 };
    union ValueUnion {
        void* pData;
    };

    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), DataAux(other.DataAux)
    {
        if (other.IsManagedValue()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

namespace {
using Scaleform::GFx::Value;

class RemoveUsedCountFunc : public Value::ObjectInterface::ArrVisitor {
public:
    RemoveUsedCountFunc(Value& arCategoryObject, Value& aEntryList, unsigned int auiFormID,
                        unsigned int auiCurrentlyProvided, int aiFilter);
    virtual ~RemoveUsedCountFunc();
    virtual void Visit(unsigned int index, const Value& value);

private:
    Value categoryObject;
    Value entryList;
    unsigned int formID;
    unsigned int currentlyProvided;
    int filter;
};

// src: PC_PDB_2019 0x140b2f010
RemoveUsedCountFunc::RemoveUsedCountFunc(Value& arCategoryObject, Value& aEntryList,
                                         unsigned int auiFormID, unsigned int auiCurrentlyProvided,
                                         int aiFilter)
    : categoryObject(arCategoryObject), entryList(aEntryList), formID(auiFormID),
      currentlyProvided(auiCurrentlyProvided), filter(aiFilter)
{
}
}
}   // namespace f4m_140b2f010

// @f4 0x140b2f4a0
// ExamineMenu::FXExamineMenu::~FXExamineMenu
namespace f4m_140b2f4b0 {
void BSTValueEventSource_dtor(void*);
void BSGFxShaderFXTarget_dtor(void*);

struct BSGFxShaderFXTarget
{
    uint8_t pad[0xb0];
    ~BSGFxShaderFXTarget()
    {
        BSGFxShaderFXTarget_dtor(this);
    }
};

struct FXExamineSubMenu : BSGFxShaderFXTarget
{
    BSGFxShaderFXTarget m_b0;
};

struct ShowingFeaturedItemVaultBoyEventSource
{
    uint8_t pad[0x18];
    ~ShowingFeaturedItemVaultBoyEventSource()
    {
        BSTValueEventSource_dtor(this);
    }
};

struct FXExamineMenu : BSGFxShaderFXTarget
{
    FXExamineSubMenu InventoryBase_mc;
    BSGFxShaderFXTarget PerkPanel0_mc;
    BSGFxShaderFXTarget PerkPanel1_mc;
    BSGFxShaderFXTarget FeaturedItemVaultboy_mc;
    BSGFxShaderFXTarget ItemName_tf;
    BSGFxShaderFXTarget LegendaryItemDescription_tf;
    BSGFxShaderFXTarget InventoryBracketBase_mc;
    BSGFxShaderFXTarget ModSlotBracketBase_mc;
    BSGFxShaderFXTarget ModBracketBase_mc;
    BSGFxShaderFXTarget ItemCardList_mc;
    BSGFxShaderFXTarget CurrentModsBase_mc;
    uint8_t timers[0x28];
    ShowingFeaturedItemVaultBoyEventSource ShowingFeaturedItemVaultBoy;

    ~FXExamineMenu();
};

FXExamineMenu::~FXExamineMenu()
{
}
}   // namespace f4m_140b2f4b0

// @f4 0x140b31ef0
// `anonymous namespace'::RemoveUsedCountFunc::Visit   examinemenu.cpp:2852
namespace f4m_140b31f00 {
namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_UInt = 0x04,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    union ValueUnion
    {
        double NValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        void* pData;
        bool BValue;
    };

    ObjectInterface* pObjectInterface;  // +0x00
    ValueType Type;                     // +0x08
    ValueUnion mValue;                  // +0x10
    size_t DataAux;                     // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

// The menu-side state the entries are counted against.
struct InventoryCountState
{
    uint8_t pad00[8];
    Scaleform::GFx::Value Root;      // +0x08
    Scaleform::GFx::Value ItemList;  // +0x28
    uint8_t pad48[4];
    uint32_t uReturnedCount;         // +0x4c
    uint32_t uFilterFlags;           // +0x50
};

void RemoveUsedCountFunc_Visit(InventoryCountState* state, unsigned int index, Scaleform::GFx::Value* entry)
{
    Scaleform::GFx::Value filterFlag;
    if (entry->GetMember("filterFlag", &filterFlag) && (state->uFilterFlags & filterFlag.GetUInt()))
    {
        Scaleform::GFx::Value invCount;
        Scaleform::GFx::Value usedCount;
        Scaleform::GFx::Value accountedFor;
        Scaleform::GFx::Value element;
        state->ItemList.GetElement(index, &element);
        entry->GetMember("invCount", &invCount);
        entry->GetMember("usedCount", &usedCount);
        invCount.SetUInt(invCount.GetUInt() + usedCount.GetUInt());
        usedCount.SetUInt(0);
        state->Root.GetMember("accountedFor", &accountedFor);
        accountedFor.SetUInt(accountedFor.GetUInt() - state->uReturnedCount);
        element.SetMember("usedCount", usedCount);
        element.SetMember("invCount", invCount);
        state->Root.SetMember("accountedFor", accountedFor);
    }
}
}   // namespace f4m_140b31f00
