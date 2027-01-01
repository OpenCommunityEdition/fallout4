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

// @f4 0x140b19850
// ExamineMenu::CreateAutoBuildArray   examinemenu.cpp:3441
namespace f4m_140b19860 {
class BGSConstructibleObject;
class TESForm;
class TESBoundObject;
class ScrapHeap;
class ExamineMenu;

namespace Scaleform {
namespace GFx {
class Value;
}
}

namespace BGSTypedFormValuePair {
union SharedVal;
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// The shared base declaration does not yet expose these members.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}
    const T& operator*() const { return *element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }

private:
    const T* element;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }

    typedef BSTArrayConstIterator<T> const_iterator;
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    const_iterator begin() const
    {
        if (!this->size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        if (!this->size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSInventoryList {
    uint64_t inventoryState[0x80 / sizeof(uint64_t)];
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > RequiredItems;
typedef BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > AvailableComponents;

class WorkbenchMenuBase {
public:
    bool GenerateBestRecipe(RequiredItems* required, const BGSInventoryList& inventory,
                            AvailableComponents& available);

protected:
    struct ModChoiceData {
        TESForm* result;
        BGSConstructibleObject* recipe;
        RequiredItems* requiredItems;
        uint64_t conditionState[4];
    };

    uint64_t menuState[0x250 / sizeof(uint64_t)];
    BGSInventoryList optimizedAutoBuildInventory;
    BSTArray<ModChoiceData> modChoices;
    unsigned int selectedModChoice;
};

// The out-of-line call operator of the component visitor.
struct AutoBuildVisitor {
    ExamineMenu* menu;
    const AvailableComponents* available;
    unsigned int* satisfiedCount;
    Scaleform::GFx::Value* output;
    bool* visitedComponent;

    BSContainer::ForEachResult operator()(TESForm* form, unsigned int requiredCount) const;
};

extern "C" BSContainer::ForEachResult lambda_9c81b566_op_call(const AutoBuildVisitor& visitor, TESForm* form,
                                                     unsigned int requiredCount);

union BGSTypedFormValuePair::SharedVal {
    unsigned int count;
    float value;
};

inline BSContainer::ForEachResult AutoBuildVisitor::operator()(TESForm* form, unsigned int requiredCount) const
{
    return lambda_9c81b566_op_call(*this, form, requiredCount);
}

namespace BGSTypedFormValuePair {
template <class Visitor>
void ForEachPair(const Visitor& visitor, const RequiredItems* items)
{
    if (!items)
        return;

    for (const auto& item : *items) {
        if (visitor(item.first, item.second.count) == BSContainer::kStop)
            break;
    }
}
}

class ExamineMenu : public WorkbenchMenuBase {
public:
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value& output);
};

// src: PC_PDB_2019 0x140b19860
unsigned int ExamineMenu::CreateAutoBuildArray(Scaleform::GFx::Value& output)
{
    unsigned int satisfiedCount = 0;
    if (modChoices[selectedModChoice].recipe) {
        AvailableComponents available;
        GenerateBestRecipe(modChoices[selectedModChoice].requiredItems, optimizedAutoBuildInventory, available);

        bool visitedComponent = false;
        AutoBuildVisitor visitor;
        visitor.menu = this;
        visitor.available = &available;
        visitor.satisfiedCount = &satisfiedCount;
        visitor.visitedComponent = &visitedComponent;
        const RequiredItems* requiredItems = modChoices[selectedModChoice].requiredItems;
        visitor.output = &output;
        BGSTypedFormValuePair::ForEachPair(visitor, requiredItems);
    }
    return satisfiedCount;
}
}   // namespace f4m_140b19860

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

// @f4 0x140b1ada0
// ExamineMenu::OnVirtualKeyboardCancel   examinemenu.cpp:860
namespace f4m_140b1adb0 {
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

// The game's input mapping.  src: modding community (Buffout 4 PDB)
class ControlMap {
public:
    // ControlMap::SetTextEntryMode  // src: modding community (Buffout 4 PDB)
    void ControlMap_SetTextEntryMode(bool on);
};

// The input mapping.  src: reasoned
extern ControlMap* DAT_1459da210;

// The workbench menu.  src: RTTI
class ExamineMenu {
public:
    // ExamineMenu::OnVirtualKeyboardCancel  // src: modding community (Buffout 4 PDB)
    void OnVirtualKeyboardCancel();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    uint8_t pad040[0x5ab];  // src: reasoned (the flag is at +0x5eb)
    bool virtualKeyboardOpen;
    uint8_t pad5ec[0x109];  // src: reasoned (the name is at +0x6f5)
    char editName[1];
};

// Ends the name edit after the virtual keyboard was cancelled.
void ExamineMenu::OnVirtualKeyboardCancel()
{
    Scaleform::GFx::Value arg(static_cast<const char*>(editName));
    menuObj.Invoke("CancelVirtualKeyboardNameEdit", 0, &arg, 1);
    virtualKeyboardOpen = false;
    DAT_1459da210->ControlMap_SetTextEntryMode(false);
}
}   // namespace f4m_140b1adb0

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

// @f4 0x140b1b270
// ExamineMenu::GetSelectedIndex   examinemenu.cpp:2352
namespace f4m_140b1b280 {
namespace Scaleform {
namespace GFx {

class Value;

class ObjectInterface {
public:
    bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
    void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
};

class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    __forceinline Value() : objectInterface(0), type(VT_Undefined) {}
    __forceinline ~Value() {
        if (IsManagedValue()) {
            objectInterface->Value_ObjectInterface_ObjectRelease(this, data);
        }
    }
    __forceinline ValueType GetType() const {
        return static_cast<ValueType>(type & VTC_TypeMask);
    }
    __forceinline bool IsManagedValue() const {
        return ((type >> 6) & 1) != 0;
    }
    __forceinline bool IsDisplayObject() const {
        return GetType() == VT_DisplayObject;
    }
    __forceinline bool IsInt() const {
        return GetType() == VT_Int;
    }
    __forceinline int32_t GetInt() const {
        return intValue;
    }
    __forceinline bool GetMember(const char* name, Value* value) const {
        return objectInterface->Value_ObjectInterface_GetMember(data, name, value, IsDisplayObject());
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    union {
        void* data;
        int32_t intValue;
    };
};

}
}

struct Menu {
    int32_t ExamineMenu_GetSelectedIndex();

    uint8_t unk000[0x488];
    Scaleform::GFx::Value list;
};

// Returns the list's selectedIndex, or -1.
int32_t Menu::ExamineMenu_GetSelectedIndex() {
    Scaleform::GFx::Value value;
    list.GetMember("selectedIndex", &value);
    return value.IsInt() ? value.GetInt() : -1;
}
}   // namespace f4m_140b1b280

// @f4 0x140b1b300
// ExamineMenu::FindWeaponMods   examinemenu.cpp:1578
namespace f4m_140b1b310 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class First, class Second>
struct BSTTuple
{
    template <class OtherFirst, class OtherSecond>
    BSTTuple(const BSTTuple<OtherFirst, OtherSecond>& arOther) : first(arOther.first), second(arOther.second) {}

    First first;
    Second second;
};

class BGSKeyword;
class BGSObjectInstanceExtra;
class ExamineMenu;
class ExtraDataList;
class NiAVObject;
class TESBoundObject;

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform GFx 4 SDK (GFx::Value, 0x20 bytes)
        class Value
        {
        public:
            enum ValueType
            {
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
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            // src: Scaleform GFx 4 SDK (GFx::Value::ObjectInterface)
            class ObjectInterface
            {
            public:
                bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
                bool RemoveElements(void* pdata, unsigned idx, int count);
                unsigned GetArraySize(void* pdata) const;
                void ObjectRelease(Value* val, void* pobj);
            };

            union ValueUnion
            {
                int IValue;
                bool BValue;
                const char* pString;
                void* pData;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            ~Value()
            {
                ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            // The managed bit, read as bit 6 of the type.
            bool IsManagedValue() const { return (static_cast<unsigned char>(static_cast<unsigned int>(Type) >> 6) & 1) != 0; }

            bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
            unsigned GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }
            bool RemoveElements(unsigned idx, int count = -1) { return pObjectInterface->RemoveElements(mValue.pData, idx, count); }
            bool ClearElements() { return RemoveElements(0); }

            void ReleaseManagedValue()
            {
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
            }

            ObjectInterface* pObjectInterface;   // 0x00
            ValueType Type;                      // 0x08
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };

        // src: Scaleform GFx 4 SDK (GFx::Movie)
        class Movie
        {
        public:
            void GFx_Movie_CreateObject(Value* pval, const char* className, const Value* pargs, unsigned nargs);   // creates an object
        };
    }
}

// src: PC_PDB_2019 (BGSTypedKeywordValueArray)
template <int kType>
class BGSTypedKeywordValueArray
{
public:
    template <class F>
    void ForEachKeyword(F& arFunctor) const;
};

// src: PC_PDB_2019 (BGSAttachParentArray: a form component, its keywords at 0x8)
class BGSAttachParentArray
{
public:
    virtual ~BGSAttachParentArray();

    BGSTypedKeywordValueArray<2> kKeywords;
};

enum
{
    ATTACH_PARENT_ARRAY_COMPONENT = 0x41505041,   // 'APPA'
};

BGSAttachParentArray* TESForm_GetFormComponent(TESBoundObject* apForm, unsigned int auiType);   // TESForm::GetFormComponent

// The sort lambda in ExamineMenu.cpp: orders slot entries by their keywords.
struct SlotSortLambda
{
};

// Inserts the slots of a keyword into the menu's sorted slot list.
struct KeywordNodeClosure
{
    ExamineMenu* pMenu;
    SlotSortLambda* pSort;
};

// The lambdas of the instance extra walk, innermost capture first.
struct ModKeywordLambda
{
    BGSAttachParentArray** ppArray;
    KeywordNodeClosure* pSortedInsertFunctor;
};

struct ModDataLambda
{
    bool* pbFound;
    ModKeywordLambda* pKeywordLambda;
};

struct ModIndexLambda
{
    ModDataLambda* pDataLambda;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void BGSObjectInstanceExtra_ForEachModIndexData(ModIndexLambda& arFunctor);   // BGSObjectInstanceExtra::ForEachModIndexData<lambda>
};

// The lambda in ExamineMenu.cpp that adds one slot to the entry list: what it captures, and its call operator.
struct SlotEntryLambda
{
    SlotEntryLambda(ExamineMenu* apMenu, const BGSKeyword*& arpNullModKeyword, Scaleform::GFx::Value& arEntryList)
        : pMenu(apMenu), ppNullModKeyword(&arpNullModKeyword), pEntryList(&arEntryList)
    {
    }

    BSContainer::ForEachResult lambda_a26b14a3_op_call(const BSTTuple<const NiAVObject*, const BGSKeyword*>& arSlot) const;   // its operator()
    BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arSlot) const { return lambda_a26b14a3_op_call(arSlot); }

    ExamineMenu* pMenu;
    const BGSKeyword** ppNullModKeyword;
    Scaleform::GFx::Value* pEntryList;
};

extern const char DAT_142d1a378[];   // "text"
extern const char DAT_142d1a3c0[];   // "filterFlag"
extern const char DAT_142d1bcb0[];   // "entryList"
extern const char DAT_142d1bcd0[];   // "noScroll"
extern const char DAT_142d1cb94[];   // "$None"
extern const char DAT_142d1cba0[];   // "filterer"
extern const char DAT_142d1cbb0[];   // "itemFilter"
extern const BGSKeyword* DAT_1458e2fe0;   // the keyword of the "no mod" entry

// src: PC_PDB_2019 (WorkbenchMenuBase: its movie at 0x40)
class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30();

    char cMenuHead[0x38];
    Scaleform::GFx::Movie* pMovie;
    char cMenuBody[0x340 - 0x48];
};

// src: PC_PDB_2019 (ExamineMenu: its fields up to InspectMode)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual void FindWeaponMods(TESBoundObject* apObj, Scaleform::GFx::Value& arModList);   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37();
    virtual BGSObjectInstanceExtra* unresolved_vfunc_38();   // slot 38 (+0x130): the instance extra of the examined item
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140): highlights the current slot object

public:
    // Looks for the slot of a keyword and counts the slots before it.
    struct FindSlotFunctor
    {
        BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arSlot) const
        {
            if (arSlot.second == pKeyword)
                return BSContainer::Stop;
            ++pMenu->uiSlotObjectIndex;
            return BSContainer::Continue;
        }

        ExamineMenu* pMenu;
        const BGSKeyword* pKeyword;
    };

    char ComponentFunctor[0x28];                                        // 0x340
    int eInspectModeState;                                              // 0x368
    unsigned int InventorySource;                                       // 0x36c
    char InvInterface[0x80];                                            // 0x370
    unsigned int hModItem;                                              // 0x3f0
    unsigned int ModStack;                                              // 0x3f4
    char ScrappableItemsMap[0x30];                                      // 0x3f8
    BSTArray<BSTTuple<TESBoundObject*, unsigned int> > ScrappingArrayA; // 0x428
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;    // 0x440
    ExtraDataList* spExtraDataList;                                     // 0x458
    unsigned int uiSlotObjectIndex;                                     // 0x460
    Scaleform::GFx::Value ButtonAnimBase;                               // 0x468
    Scaleform::GFx::Value ItemList;                                     // 0x488
    Scaleform::GFx::Value ItemNameTextField;                            // 0x4a8
    Scaleform::GFx::Value ItemInfoList;                                 // 0x4c8
    Scaleform::GFx::Value ModChoiceList;                                // 0x4e8
    Scaleform::GFx::Value ModSlotList;                                  // 0x508
    Scaleform::GFx::Value CurrentModsList;                              // 0x528
    void* ModdedInventoryItem[2];                                       // 0x548
    bool bQueueItemHighlight;                                           // 0x558
    float ZoomDistance;                                                 // 0x55c
    float LastFrameDelta;                                               // 0x560
    float MenuCursorLeftPct;                                            // 0x564
    float MenuCursorRightPct;                                           // 0x568
    float MenuCursorTopPct;                                             // 0x56c
    float MenuCursorBottomPct;                                          // 0x570
    BSTArray<void*> QueuedSoundArray;                                   // 0x578
    void* hattachPointSource3D;                                         // 0x590
    const void* pNullMod;                                               // 0x598
    Scaleform::GFx::Value RequirementsList;                             // 0x5a0
    Scaleform::GFx::Value ItemSelectList;                               // 0x5c0
    const BGSKeyword* pKeyword;                                         // 0x5e0
    bool bQueueChangeCameraPosition;                                    // 0x5e8
    bool bReturnToInspect;                                              // 0x5e9
    bool bHighlightStoredItem;                                          // 0x5ea
    bool bTextEntry;                                                    // 0x5eb
    bool bVirtualKeyboardPendingEvt;                                    // 0x5ec
    bool InspectMode;                                                   // 0x5ed
};

// Collects the mod slots of an object and fills the mod list of the menu with them.
// src: PC_PDB_2019 0x140b1b310
void ExamineMenu::FindWeaponMods(TESBoundObject* apObj, Scaleform::GFx::Value& arModList)
{
    SlotSortLambda lambda;
    KeywordNodeClosure sortedInsertFunctor = { this, &lambda };
    BGSAttachParentArray* parray = TESForm_GetFormComponent(apObj, ATTACH_PARENT_ARRAY_COMPONENT);
    if (parray)
        parray->kKeywords.ForEachKeyword(sortedInsertFunctor);
    BGSObjectInstanceExtra* pextra = unresolved_vfunc_38();
    if (pextra)
    {
        bool bfound = false;
        ModKeywordLambda keywordLambda = { &parray, &sortedInsertFunctor };
        ModDataLambda dataLambda = { &bfound, &keywordLambda };
        ModIndexLambda indexLambda = { &dataLambda };
        pextra->BGSObjectInstanceExtra_ForEachModIndexData(indexLambda);
    }

    if (pKeyword && bHighlightStoredItem)
    {
        uiSlotObjectIndex = 0;
        FindSlotFunctor find = { this, pKeyword };
        SlotObjects.ForEach(find);
        if (uiSlotObjectIndex >= SlotObjects.size)
            uiSlotObjectIndex = 0;
        if (SlotObjects.size)
            unresolved_vfunc_40();
        bHighlightStoredItem = false;
        pKeyword = 0;
    }
    else if (SlotObjects.size > uiSlotObjectIndex)
    {
        unresolved_vfunc_40();
    }

    const BGSKeyword* pinspectMenuNullModKeyword = InspectMode ? DAT_1458e2fe0 : 0;
    Scaleform::GFx::Value entryList;
    if (arModList.GetMember(DAT_142d1bcb0, &entryList))
    {
        entryList.ClearElements();
        SlotObjects.ForEach(SlotEntryLambda(this, pinspectMenuNullModKeyword, entryList));
        if (InspectMode && entryList.GetArraySize() == 0)
        {
            Scaleform::GFx::Value obj;
            pMovie->GFx_Movie_CreateObject(&obj, 0, 0, 0);
            obj.SetMember(DAT_142d1a378, DAT_142d1cb94);
            obj.SetMember(DAT_142d1bcd0, !InspectMode);
            obj.SetMember(DAT_142d1a3c0, 1);
            entryList.PushBack(obj);
        }
    }

    Scaleform::GFx::Value filterer;
    arModList.GetMember(DAT_142d1cba0, &filterer);
    filterer.SetMember(DAT_142d1cbb0, 1);
    arModList.SetMember(DAT_142d1bcb0, entryList);
}
}   // namespace f4m_140b1b310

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

// @f4 0x140b1bd90
// ExamineMenu::CreatePropertyModList   examinemenu.cpp:3583
namespace f4m_140b1bda0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();

class TESBoundObject;
class BGSObjectInstanceExtra;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class DynamicMemoryManagementPol;
template <class T, int Max, class Policy> class BSStringT {
public:
  bool Set(const char *, unsigned __int64);
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  BSStringT(const char *s) : pString(0), sLen(0), sMaxLen(0) { Set(s, 0); }
  ~BSStringT() {
    char *buffer = pString;
    if (buffer) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
      MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
      pString = 0;
    }
  }
  unsigned Length() const {
    unsigned n;
    if (sLen == 0xffff) {
      unsigned __int64 k = (unsigned __int64)-1;
      do
        ++k;
      while (pString[k]);
      n = (unsigned)k;
    } else {
      n = sLen;
    }
    return n;
  }
  char *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
namespace BGSMod {
namespace Property {
class BridgeI;
}
} // namespace BGSMod
using BGSMod::Property::BridgeI;
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T> class BSScrapArray;
class ExamineMenu {
public:
  struct PropertyModInfo;
  typedef BSTTuple<BSString, PropertyModInfo> ModTuple;

protected:
  void CreatePropertyModList(BGSObjectInstanceExtra *, const BridgeI *,
                             BSScrapArray<ModTuple> &, TESBoundObject *, bool);

public:
  struct PropertyModInfo {
    PropertyModInfo() : Label(""), Value("") {}
    ~PropertyModInfo();
    BSString Label;
    BSString Value;
    int iValue;
    float fValue;
    float fMultBy;
    bool bMult;
  };
};

typedef ExamineMenu::ModTuple ModTuple;

struct SpData {
  SpData() : ptr(0) {}
  ~SpData() {
    TBO_InstanceData *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  TBO_InstanceData *ptr;
};

struct PropValue {
  unsigned type;
  union {
    float f;
    int i;
    const char *s;
    void *p;
  } v;
};

namespace BGSMod {
namespace Property {
class BridgeI {
public:
  struct Methods {
    unsigned (*GetCount)(const BridgeI *);
    void *slots1And2[2];
    const char *(*GetName)(const BridgeI *, unsigned);
    void *slot4;
    float (*GetScale)(const BridgeI *, unsigned);
    void *slots6Through9[4];
    bool (*GetValue)(const BridgeI *, unsigned, TBO_InstanceData *,
                     PropValue &);
  };
  const Methods *methods;
};
} // namespace Property
} // namespace BGSMod

typedef BSScrapArray<ModTuple> ScrapArray;
extern unsigned BSTArray_Add(ScrapArray *self, const ModTuple &aValue);

struct PropertyDataVisitor {
  ExamineMenu *self;
  TBO_InstanceData **ppdata;
};
struct ModOnlyVisitor {
  bool *pFlag;
  PropertyDataVisitor *a;
};
struct ModVisitor {
  ModOnlyVisitor *b;
};
struct PropertyListVisitor {
  TBO_InstanceData **ppdata;
  const BridgeI **ppbridge;
  ScrapArray *arr;
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_2(BGSObjectInstanceExtra *self, ModVisitor *fn);
extern void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(BGSObjectInstanceExtra *self, PropertyListVisitor *fn,
                          TESBoundObject *apObject, bool abFlag);
extern void BGSObjectInstanceExtra_CreateBaseInstanceData(BGSObjectInstanceExtra *self,
                          TESBoundObject *apObject, SpData &arpInstanceData);

// src: PC_PDB_2019 0x140b1bda0
void ExamineMenu::CreatePropertyModList(BGSObjectInstanceExtra *pmodextra,
                                        const BridgeI *pbridge,
                                        ScrapArray &tmpArray,
                                        TESBoundObject *apObject,
                                        bool abModOnly) {
  if (abModOnly) {
    TBO_InstanceData *pmod = 0;
    if (pmodextra) {
      PropertyDataVisitor a = {this, &pmod};
      ModOnlyVisitor b = {&abModOnly, &a};
      ModVisitor c = {&b};
      abModOnly = false;
      BGSObjectInstanceExtra_ForEachModIndexData_2(pmodextra, &c);
      if (pmod) {
        PropertyListVisitor d = {&pmod, &pbridge, &tmpArray};
        BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(pmodextra, &d, apObject, true);
      }
    }
  } else if (pmodextra) {
    SpData spdata;
    BGSObjectInstanceExtra_CreateBaseInstanceData(pmodextra, apObject, spdata);
    unsigned count = pbridge->methods->GetCount(pbridge);
    for (unsigned i = 0; i < count; ++i) {
      PropValue kvalue;
      kvalue.type = 0xff;
      kvalue.v.p = 0;
      if (!pbridge->methods->GetValue(pbridge, i, spdata.ptr, kvalue))
        continue;
      ModTuple modInfo;
      const BridgeI::Methods *methods = pbridge->methods;
      modInfo.second.iValue = INT_MAX;
      modInfo.second.fValue = FLT_MAX;
      modInfo.second.fMultBy = FLT_MAX;
      modInfo.second.bMult = false;
      modInfo.first.Set(methods->GetName(pbridge, i), 0);
      float scale = pbridge->methods->GetScale(pbridge, i);
      int type = kvalue.type;
      switch (type) {
      case 0:
        modInfo.second.fValue = kvalue.v.f * scale;
        break;
      case 1:
        modInfo.second.fValue = (float)kvalue.v.i * scale;
        break;
      case 2:
        modInfo.second.Value.Set(kvalue.v.s, 0);
        break;
      default:
        continue;
      }
      if (modInfo.first.Length() != 0)
        BSTArray_Add(&tmpArray, modInfo);
    }
  }
}
}   // namespace f4m_140b1bda0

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

// @f4 0x140b1cc80
// ExamineMenu::RecursiveWeaponTree   examinemenu.cpp:2020
namespace f4m_140b1cc90 {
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

    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

class NiNode;

// A Gamebryo object with a name and extra data.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the name at +10)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // The object as a node, or null.  src: modding community (CommonLibF4 NiObject::IsNode)
    virtual NiNode* IsNode();

    // src: PC_PDB_2019 (bound name)
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    const BSFixedString& GetName() const { return m_kName; }

    uint8_t pad08[8];
    BSFixedString m_kName;     // +10
};
// An object of the scene graph.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiObjectNET {
};
// An array of Gamebryo objects.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }

    T* m_pBase;                // +08
    uint16_t m_usMaxSize;      // +10
    uint16_t m_usSize;         // +12
};
// A smart pointer to an object with a reference count.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
// A node of the scene graph with children.  src: PC_PDB_2019 (class name and field names)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

    uint8_t pad18[0x108];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // +120
};

// The name of the extra data that keeps a part out of the VATS highlight.  src: reasoned
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

// A part of the examined item that VATS can highlight.  src: PC_PDB_2019 (class name)
class VatsEffectTarget {
public:
    // src: PC_PDB_2019 (bound names)
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    long refCount;
    uint8_t pad04[0xa4];
};

// The reference count policy of an object that holds its own count.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
};
// A counted pointer; the last release deletes the object.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* rhs) : ptr(rhs)
    {
        if (ptr) {
            RefManager<T>::Acquire(ptr);
        }
    }
    ~BSTSmartPointer()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            delete old;
        }
    }
    T* ptr;
};

// The VATS highlight of the examined item.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void RecursiveWeaponTree(NiNode* apNode);
};

// Walks the item's scene graph and makes a VATS highlight target of each leaf, skipping objects marked to be left
// out and nodes whose names start with "P-".  src: PC_PDB_2019 0x140b1cc90
void ExamineMenu::RecursiveWeaponTree(NiNode* apNode)
{
    for (unsigned int i = 0; i < apNode->GetArrayCount(); ++i) {
        NiAVObject* child = apNode->GetAt(i);
        if (child) {
            NiNode* node = child->IsNode();
            if (!child->GetExtraData(BSConnectPoint_ChildOrigin_TagS)) {
                bool isPartNode = node && strlen(node->GetName().QString()) > 2 && node->GetName().QString()[0] == 'P' &&
                                  node->GetName().QString()[1] == '-';
                if (!node) {
                    BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(child));
                    VatsEffectControl::AddTarget(sptarget);
                } else if (!isPartNode) {
                    RecursiveWeaponTree(node);
                }
            }
        }
    }
}
}   // namespace f4m_140b1cc90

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

// @f4 0x140b1d650
// ExamineMenu::CreateModdedInventoryItem   examinemenu.cpp:3767
namespace f4m_140b1d660 {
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

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    // src: PC_PDB_2019 (bound name)
    const BSTSmartPointer& operator=(T* rhs);
    T* ptr;
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name); size src: reasoned (0x28)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound names)
    ExtraDataList();
    void CopyList(const ExtraDataList* source);

    uint8_t pad00[0x28];
};

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kAMMO = 0x2c,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    const ExtraDataList* GetExtraDataAt(unsigned int index) const;
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x18];
        BSTSmartPointer<ExtraDataList> spExtra;   // +18
        unsigned int count;                       // +20
    };

    // Sets the object, the count and the extra data of the item.  src: reasoned
    void Set(TESBoundObject* newObject, unsigned int count, ExtraDataList* extra)
    {
        object = newObject;
        if (stackData) {
            stackData->count = count;
        }
        if (stackData) {
            stackData->spExtra = extra;
        }
    }

    TESBoundObject* object;   // +00
    Stack* stackData;         // +08
};

class InventoryUserUIInterfaceEntry;

// The lambda that adds up the counts of an entry's stacks, written as a class named after its type (lambda types
// cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_2b82c6cd2b376296f24f961b4c377aaf_ {
    unsigned int& count;
};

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
    // InventoryUserUIInterfaceEntry::ForEachEntryStack<lambda>  // src: PC_PDB_2019 0x140b2b9a0
    void InventoryUserUIInterfaceEntry_ForEachEntryStack(_lambda_2b82c6cd2b376296f24f961b4c377aaf_& functor) const;

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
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
    uint8_t pad08[0x368];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void CreateModdedInventoryItem();
    int GetSelectedIndex() const;

public:
    InventoryUserUIInterface InvInterface;               // +370  src: PC_PDB_2019 (field names)
    uint8_t pad3F0[0x68];
    BSTSmartPointer<ExtraDataList> spExtraDataList;      // +458
    uint8_t pad460[0xe8];
    BGSInventoryItem ModdedInventoryItem;                // +548
};

// Builds the item the menu modifies from the selected entry: its object, a copy of the first stack's extra data
// and the count (every stack's count for ammunition, otherwise 1).
// src: PC_PDB_2019 0x140b1d660
void ExamineMenu::CreateModdedInventoryItem()
{
    const InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry.handle);
    if (item) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraDataList), 0, false);
        ExtraDataList* extra = memory ? new (memory) ExtraDataList : 0;
        if (item->GetExtraDataAt(entry.GetFirstStack())) {
            extra->CopyList(item->GetExtraDataAt(entry.GetFirstStack()));
        }
        unsigned int count = 0;
        if (item->object && item->object->formType == kAMMO) {
            count = 0;
            _lambda_2b82c6cd2b376296f24f961b4c377aaf_ lambda = { count };
            entry.InventoryUserUIInterfaceEntry_ForEachEntryStack(lambda);
        } else {
            count = 1;
        }
        ModdedInventoryItem.Set(item->object, count,
            extra ? extra : const_cast<ExtraDataList*>(item->GetExtraDataAt(entry.GetFirstStack())));
    } else {
        ModdedInventoryItem.Set(0, 0, spExtraDataList.ptr);
    }
}
}   // namespace f4m_140b1d660

// @f4 0x140b1daf0
// ExamineMenu::UpdateItemSelectList   examinemenu.cpp:2720
namespace f4m_140b1db00 {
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
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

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
};
}  // namespace GFx
}  // namespace Scaleform

class TESForm;

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A form and a count, as kept in a recipe's component list.  src: PC_PDB_2019 (class name BSTTuple)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// A list of components.  src: reasoned (a BSTArray: data +0, capacity +8, size +10)
struct ComponentArray {
    typedef BSTTuple<TESForm*, unsigned int> value_type;
    value_type* begin() const { return size == 0 ? 0 : data; }
    value_type* end() const { return size == 0 ? 0 : data + size; }
    value_type* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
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
        uint8_t pad00[0x10];
        ComponentArray* requiredItems;           // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
};

class ExamineMenu;

// The lambda that adds one required component to the lists, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_a53904bf36f58ee2e3a05f6d6e838a85_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value* itemArray;
    int* uicount;
    Scaleform::GFx::Value* categoryName;
    BSContainer::ForEachResult operator()(TESForm* form, unsigned int number) { return lambda_a53904bf_op_call(form, number); }
    // _lambda_a53904bf36f58ee2e3a05f6d6e838a85_::operator()  // src: PC_PDB_2019 0x140b25290
    BSContainer::ForEachResult lambda_a53904bf_op_call(TESForm* form, unsigned int number);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    void UpdateItemSelectList();

    uint8_t pad2F0[0x2b0];
    Scaleform::GFx::Value RequirementsList;      // +5A0  src: PC_PDB_2019 (field name)
    Scaleform::GFx::Value ItemSelectList;        // +5C0  src: PC_PDB_2019 (field name)
};

// Lists the components the selected modification needs and passes them, with the category names and the item
// filter of the selected category, to the item selection list.
// src: PC_PDB_2019 0x140b1db00
void ExamineMenu::UpdateItemSelectList()
{
    if (modChoiceArray.size > 0) {
        int uicount = 0;
        Scaleform::GFx::Value itemArray;
        Scaleform::GFx::Value categoryName;
        uiMovie->CreateArray(&itemArray);
        uiMovie->CreateArray(&categoryName);
        {
            _lambda_a53904bf36f58ee2e3a05f6d6e838a85_ lambda = { this, &itemArray, &uicount, &categoryName };
            if (modChoiceIndex < modChoiceArray.size) {
                ComponentArray* items = modChoiceArray.data[modChoiceIndex].requiredItems;
                if (items) {
                    BSContainer::ForEachResult result = BSContainer::kContinue;
                    ComponentArray::value_type* it = items->begin();
                    ComponentArray::value_type* end = items->end();
                    for (; it != end; ++it) {
                        result = lambda(it->first, it->second);
                        if (result == BSContainer::kStop) {
                            break;
                        }
                    }
                }
            }
        }
        Scaleform::GFx::Value selectedIndex;
        RequirementsList.GetMember("selectedIndex", &selectedIndex);
        Scaleform::GFx::Value filterer;
        ItemSelectList.GetMember("filterer", &filterer);
        int selected = selectedIndex.GetInt();
        int index = 0;
        if (selected >= 0) {
            index = selected;
        }
        filterer.SetMember("itemFilter", Scaleform::GFx::Value(1 << index));
        ItemSelectList.SetMember("filterer", filterer);
        ItemSelectList.SetMember("entryList", itemArray);
        ItemSelectList.SetMember("CategoryNameList", categoryName);
    }
}
}   // namespace f4m_140b1db00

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

// @f4 0x140b1ec20
// ExamineMenu::ConsumeSelectedItems   examinemenu.cpp:3402
namespace f4m_140b1ec30 {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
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
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return static_cast<T*>(data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};


class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSSoundDescriptorForm;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RecipeComponentArray;

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    uint8_t pad00[0x80];
};

// The workbench helpers.  src: PC_PDB_2019 (namespace name)
namespace nsWorkbenchUtils {
    // src: PC_PDB_2019 (bound name)
    void GiveSpareChangeToPlayer(RecipeComponentArray* requiredItems,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& usedItems, TESObjectREFR& container, bool silent);
}

// The player.  src: PC_PDB_2019 (PlayerCharacter* pinstanceS)
extern TESObjectREFR* pPlayer;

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
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name, virtual order and layout)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        const void* mod;                         // +00
        void* recipe;                            // +08
        RecipeComponentArray* requiredItems;     // +10
        uint8_t pad18[0x20];
    };

    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    // The selected modification, if any.  src: reasoned (it returns the entry of ModChoiceArray at
    // uiModChoiceIndex)
    virtual ModChoiceData* GetCurrentModChoiceData();

    // src: PC_PDB_2019 (bound names)
    bool GenerateBestRecipe(RecipeComponentArray* requiredItems, const BGSInventoryList& inventory,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& itemsToUse);
    void QueueCraftingComponent(TESForm* component);
    void StartCraftingSoundLoop(const BGSSoundDescriptorForm* sound);

protected:
    // src: PC_PDB_2019 (bound names)
    void RemoveItemFromWorkshopContainers(TESBoundObject* object, unsigned int count);
    void UpdateOptimizedAutoBuildInv();

public:
    uint8_t pad08[0xe0];
    TESObjectREFR* spWorkbenchContainerRef;     // +E8  (a NiPointer<TESObjectREFR>)
    uint8_t padF0[0x160];
    BGSInventoryList OptimizedAutoBuildInv;     // +250
    uint8_t pad2D0[0x70];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm* apConsumeSound);
};

// Uses up the components of the selected recipe: picks the best items for it, gives back the spare change, removes
// the items from the workshop containers, queues the crafting sounds of the components and refreshes the
// auto-build inventory.
// src: PC_PDB_2019 0x140b1ec30
void ExamineMenu::ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm* apConsumeSound)
{
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > itemsToUse;
    GenerateBestRecipe(GetCurrentModChoiceData()->requiredItems, OptimizedAutoBuildInv, itemsToUse);
    TESObjectREFR* container = spWorkbenchContainerRef ? spWorkbenchContainerRef : pPlayer;
    nsWorkbenchUtils::GiveSpareChangeToPlayer(GetCurrentModChoiceData()->requiredItems, itemsToUse, *container, false);
    BSTTuple<TESBoundObject*, unsigned int>* it = itemsToUse.begin();
    BSTTuple<TESBoundObject*, unsigned int>* last = itemsToUse.end();
    for (; it != last; ++it) {
        RemoveItemFromWorkshopContainers(it->first, it->second);
    }
    RecipeComponentArray* components = GetCurrentModChoiceData()->requiredItems;
    if (components) {
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = components->begin();
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = components->end();
        for (; it != end; ++it) {
            QueueCraftingComponent(it->first);
        }
    }
    if (apConsumeSound) {
        StartCraftingSoundLoop(apConsumeSound);
    }
    UpdateOptimizedAutoBuildInv();
}
}   // namespace f4m_140b1ec30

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

// @f4 0x140b1fef0
// ExamineMenu::SetFilter   examinemenu.cpp:4127
namespace f4m_140b1ff00 {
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
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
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

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }
    T* ptr;
};
class TESObjectREFR;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem;

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound name)
    int GetFilterFlag() const;
    // The entry's stack at an index.  src: reasoned
    unsigned int GetStack(unsigned int index) const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[index];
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

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    const InventoryUserUIInterfaceEntry* begin() const { return entryCount == 0 ? 0 : entries; }
    const InventoryUserUIInterfaceEntry* end() const { return entryCount == 0 ? 0 : entries + entryCount; }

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
    uint8_t pad08[0x2f0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetInventoryFilterFlag();

    NiPointer<TESObjectREFR> spWorkbenchRef;          // +2F8
    uint8_t pad300[0x40];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void SetFilter();

public:
    uint8_t pad340[0x30];
    InventoryUserUIInterface InvInterface;            // +370  src: PC_PDB_2019 (field names)
    unsigned int hModItem;                            // +3F0
    unsigned int ModStack;                            // +3F4
    uint8_t pad3F8[0x90];
    Scaleform::GFx::Value ItemList;                   // +488
};

// Sets the item list's filter: the workbench's filter, or, away from a workbench, the filter of the entry that holds
// the item being modified.
// src: PC_PDB_2019 0x140b1ff00
void ExamineMenu::SetFilter()
{
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    int filterFlag = GetInventoryFilterFlag();
    const InventoryUserUIInterfaceEntry* it = InvInterface.begin();
    const InventoryUserUIInterfaceEntry* end = InvInterface.end();
    for (; it != end; ++it) {
        if (InvInterface.updating) {
            break;
        }
        if (DAT_1458d4980->RequestInventoryItem(it->handle) && it->handle == hModItem) {
            int found = -1;
            for (unsigned int i = 0; i < it->stackCount && found == -1; ++i) {
                if (it->GetStack(i) == ModStack) {
                    found = i;
                }
            }
            if (found != -1 && !spWorkbenchRef) {
                filterFlag = it->GetFilterFlag();
            }
        }
        if (filterFlag) {
            break;
        }
    }
    if (filterFlag) {
        filterer.SetMember("itemFilter", Scaleform::GFx::Value(filterFlag));
    }
}
}   // namespace f4m_140b1ff00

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

// @f4 0x140b211a0
// ExamineMenu::VerifyComponents   examinemenu.cpp:4214
namespace f4m_140b211b0 {
// src: PC_PDB_2019 0x140b211b0
// ExamineMenu::VerifyComponents (Game/Interface/Menus/ExamineMenu.cpp): walks the category list passed from the
// menu script, checking each entry's component counts against the requirements list, then refreshes that list.

namespace Scaleform
{
namespace GFx
{
    class Movie;

    // src: Scaleform GFx 4 SDK (Value, reduced)
    class Value
    {
    public:
        enum ValueTypeControl
        {
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = 0x8F
        };

        enum ValueType
        {
            VT_Undefined = 0x00,
            VT_DisplayObject = 0x0A
        };

        union ValueUnion
        {
            void* pData;
        };

        class ObjectInterface
        {
        public:
            class ArrVisitor
            {
            public:
                virtual ~ArrVisitor() {}
                virtual void Visit(unsigned int idx, const Value& val) = 0;
            };

            void ObjectAddRef(Value* val, void* pobj);
            void ObjectRelease(Value* val, void* pobj);
            bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
            void VisitElements(void* pdata, ArrVisitor* visitor, unsigned int idx, int count) const;
        };

        Value() : pObjectInterface(0), Type(VT_Undefined) {}

        Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
        {
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }

        ~Value()
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = VT_Undefined;
        }

        bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
        ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
        bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

        bool GetMember(const char* name, Value* pval) const
        {
            return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
        }

        bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, size_t nargs = 0)
        {
            return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
        }

        void VisitElements(ObjectInterface::ArrVisitor* visitor, unsigned int idx = 0, int count = -1) const
        {
            pObjectInterface->VisitElements(mValue.pData, visitor, idx, count);
        }

    protected:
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

        ObjectInterface* pObjectInterface;  // 00
        unsigned int Type;                  // 08
        ValueUnion mValue;                  // 10
        size_t DataAux;                     // 18
    };

    // src: Scaleform GFx 4 SDK / PC_PDB_2019 (FunctionHandler::Params)
    class FunctionHandler
    {
    public:
        struct Params
        {
            Value* pRetVal;             // 00
            Movie* pMovie;              // 08
            Value* pThis;               // 10
            Value* pArgsWithThisRef;    // 18
            Value* pArgs;               // 20
            unsigned int ArgCount;      // 28
            void* pUserData;            // 30
        };
    };
}
}

// src: RTTI (`anonymous namespace'::ComponentCountVerifyFunc); its constructor is not bound yet, so the class sits in
// a namespace named after it
namespace ComponentCountVerifyFunc_ctor
{
    class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor
    {
    public:
        ComponentCountVerifyFunc(const Scaleform::GFx::Value& arRequirements, const Scaleform::GFx::Value& arEntries);
        virtual void Visit(unsigned int idx, const Scaleform::GFx::Value& val);

        unsigned int uiCount;                       // 08
        Scaleform::GFx::Value RequirementsList;     // 10
        Scaleform::GFx::Value EntryList;            // 30
    };
}
using ComponentCountVerifyFunc_ctor::ComponentCountVerifyFunc;

// src: PC_PDB_2019 (ExamineMenu, reduced to the field this function reads)
class ExamineMenu
{
public:
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);

    char pad000[0x5a0];
    Scaleform::GFx::Value RequirementsList;     // 5a0
};

// src: PC_PDB_2019 0x140b211b0
void ExamineMenu::VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    Scaleform::GFx::Value categoryList(arParams.pArgs[0]);
    Scaleform::GFx::Value requirementsEntryList1(arParams.pArgs[1]);
    Scaleform::GFx::Value entryList;
    RequirementsList.GetMember("entryList", &entryList);
    ComponentCountVerifyFunc componentCountVerify1(requirementsEntryList1, entryList);
    categoryList.VisitElements(&componentCountVerify1);
    RequirementsList.Invoke("RefreshList");
}
}   // namespace f4m_140b211b0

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

// @f4 0x140b218e0
// ExamineMenu::ShouldShowTagForSearchButton   examinemenu.cpp:4513
namespace f4m_140b218f0 {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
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
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
};


class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSSoundDescriptorForm;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class TESContainer;
class ExtraDataList;

// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            if (functor(it->first, it->second) == BSContainer::kStop) {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RecipeComponentArray;

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stacks;
};

// The items of a reference.  src: PC_PDB_2019 (class name and layout)
class BGSInventoryList {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // +58
    uint8_t pad70[0x10];
};

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };
    union ValueUnion {
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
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
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* pv);
};
}
}
class BGSConstructibleObject;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;          // +40  (a BSTSmartPointer)  src: reasoned
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipe +8, its components
    // +10)
    struct ModChoiceData {
        const void* mod;                         // +00
        BGSConstructibleObject* recipe;          // +08
        RecipeComponentArray* requiredItems;     // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;   // +2D0
    unsigned int uiModChoiceIndex;                                   // +2E8
};

class ExamineMenu;

// The lambda that checks one component of the recipe, written as a class named after its type (lambda types cannot
// be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_ee5c3f3a072bf1ad020746a6838daccb_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value& itemArray;
    unsigned int& uicount;
    unsigned int& showTagButton;
    BSContainer::ForEachResult operator()(TESForm* form, BGSTypedFormValuePair::SharedVal value)
    {
        return lambda_ee5c3f3a_op_call(form, value);
    }
    // _lambda_ee5c3f3a072bf1ad020746a6838daccb_::operator()  // src: PC_PDB_2019 0x140b27840
    BSContainer::ForEachResult lambda_ee5c3f3a_op_call(TESForm* form, BGSTypedFormValuePair::SharedVal value);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    unsigned int ShouldShowTagForSearchButton();
};

// Tells whether the selected recipe has components the player can tag for search, checking each component.
// src: PC_PDB_2019 0x140b218f0
unsigned int ExamineMenu::ShouldShowTagForSearchButton()
{
    unsigned int showTagButton = 0;
    if (uiModChoiceIndex < ModChoiceArray.size && ModChoiceArray.GetData()[uiModChoiceIndex].recipe) {
        unsigned int uicount = 0;
        Scaleform::GFx::Value itemArray;
        uiMovie->CreateArray(&itemArray);
        _lambda_ee5c3f3a072bf1ad020746a6838daccb_ lambda = { this, itemArray, uicount, showTagButton };
        RecipeComponentArray* requiredItems = ModChoiceArray.GetData()[uiModChoiceIndex].requiredItems;
        if (requiredItems) {
            requiredItems->ForEach(lambda);
        }
    }
    return showTagButton;
}
}   // namespace f4m_140b218f0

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

// @f4 0x140b23170
// <lambda_a26b14a33f77c792f6853fc038c6b042>::operator()   examinemenu.cpp:1686
#pragma push_macro("VSLOT")
namespace f4m_140b23180 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSKeyword
{
public:
    const char* GetDisplayName() const;
};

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
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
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

    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
        bool PushBack(void* pdata, const Value& value);
    };

    union ValueUnion
    {
        int IValue;
        unsigned UValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); Type = VT_Undefined; }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

class Movie
{
public:
    // CreateObject (no name in the map)
    void GFx_Movie_CreateObject(Value* pval, const char* className, const Value* pargs, unsigned nargs);
};
}
}

class BGSObjectInstanceExtra;

// Names of the members the examine menu sets on each slot object.
extern const char DAT_142d1bd28[];
extern const char DAT_142c9e610[];
extern const char DAT_142d1a3c0[];

#define VSLOT(n) virtual void VirtualSlot##n();

class ExamineMenu
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37)
    virtual BGSObjectInstanceExtra* VirtualSlot38();   // +0x130: the examined item's instance data
    VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68)
    virtual bool VirtualSlot69(BGSKeyword* apKeyword);   // +0x228

    char cPad08[0x40 - 0x08];
    Scaleform::GFx::Movie* uiMovie;   // 40
    char cPad48[0x5ed - 0x48];
    bool bFlag5ed;                    // 5ED
};

// The outer lambda's second by-reference capture; its type is not known (only its address is passed on).
struct ExamineModEntry;

// The captures of the per-mod lambda this function builds (all by reference, in order of first use).
struct ExamineSlotModLambda
{
    const BSTTuple<unsigned int, BGSKeyword*>& rtuple;
    ExamineModEntry*& rpEntry;
    ExamineMenu* const& rpMenu;
    Scaleform::GFx::Value& robj;
    Scaleform::GFx::Value& rslotList;
    bool& rbnameFound;
};

// The game builds this object on the stack around the per-mod lambda: a stop flag and the functor, both by
// reference; lambda_a687... (the type the callee is instantiated with) captures it by reference.
struct ExamineSlotModWrapper
{
    bool& rbStop;
    ExamineSlotModLambda& rfunc;
};

struct lambda_a687f2d4cab31158512ee36627f26c91
{
    ExamineSlotModWrapper& rwrapper;
};

class BGSObjectInstanceExtra
{
public:
    void BGSObjectInstanceExtra_ForEachModIndexData_3(const lambda_a687f2d4cab31158512ee36627f26c91& arFunc) const;
};

// src: PC_PDB_2019 name <lambda_a26b14a33f77c792f6853fc038c6b042>::operator() (Game/Interface/Menus/ExamineMenu.cpp):
// the lambda ExamineMenu hands each mod slot to; captures this, one reference and the slot list.
struct ExamineSlotLambda
{
    BSContainer::ForEachResult operator()(const BSTTuple<unsigned int, BGSKeyword*>& atuple) const;

    ExamineMenu* pMenu;
    ExamineModEntry*& rpEntry;
    Scaleform::GFx::Value& rslotList;
};

// src: PC_PDB_2019 0x140b23180
BSContainer::ForEachResult ExamineSlotLambda::operator()(const BSTTuple<unsigned int, BGSKeyword*>& atuple) const
{
    Scaleform::GFx::Value obj;
    pMenu->uiMovie->GFx_Movie_CreateObject(&obj, 0, 0, 0);
    bool bnameFound = false;
    Scaleform::GFx::Value slotName(atuple.second->GetDisplayName());
    obj.SetMember(DAT_142d1bd28, slotName);
    obj.SetMember(DAT_142c9e610, Scaleform::GFx::Value(true));
    BGSObjectInstanceExtra* pExtra = pMenu->VirtualSlot38();
    if (pExtra)
    {
        ExamineSlotModLambda kModFunc = { atuple, rpEntry, pMenu, obj, rslotList, bnameFound };
        bool bStop = false;
        ExamineSlotModWrapper kWrapper = { bStop, kModFunc };
        lambda_a687f2d4cab31158512ee36627f26c91 kFunc = { kWrapper };
        pExtra->BGSObjectInstanceExtra_ForEachModIndexData_3(kFunc);
    }
    if (!pMenu->bFlag5ed && !bnameFound && atuple.second->GetDisplayName() && strlen(atuple.second->GetDisplayName()))
    {
        obj.SetMember(DAT_142d1a3c0, Scaleform::GFx::Value(pMenu->VirtualSlot69(atuple.second) ? 1 : 2));
        obj.SetMember("text", Scaleform::GFx::Value(atuple.second->GetDisplayName()));
        rslotList.PushBack(obj);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b23180
#pragma pop_macro("VSLOT")

// @f4 0x140b23e90
// <lambda_fe293f0f48b47417672fbbe9d35d3383>::operator()   examinemenu.cpp:2468
namespace f4m_140b23ea0 {
// Builds one perk entry object for the perk list of a menu and pushes it into the list array.
// src: reasoned name (member names such as nullMod, text, rank, description, hasRequired and perkData in the executable)

struct MovieInterface;
struct MovieValue;
void Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
void Value_ObjectInterface_PushBack(MovieInterface*, void*, const MovieValue*);

struct MovieValue
{
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, UInt = 4, String = 6, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; void* object; bool boolean; const char* text; } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(uint32_t v) : objectInterface(0), type(UInt) { data.integer = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    ~MovieValue() { Clear(); }
    void Clear()
    {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
        {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void SetBoolean(bool v)
    {
        Clear();
        type = Boolean;
        data.boolean = v;
    }
    bool GetBool() const { return data.boolean; }
    void Set(const char* name, const MovieValue& value)
    {
        Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    void PushBack(const MovieValue& value) { Value_ObjectInterface_PushBack(objectInterface, data.object, &value); }
};

struct MovieView;
void GFx_Movie_CreateObject(MovieView* movie, MovieValue* out, const char* className, const MovieValue* args, uint32_t count);
void GFx_Movie_CreateArray(MovieView* movie, MovieValue* out);
void UIUtils_CreateManagedString(MovieView* movie, MovieValue* out, const char* text);

class TESForm;

extern "C" const char DAT_142c4bb83[];

class BSString
{
public:
    BSString() : data(0), size(0), capacity(0) {}
    ~BSString();
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
    char* data;
    uint16_t size;
    uint16_t capacity;
};

class TESDescription
{
public:
    void Get(BSString* out, TESForm* owner);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline void HeapFree(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

inline BSString::~BSString()
{
    if (data)
    {
        HeapFree(data);
        data = 0;
    }
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct TESFullName
{
    virtual void V00();
    // slot 8
    const char* GetFullName() { return ((const char*(*)(TESFullName*))(*(void***)this)[8])(this); }
};

struct PerkKeywordData
{
    bool BGSTypedKeywordValueArray_HasKeyword(void* keyword);
};

struct Globals
{
    uint8_t pad000[0xB18];
    void* nullModKeyword;
};
Globals* BSTSingletonImplicit_QInstance();

class BGSPerk
{
public:
    void* vtable;
    uint8_t pad08[0x20 - 0x08];
    TESFullName fullName;
    uint8_t pad28[0x30 - 0x28];
    TESDescription description;
    uint8_t pad31[0xB0 - 0x31];
    PerkKeywordData keywords;

    // slot 58
    const char* GetEditorName() { return ((const char*(*)(BGSPerk*))((void**)vtable)[58])(this); }
};

struct ConditionList
{
    bool TESCondition_IsTrue(void* subject, void* target);
};

struct PerkLink
{
    uint8_t pad00[0x58];
    void* conditions;
};

struct PerkEntry
{
    BGSPerk* perk;
    PerkLink* link;
    void* owner;
    uint8_t pad18[0x30 - 0x18];
    uint8_t rank;
};

bool BGSConstructibleObject_ListHasRequiredItems(void* owner, void* list, void* a, void* b);
extern void* pPlayer;

// One rank of the visible list.
struct RankElement
{
    void* data[2];
};

struct RankIterator
{
    RankIterator(RankElement* e) : element(e) {}
    bool operator!=(const RankIterator& other) const { return element != other.element; }
    void operator++() { ++element; }
    RankElement* element;
};

struct RankArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RankElement* Data() const { return (RankElement*)data; }
    RankIterator begin() const { return RankIterator(size == 0 ? 0 : Data()); }
    RankIterator end() const { return RankIterator(size == 0 ? 0 : Data() + size); }
};

struct RankLock
{
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

// Holds the read lock of the rank list; released by hand.
struct RankLockGuard
{
    RankLockGuard(RankLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    void Release()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    RankLock* lock;
};

struct RankList
{
    uint8_t pad00[0x58];
    RankArray ranks;
    uint8_t pad70[0x78 - 0x70];
    RankLock lock;
};

struct MenuData
{
    uint8_t pad00[0xF8];
    RankList* rankList;
};

class PerkMenu
{
public:
    void* vtable;
    uint8_t pad08[0x40 - 0x08];
    MovieView* movie;
    uint8_t pad48[0xE0 - 0x48];
    MenuData* data;
    uint8_t padE8[0x250 - 0xE8];
    uint8_t requirementList[8];

    // slot 64
    const char* GetRankText(uint8_t rank) { return ((const char*(*)(PerkMenu*, uint8_t))((void**)vtable)[64])(this, rank); }
    // slot 67
    void Refresh() { ((void(*)(PerkMenu*))((void**)vtable)[67])(this); }
};

void ExamineMenu_FillPerkArrayForRecipe(PerkMenu* menu, PerkEntry* entry, MovieValue* out);

struct PerkSearch
{
    bool FavoritesManager_IsModFavorite(PerkLink* link);
};
extern PerkSearch* DAT_145a5fc90;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142d1ccc0[];  // "nullMod"
extern "C" const char DAT_142c7cb48[];  // "%s %s"
extern "C" const char DAT_142d1cbc0[];  // "rank"
extern "C" const char DAT_142d1bd00[];  // "modTaggedForSearch"
extern "C" const char DAT_142d1bd18[];  // "perkData"
extern "C" const char DAT_142d1a378[];  // "text"
extern "C" const char DAT_142d1bcd0[];  // "noScroll"
extern "C" const char DAT_142d1bce0[];  // "description"
extern "C" const char DAT_142d1bcf0[];  // "hasRequired"


struct PerkListBuilder;

// Context for the rank visitor.
struct RankVisitor
{
    PerkEntry* entry;
    PerkListBuilder* builder;
    MovieValue* object;
    bool* found;
};
int lambda_9bab4bf8_op_call(RankVisitor* visitor, RankElement* element);

struct RankSource
{
    void TESContainer_ForEachContainerObject(void* arg);
};
RankSource* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();

struct RankSourceArg
{
    void* key;
    RankVisitor* visitor;
};

// Context for the follow-up visitor.
struct LinkVisitor
{
    BGSPerk** perk;
    uint8_t* rank;
    PerkEntry* entry;
    int32_t* selectIndex;
    int32_t* count;
    void* extra;
};

struct LinkVisitorArg
{
    bool* done;
    LinkVisitor* visitor;
};

struct LinkSource
{
    void BGSObjectInstanceExtra_ForEachMod(LinkVisitorArg* arg);
};

struct PerkListBuilder
{
    PerkMenu* menu;
    MovieValue* list;
    LinkSource** source;
    int32_t* selectIndex;
    int32_t* count;
    void* extra;

    int lambda_fe293f0f_op_call(PerkEntry* entry);
};

int PerkListBuilder::lambda_fe293f0f_op_call(PerkEntry* entry)
{
    BGSPerk* perk = entry->perk;
    MovieValue object;
    MovieValue nullModValue;
    GFx_Movie_CreateObject(menu->movie, &object, 0, 0, 0);
    nullModValue.SetBoolean(perk->keywords.BGSTypedKeywordValueArray_HasKeyword(BSTSingletonImplicit_QInstance()->nullModKeyword));
    object.Set(DAT_142d1ccc0, nullModValue);
    uint8_t rank = entry->rank;
    char buffer[260];
    memset(buffer, 0, sizeof(buffer));
    if (rank > 1 && !nullModValue.GetBool())
    {
        BGSPerk* form = perk;
        const char* rankText = menu->GetRankText(rank);
        FormatTextBuffer(buffer, sizeof(buffer), DAT_142c7cb48, form->fullName.GetFullName(), rankText);
    }
    else
        strcpy_s(buffer, sizeof(buffer), perk->fullName.GetFullName());
    MovieValue textValue;
    UIUtils_CreateManagedString(menu->movie, &textValue, strlen(buffer) ? buffer : perk->GetEditorName());
    object.Set(DAT_142d1a378, textValue);
    {
        MovieValue noScroll(true);
        object.Set(DAT_142d1bcd0, noScroll);
    }
    bool found = false;
    {
    RankVisitor visitor;
    visitor.entry = entry;
    visitor.builder = this;
    visitor.object = &object;
    visitor.found = &found;
    RankList* rankList = menu->data->rankList;
    if (rankList)
    {
        RankLockGuard guard(&rankList->lock);
        for (RankIterator it = rankList->ranks.begin(), end = rankList->ranks.end(); it != end; ++it)
        {
            if (lambda_9bab4bf8_op_call(&visitor, it.element) != 1)
                break;
        }
        guard.Release();
    }
    else
    {
        RankSource* source = TESObjectREFR_HasContainer();
        if (source)
        {
            RankSourceArg arg;
            arg.key = BGSInventoryItem_GetScratchItem();
            arg.visitor = &visitor;
            source->TESContainer_ForEachContainerObject(&arg);
        }
    }
    }
    {
        MovieValue rankValue((uint32_t)rank);
        object.Set(DAT_142d1cbc0, rankValue);
    }
    BSString description;
    perk->description.Get(&description, 0);
    {
        MovieValue descriptionValue(description.c_str());
        object.Set(DAT_142d1bce0, descriptionValue);
    }
    menu->Refresh();
    bool hasRequired = (BGSConstructibleObject_ListHasRequiredItems(entry->owner, menu->requirementList, 0, 0)
        && (!entry->link || !entry->link->conditions
            || ((ConditionList*)&entry->link->conditions)->TESCondition_IsTrue(pPlayer, pPlayer)))
        || found;
    {
        MovieValue hasRequiredValue(hasRequired);
        object.Set(DAT_142d1bcf0, hasRequiredValue);
    }
    PerkSearch* search = DAT_145a5fc90;
    nsUIUtils_pModdedObject = 0;
    nsUIUtils_pModdedInstanceData = 0;
    MovieValue taggedValue;
    taggedValue.SetBoolean(search->FavoritesManager_IsModFavorite(entry->link));
    object.Set(DAT_142d1bd00, taggedValue);
    MovieValue perkData;
    GFx_Movie_CreateArray(menu->movie, &perkData);
    if (entry->link)
        ExamineMenu_FillPerkArrayForRecipe(menu, entry, &perkData);
    object.Set(DAT_142d1bd18, perkData);
    list->PushBack(object);
    if (*source && *selectIndex == -1)
    {
        LinkVisitor linkVisitor;
        linkVisitor.perk = &perk;
        linkVisitor.rank = &rank;
        linkVisitor.entry = entry;
        linkVisitor.selectIndex = selectIndex;
        linkVisitor.count = count;
        linkVisitor.extra = extra;
        bool done = false;
        LinkVisitorArg arg;
        arg.done = &done;
        arg.visitor = &linkVisitor;
        (*source)->BGSObjectInstanceExtra_ForEachMod(&arg);
    }
    ++*count;
    return 1;
}
}   // namespace f4m_140b23ea0

// @f4 0x140b24620
// <lambda_b76091550900f34d18b022666da2d0f5>::operator()   examinemenu.cpp:2563
namespace f4m_140b24630 {
// src: symbol map
class BSString;
// src: RTTI
class TESForm;
struct MovieValue_140b24d80;
struct ModValue_140b24630;

void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140b24d80* value, const char* data);
void Value_ObjectInterface_SetMember(void* objectInterface, void* data, const char* name, MovieValue_140b24d80* value, bool isDisplayObject);
void Value_ObjectInterface_PushBack(void* objectInterface, void* data, const ModValue_140b24630* value);

// A Scaleform value: its object interface, type tag and payload.
struct ModValue_140b24630
{
    void* objectInterface;           // 0x00
    uint32_t type;                   // 0x08
    union
    {
        void* raw;
        bool boolean;
        uint32_t number;
        const char* string;
    };                               // 0x10
    uint64_t field18;

    ModValue_140b24630() : objectInterface(0), type(0) {}
    explicit ModValue_140b24630(bool value) : objectInterface(0), type(2) { boolean = value; }
    explicit ModValue_140b24630(uint32_t value) : objectInterface(0), type(4) { number = value; }
    explicit ModValue_140b24630(const char* value) : objectInterface(0), type(6) { string = value; }
    ~ModValue_140b24630()
    {
        if (IsManaged())
        {
            Value_ObjectInterface_ObjectRelease(objectInterface, reinterpret_cast<MovieValue_140b24d80*>(this), string);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }

    void SetBoolean(bool value)
    {
        if (IsManaged())
        {
            Value_ObjectInterface_ObjectRelease(objectInterface, reinterpret_cast<MovieValue_140b24d80*>(this), string);
            objectInterface = 0;
        }
        type = 2;
        boolean = value;
    }

    void SetMember(const char* name, const ModValue_140b24630& value)
    {
        Value_ObjectInterface_SetMember(objectInterface, raw, name,
                      reinterpret_cast<MovieValue_140b24d80*>(const_cast<ModValue_140b24630*>(&value)), IsDisplayObject());
    }

    void PushBack(const ModValue_140b24630& value)
    {
        Value_ObjectInterface_PushBack(objectInterface, raw, &value);
    }
};

struct OwnedObject;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void MemoryManager_Deallocate(uint64_t* manager, OwnedObject* block, int aligned);

// src: symbol map
class BSString
{
public:
    BSString() : text(0), lengths(0) {}
    ~BSString()
    {
        char* block = text;
        if (block)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(block), 0);
            text = 0;
        }
    }

    char* text;                      // 0x00
    uint32_t lengths;                // 0x08
};

static inline const char* TextOrEmpty_140b24630(const BSString& s) { return s.text ? s.text : ""; }

// src: RTTI TESDescription
class TESDescription
{
public:
    void Get(BSString* text, TESForm* owner);
};

struct NamedPart_140b24630
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual const char* unk40();   // 0x40
    void* field08;
    uint64_t field10;
    uint64_t field18;
};

struct LooseMod_140b24630
{
    uint8_t field00[0x20];
    NamedPart_140b24630* NamePart() { return reinterpret_cast<NamedPart_140b24630*>(reinterpret_cast<uint8_t*>(this) + 0x20); }
    TESDescription* Description() { return reinterpret_cast<TESDescription*>(reinterpret_cast<uint8_t*>(this) + 0x30); }
    uint8_t* Requirements() { return reinterpret_cast<uint8_t*>(this) + 0xb0; }
    uint16_t AttachPoint() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xc0); }
};

struct InventoryForm_140b24630
{
    uint8_t field00[0x10];
    uint32_t flags;                  // 0x10
    uint8_t unk14[6];
    uint8_t formType;                // 0x1a
};

struct ExtraNode_140b24630
{
    uint8_t field00[0x10];
    ExtraNode_140b24630* next;       // 0x10
    void* data;                      // 0x18
};

struct InventoryEntry_140b24630
{
    InventoryForm_140b24630* form;   // 0x00
    ExtraNode_140b24630* extra;      // 0x08
};

struct AttachSlot_140b24630
{
    void* field00;
    void* point;                     // 0x08
};

struct ModMenu_140b24630
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void* unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void* unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual const char* unk200(uint32_t rank);
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual bool unk220(LooseMod_140b24630* mod, uint8_t rank);

    uint8_t* Base() { return reinterpret_cast<uint8_t*>(this); }
    void* View() { return *reinterpret_cast<void**>(Base() + 0x40); }
    uint8_t* KnownMods() { return Base() + 0x2d0; }
    AttachSlot_140b24630* Slots() { return *reinterpret_cast<AttachSlot_140b24630**>(Base() + 0x440); }
    uint32_t SlotIndex() { return *reinterpret_cast<uint32_t*>(Base() + 0x460); }
};

struct SelectContext_140b24630
{
    LooseMod_140b24630** mod;
    uint8_t* rank;
    uint32_t* index;
    void* field18;
    void* field20;
};

struct SelectResult_140b24630
{
    bool* found;
    SelectContext_140b24630* context;
};

struct SelectVisitor_140b24630
{
    SelectResult_140b24630* result;
};

struct AddLooseMod_140b24630
{
    ModMenu_140b24630* menu;         // 0x00
    ModValue_140b24630* list;        // 0x08
    void** selection;                // 0x10
    uint32_t* index;                 // 0x18
    void* field20;
    void* field28;
};

LooseMod_140b24630* TESObjectMISC_GetDefaultMod(InventoryForm_140b24630* form);
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t attachPoint);
bool Attachment_Mod_CanBeUsedOnForm(LooseMod_140b24630* mod, void* instance, void* item);
int Find(uint8_t* known, InventoryEntry_140b24630* entry, uint32_t start, AddLooseMod_140b24630** context);
void GFx_Movie_CreateObject(void* view, ModValue_140b24630* value, void* first, void* second, uint32_t count);
uint8_t* BSTSingletonImplicit_QInstance();
bool BGSTypedKeywordValueArray_HasKeyword(uint8_t* requirements, void* player);
uint32_t ExtraDataList_GetModRank(void* data);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void UIUtils_CreateManagedString(void* view, ModValue_140b24630* value, const char* text);
void BGSObjectInstanceExtra_ForEachModIndexData_4(void*,void*);

static inline int FindKnownMod_140b24630(AddLooseMod_140b24630* context, InventoryEntry_140b24630* entry)
{
    uint8_t* known = context->menu->KnownMods();
    AddLooseMod_140b24630* self = context;
    return Find(known, entry, 0, &self);
}



// Adds a loose weapon or armor mod from the inventory to the menu's list.
int lambda_b7609155_op_call(AddLooseMod_140b24630* context, InventoryEntry_140b24630* entry)
{
    InventoryForm_140b24630* form = entry->form;
    if (form && form->formType == 0x23 && (static_cast<uint8_t>(form->flags >> 7) & 1))
    {
        LooseMod_140b24630* mod = TESObjectMISC_GetDefaultMod(form);
        void* slotPoint = context->menu->Slots()[context->menu->SlotIndex()].point;
        if (BGSKeyword_GetTypedKeywordByIndex(2, mod->AttachPoint()) == slotPoint)
        {
            if (Attachment_Mod_CanBeUsedOnForm(mod, context->menu->unkf0(), context->menu->unk138()))
            {
                if (FindKnownMod_140b24630(context, entry) == -1)
                {
                    ModValue_140b24630 row;
                    ModValue_140b24630 nullMod;
                    GFx_Movie_CreateObject(context->menu->View(), &row, 0, 0, 0);
                    void* player = *reinterpret_cast<void**>(BSTSingletonImplicit_QInstance() + 0xb18);
                    nullMod.SetBoolean(BGSTypedKeywordValueArray_HasKeyword(mod->Requirements(), player));
                    row.SetMember("nullMod", nullMod);

                    uint32_t rank = 0;
                    ExtraNode_140b24630* node = entry->extra;
                    do
                    {
                        if (!node)
                            break;
                        rank = ExtraDataList_GetModRank(node->data);
                        node = node->next;
                    } while (!rank);

                    char name[260];
                    memset(name, 0, sizeof(name));
                    if (rank > 1 && !nullMod.boolean)
                    {
                        LooseMod_140b24630* named = mod;
                        const char* rankName = context->menu->unk200(rank);
                        BSsprintf(name, sizeof(name), "%s %s", named->NamePart()->unk40(), rankName);
                    }
                    else
                    {
                        strcpy_s(name, sizeof(name), mod->NamePart()->unk40());
                    }

                    ModValue_140b24630 text;
                    UIUtils_CreateManagedString(context->menu->View(), &text, name);
                    row.SetMember("text", text);
                    row.SetMember("hasLooseMod", ModValue_140b24630(true));
                    row.SetMember("looseModRank", ModValue_140b24630(rank));
                    row.SetMember("rank", ModValue_140b24630(rank));

                    BSString description;
                    mod->Description()->Get(&description, 0);
                    row.SetMember("description", ModValue_140b24630(TextOrEmpty_140b24630(description)));
                    row.SetMember("hasRequired", ModValue_140b24630(true));

                    uint8_t rankByte = static_cast<uint8_t>(rank);
                    if (context->menu->unk220(mod, rankByte))
                        context->list->PushBack(row);

                    void* selection = *context->selection;
                    if (selection && *context->index == static_cast<uint32_t>(-1))
                    {
                        SelectContext_140b24630 selectContext = { &mod, &rankByte, context->index, context->field20, context->field28 };
                        bool found = false;
                        SelectResult_140b24630 result = { &found, &selectContext };
                        SelectVisitor_140b24630 visitor = { &result };
                        BGSObjectInstanceExtra_ForEachModIndexData_4(selection, (void*)&visitor);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b24630

// @f4 0x140b25990
// <lambda_10867f621094f8af94e58294f4e9cf6b>::operator()   examinemenu.cpp:3217
namespace f4m_140b259a0 {
// src: PC_PDB_2019 0x140b259a0

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    void* unk00;
    void* unk08;
};

struct ExtraDataList {
    char unk00[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

namespace InventoryInterface {
    class Handle {
    public:
        unsigned int id;
        Handle& operator=(const unsigned int& rhs);
    };
}

struct TargetObj {
    char unk00[0x3f0];
    InventoryInterface::Handle handle;
    unsigned int unk3f4;
};

struct ArgObj {
    char unk00[0x18];
    ExtraDataList* extraList;
};

struct ExamineFunctor {
    BSExtraData** ppData;
    TargetObj* pTarget;
    unsigned int* pNewHandle;
    unsigned int* pCounter;

    int operator()(const ArgObj& arg) const;
};

int ExamineFunctor::operator()(const ArgObj& arg) const {
    int result = 1;
    ExtraDataList* extraList = arg.extraList;
    if (extraList) {
        BSExtraData* data;
        {
            BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extraList->lock);
            data = extraList->list.GetExtraData(0x35);
        }
        if (data && *ppData && !(*ppData)->Compare(data)) {
            pTarget->handle = *pNewHandle;
            pTarget->unk3f4 = *pCounter;
            result = 0;
        }
    }
    ++(*pCounter);
    return result;
}
}   // namespace f4m_140b259a0

// @f4 0x140b25f40
// <lambda_3e5ceb78fa7dc9d54de231a5f332dd27>::operator()   examinemenu.cpp:3288
namespace f4m_140b25f50 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct ComponentSourceEntry
{
    TESForm* pObject;
    uint32_t uiCount;

    ComponentSourceEntry(const ComponentSourceEntry& arOther)
        : pObject(arOther.pObject), uiCount(arOther.uiCount)
    {
    }
};

class ComponentSourceIterator
{
    friend class ComponentSourceArray;

public:
    ComponentSourceIterator(const ComponentSourceIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~ComponentSourceIterator() {}

    bool operator!=(const ComponentSourceIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    ComponentSourceEntry& operator*() const { return *pCurrent; }
    ComponentSourceIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    ComponentSourceIterator(ComponentSourceEntry* apItem) : pCurrent(apItem) {}

    ComponentSourceEntry* pCurrent;
};

class ComponentSourceArray : protected BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ComponentSourceIterator begin()
    {
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()));
    }

    ComponentSourceIterator end()
    {
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()) + size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(ComponentSourceEntry));
            size -= auiCount;
        }
    }

    ComponentSourceIterator RemoveAt(ComponentSourceIterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<ComponentSourceEntry*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()) + uiIndex);
    }
};

struct lambda_3e5ceb78fa7dc9d54de231a5f332dd27
{
    ComponentSourceArray& componentSourcesA;

    // src: PC_PDB_2019 0x140b25f50
    BSContainer::ForEachResult operator()(TESForm* apForm, uint32_t auiCount) const;
};

// src: PC_PDB_2019 0x140b25f50
BSContainer::ForEachResult lambda_3e5ceb78fa7dc9d54de231a5f332dd27::operator()(TESForm* apForm, uint32_t auiCount) const
{
    // Q14: inlined BSTArray::ConditionalRemove loop (eContinue guard preserves the
    // conditional temporary flag) and value-copied entry decrement for exact codegen.
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    ComponentSourceArray& rSources = componentSourcesA;
    for (ComponentSourceIterator iter = rSources.begin();
         iter != rSources.end() && eContinue == BSContainer::Continue; )
    {
        ComponentSourceEntry entry = *iter;
        bool bRemove = false;
        if (entry.pObject == apForm)
        {
            entry.uiCount -= auiCount;
            bRemove = entry.uiCount == 0;
        }
        if (bRemove)
            iter = rSources.RemoveAt(iter);
        else
            ++iter;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140b25f50

// @f4 0x140b266c0
// <lambda_9c81b566c98445cdbd83065ce5bf7cd5>::operator()   examinemenu.cpp:3472
namespace f4m_140b266d0 {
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
        const char* const* pStringManaged;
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
    void SetUInt(unsigned int value)
    {
        ChangeType(VT_UInt);
        mValue.UIValue = value;
    }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    bool operator==(const Value& other) const;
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
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm;
class TESBoundObject;
class TESContainer;
class BGSInventoryItem;

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form);
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int i;
    float f;
};

unsigned int FindIndexForForm(const TESForm* form, BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* pairs);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class BGSConstructibleObject {
public:
    static bool RequiredItemArrayHasItem(RequiredItemArray* requiredItems, unsigned int index,
        const BSScrapArray<BSTTuple<TESBoundObject*, unsigned int>>* items, unsigned int* unaccountedFor);
};

class FavoritesManager {
public:
    bool IsComponentFavorite(const TESBoundObject* component) const;
};

extern FavoritesManager* DAT_145a5fc90;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint64_t state;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
};

// Adds up how many of one form the inventory holds.
struct CountFormFunctor {
    TESForm** form;
    unsigned int* total;
};

struct ContainerItemFunctor {
    BGSInventoryItem* scratchItem;
    CountFormFunctor* functor;
};

class BGSInventoryList {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> dataA;
    uint64_t unk70;
    mutable BSReadWriteLock rwLock;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* ref);   // TESObjectREFR::HasContainer
void BSTArray_ForEach(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* items, CountFormFunctor& functor);
void TESContainer_ForEachContainerObject_2(TESContainer* container, ContainerItemFunctor& functor);

struct ModChoiceData {
    void* pMod;
    const void* pRecipe;
    RequiredItemArray* pRequiredItems;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class ExamineMenu {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::Movie* pMovie;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESObjectREFR* pContainerRef;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
    uint32_t uiCurrentModChoice;
};

// A value that clears itself when it goes out of scope.
class ScopedValue : public Scaleform::GFx::Value {
public:
    ~ScopedValue() { SetUndefined(); }
};

// The closure ExamineMenu passes when it lists a recipe's required components.
class RequiredComponentFunctor {
public:
    int lambda_9c81b566_op_call(TESForm* apForm, unsigned int auiCount);

    ExamineMenu* menu;
    const BSScrapArray<BSTTuple<TESBoundObject*, unsigned int>>* items;
    unsigned int* satisfiedCount;
    Scaleform::GFx::Value* components;
    bool* hasComponents;
};

int RequiredComponentFunctor::lambda_9c81b566_op_call(TESForm* apForm, unsigned int auiCount)
{
    Scaleform::GFx::Value itemInfo;
    GFx_Movie_CreateObject(menu->pMovie, &itemInfo, 0, 0, 0);

    ScopedValue name;
    ScopedValue requiredCount;
    ScopedValue accountedFor;
    name.SetString(TESFullName::GetFullName(apForm));
    requiredCount.SetUInt(auiCount);

    if (strlen(name.GetString()) != 0) {
        itemInfo.SetMember("text", name);
        itemInfo.SetMember("requiredCount", requiredCount);
        itemInfo.SetMember("taggedForSearch", DAT_145a5fc90->IsComponentFavorite(reinterpret_cast<TESBoundObject*>(apForm)));

        unsigned int index = BGSTypedFormValuePair::FindIndexForForm(apForm, menu->ModChoiceArray[menu->uiCurrentModChoice].pRequiredItems);
        unsigned int uiunaccountedFor = 0;
        BGSConstructibleObject::RequiredItemArrayHasItem(menu->ModChoiceArray[menu->uiCurrentModChoice].pRequiredItems, index, items, &uiunaccountedFor);

        unsigned int uitotal = 0;
        CountFormFunctor functor = { &apForm, &uitotal };
        TESObjectREFR* ref = menu->pContainerRef;
        BGSInventoryList* inventory = ref->pInventoryList;
        if (inventory) {
            BSAutoReadLock lock(inventory->rwLock);
            BSTArray_ForEach(&inventory->dataA, functor);
        } else {
            TESContainer* container = TESObjectREFR_HasContainer(ref);
            if (container) {
                ContainerItemFunctor itemFunctor = { &BGSInventoryItem::GetScratchItem(), &functor };
                TESContainer_ForEachContainerObject_2(container, itemFunctor);
            }
        }

        accountedFor.SetUInt(uitotal);
        itemInfo.SetMember("accountedFor", accountedFor);
        if (requiredCount == accountedFor)
            ++*satisfiedCount;
        components->PushBack(itemInfo);
    }
    *hasComponents = true;
    return 1;
}
}   // namespace f4m_140b266d0

// @f4 0x140b26e80
// <lambda_543015b2275531a10f82cce0640f97d9>::operator()   examinemenu.cpp:4060
namespace f4m_140b26e90 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();

  Movie *pMovieRoot;
};

bool Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
void Value_ObjectInterface_ObjectAddRef(ObjectInterface *self, Value *value, void *data);
void Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);
bool Value_ObjectInterface_PushBack(ObjectInterface *self, void *data, const Value &value);
bool Value_ObjectInterface_SetMember(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);
void GFx_Movie_CreateObject(Movie *movie, Value *value, const char *className,
                   const Value *args, uint32_t argCount);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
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

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(bool value) : pObjectInterface(0), Type(VT_Boolean) {
    mValue.BValue = value;
  }
  Value(int32_t value) : pObjectInterface(0), Type(VT_Int) {
    mValue.IValue = value;
  }
  Value(const char *value) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  Value &operator=(const Value &rhs) {
    if (this != &rhs) {
      if (IsManagedValue())
        ReleaseManagedValue();
      Type = rhs.Type;
      mValue = rhs.mValue;
      DataAux = rhs.DataAux;
      if (rhs.IsManagedValue())
        AcquireManagedValue(rhs);
    }
    return *this;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  int32_t GetInt() const { return mValue.IValue; }
  void AcquireManagedValue(const Value &rhs) {
    pObjectInterface = rhs.pObjectInterface;
    Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
  }
  void ReleaseManagedValue() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &value) {
    return Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool PushBack(const Value &value) {
    return Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESForm;
class BGSInventoryInterface;

class BGSInventoryItem {
public:
  TESForm *object;
};

class BaseFormComponent {
public:
  virtual void Unk_00();
};

struct BGSTypedKeywordValueArray {
  void *array;
  uint32_t size;
};

class BGSAttachParentArray : public BaseFormComponent {
public:
  BGSTypedKeywordValueArray parents;
};

extern BGSInventoryItem const *BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface const *self,
                                             unsigned int const &arHandleID);
extern char const *BGSInventoryItem_GetDisplayFullName(BGSInventoryItem const *self,
                                 unsigned int auiStackID);
extern BaseFormComponent *TESForm_GetFormComponent(TESForm *self,
                                        unsigned int auiComponentType);
extern BGSInventoryInterface *DAT_1458d4980;

struct StackIDArray {
  uint32_t capacity;
  uint32_t pad;
  union {
    uint16_t *heap;
    uint16_t local[4];
  };
  uint32_t size;

  uint16_t *data() { return (capacity & 0x80000000) ? local : heap; }
  uint16_t &operator[](uint32_t i) { return data()[i]; }
};

struct InventoryEntry {
  uint32_t handleID;
  StackIDArray stackIDs;
};

class ExamineMenu {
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
  virtual void Unk_28();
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
  virtual void Unk_34();
  virtual void Unk_35();
  virtual void Unk_36();
  virtual void Unk_37();
  virtual void FillItemData(const uint32_t &index, const InventoryEntry &entry,
                            Value &out);
  uint8_t unk08[0x18];
  Value itemNameObj;
  Scaleform::GFx::Movie *movie;
  uint8_t unk48[0x3a8];
  uint32_t curHandleID;
  uint32_t curStackID;
  uint8_t unk3f8[0x90];
  Value selectedObj;
  uint8_t unk4a8[0x145];
  bool flagX;
};

struct SlotVisitor {
  bool *shown;
  BGSInventoryItem **item;
  const InventoryEntry *entry;
  void *ref;
};
extern void BGSTypedKeywordValueArray_ForEachKeyword(BGSTypedKeywordValueArray *array, SlotVisitor *visitor);

struct EntryLambda {
  ExamineMenu *menu;
  int32_t &selectedIndex;
  int32_t &counter;
  Value &entryObj;
  uint32_t &listIndex;
  void *ref;
  Value &list;
  int operator()(const InventoryEntry &arEntry) const;
};

// src: PC_PDB_2019 0x140b26e90
int EntryLambda::operator()(const InventoryEntry &arEntry) const {
  const BGSInventoryItem *apItem = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, arEntry.handleID);
  if (apItem) {
    InventoryEntry &e = const_cast<InventoryEntry &>(arEntry);
    if (arEntry.handleID == menu->curHandleID) {
      int32_t idx = -1;
      for (uint32_t i = 0; i < e.stackIDs.size && idx == -1; ++i) {
        if (e.stackIDs[i] == menu->curStackID)
          idx = i;
      }
      if (idx != -1) {
        selectedIndex = counter;
        menu->selectedObj.SetMember("selectedIndex", Value(selectedIndex));
        Value name(BGSInventoryItem_GetDisplayFullName(apItem, e.stackIDs[0]));
        menu->itemNameObj.SetMember("itemName", name);
      }
    }
    Scaleform::GFx::GFx_Movie_CreateObject(menu->movie, &entryObj, 0, 0, 0);
    {
      uint32_t id = listIndex;
      menu->FillItemData(id, arEntry, entryObj);
    }
    entryObj.SetMember("enabled", Value(true));
    TESForm *form = apItem->object;
    BGSAttachParentArray *comp =
        static_cast<BGSAttachParentArray *>(TESForm_GetFormComponent(form, 'APPA'));
    bool shouldShowASlot = !comp || comp->parents.size == 0;
    if (comp && !shouldShowASlot) {
      bool shown = false;
      SlotVisitor visitor = {&shown, const_cast<BGSInventoryItem **>(&apItem),
                             &arEntry, ref};
      BGSTypedKeywordValueArray_ForEachKeyword(&comp->parents, &visitor);
      shouldShowASlot = !shown;
    }
    if (!menu->flagX && shouldShowASlot)
      entryObj.SetMember("filterFlag", Value(0));
    if (menu->flagX) {
      Value filterFlagVal(0);
      entryObj.GetMember("filterFlag", &filterFlagVal);
      filterFlagVal = Value(filterFlagVal.GetInt() & ~1);
      entryObj.SetMember("filterFlag", filterFlagVal);
    }
    list.PushBack(entryObj);
  }
  ++counter;
  return 1;
}
}   // namespace f4m_140b26e90

// @f4 0x140b29540
// <lambda_14f0d974ff2cefe4bb17e6eb6a976d0d>::operator()   inventoryuseruiinterface.h:311
namespace f4m_140b29550 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator<8>: the capacity, a "local storage" bit, then the heap block or the
// local items.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown140b29550SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140b29550ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140b29550SmallFunctor {
    const void* const* vtable;
    Unknown140b29550SmallAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b29550ScrapFunctor {
    const void* const* vtable;
    Unknown140b29550ScrapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown140b29550SmallAllocator* allocator) throw();

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.
struct Unknown140b29550IndexArray {
    Unknown140b29550IndexArray()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140b29550IndexArray()
    {
        if (allocator.local || allocator.data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(&allocator.data);
        } else {
            pData = static_cast<uint16_t*>(allocator.data);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown140b29550SmallFunctor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    Unknown140b29550SmallAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
Unknown140b29550IndexArray* BSTArray_ctor(Unknown140b29550IndexArray* array, const Unknown140b29550IndexArray& aCopy);

// src: f4decomp_symbols.json
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown140b29550ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pointer; }
    ExtraDataList* operator->() const { return pointer; }

    ExtraDataList* pointer;
};

// A stack of an inventory item: its extra data at 0x18.  src: PC_PDB_2019 (BGSInventoryItem::Stack)
class Unknown140b29550Stack {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown140b29550ExtraPtr extra;
};

// One entry of the list being built: a stack and the indices that share its extra data.
struct Unknown140b29550EntryInfo {
    const Unknown140b29550Stack* stack;
    Unknown140b29550IndexArray indices;
};

// A position in the list.
class Unknown140b29550Iterator {
public:
    explicit Unknown140b29550Iterator(Unknown140b29550EntryInfo* item) : item(item) {}
    Unknown140b29550EntryInfo& operator*() const { return *item; }
    Unknown140b29550Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b29550Iterator& other) const { return item != other.item; }

    Unknown140b29550EntryInfo* item;
};

// A BSScrapArray of entries.
struct Unknown140b29550EntryArray {
    Unknown140b29550Iterator begin()
    {
        Unknown140b29550EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b29550EntryInfo*>(allocator.data);
        }
        return Unknown140b29550Iterator(first);
    }
    Unknown140b29550Iterator end()
    {
        Unknown140b29550EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b29550EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown140b29550Iterator(last);
    }

    void Add(const Unknown140b29550EntryInfo& item)
    {
        Unknown140b29550ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b29550EntryInfo));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140b29550EntryInfo* slot = static_cast<Unknown140b29550EntryInfo*>(allocator.data) + index;
            if (slot) {
                slot->stack = item.stack;
                BSTArray_ctor(&slot->indices, item.indices);
            }
        }
    }

    Unknown140b29550ScrapAllocator allocator;
    BSTArrayBase base;
};

class Unknown140b29550Item;

// The object asked whether an item belongs in the list.
class Unknown140b29550Filter {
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
    virtual void Unk198();
    virtual void Unk1a0();
    virtual bool Unk1a8(const Unknown140b29550Item& item, uint16_t index);

    bool Accepts(const Unknown140b29550Item& item, uint16_t index) { return Unk1a8(item, index); }
};

// The lambda's captures, all by reference.
struct Unknown140b29550Lambda {
    uint32_t lambda_14f0d974_op_call(const Unknown140b29550Stack& arStack) const;

    Unknown140b29550EntryArray* entries;
    uint16_t* index;
    Unknown140b29550Filter** filter;
    Unknown140b29550Item* item;
};

// Adds the index of the stack to every entry whose extra data the comparison does not reject; when there is none
// and the filter accepts the item, starts a new entry for the stack. Moves on to the next index.
// src: PC_PDB_2019 0x140b29550
uint32_t Unknown140b29550Lambda::lambda_14f0d974_op_call(const Unknown140b29550Stack& arStack) const
{
    bool found = false;
    for (auto& entry : *entries) {
        if (!arStack.extra->CompareListForUI(*entry.stack->extra)) {
            entry.indices.Add(*index);
            found = true;
        }
    }
    if (!found) {
        if ((*filter)->Accepts(*item, *index)) {
            Unknown140b29550EntryInfo newEntryInfo;
            newEntryInfo.stack = &arStack;
            newEntryInfo.indices.Add(*index);
            entries->Add(newEntryInfo);
        }
    }
    ++*index;
    return 1;
}
}   // namespace f4m_140b29550

// @f4 0x140b29bf0
// InventoryUserUIInterface::AddEntries<<lambda_bf11cf91709535ee2ea95b273924fc17>,InventoryUserUIUtils::ItemSorter>   inventoryuseruiinterface.h:300
namespace f4m_140b29c00 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
private:
    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const
    {
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(data));
    }
    iterator end() const
    {
        return iterator(size ? static_cast<T*>(data) + size : 0);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

namespace InventoryUserUIUtils { class ItemSorter; }
class InvInterfaceStateChangeEvent;
class lambda_bf11cf91709535ee2ea95b273924fc17;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Stands in for the per-item lambda of AddEntries (its compiler-generated name); it captures by reference.
struct lambda_0f881832d1ec985b3fd5319fc03fb414
{
    const lambda_bf11cf91709535ee2ea95b273924fc17& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }  // enumerator names are guesses
BSContainer::ForEachResult lambda_0f881832_op_call(const lambda_0f881832d1ec985b3fd5319fc03fb414&, BGSInventoryItem&);

// src: PC_PDB_2019 0x140b29c00
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_bf11cf91709535ee2ea95b273924fc17& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            lambda_0f881832d1ec985b3fd5319fc03fb414 visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            BSTArray<BGSInventoryItem>::iterator item = list->Items.begin();
            BSTArray<BGSInventoryItem>::iterator end = list->Items.end();
            for (; item != end; ++item) {
                if (lambda_0f881832_op_call(visitor, *item) != BSContainer::kContinue)
                    break;
            }
        }
    }
}
}   // namespace f4m_140b29c00

// @f4 0x140b29e80
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ConditionalRemove<<lambda_9dd1f8a3abbb304b62e7b18a3253cd07> >   bstarray.h:614
namespace f4m_140b29e90 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRhs) : first(arRhs.first), second(arRhs.second) {}

    T1 first;
    T2 second;
};

class TESBoundObject;

typedef BSTTuple<TESBoundObject*, unsigned int> ObjectCount;   // an object and a count

// The lambda in ExamineMenu.cpp that marks the entries of one object and count for removal.
class lambda_9dd1f8a3abbb304b62e7b18a3253cd07
{
public:
    bool IsMatch(const ObjectCount& arEntry) const
    {
        const ObjectCount kEntry = arEntry;
        if (kEntry.first != rpObject)
            return false;
        return kEntry.second == ruiCount;
    }

    BSContainer::ForEachResult operator()(const ObjectCount& arEntry, bool& rbRemove) const
    {
        if (IsMatch(arEntry))
            rbRemove = true;
        return BSContainer::Continue;
    }

    TESBoundObject* const& rpObject;
    const unsigned int& ruiCount;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140b29e90
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ObjectCount, BSScrapArrayAllocator>::ConditionalRemove<lambda_9dd1f8a3abbb304b62e7b18a3253cd07>(
    const lambda_9dd1f8a3abbb304b62e7b18a3253cd07& aFunctor, bool abRemoveFast);
}   // namespace f4m_140b29e90

// @f4 0x140b2bf50
// TESObjectREFR::ForEachInventoryItem<<lambda_0f881832d1ec985b3fd5319fc03fb414> >   tesobjectrefr.h:1031
namespace f4m_140b2bf60 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_2(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_3(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_2(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_3(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2bf60

// @f4 0x140b2bfe0
// TESObjectREFR::ForEachInventoryItem<<lambda_5fbeff62ef068090e7eb59983bd11f4a> >   tesobjectrefr.h:1031
namespace f4m_140b2bff0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_2(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_2(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_2(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2bff0

// @f4 0x140b2c070
// TESObjectREFR::ForEachInventoryItem<<lambda_9bab4bf8b9420d100f09f54bb1970a28> >   tesobjectrefr.h:1031
namespace f4m_140b2c080 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_3(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_3(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_3(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2c080

// @f4 0x140b2c100
// TESObjectREFR::ForEachInventoryItem<<lambda_b76091550900f34d18b022666da2d0f5> >   tesobjectrefr.h:1031
namespace f4m_140b2c110 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_4(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_4(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_4(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_4(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_4(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2c110

// @f4 0x140b2c190
// TESObjectREFR::ForEachInventoryItem<<lambda_bbb8598a179371a9789aca7fa2c6737e> >   tesobjectrefr.h:1031
namespace f4m_140b2c1a0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_5(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_5(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_5(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_5(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_5(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2c1a0

// @f4 0x140b2c220
// TESObjectREFR::ForEachInventoryItem<<lambda_ddde488787a63f4c4b81dc6805bdccbe> >   tesobjectrefr.h:1004
namespace f4m_140b2c230 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_6(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_6(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_6(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_6(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_6(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2c230

// @f4 0x140b2c2b0
// TESObjectREFR::ForEachInventoryItem<`anonymous namespace'::MiscItemFinder>   tesobjectrefr.h:1004
namespace f4m_140b2c2c0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_7(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_7(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_7(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_7(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_7(manager, &pair);
        }
    }
}
}   // namespace f4m_140b2c2c0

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

// @f4 0x140b2f8e0
// `anonymous namespace'::MiscItemFinder::operator()   examinemenu.cpp:660
namespace f4m_140b2f8f0 {
extern const char DAT_142d1a3c0[]; // filterFlag
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;

class BGSInventoryItem {
public:
  struct Stack {
    char referenceData[16];
    Stack *spNextStack;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    unsigned count;
  };
  TESForm *object;
  Stack *spStackData;

  struct SumCount {
    unsigned &count;
    bool operator()(const Stack &s) const {
      count += s.count;
      return true;
    }
  };
  template <class F> void ForEachStack(const F &f) const {
    bool keepGoing = true;
    for (const Stack *stack = spStackData; keepGoing && stack; stack = stack->spNextStack)
      keepGoing = f(*stack);
  }
  void sumCount(unsigned &count) const {
    SumCount sum = {count};
    ForEachStack(sum);
  }
};
class TESObjectMISC : public TESForm {
public:
  char componentsAndModel[0x138];
  void *componentData;
};
extern const BGSInventoryItem::Stack *BGSInventoryItem_GetStackAt(BGSInventoryItem const *, unsigned);
extern bool ExtraDataList_HasQuestObjectAlias(ExtraDataList const *);
extern unsigned BGSTypedFormValuePair_GetFormValue(void *, TESForm const *);
extern void Value_ObjectInterface_VisitElements(void *, void *, void *, unsigned, int);
extern bool Value_ObjectInterface_GetMember(void *, void *, const char *, Value *, bool);
extern void Value_ObjectInterface_ObjectRelease(void *, Value *, void *);
extern bool Value_ObjectInterface_SetMember(void *, void *, const char *, const Value &, bool);
extern bool Value_ObjectInterface_SetElement(void *, void *, unsigned, const Value &);
// This call passes a class name, an argument array and its size after the output value.
extern void GFx_Movie_CreateObject(Movie *, Value *, const char *, const Value *, unsigned);
extern const char *BGSInventoryItem_GetDisplayFullName(BGSInventoryItem const *, unsigned);
extern void GFx_Movie_CreateArray(Movie *, Value *);
extern bool Value_ObjectInterface_PushBack(void *, void *, const Value &);
extern const void *DAT_142d1c630[];
extern const void *DAT_142d1c0c0[];
static inline bool isManaged(const Value &v) {
  return ((static_cast<unsigned>(v.Type) >> 6) & 1) != 0;
}
static inline void release(Value &v) {
  if (isManaged(v)) {
    Value_ObjectInterface_ObjectRelease(v.pObjectInterface, &v, v.mValue.pData);
    v.pObjectInterface = 0;
  }
}
static inline void setUInt(Value &v, unsigned n) {
  release(v);
  v.Type = Value::VT_UInt;
  v.mValue.UIValue = n;
}
static inline bool isDisplay(const Value &v) {
  return (v.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject;
}
static inline bool setMember(Value &v, const char *name, const Value &member) {
  return Value_ObjectInterface_SetMember(v.pObjectInterface, v.mValue.pData, name, member, isDisplay(v));
}
static inline bool getMember(Value &v, const char *name, Value &member) {
  return Value_ObjectInterface_GetMember(v.pObjectInterface, v.mValue.pData, name, &member, isDisplay(v));
}
struct ScopedValue : Value {
  ScopedValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ScopedValue(unsigned n) {
    pObjectInterface = 0;
    Type = VT_UInt;
    mValue.UIValue = n;
  }
  ~ScopedValue() {
    release(*this);
    Type = VT_Undefined;
  }
};
struct ArrayVisitor {
  const void **vtable;
  ~ArrayVisitor() { vtable = DAT_142d1c0c0; }
};
struct FindFormFunc : ArrayVisitor {
  ScopedValue result;
  TESForm *form;
  bool found;
  FindFormFunc(const BGSInventoryItem &item) : found(false) {
    vtable = DAT_142d1c630;
    form = item.object;
  }
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
class MiscItemFinder {
public:
  BSTArray<void *, BSScrapArrayAllocator> outItems;
  TESForm *component;
  Value *outArray;
  Movie *movie;
  unsigned total, accountedFor;
  BSContainer::ForEachResult operator()(BGSInventoryItem const &arItem);
};
}
// src: PC_PDB_2019 0x140b2f8f0
BSContainer::ForEachResult MiscItemFinder::operator()(BGSInventoryItem const &arItem) {
  if (!arItem.object || ExtraDataList_HasQuestObjectAlias(BGSInventoryItem_GetStackAt(&arItem, 0)->extra.pPtr))
    return BSContainer::Continue;
  unsigned count = 0;
  TESObjectMISC *misc = arItem.object && arItem.object->cFormType == 35
                            ? static_cast<TESObjectMISC *>(arItem.object)
                            : 0;
  TESForm *ingredient = component && component->cFormType == 8 ? component : 0;
  if (misc && ingredient) {
    unsigned amount = BGSTypedFormValuePair_GetFormValue(misc->componentData, ingredient);
    if (amount) {
      arItem.sumCount(count);
      count *= amount;
    }
  } else if (arItem.object == component) {
    arItem.sumCount(count);
  }
  if (count) {
    ScopedValue obj;
    FindFormFunc find(arItem);
    Value_ObjectInterface_VisitElements(outArray->pObjectInterface, outArray->mValue.pData, &find, 0, -1);
    if (find.found) {
      ScopedValue tmpVal, tmpArray;
      getMember(find.result, DAT_142d1a3c0, tmpVal);
      setUInt(tmpVal, tmpVal.mValue.UIValue | (1u << total));
      setMember(find.result, DAT_142d1a3c0, tmpVal);
      getMember(find.result, "componentCountA", tmpArray);
      setUInt(tmpVal, count);
      Value_ObjectInterface_SetElement(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
      setMember(find.result, "usedCount", tmpVal);
      accountedFor += tmpVal.mValue.UIValue;
    } else {
      GFx_Movie_CreateObject(movie, &obj, 0, 0, 0);
      ScopedValue tmpVal, tmpArray;
      setUInt(tmpVal, arItem.object->GetFormID());
      setMember(obj, "formID", tmpVal);
      const char *name = BGSInventoryItem_GetDisplayFullName(&arItem, 0);
      release(tmpVal);
      tmpVal.Type = Value::VT_String;
      tmpVal.mValue.pString = name;
      setMember(obj, "text", tmpVal);
      setUInt(tmpVal, BGSInventoryItem_GetStackAt(&arItem, 0)->count);
      setMember(obj, "invCount", tmpVal);
      accountedFor += count;
      setMember(obj, "usedCount", ScopedValue(count));
      setUInt(tmpVal, 1u << total);
      setMember(obj, DAT_142d1a3c0, tmpVal);
      setUInt(tmpVal, count);
      if (getMember(obj, "componentCountA", tmpArray)) {
        Value_ObjectInterface_SetElement(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
      } else {
        GFx_Movie_CreateArray(movie, &tmpArray);
        Value_ObjectInterface_SetElement(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
        setMember(obj, "componentCountA", tmpArray);
      }
      if (strlen(BGSInventoryItem_GetDisplayFullName(&arItem, 0)))
        Value_ObjectInterface_PushBack(outArray->pObjectInterface, outArray->mValue.pData, obj);
    }
  }
  return BSContainer::Continue;
}
}   // namespace f4m_140b2f8f0

// @f4 0x140b304b0
// BSTArray<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140b304c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT(const BSStringT& aCopy) : pString(nullptr), sLen(0), sMaxLen(0) { Set(aCopy.c_str(), 0); }

    const T* c_str() const { return pString ? pString : ""; }
    bool Set(const T* apString, size_t aMaxLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (ExamineMenu)
class ExamineMenu {
public:
    // One line of a mod's property list.  src: PC_PDB_2019 ExamineMenu::PropertyModInfo
    struct PropertyModInfo {
        PropertyModInfo(const PropertyModInfo& other);

        BSString Label;
        BSString Value;
        int32_t iValue;
        float fValue;
        float fMultBy;
        bool bMult;
    };
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

typedef BSTTuple<BSString, ExamineMenu::PropertyModInfo> Unknown140b304c0Item;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140b304c0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b304c0Functor {
    const void* const* vtable;
    Unknown140b304c0Allocator* allocator;
};

// A BSTArray<BSTTuple<BSString, ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140b304c0Array {
    // Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
    // src: PC_PDB_2019 0x140b304c0 (BSTArray<BSTTuple<BSStringT,ExamineMenu::PropertyModInfo>,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_Add(const Unknown140b304c0Item& aValue);

    Unknown140b304c0Allocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown140b304c0Array::BSTArray_Add(const Unknown140b304c0Item& aValue)
{
    Unknown140b304c0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b304c0Item));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140b304c0Item*>(allocator.data) + index) Unknown140b304c0Item(aValue);
    }
    return index;
}
}   // namespace f4m_140b304c0

// @f4 0x140b30810
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140b30820 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_BroadcastEvent(Owner_140b30820* self);

struct Locker_140b30820 {
    Locker_140b30820(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140b30820()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_ClearValue(Owner_140b30820* self)
{
    Locker_140b30820 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_BroadcastEvent(self);
}
}   // namespace f4m_140b30820

// @f4 0x140b30890
// TMenuFactory<ExamineMenu,&g_pExamineMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140b308a0 {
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
class ExamineMenu : public IMenu {
public:
    // ExamineMenu::ExamineMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ExamineMenu* ExamineMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pExamineMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ExamineMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ExamineMenu, &g_pExamineMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x810);  // sizeof(ExamineMenu)
    if (memory) {
        return static_cast<ExamineMenu*>(memory)->ExamineMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_140b308a0

// @f4 0x140b30f00
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140b30f10 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10() : valid(false) {}
    explicit ValueEvent_140b30f10(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10 {
    virtual ~ValueSink_140b30f10();
    virtual int ProcessEvent(const ValueEvent_140b30f10& event, void* source);
};

struct ValueSource_140b30f10 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope_140b30f10()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_ProcessEvent(ValueSource_140b30f10* self, ValueSink_140b30f10** sink)
{
    LockScope_140b30f10 guard(&self->lock);
    ValueSink_140b30f10* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10(), 0);
    }
    return 0;
}
}   // namespace f4m_140b30f10

// @f4 0x140b31630
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140b31640 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace f4m_140b31640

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

// @f4 0x140b32220
// `anonymous namespace'::ApplyChangesFunctor::WriteDataImpl   examinemenu.cpp:426
namespace f4m_140b32230 {
class TESBoundObject;
class TBO_InstanceData;
class BGSAttachParentArray;

namespace BGSMod { namespace Attachment {
class Mod {
public:
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject&, const Mod&);
};
} }

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t, unsigned int, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    explicit BSExtraData(unsigned char type) : pNext(0), uiUnknown10(0), cType(type) {}
    // Field names below are guesses (only their offsets are known).
    BSExtraData* pNext;
    unsigned short uiUnknown10; // meaning unknown
    unsigned char cType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    virtual ~BGSObjectInstanceExtra();
    BGSObjectInstanceExtra() : BSExtraData(0x35), pModData(0) {}
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    unsigned RemoveMod(const BGSMod::Attachment::Mod*, unsigned char);
    void AddMod(const BGSMod::Attachment::Mod&, unsigned char, unsigned char, bool);
    unsigned RemoveInvalidMods(const BGSAttachParentArray*);

    void* pModData; // inferred from mod operations
    unsigned short usItemIndex; // inferred from GetItem
};

class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData*);
    bool RemoveExtra(unsigned char);
    // Field names below are guesses (only their offsets are known).
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    void RemoveExtra(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
        list.RemoveExtra(type);
    }
    void AddExtra(BSExtraData* extra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
        list.AddExtra(extra);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject*, bool);
    void SetFavorite(char);
    BaseExtraList list;
    BSReadWriteLock lock;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
        bool HasFlag5() const { return (usFlags >> 5) & 1; }
    };
    class StackDataWriteFunctor {
    public:
        virtual void WriteDataImpl(TESBoundObject&, Stack&) = 0;
        unsigned short uiUnknown08; // meaning unknown
    };
};

// TESForm::GetFormComponent
BGSAttachParentArray* TESForm_GetFormComponent(TESBoundObject*, unsigned int);

namespace {
class ApplyChangesFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    virtual void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack);
    // Field roles inferred from the constructor and WriteDataImpl.
    BGSObjectInstanceExtra* pInstanceExtra;
    TESBoundObject* pObject;
    const BGSMod::Attachment::Mod* pMod;
    unsigned char cRank;
    bool bRemoveMod;
    bool bCheckStackFlags;
    char cFavorite;
};
}

// src: PC_PDB_2019 0x140b32230
void ApplyChangesFunctor::WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack)
{
    if (bCheckStackFlags && arStack.HasFlag5())
        return;

    ExtraDataList* extra = arStack.spExtra.ptr;
    extra->RemoveExtra(0x35);
    extra->RemoveExtra(0xBA);

    if (!pInstanceExtra)
        pInstanceExtra = new BGSObjectInstanceExtra;
    if (pMod) {
        unsigned char rank = cRank;
        if (!rank)
            rank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*pObject, *pMod);
        if (bRemoveMod)
            pInstanceExtra->RemoveMod(pMod, 0xFF);
        else
            pInstanceExtra->AddMod(*pMod, 0, rank, true);
    }

    pInstanceExtra->RemoveInvalidMods(TESForm_GetFormComponent(pObject, 'APPA'));
    extra->AddExtra(pInstanceExtra);
    extra->CreateInstanceData(pObject, true);
    if (cFavorite != -2)
        extra->SetFavorite(cFavorite);
}
}   // namespace f4m_140b32230

// @f4 0x142a83800
// `dynamic initializer for 'bShowAllModRanks''   examinemenu.cpp:96
namespace f4m_142a83810 {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace f4m_142a83810

// @f4 0x142a83b90
// `dynamic initializer for 'fInspectModeThumbstickToPanSpeed''   examinemenu.cpp:102
namespace f4m_142a83ba0 {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace f4m_142a83ba0

// @f4 0x142bcc070
// `dynamic atexit destructor for 'bShowAllModRanks''
namespace f4m_142bcc080 {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace f4m_142bcc080

// @f4 0x142bcc0b0
// `dynamic atexit destructor for 'fInspect3DScreenPositionX''
namespace f4m_142bcc0c0 {
// src: PC_PDB_2019 0x142a83890: fInspect3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a83890 and its atexit
// destructor 0x142bcc0c0.
SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142bcc0c0

// @f4 0x142bcc0f0
// `dynamic atexit destructor for 'fInspect3DScreenPositionY''
namespace f4m_142bcc100 {
// src: PC_PDB_2019 0x142a83900: fInspect3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a83900 and its atexit
// destructor 0x142bcc100.
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);
}   // namespace f4m_142bcc100

// @f4 0x142bcc130
// `dynamic atexit destructor for 'fInspectItemScreenScale''
namespace f4m_142bcc140 {
// src: PC_PDB_2019 0x142a83970: fInspectItemScreenScale. One definition, two functions: its dynamic initializer 0x142a83970 and its atexit
// destructor 0x142bcc140.
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142bcc140

// @f4 0x142bcc170
// `dynamic atexit destructor for 'fInspectModeMaxZoomDistance''
namespace f4m_142bcc180 {
// src: PC_PDB_2019 0x142a839e0: fInspectModeMaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a839e0 and its atexit
// destructor 0x142bcc180.
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);
}   // namespace f4m_142bcc180

// @f4 0x142bcc1b0
// `dynamic atexit destructor for 'fInspectModeMinZoomDistance''
namespace f4m_142bcc1c0 {
// src: PC_PDB_2019 0x142a83a50: fInspectModeMinZoomDistance. One definition, two functions: its dynamic initializer 0x142a83a50 and its atexit
// destructor 0x142bcc1c0.
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);
}   // namespace f4m_142bcc1c0

// @f4 0x142bcc1f0
// `dynamic atexit destructor for 'fInspectModePCControlsZoomMultiplier''
namespace f4m_142bcc200 {
// src: PC_PDB_2019 0x142a83ac0: fInspectModePCControlsZoomMultiplier. One definition, two functions: its dynamic initializer 0x142a83ac0 and its atexit
// destructor 0x142bcc200.
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);
}   // namespace f4m_142bcc200

// @f4 0x142bcc230
// `dynamic atexit destructor for 'fInspectModeThumbstickAxisMin''
namespace f4m_142bcc240 {
// src: PC_PDB_2019 0x142a83b30: fInspectModeThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a83b30 and its atexit
// destructor 0x142bcc240.
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142bcc240

// @f4 0x142bcc270
// `dynamic atexit destructor for 'fInspectModeThumbstickToPanSpeed''
namespace f4m_142bcc280 {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace f4m_142bcc280

// @f4 0x142bcc2b0
// `dynamic atexit destructor for 'fInspectModeTriggerRepeatRate''
namespace f4m_142bcc2c0 {
// src: PC_PDB_2019 0x142a83c10: fInspectModeTriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142a83c10 and its atexit
// destructor 0x142bcc2c0.
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142bcc2c0

// @f4 0x142bcc2f0
// `dynamic atexit destructor for 'fInspectModeZoomDelta''
namespace f4m_142bcc300 {
// src: PC_PDB_2019 0x142a83c80: fInspectModeZoomDelta. One definition, two functions: its dynamic initializer 0x142a83c80 and its atexit
// destructor 0x142bcc300.
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
}   // namespace f4m_142bcc300
