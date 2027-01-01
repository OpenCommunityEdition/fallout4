#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include <intrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"
#include "TESFileContainer.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x141263740
// ContainerMenu::ContainerMenu   containermenu.cpp:347
namespace f4m_141263750 {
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

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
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
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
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

// The container menu.  src: PC_PDB_2019 (class name and field names)
class ContainerMenu : public ContainerMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenu(const UIMessage& arMessage);
    virtual ~ContainerMenu();

    std::unique_ptr<BSGFxShaderFXTarget> pPickpocketInfo_mc;   // +430
    unsigned int uiValueStolenFromContainer;                   // +438
    bool bContainerAccessed;                                   // +43C
    bool bAddedTempItems;                                      // +43D
    bool bPlantedExplosiveWeapon;                              // +43E
    bool ContainerIsAnimatingOpen;                             // +43F
};

// Builds the container menu: the pickpocket panel, shaded for the HUD, and counts the opening.
// src: PC_PDB_2019 0x141263750
ContainerMenu::ContainerMenu(const UIMessage&)
    : ContainerMenuBase("ContainerMenu"), uiValueStolenFromContainer(0), bContainerAccessed(false),
      bAddedTempItems(false), bPlantedExplosiveWeapon(false), ContainerIsAnimatingOpen(false)
{
    BSGFxObject::make_unique_ptr(pPickpocketInfo_mc, *uiMovie.pObject, "root1.FilterHolder_mc.Menu_mc.PickpocketInfo_mc");
    pPickpocketInfo_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(pPickpocketInfo_mc.get());
    ++ImageSpaceManager_pInstance->uiContainerMenusOpened;
}
}   // namespace f4m_141263750

// @f4 0x1412638b0
// ContainerMenu::ProcessMessage   containermenu.cpp:365
namespace f4m_1412638c0 {
// ContainerMenu_ProcessMessage: the container menu's message handler (open, close, item changes, updates).

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* data;
};

struct MenuModeEvent {
    MenuModeEvent(const BSFixedString& text) : name(text), arg(0) {}
    BSFixedString name;
    void* arg;
};

struct MovieValue;
struct MovieObjects;
bool Value_ObjectInterface_Invoke(MovieObjects* objects, void* data, MovieValue* result, const char* name, const MovieValue* args, size_t count, bool isDisplay);
void Value_ObjectInterface_ObjectRelease(MovieObjects* objects, MovieValue* value, void* data);

struct MovieValue {
    MovieValue() : objects(0), type(0) {}
    MovieValue(const char* text) : objects(0), type(6) { value.text = text; }
    MovieValue(uint32_t number) : objects(0), type(4) { value.number = number; }
    ~MovieValue()
    {
        if ((bool)((type >> 6) & 1)) {
            Value_ObjectInterface_ObjectRelease(objects, this, value.data);
            objects = 0;
        }
        type = 0;
    }
    void SetString(const char* text) { type = 6; value.text = text; }
    void SetUInt(uint32_t number) { type = 4; value.number = number; }
    bool Invoke(const char* name, MovieValue* result, const MovieValue* args, size_t count)
    {
        return Value_ObjectInterface_Invoke(objects, value.data, result, name, args, count, (type & 0x8f) == 10);
    }

    MovieObjects* objects;
    uint32_t type;
    union {
        const char* text;
        uint32_t number;
        void* data;
    } value;
    void* unk18;
};

struct HandleCount {
    virtual void Unk00();
    virtual void DeleteThis();
    long count;
};

struct KeywordList {
    virtual void Unk00();
    virtual bool HasKeyword(void* keyword, void* instance);
};

struct BaseForm {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct Reference {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1B[5];
    HandleCount handleCount;
    uint8_t unk30[0x20];
    KeywordList keywords;
    uint8_t unk58[0x88];
    BaseForm* base;
    uint8_t unkE8[0x18];
    void* unk100;
};

struct ReferencePtr {
    ReferencePtr(Reference* object) : ref(object) {}
    ~ReferencePtr()
    {
        if (ref) {
            HandleCount* handle = &ref->handleCount;
            if ((_InterlockedDecrement(&handle->count) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
    Reference* ref;
};

struct MenuMessage {
    virtual void Unk00();
    virtual void Unk01();
    virtual void* GetData();
    void* menuName;
    uint32_t type;
};

struct ObjectHandle {
    uint32_t id;
};

inline bool operator==(const ObjectHandle& left, const ObjectHandle& right)
{
    return left.id == right.id;
}

struct ItemMessageData {
    uint8_t unk00[0x18];
    ObjectHandle handle;
    uint32_t unk1C;
    void* item;
};

struct OpenMessageData {
    uint8_t unk00[0x18];
    uint32_t handle;
    uint32_t mode;
    bool flag;
};

struct PlayerObject {
    void* vtable;
    uint8_t unk08[0x2f8];
    void* unk300;
};

struct Interface {
    uint8_t unk00[0x120];
    uint8_t eventSource[0xc0];
    uint32_t unk1E0;
};

struct ItemSet {
    void* unk[3];
};

struct ContainerMenu {
    void* vtable;
    uint8_t unk08[0x18];
    MovieValue menuObject;
    uint8_t unk40[0x18];
    uint32_t flags;
    uint8_t unk5C[0x11c];
    void* unk178;
    uint8_t unk180[0x260];
    ItemSet playerItems;
    ItemSet containerItems;
    uint32_t mode;
    uint8_t unk414[0x14];
    ObjectHandle containerHandle;
    uint8_t unk42C;
    bool unk42D;
    uint8_t unk42E[0xa];
    uint32_t unk438;
    uint8_t unk43C[3];
    bool unk43F;
};

struct FadeParams {
    float unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct ContextSave {
    ContextSave(uint32_t context);
    void Restore();
    uint32_t saved;
};

extern __declspec(thread) uint32_t etMemContextS;

inline ContextSave::ContextSave(uint32_t context)
{
    saved = etMemContextS;
    etMemContextS = context;
}

inline void ContextSave::Restore()
{
    etMemContextS = saved;
}

uint32_t IMenu_ProcessMessage(ContainerMenu* menu);
bool IsInSortedArray(ItemSet* set, void** item);
void SortedInsert(ItemSet* set, void** item);
uint16_t AIProcess_GetAll3DUpdateFlags(void* a);
void AIProcess_Update3dModel(void* a, PlayerObject* player, bool b);
void ContainerMenu_TakeAllItems(ContainerMenu* menu);
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference** out);
void* PowerArmor_GetFurnitureKeyword();
void BSTEventSource_Notify(void* source, MenuModeEvent* event);
void ContainerMenu_RemoveTempItems(ContainerMenu* menu);
int BGSOpenCloseForm_GetOpenState(Reference* ref);
void BGSOpenCloseForm_HandleActivate(Reference* ref, PlayerObject* player);
void* TESObjectREFR_GetOwner(Reference* ref);
void Actor_StealAlarm(PlayerObject* player, Reference* ref, int a, int b, uint32_t c, void* d, bool e);
void PlayerCharacter_UpdateLoadedAmmoRefCount(PlayerObject* player);
void ContainerMenuBase_SetContainerRef(ContainerMenu* menu, uint32_t* handle);
void ContainerMenuBase_SetContainerMenuMode(ContainerMenu* menu, uint32_t mode);
const char* TESNPC_GetShortName(BaseForm* base);
const char* TESObjectREFR_GetDisplayFullName(Reference* ref);
void ContainerMenu_AddTempDroppedItems(ContainerMenu* menu);
bool PowerArmor_QActorInPowerArmor(Reference* actor);
void* PowerArmor_GetPreventCoreStealingKeyword();
bool TESObjectREFR_WornHasKeyword(Reference* ref, void* keyword);
BaseForm* Actor_GetCurrentPackage(Reference* actor);
uint8_t ExtraDataList_GetPowerArmorState(void* a);
void ContainerMenu_AddTempFusionCore(ContainerMenu* menu);
void BSGFxShaderFXTarget_SetToHUDColor(void* a, bool b);
void ContainerMenuBase_UpdatePlayerHasJunk(ContainerMenu* menu);
void* InterfaceStrings_QContainerMenu();
void UI_UpdateMenuMode(Interface* ui, void* a, bool b);
void NiAVObject_UpdateSelected(void* a, FadeParams* params);

extern ObjectHandle hPlayer;
extern PlayerObject* pPlayer_f;
extern void* strTakeAllTheThings;
extern Interface* DAT_1458d0898;

static inline void* GetInventory(PlayerObject* player)
{
    return player->unk300;
}

static inline Reference* Lookup(const uint32_t* handle)
{
    Reference* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &object);
    return object;
}

static inline bool Contains(ItemSet* set, void* item)
{
    return IsInSortedArray(set, &item);
}

static inline void Insert(ItemSet* set, void* item)
{
    SortedInsert(set, &item);
}

static inline void SetVisible(ContainerMenu* menu, bool value)
{
    (*(void (**)(ContainerMenu*, bool))(*(uint8_t**)menu + 0x100))(menu, value);
}

static inline void SetList(ContainerMenu* menu, bool value, int index)
{
    (*(void (**)(ContainerMenu*, bool, int))(*(uint8_t**)menu + 0xf0))(menu, value, index);
}

static inline void RefreshPlayer(ItemMessageData* data)
{
    if (data->handle == hPlayer) {
        if (AIProcess_GetAll3DUpdateFlags(GetInventory(pPlayer_f)))
            AIProcess_Update3dModel(pPlayer_f->unk300, pPlayer_f, true);
    }
}

uint32_t ContainerMenu_ProcessMessage(ContainerMenu* menu, MenuMessage* message)
{
    uint32_t result = 0;
    uint32_t value; // one scratch number: the menu mode on close, the sender handle on item changes
    ContextSave context(0x42);

    switch (message->type) {
    case 0:
        if (menu->unk43F) {
            ReferencePtr container(Lookup(&menu->containerHandle.id));
            if (!container.ref || BGSOpenCloseForm_GetOpenState(container.ref) != 2) {
                Interface* ui = DAT_1458d0898;
                UI_UpdateMenuMode(ui, InterfaceStrings_QContainerMenu(), true);
                menu->unk43F = false;
            }
        }
        if (!(DAT_1458d0898->unk1E0 > 0) && !menu->unk42D) {
            void* target = (*(void* (**)(PlayerObject*, bool))(*(uint8_t**)pPlayer_f + 0x458))(pPlayer_f, true);
            if (target) {
                FadeParams params;
                params.unk08 = 0;
                params.unk10 = 0x200;
                params.unk18 = 0;
                params.unk00 = 0.0f;
                NiAVObject_UpdateSelected(target, &params);
            }
        }
        result = 2;
        break;

    case 1: {
        OpenMessageData* data = (OpenMessageData*)message->GetData();
        uint32_t handle = data->handle;
        ContainerMenuBase_SetContainerRef(menu, &handle);
        ContainerMenuBase_SetContainerMenuMode(menu, data->mode);
        if (data->flag) {
            menu->flags &= ~1u;
            menu->unk43F = true;
        }
        ReferencePtr container(Lookup(&menu->containerHandle.id));
        if (container.ref && container.ref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
            BSTEventSource_Notify(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PowerArmorTransferEntered")));

        const char* title = "$CONTAINER";
        if (menu->mode == 5) {
            title = "$JUNK JET";
        } else if (menu->mode == 7) {
            title = "$SYRINGER";
        } else if (container.ref) {
            BaseForm* base = container.ref->base;
            if (!(base && base->formType == 0x2d) || ((title = TESNPC_GetShortName(base)) != 0 && *title))
                title = TESObjectREFR_GetDisplayFullName(container.ref);
        }

        MovieValue args[2] = { MovieValue(title), MovieValue(menu->mode) };
        menu->menuObject.Invoke("SetContainerInfo", 0, args, 2);
        ContainerMenu_AddTempDroppedItems(menu);

        if (menu->mode == 2) {
            BSTEventSource_Notify(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PickpocketingEntered")));
            if (container.ref) {
                Reference* actor = container.ref->formType == 0x41 ? container.ref : 0;
                if (actor && PowerArmor_QActorInPowerArmor(actor) && !TESObjectREFR_WornHasKeyword(container.ref, PowerArmor_GetPreventCoreStealingKeyword())) {
                    if (!(Actor_GetCurrentPackage(actor) && Actor_GetCurrentPackage(actor)->unk08[0x1c] == 0x2c)) {
                        if (ExtraDataList_GetPowerArmorState(actor->unk100) == 2)
                            ContainerMenu_AddTempFusionCore(menu);
                    }
                }
            }
        }

        BSGFxShaderFXTarget_SetToHUDColor(menu->unk178, menu->mode - 1 <= 1);
        SetVisible(menu, false);
        SetVisible(menu, true);
        menu->menuObject.Invoke("InvalidateLists", 0, 0, 0);
        SetList(menu, false, 0);
        SetList(menu, true, 0);
        ContainerMenuBase_UpdatePlayerHasJunk(menu);
        break;
    }

    case 3: {
        ReferencePtr container(Lookup(&menu->containerHandle.id));
        if (container.ref && container.ref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
            BSTEventSource_Notify(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PowerArmorTransferExited")));
        if (menu->mode == 2)
            BSTEventSource_Notify(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PickpocketingExited")));
        ContainerMenu_RemoveTempItems(menu);
        if (container.ref) {
            if (BGSOpenCloseForm_GetOpenState(container.ref) == 1)
                BGSOpenCloseForm_HandleActivate(container.ref, pPlayer_f);
            value = menu->mode;
            if ((value == 1 || value == 8) && menu->unk438 > 0) {
                PlayerObject* player = pPlayer_f;
                Actor_StealAlarm(player, container.ref, 0, 0, menu->unk438, TESObjectREFR_GetOwner(container.ref), true);
            } else if (value == 5 || value == 7) {
                PlayerCharacter_UpdateLoadedAmmoRefCount(pPlayer_f);
            }
        }
        break;
    }

    case 6:
        if (message->GetData()) {
            ItemMessageData* data = (ItemMessageData*)message->GetData();
            if (data->item == strTakeAllTheThings)
                ContainerMenu_TakeAllItems(menu);
        }
        break;

    case 7:
        if (message->GetData()) {
            ItemMessageData* data = (ItemMessageData*)message->GetData();
            value = data->handle.id;
            if (value == hPlayer.id || value == menu->containerHandle.id) {
                void* item = data->item;
                if (item) {
                    if (value == hPlayer.id && !Contains(&menu->playerItems, item))
                        Insert(&menu->playerItems, item);
                    else if (value == menu->containerHandle.id && !Contains(&menu->containerItems, item))
                        Insert(&menu->containerItems, item);
                } else {
                    SetVisible(menu, value == menu->containerHandle.id);
                    menu->menuObject.Invoke("InvalidateLists", 0, 0, 0);
                    RefreshPlayer(data);
                }
            }
        }
        break;

    default:
        if (!menu->unk42D)
            result = IMenu_ProcessMessage(menu);
        break;
    }

    context.Restore();
    return result;
}
}   // namespace f4m_1412638c0

// @f4 0x1412640a0
// ContainerMenu::OnButtonEventRelease   containermenu.cpp:560
namespace f4m_1412640b0 {
// src: PDB 1.10.155 (the game's global new over the memory manager, its parameter)
inline void* operator new(size_t a_size)
{
    return MemoryManager::Instance().Allocate(a_size, 0, false);
}

namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its constructor and comparison are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_other) const
    {
        return pData == a_other.pData;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// A count the object keeps itself.
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted()
        : uiRefCount(0)
    {
    }

    unsigned int uiRefCount;        // 0x00
};

// What a message box calls with the button pressed.
class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char a_button) = 0;
};

enum WARNING_TYPES
{
    WARN_INGAME_MESSAGE = 0x1a
};

class MessageMenuManager
{
public:
    static MessageMenuManager& QInstance();

    void Create(const char* a_headerText, const char* a_bodyText, IMessageBoxCallback* a_callback,
        WARNING_TYPES a_warningContext, const char* a_button1, const char* a_button2, const char* a_button3,
        const char* a_button4, bool a_ensureUnique);
};

extern MessageMenuManager* DAT_1458d0ae8;      // the message menu manager's instance

enum UI_MESSAGE_TYPE
{
    UIMT_HIDE = 3
};

class UIMessageQueue
{
public:
    static UIMessageQueue& QInstance();

    void AddMessage(const BSFixedString& a_message, UI_MESSAGE_TYPE a_type);
};

extern UIMessageQueue* DAT_1458d0ac8;          // the UI message queue's instance

namespace InterfaceStrings
{
    const BSFixedString& QContainerMenu();
}

// src: PDB 1.10.155 (the two settings): how many entries a container needs before taking all asks, and the question
extern SettingT<GameSettingCollection> sConfirmContainerTakeAll;
extern SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems;

namespace UserEvents
{
    const BSFixedString& QYButton();
    const BSFixedString& QL3();
    const BSFixedString& QR3();
}

extern unsigned int DAT_145a66d78;      // guard of the Cancel string
extern BSFixedString DAT_145a66d70;     // the Cancel string
extern void QCancel_2_destroy_CancelStr();            // destructor of the Cancel string
extern unsigned int DAT_145a66db8;      // guard of the XButton string
extern BSFixedString DAT_145a66db0;     // the XButton string
extern void QXButton_2_destroy_XButtonStr();            // destructor of the XButton string

namespace Scaleform
{
    namespace GFx
    {
        // A script value; calling a method of a display object goes through its object interface.
        class Value
        {
        public:
            enum ValueType
            {
                VT_DisplayObject = 10
            };

            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* a_object, Value* a_result, const char* a_method, const Value* a_arguments,
                    unsigned __int64 a_count, bool a_displayObject);
            };

            union ValueUnion
            {
                void* pData;
            };

            bool IsDisplayObject() const
            {
                return (Type & VTC_TypeMask) == VT_DisplayObject;
            }

            bool Invoke(const char* a_method, Value* a_result, const Value* a_arguments, unsigned __int64 a_count)
            {
                return pObjectInterface->Invoke(mValue.pData, a_result, a_method, a_arguments, a_count, IsDisplayObject());
            }

            bool Invoke(const char* a_method, Value* a_result = 0)
            {
                return Invoke(a_method, a_result, 0, 0);
            }

            ObjectInterface* pObjectInterface;   // 0x00
            ValueType Type;                      // 0x08
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };
    }
}

// The engine's dynamic array, on the shared base types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct InventoryUserUIInterfaceEntry;

class InventoryUserUIInterface
{
public:

    void* unk000;                   // 0x000
    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* unk020;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* unk038;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;   // 0x060

    void* unk078;                   // 0x078
};

class IMenu
{
public:
    virtual ~IMenu();


    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    Scaleform::GFx::Value MenuObj;  // 0x020

    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
};

class GameMenuBase : public IMenu
{
public:

    void* unk070;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    void* unk088;                   // 0x088
    void* unk090;                   // 0x090
    void* unk098;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* unk0B0;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* unk0D0;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
};

enum ContainerMenuMode
{
    WORKBENCH = 6
};

class ContainerMenuBase : public GameMenuBase
{
public:
    void SetMessageBoxMode(bool a_messageBoxMode);

protected:
    void UpdatePlayerHasJunk();

public:

    void* unk0E0;                   // 0x0E0
    void* unk0E8;                   // 0x0E8
    void* unk0F0;                   // 0x0F0
    void* unk0F8;                   // 0x0F8
    void* unk100;                   // 0x100
    void* unk108;                   // 0x108
    void* unk110;                   // 0x110
    void* unk118;                   // 0x118
    void* unk120;                   // 0x120
    void* unk128;                   // 0x128
    void* unk130;                   // 0x130
    void* unk138;                   // 0x138
    void* unk140;                   // 0x140
    void* unk148;                   // 0x148
    void* unk150;                   // 0x150
    void* unk158;                   // 0x158
    void* unk160;                   // 0x160
    void* unk168;                   // 0x168
    void* unk170;                   // 0x170
    void* unk178;                   // 0x178
    void* unk180;                   // 0x180
    void* unk188;                   // 0x188
    void* unk190;                   // 0x190
    void* unk198;                   // 0x198
    void* unk1A0;                   // 0x1A0
    void* unk1A8;                   // 0x1A8
    void* unk1B0;                   // 0x1B0
    void* unk1B8;                   // 0x1B8
    void* unk1C0;                   // 0x1C0
    void* unk1C8;                   // 0x1C8
    void* unk1D0;                   // 0x1D0
    void* unk1D8;                   // 0x1D8
    void* unk1E0;                   // 0x1E0
    void* unk1E8;                   // 0x1E8
    void* unk1F0;                   // 0x1F0
    void* unk1F8;                   // 0x1F8
    void* unk200;                   // 0x200
    void* unk208;                   // 0x208
    void* unk210;                   // 0x210
    void* unk218;                   // 0x218
    InventoryUserUIInterface ContainerInv;   // 0x220

    void* unk2A0;                   // 0x2A0
    void* unk2A8;                   // 0x2A8
    void* unk2B0;                   // 0x2B0
    void* unk2B8;                   // 0x2B8
    void* unk2C0;                   // 0x2C0
    void* unk2C8;                   // 0x2C8
    void* unk2D0;                   // 0x2D0
    void* unk2D8;                   // 0x2D8
    void* unk2E0;                   // 0x2E0
    void* unk2E8;                   // 0x2E8
    void* unk2F0;                   // 0x2F0
    void* unk2F8;                   // 0x2F8
    void* unk300;                   // 0x300
    void* unk308;                   // 0x308
    void* unk310;                   // 0x310
    void* unk318;                   // 0x318
    void* unk320;                   // 0x320
    void* unk328;                   // 0x328
    void* unk330;                   // 0x330
    void* unk338;                   // 0x338
    void* unk340;                   // 0x340
    void* unk348;                   // 0x348
    void* unk350;                   // 0x350
    void* unk358;                   // 0x358
    void* unk360;                   // 0x360
    void* unk368;                   // 0x368
    void* unk370;                   // 0x370
    void* unk378;                   // 0x378
    void* unk380;                   // 0x380
    void* unk388;                   // 0x388
    void* unk390;                   // 0x390
    void* unk398;                   // 0x398
    void* unk3A0;                   // 0x3A0
    void* unk3A8;                   // 0x3A8
    void* unk3B0;                   // 0x3B0
    void* unk3B8;                   // 0x3B8
    void* unk3C0;                   // 0x3C0
    void* unk3C8;                   // 0x3C8
    void* unk3D0;                   // 0x3D0
    void* unk3D8;                   // 0x3D8
    void* unk3E0;                   // 0x3E0
    void* unk3E8;                   // 0x3E8
    void* unk3F0;                   // 0x3F0
    void* unk3F8;                   // 0x3F8
    void* unk400;                   // 0x400
    void* unk408;                   // 0x408
    ContainerMenuMode eMode;         // 0x410

    void* unk418;                   // 0x418
    void* unk420;                   // 0x420
    void* unk428;                   // 0x428
};

namespace nsContainerMenu
{
    // Asks whether to take everything.
    class ConfirmTakeAllTheThingsCallback : public IMessageBoxCallback
    {
    public:
        ConfirmTakeAllTheThingsCallback(ContainerMenuBase* a_menu)
            : pThisMenu(a_menu)
        {
        }

        virtual void operator()(char a_button);

        ContainerMenuBase* pThisMenu;   // 0x10
    };
}

class BSGFxShaderFXTarget;

class ContainerMenu : public ContainerMenuBase
{
public:
    virtual bool OnButtonEventRelease(const BSFixedString& a_eventName);

protected:
    void TakeAllItems();
    void StoreAllMiscItems();

public:
    BSGFxShaderFXTarget* pPickpocketInfo_mc;    // 0x430
    unsigned int uiValueStolenFromContainer;    // 0x438
    bool bContainerAccessed;                    // 0x43C
    bool bAddedTempItems;                       // 0x43D
    bool bPlantedExplosiveWeapon;               // 0x43E
    bool ContainerIsAnimatingOpen;              // 0x43F
};

inline MessageMenuManager& MessageMenuManager::QInstance()
{
    return *DAT_1458d0ae8;
}

inline UIMessageQueue& UIMessageQueue::QInstance()
{
    return *DAT_1458d0ac8;
}

namespace
{
    // The "Cancel" user event. This accessor is inlined at its call.
    inline const BSFixedString& QCancel()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = DAT_145a66d78;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a66d78 = flags;
            new (&DAT_145a66d70) BSFixedString("Cancel");
            atexit(QCancel_2_destroy_CancelStr);
        }
        return DAT_145a66d70;
    }

    // The "XButton" user event. This accessor is inlined at its call.
    inline const BSFixedString& QXButton()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = DAT_145a66db8;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a66db8 = flags;
            new (&DAT_145a66db0) BSFixedString("XButton");
            atexit(QXButton_2_destroy_XButtonStr);
        }
        return DAT_145a66db0;
    }
}

// src: PC_PDB_2019 0x1412640b0
bool ContainerMenu::OnButtonEventRelease(const BSFixedString& a_eventName)
{
    bool bResult = true;
    if (a_eventName == QCancel())
    {
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QContainerMenu(), UIMT_HIDE);
    }
    else if (a_eventName == QXButton())
    {
        if (ContainerInv.StackedEntriesA.size >= uConfirmContainerTakeAllMinimumItems.uValue.u)
        {
            MessageMenuManager::QInstance().Create("", sConfirmContainerTakeAll.uValue.str,
                new nsContainerMenu::ConfirmTakeAllTheThingsCallback(this), WARN_INGAME_MESSAGE, "$OK", "$Cancel", 0, 0,
                false);
            SetMessageBoxMode(true);
        }
        else
        {
            TakeAllItems();
        }
    }
    else if (a_eventName == UserEvents::QYButton())
    {
        if (eMode == WORKBENCH)
        {
            StoreAllMiscItems();
            UpdatePlayerHasJunk();
        }
        else
        {
            MenuObj.Invoke("onToggleEquip");
        }
    }
    else if (a_eventName == UserEvents::QL3())
    {
        MenuObj.Invoke("requestSort");
    }
    else if (a_eventName == UserEvents::QR3())
    {
        MenuObj.Invoke("onInspect");
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
}   // namespace f4m_1412640b0

// @f4 0x141264f30
// ContainerMenu::OpenContainerMenu   containermenu.cpp:1196
namespace f4m_141264f40 {
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kACHR = 0x41,
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetOwnedNoCrime() const;
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound names)
    BSPointerHandle<TESObjectREFR> GetHandle();
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;

    // The reference as an actor, or null.  src: reasoned
    Actor* AsActor() { return formType == kACHR ? reinterpret_cast<Actor*>(this) : 0; }

    virtual ~TESObjectREFR();
    uint8_t pad08[0x12];
    uint8_t formType;                        // +1A
    uint8_t pad1B[0xe5];
    ExtraDataList* spExtraList;              // +100  (a BSTSmartPointer)
};
// The player.  src: reasoned
extern Actor* pPlayer_f;

// How the container menu opens.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ContainerMenuMode {
    kLoot = 0,
    kSteal = 1,
    kPickpocket = 2,
};

// Sent when the container menu opens.  src: PC_PDB_2019 (struct name); layout src: reasoned
struct OpenContainerMenuEventData {
    BSPointerHandle<TESObjectREFR> containerRef;   // +0
    ContainerMenuMode mode;                        // +4
    bool containerAnimatingOpen;                   // +8
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void Notify(const Event& event);
};

// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;
// The container event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>)
extern BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* DAT_145a65b08;
extern uint64_t DAT_145a65b50[];

// The container event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* GetOpenContainerMenuEventSource()
{
    if (!DAT_145a65b08) {
        DAT_145a65b08 = new (DAT_145a65b50) BSTGlobalEvent::EventSource<OpenContainerMenuEventData>(DAT_1458cec18->eventSources);
    }
    return DAT_145a65b08;
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The container menu.  src: PC_PDB_2019 (class name)
class ContainerMenu : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    static void OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
};

// Asks for the container menu on a reference: looting an unowned or allowed container, or stealing from one the
// player does not own; says whether the container plays its opening animation.  src: PC_PDB_2019 0x141264f40
void ContainerMenu::OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen)
{
    OpenContainerMenuEventData data = { arContainer.GetHandle(), aeMode, aContainerAnimatingOpen };
    if (aeMode == kLoot && !arContainer.AsActor() && !arContainer.IsAnOwner(pPlayer_f, true, false) &&
        !arContainer.spExtraList->GetOwnedNoCrime()) {
        data.mode = kSteal;
    }
    GetOpenContainerMenuEventSource()->source.Notify(data);
}
}   // namespace f4m_141264f40

// @f4 0x141265000
// ContainerMenu::PopulateMenuObj   containermenu.cpp:612
namespace f4m_141265010 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    bool operator!=(const BSUntypedPointerHandle& other) const { return handle != other.handle; }
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESForm;
class TBO_InstanceData;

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
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    uint8_t pad08[0x18];
    BSHandleRefObject handleRef;   // +20
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    T* ptr;
};

class HandleManager;
// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};
// A counted pointer found by handle.  src: PC_PDB_2019 (class name)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
};
// The player's handle.  src: reasoned
extern BSPointerHandle<TESObjectREFR> hPlayer;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound names)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;
    int GetInventoryValue(unsigned int stack, bool scaled) const;

    TESForm* object;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetIsStolen(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& owner,
        int value) const;
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int hInvHandle;                 // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound names)
    void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);
    void PopulateItemCardInfo(const InventoryUserUIInterfaceEntry& entry, Scaleform::GFx::Value& menuObject);
}

// Tells whether an item is too heavy for the side it would go to.  src: PC_PDB_2019 (class name); layout src:
// reasoned (the weights and capacities of the container and the player)
class DisableHeavyItemsFunc {
public:
    float containerWeight;                   // +00
    float containerCapacity;                 // +04
    float playerWeight;                      // +08
    float playerCapacity;                    // +0C
};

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

    uint8_t pad08[0x408];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
protected:
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);

public:

    int eMode;                               // +410  src: PC_PDB_2019 (field name; ContainerMenuMode)
    uint32_t pad414;
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// The menu that shows a container's or another actor's inventory.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
protected:
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);
    // src: PC_PDB_2019 (bound name)
    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem& item) const;
};

// Fills the movie's object of one entry: the base menu's fields, then for the container's items whether taking them
// is stealing, that they are in the container, and no quantity box for weightless items; for the player's items, no
// quantity box in mode 4 or when the item is an explosive to plant.
// src: PC_PDB_2019 0x141265010
void ContainerMenu::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    ContainerMenuBase::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        if (ahInventoryRef != hPlayer) {
            if (eMode != 3) {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahInventoryRef, spRef);
                arMenuObj.SetMember("isStealing",
                    Scaleform::GFx::Value(arEntry.GetIsStolen(spRef, item->GetInventoryValue(arEntry.GetFirstStack(), false))));
            }
            arMenuObj.SetMember("inContainer", Scaleform::GFx::Value(true));
            unsigned int stack = arEntry.GetFirstStack();
            TESForm* object = item->object;
            arMenuObj.SetMember("suppressQuantityMenu",
                Scaleform::GFx::Value(!(TESWeightForm::GetFormWeight(object, item->GetInstanceData(stack)) > 0.0f)));
        } else if (eMode == 4 || ShouldPlantExplosiveWeapon(*item)) {
            arMenuObj.SetMember("suppressQuantityMenu", Scaleform::GFx::Value(true));
        }
    }
}
}   // namespace f4m_141265010

// @f4 0x1412655b0
// ContainerMenu::UpdateList   containermenu.cpp:1479
namespace f4m_1412655c0 {
// src: PC_PDB_2019 0x1412655c0 (function name, the parameter abInContainer and the locals listArray, containerValidFunc,
// hplayerRef and playerValidFunc)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, typedef and template argument names and
// the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSInventoryItem;
class ButtonEvent;
class InventoryUserUIInterfaceEntry;
class MenuOpenCloseEvent;
class TESBoundObject;
class UIMessage;
struct InvInterfaceStateChangeEvent;
struct UIShaderFXInfo;

template <class T>
class NiRect;

// src: PDB 1.10.155 (class template, member, the constructor; the destructor, the conversion, the dereference, the
// assignment of a pointer and getPtr are header definitions after the class, where the debug data places them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    NiPointer& operator=(T* apObject);

    T* getPtr() const;

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 0x14000a2c0 (the TESObjectREFR instance)
template <class T>
inline NiPointer<T>::~NiPointer()
{
    if (m_pObject) m_pObject->DecRefCount();
}

// src: PDB 1.10.155 (the conversion to the pointer)
template <class T>
inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}

// src: PDB 1.10.155 (the dereference)
template <class T>
inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}

// src: PC_PDB_2019 0x14000a3b0 (the TESObjectREFR instance)
template <class T>
inline NiPointer<T>& NiPointer<T>::operator=(T* apObject)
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

// src: PDB 1.10.155 (getPtr)
template <class T>
inline T* NiPointer<T>::getPtr() const
{
    return m_pObject;
}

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

// src: PDB 1.10.155 (class template, the constants, member, the two constructors, QAge, QIndex, IsBitwiseNull and
// SetBitwiseNull; the handle manager's interface reads the protected members, so the debug data's labels imply its friend line)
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

    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int auiBits) : iBits(auiBits) {}

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }
    void SetBitwiseNull() { iBits = 0; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahHandle) : Handle(ahHandle) {}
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

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155 (class
// template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // a stale handle (the entry no longer in use, of another age, or naming another object) is cleared as well
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            aHandle.SetBitwiseNull();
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

    BSPointerHandleSmartPointer(H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class, base, the destructor, IsActor, the members): a private stand-in, because the shared header's
// TESForm declares no IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only declared here, so the pointer is
// converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

// src: PC_PDB_2019 0x140411410 (GetHandle); src: PDB 1.10.155 (class, the first two bases, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PC_PDB_2019 0x140daa580 (RequestDetectionLevel); src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();

    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_f;

// src: PDB 1.10.155 (class template over the shared allocator and base)
template <class Elem, class Store>
class BSTArray : protected Store, public BSTArrayBase
{
};

// src: PDB 1.10.155 (class, members; the base is one gap)
class InventoryUserUIInterface
{
protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;   // 60
    bool bEntriesInvalid;                                                             // 78
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (struct template, the nested class Allocator): a private declaration, because the shared header
// BSTAlignedHeapArrayAllocator_16.h names the nested class differently
template <int AlignBytes>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

namespace Scaleform
{
// src: PDB 1.10.155 (class, the destructor, member)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // 08
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class CountImpl, int StatId>
class RefCountBaseStatImpl : public CountImpl
{
};

// src: PDB 1.10.155 (class template, base)
template <class Owner, int StatId>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatId>
{
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
// src: PDB 1.10.155 (class, base, the nested struct Params, the destructor, Call)
class FunctionHandler : public RefCountBase<FunctionHandler, 2>
{
public:
    struct Params;

    virtual ~FunctionHandler();
    virtual void Call(const Params&) = 0;
};

// src: PDB 1.10.155 (class Value: the enumerations ValueTypeControl and ValueType with the enumerators used, the nested class
// ObjectInterface with GetMember and ObjectRelease, the union ValueUnion, the members, the constructor, the destructor,
// GetType, IsDisplayObject, GetMember, IsManagedValue and ReleaseManagedValue); the library forces GetType, IsDisplayObject,
// GetMember and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_OrphanedBit = 0x20,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease and GetMember; its other members are left out)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}

        void ObjectRelease(Value*, void*);
        bool GetMember(void*, const char*, Value*, bool) const;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetMember(const char* apMemberName, Value* apMemberOut) const
    {
        return pObjectInterface->GetMember(mValue.pData, apMemberName, apMemberOut, IsDisplayObject());
    }

protected:
    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;   // 00
    ValueType Type;                      // 08
    ValueUnion mValue;                   // 10
    unsigned __int64 DataAux;            // 18

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (class, base, the destructor, MapCodeObjectFunctions, Call)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    virtual void MapCodeObjectFunctions();
    virtual void Call(const Params&);
};

// src: PDB 1.10.155 (class, the destructor, member)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

protected:
    bool InputEventHandlingEnabled;   // 08
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED = 0,
    UIMR_IGNORE = 1,
    UIMR_PASS_ON = 2
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum MENU_RENDER_CONTEXT
{
    MRC_MENU_DELETE = 0,
    MRC_PRE_DISPLAY = 1,
    MRC_RENDER_SCREENSPACE = 2,
    MRC_RENDER_COPYQUADS = 3,
    MRC_RENDER_IMAGESPACE = 4,
    MRC_ENSURE_DISPLAY_MENU_CALLED = 5,
    MRC_POST_DISPLAY = 6
};

// src: PDB 1.10.155 (class, bases, the destructor, the virtual functions of the primary table in order, member MenuObj; the
// members after it are one gap)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);

private:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

public:
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the destructor, AppendShaderFXInfos; its members are one gap)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;

protected:
    unsigned char unknown070[0x70];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum ContainerMenuMode
{
    LOOT = 0,
    STEALING_FROM_CONTAINER = 1,
    PICKPOCKET = 2,
    TEAMMATE = 3,
    POWER_ARMOR = 4,
    JUNK_JET_RELOAD = 5,
    WORKBENCH = 6,
    SYRINGER_RELOAD = 7,
    STEALING_FROM_POWER_ARMOR = 8
};

// src: PC_PDB_2019 0x140b0c2f0 (UpdateList_Helper); src: PDB 1.10.155 (class, bases, the nested class IValidFunc, the
// destructor, QContainerRef, the virtual functions of the primary table in order, members; untouched ranges are gaps named by
// their offset)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    // src: PDB 1.10.155 (class, members, the constructor with its parameters ahInventoryRef and arMenu, the copy constructor,
    // operator() and the assignment)
    class IValidFunc
    {
    public:
        IValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu) : hInventoryRef(ahInventoryRef), rMenu(arMenu) {}

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const = 0;

    protected:
        IValidFunc(const IValidFunc&);
        IValidFunc& operator=(const IValidFunc&);

        BSPointerHandle<TESObjectREFR> hInventoryRef;   // 08
        ContainerMenuBase& rMenu;                       // 10
    };

    virtual ~ContainerMenuBase();

protected:
    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }

    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR>, const InventoryUserUIInterfaceEntry&, Scaleform::GFx::Value&) = 0;
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;

    void UpdateList_Helper(InventoryUserUIInterface&, BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>&, Scaleform::GFx::Value&,
                           IValidFunc&, bool);

    unsigned char unknown0f0[0xb0];
    InventoryUserUIInterface PlayerInv;                                                  // 1a0
    InventoryUserUIInterface ContainerInv;                                               // 220
    unsigned char unknown2a0[0x140];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialPlayerUpdateList;      // 3e0
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialContainerUpdateList;   // 3f8
    ContainerMenuMode eMode;                                                             // 410
    unsigned char unknown414[0x14];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

namespace nsContainerMenu
{
    // src: PC_PDB_2019 0x141268f20 (the constructor, its parameters ahInventoryRef, arMenu and aeMode); src: PDB 1.10.155
    // (namespace, class, base, members, operator(), the copy constructor and the assignment)
    class ValidFunc : public ContainerMenuBase::IValidFunc
    {
    public:
        ValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode) :
            IValidFunc(ahInventoryRef, arMenu),
            eMode(aeMode)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spInventoryRef(ahInventoryRef);
            Actor* pInventoryActor = spInventoryRef ? spInventoryRef->IsActor() : 0;
            iDetectionLevel = pInventoryActor ? pInventoryActor->RequestDetectionLevel(pPlayer_f, DETECTION_PRIORITY_NORMAL) : 0;
        }

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const;

    private:
        ValidFunc(const ValidFunc&);
        ValidFunc& operator=(const ValidFunc&);

        ContainerMenuMode eMode;   // 18
        int iDetectionLevel;       // 1c
    };
}

// src: PC_PDB_2019 0x1412655c0 (UpdateList); src: PDB 1.10.155 (class, base, the destructor)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual void UpdateList(bool abInContainer);
};

// src: PC_PDB_2019 0x1412655c0
void ContainerMenu::UpdateList(bool abInContainer)
{
    Scaleform::GFx::Value listArray;

    if (abInContainer)
    {
        nsContainerMenu::ValidFunc containerValidFunc(QContainerRef(), *this, eMode);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, PartialContainerUpdateList, listArray, containerValidFunc, true);
    }
    else
    {
        BSPointerHandle<TESObjectREFR> hplayerRef = pPlayer_f->GetHandle();
        nsContainerMenu::ValidFunc playerValidFunc(hplayerRef, *this, eMode);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PartialPlayerUpdateList, listArray, playerValidFunc, false);
    }

    UpdateEncumbranceAndCaps(abInContainer, 0);
}
}   // namespace f4m_1412655c0

// @f4 0x141265800
// ContainerMenu::DoItemTransfer   containermenu.cpp:703
namespace f4m_141265810 {
// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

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
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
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
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    const char* GetDisplayFullName();

    BSHandleRefObject handleRef;   // +20
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr) {
                ptr->handleRef.DecRefCount();
            }
            ptr = other.ptr;
            other.ptr = 0;
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    T* ptr;
};

class HandleManager;
// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        unsigned int id;
    };
}

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem;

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

    InventoryInterface::Handle hInvHandle;   // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    void QueueListUpdate();
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !listChanged && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                               : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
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

// A string the engine shares by pointer.  src: PC_PDB_2019 (class name)
class BSFixedString;
// The interface's menu names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QContainerMenu();
}
// The kinds of menu messages.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kHide = 3,
};
// The queue of menu messages.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
    // The queue.  src: modding community (CommonLibF4 UIMessageQueue::GetSingleton)
    static UIMessageQueue* GetSingleton();
};
// The menu message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // Groups the inventory-change messages sent while it lives.  src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext {
    public:
        // src: PC_PDB_2019 (bound names)
        ScopedInventoryChangeMessageContext(bool groupMessages, bool silent);
        ~ScopedInventoryChangeMessageContext();
        uint8_t pad00[1];
    };
};

// The messages of the HUD.  src: PC_PDB_2019 (namespace name)
namespace SendHUDMessage {
    // src: PC_PDB_2019 (bound name)
    void ShowHUDMessage(const char* message, const char* sound, bool throttle, bool warning);
}
// The crimes of taking items.  src: PC_PDB_2019 (namespace name)
namespace ItemSteal {
    // src: PC_PDB_2019 (bound name)
    void NotifyOfItemSteal(unsigned int count);
}

// src: PC_PDB_2019 (bound name)
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
// The message shown when a teammate cannot carry more.  src: PC_PDB_2019 (symbol name)
extern SettingT<GameSettingCollection> sTeammateOverencumbered;
// The format "%s %s".  src: reasoned
extern const char DAT_142c7cb48[];

// The modes of the container menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ContainerMenuMode {
    kLoot = 0,
    kSteal = 1,
    kPickpocket = 2,
    kTeammate = 3,
    kPowerArmor = 4,
    kStealingPowerArmor = 8,
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    bool ClampItemAmountByWeight(const BGSInventoryItem& item, unsigned int stack, unsigned int count,
        unsigned int& clampedCount, bool fromContainer) const;

public:
    uint8_t pad08[0x198];
    InventoryUserUIInterface PlayerInv;              // +1A0
    InventoryUserUIInterface ContainerInv;           // +220
    uint8_t pad2A0[0x170];
    ContainerMenuMode eMode;                         // +410
    uint8_t pad414[0x14];
    BSPointerHandle<TESObjectREFR> hContainerRef;    // +428
    uint8_t pad42C[4];
};

// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
public:
    // The results of moving an item.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum TRANSFER_RESULT {
        kTransferFailed = 0,
        kTransferDone = 1,
        kTransferTooHeavy = 2,
        kTransferStolen = 4,
    };
    // src: PC_PDB_2019 (bound name)
    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& entry, unsigned int count, bool fromContainer);

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer);
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& item, unsigned int stack) const;
};

// Moves the chosen amount of one entry between the lists: clamps the amount by what the receiver can carry (one at a
// time for power armor), tells the player when a teammate can carry nothing more, and after the move closes the menu
// or refreshes both lists and reports a theft.
// src: PC_PDB_2019 0x141265810
void ContainerMenu::DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry& entry =
        abFromContainer ? ContainerInv.GetEntry(auiItemIndex) : PlayerInv.GetEntry(auiItemIndex);
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry.hInvHandle.id);
    if (item && !IsPlantedExplosiveWeapon(*item, entry.GetFirstStack())) {
        unsigned int uiamount = auiAmount;
        ClampItemAmountByWeight(*item, entry.GetFirstStack(), auiAmount, uiamount, abFromContainer);
        if (eMode == kPowerArmor) {
            if (uiamount) {
                uiamount = 1;
            }
        }
        if (eMode == kTeammate && uiamount == 0 && auiAmount != 0) {
            NiPointer<TESObjectREFR> spcontainer;
            {
                NiPointer<TESObjectREFR> found;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, found);
                spcontainer = static_cast<NiPointer<TESObjectREFR>&&>(found);
            }
            char message[0x104];
            FormatTextBuffer(message, 0x104, DAT_142c7cb48, spcontainer->GetDisplayFullName(),
                sTeammateOverencumbered.uValue.str);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        } else {
            TRANSFER_RESULT result = TransferItem(entry, uiamount, abFromContainer);
            if (result == kTransferTooHeavy) {
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QContainerMenu(), kHide);
            } else if (result == kTransferStolen) {
                PlayerInv.QueueListUpdate();
                ContainerInv.QueueListUpdate();
                if (eMode == kSteal || eMode == kPickpocket || eMode == kStealingPowerArmor) {
                    ItemSteal::NotifyOfItemSteal(uiamount);
                }
            }
        }
    }
}
}   // namespace f4m_141265810

// @f4 0x141265f30
// ContainerMenu::ToggleItemEquipped   containermenu.cpp:1444
namespace f4m_141265f40 {
struct BSFixedString;
struct TESBoundObject;
struct PlayerCharacter;
struct AIProcess;
struct UIMessageQueue;
class BGSInventoryInterface;

// A packed handle into the game's pointer handle manager.  src: CommonLibF4
struct BSPointerHandle
{
    unsigned int iBits; // 0x00
};

// The reference count a handle-referenced form carries, and the call that frees it.  src: PDB 1.10.155
struct NiRefObject
{
    virtual ~NiRefObject();    // 0x00 the vtable
    virtual void DeleteThis(); // 0x08 the second virtual, called once the count reaches zero
    long uiRefCount;           // 0x08

    void DecRef()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct BSHandleRefObject : NiRefObject // src: PDB 1.10.155
{
};

// Holds one reference count of a form; the count is dropped when the pointer dies.  src: CommonLibF4
template <class T>
struct NiPointer
{
    T* m_pObject; // 0x00

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        if (m_pObject != nullptr)
            m_pObject->handleRefObject.DecRef();
    }
};

struct TESForm // src: PDB 1.10.155
{
    char pad_0000[0x1a];
    unsigned char cFormType; // 0x1a
};

struct TESBoundObject : TESForm // src: PDB 1.10.155
{
};

struct TESObjectREFR : TESForm // src: PDB 1.10.155
{
    char pad_001b[5];
    BSHandleRefObject handleRefObject; // 0x20
};

struct PlayerCharacter : TESObjectREFR // src: PDB 1.10.155
{
    char pad_0030[0x2d0];
    AIProcess* pCurrentProcess; // 0x300
    char pad_0308[0x138];
    unsigned int uiMoreFlags;   // 0x440
};

struct BGSInventoryItem // src: PDB 1.10.155
{
    TESBoundObject* pObject; // 0x00
};

// The id an inventory item is looked up by.  src: PDB 1.10.155
struct InventoryInterfaceHandle
{
    unsigned int uiID; // 0x00
};

// The stack indices of one entry: four inline shorts, a heap block past that.  src: CommonLibF4
struct StackIndexAllocator
{
    uint32_t capacity : 31;          // 0x00
    uint32_t usesInternalBuffer : 1; // 0x00:31
    union
    {
        void* pExternal;             // 0x08
        unsigned short usInline[4];  // 0x08
    } Buffer;
};

struct StackIndexArray : StackIndexAllocator, BSTArrayBase // src: PDB 1.10.155
{
};

// One row of an inventory list.  src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle; // 0x00
    StackIndexArray usStackIndexA;       // 0x08
};

// One side of the container menu: the listed entries and whether they are stale.  src: PDB 1.10.155
struct InventoryUserUIInterface
{
    struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase // the heap block, its capacity and the count
    {
    };

    EntryArray StackedEntriesA; // 0x00
    bool bEntriesInvalid;       // 0x18
    char pad_0019[0x67];
};

// What an inventory update message carries back to the interface.  src: PDB 1.10.155
struct IUIMessageData
{
    virtual ~IUIMessageData(); // 0x00
    char pad_0008[0x10];
};

struct InventoryUpdateData : IUIMessageData // src: PDB 1.10.155
{
    InventoryUpdateData();
    BSPointerHandle hInventoryRef;      // 0x18
    const TESBoundObject* pUpdateObj;   // 0x20
};

class ContainerMenu // src: PC_PDB_2019 0x141265f40
{
protected:
    virtual void ToggleItemEquipped(int aItemIndex, bool aInContainer); // vtable slot 25

public:
    char pad_0008[0x1f8];
    InventoryUserUIInterface PlayerInv;    // 0x200
    InventoryUserUIInterface ContainerInv; // 0x280
    char pad_0300[0x110];
    int eMode;                             // 0x410
    char pad_0414[0x14];
    BSPointerHandle hContainerRef;         // 0x428
};

extern PlayerCharacter* pPlayer_f;
extern BGSInventoryInterface* DAT_1458d4980;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern void* DAT_1459d75c8;
extern UIMessageQueue* DAT_1458d0ac8;
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern unsigned int hPlayer;

bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle& arHandle, NiPointer<TESObjectREFR>& arOut);
const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface* apInterface, const unsigned int& aruiHandleID);
bool ActorEquipManager_ToggleEquipItem(void* apManager,
                   PlayerCharacter* apActor,
                   const InventoryInterfaceHandle& arHandle,
                   unsigned int auiStackIndex,
                   const TESBoundObject* apEquipSlot,
                   bool abPlaySound,
                   bool abIsPlayer);
void Actor_DispelPermanentMagic(PlayerCharacter* apActor, bool abFirst, bool abSecond, bool abThird, bool abFourth, bool abFifth);
void AIProcess_Update3dModel(AIProcess* apProcess, PlayerCharacter* apActor, bool abUpdate);
const BSFixedString& InterfaceStrings_QContainerMenu();
void UIMessageQueue_AddMessage(UIMessageQueue* apQueue,
                   const BSFixedString& arMenuName,
                   int aeMessageType,
                   std::unique_ptr<InventoryUpdateData>& arData);

void ContainerMenu::ToggleItemEquipped(int aItemIndex, bool aInContainer)
{
    if (aItemIndex > -1)
    {
        PlayerCharacter* pPlayer = pPlayer_f;
        if (aInContainer)
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface_GetSmartPointer(this->hContainerRef, spref);
            if (spref.m_pObject == nullptr)
                return;
            pPlayer = nullptr;
            if (spref.m_pObject->cFormType == 65)
                pPlayer = (PlayerCharacter*)spref.m_pObject;
        }
        if (pPlayer != nullptr)
        {
            InventoryUserUIInterfaceEntry* pEntry;
            if (aInContainer)
            {
                if (!this->ContainerInv.bEntriesInvalid
                    && aItemIndex >= 0
                    && (unsigned int)aItemIndex < this->ContainerInv.StackedEntriesA.size)
                    pEntry = &((InventoryUserUIInterfaceEntry*)this->ContainerInv.StackedEntriesA.data)[(unsigned int)aItemIndex];
                else
                    pEntry = &InventoryUserUIInterface_INVALID_ENTRY;
            }
            else
            {
                if (!this->PlayerInv.bEntriesInvalid
                    && aItemIndex >= 0
                    && (unsigned int)aItemIndex < this->PlayerInv.StackedEntriesA.size)
                    pEntry = &((InventoryUserUIInterfaceEntry*)this->PlayerInv.StackedEntriesA.data)[(unsigned int)aItemIndex];
                else
                    pEntry = &InventoryUserUIInterface_INVALID_ENTRY;
            }

            const BGSInventoryItem* pItem = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, pEntry->hInvHandle.uiID);
            if (pItem != nullptr)
            {
                TESBoundObject* pObject = pItem->pObject;
                if (pObject != nullptr && pObject->cFormType != 44)
                {
                    if (this->eMode == 3)
                        pPlayer->uiMoreFlags |= 0x1000;

                    unsigned char* pBuffer;
                    if (pEntry->usStackIndexA.usesInternalBuffer)
                        pBuffer = (unsigned char*)&pEntry->usStackIndexA.Buffer;
                    else
                        pBuffer = (unsigned char*)pEntry->usStackIndexA.Buffer.pExternal;

                    ActorEquipManager_ToggleEquipItem(DAT_1459d75c8,
                                  pPlayer,
                                  pEntry->hInvHandle,
                                  *(unsigned short*)pBuffer,
                                  nullptr,
                                  true,
                                  pPlayer != TESObjectREFR_pPlayerRefr);
                    Actor_DispelPermanentMagic(pPlayer, false, false, false, true, false);
                    AIProcess_Update3dModel(pPlayer->pCurrentProcess, pPlayer, true);

                    std::unique_ptr<InventoryUpdateData> pinvData(new InventoryUpdateData);
                    if (aInContainer)
                        pinvData->hInventoryRef.iBits = this->hContainerRef.iBits;
                    else
                        pinvData->hInventoryRef.iBits = hPlayer;

                    UIMessageQueue* pQueue = DAT_1458d0ac8;
                    UIMessageQueue_AddMessage(pQueue, InterfaceStrings_QContainerMenu(), 7, pinvData);
                }
            }
        }
    }
}
}   // namespace f4m_141265f40

// @f4 0x141266140
// ContainerMenu::TakeAllItems   containermenu.cpp:757
namespace f4m_141266150 {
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

// The inline-storage allocator of BSTSmallArray: N bytes of items live inside the object until it outgrows them.
// src: RTTI (class key, template argument)
class BSTSmallArrayHeapAllocatorCore {
public:
    // src: PC_PDB_2019 (bound name)
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() const { return local ? (void*)buffer : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};
// A BSTArray that keeps up to N items inside the object.  src: modding community (Buffout 4 PDB)
template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    __forceinline ~BSTSmallArray()
    {
        if (Allocator::GetData()) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        // src: PC_PDB_2019 (bound name)
        ~Handle();
        unsigned int id;
    };
}

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name and field names)
class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;           // +00
    BSTSmallArray<uint16_t, 4> usStackIndexA;        // +08
};

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // Visits each entry while the functor goes on and the list has not changed.  src: reasoned
    template <class F>
    void ForEachEntry(const F& functor) const
    {
        InventoryUserUIInterfaceEntry* it = entryCount == 0 ? 0 : entries;
        InventoryUserUIInterfaceEntry* last = entryCount == 0 ? 0 : entries + entryCount;
        for (; it != last && !listChanged; ++it) {
            if (functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
    uint8_t pad79[7];
};

// A string the engine shares by pointer.  src: PC_PDB_2019 (class name)
class BSFixedString;
// The interface's menu names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QContainerMenu();
}
// The kinds of menu messages.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kHide = 3,
};
// The queue of menu messages.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
    // The queue.  src: modding community (CommonLibF4 UIMessageQueue::GetSingleton)
    static UIMessageQueue* GetSingleton();
};
// The menu message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // Groups the inventory-change messages sent while it lives.  src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext {
    public:
        // src: PC_PDB_2019 (bound names)
        ScopedInventoryChangeMessageContext(bool groupMessages, bool silent);
        ~ScopedInventoryChangeMessageContext();
        uint8_t pad00[1];
    };
};

// Whether the container menu is taking every item.  src: reasoned
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
public:
    uint8_t pad08[0x198];
    InventoryUserUIInterface PlayerInv;      // +1A0
    InventoryUserUIInterface ContainerInv;   // +220
    uint8_t pad2A0[0x190];
};

class ContainerMenu;

// The lambda that collects the entries to take, written as a class named after its type (lambda types cannot be
// named); its body is out of line.  src: PC_PDB_2019 (class name)
struct _lambda_7c9e9eadacbf389f7d71a481e8312eb9_ {
    explicit _lambda_7c9e9eadacbf389f7d71a481e8312eb9_(BSScrapArray<InventoryUserUIInterfaceEntry>& tempInv) : tempInv(tempInv) {}
    BSScrapArray<InventoryUserUIInterfaceEntry>& tempInv;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& entry) const { return lambda_7c9e9ead_op_call(entry); }
    // _lambda_7c9e9eadacbf389f7d71a481e8312eb9_::operator()  // src: PC_PDB_2019 0x141266ec0
    BSContainer::ForEachResult lambda_7c9e9ead_op_call(const InventoryUserUIInterfaceEntry& entry) const;
};
// The lambda that takes one collected entry, written as a class named after its type.  src: PC_PDB_2019 (class name)
struct _lambda_22f1914c3f3dfb16fe491be57ef60eec_ {
    explicit _lambda_22f1914c3f3dfb16fe491be57ef60eec_(ContainerMenu* menu) : menu(menu) {}
    ContainerMenu* menu;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& entry) const { return lambda_22f1914c_op_call(entry); }
    // _lambda_22f1914c3f3dfb16fe491be57ef60eec_::operator()  // src: PC_PDB_2019 0x141266fb0
    BSContainer::ForEachResult lambda_22f1914c_op_call(const InventoryUserUIInterfaceEntry& entry) const;
};

// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void TakeAllItems();
};

// Takes every item of the container: collects its entries first (the list changes while items move), takes each one
// and closes the menu.
// src: PC_PDB_2019 0x141266150
void ContainerMenu::TakeAllItems()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
    BSScrapArray<InventoryUserUIInterfaceEntry> tempInv;
    ContainerInv.ForEachEntry(_lambda_7c9e9eadacbf389f7d71a481e8312eb9_(tempInv));
    tempInv.ForEach(_lambda_22f1914c3f3dfb16fe491be57ef60eec_(this));
    InventoryUpdateData_bSuppressInventoryUpdateMessages = false;
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QContainerMenu(), kHide);
}
}   // namespace f4m_141266150

// @f4 0x1412662e0
// ContainerMenu::StoreAllMiscItems   containermenu.cpp:819
namespace f4m_1412662f0 {
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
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

class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool abSendMessages, bool abForceSend);
        ~ScopedInventoryChangeMessageContext();

        bool bSendMessages;
        bool bForceSend;
    };
};

namespace InventoryInterface {
class Handle {
public:
    ~Handle();

    uint32_t uiHandleID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (data()) {
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
};

struct InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle invHandle;
    BSTSmallArray<uint32_t, 2> stackIndex;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    ~BSScrapArray()
    {
        T* pItems = (T*)this->data;
        if (pItems) {
            const uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                pItems[i].~T();
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    T* begin() { T* p = (T*)this->data; return !size ? 0 : p; }
    T* end() { return !size ? 0 : (T*)this->data + size; }
};

extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;
extern const char DAT_142d86750[];
extern const char DAT_142d1aa30[];

struct ItemListPart {
    InventoryUserUIInterfaceEntry* pData;
    uint64_t uiCapacity;
    uint32_t uiSize;
    uint32_t unk14;
    bool bStop;
};

class ContainerMenu;

struct StoreAllMiscCollect {
    int lambda_418c70d6_op_call(const InventoryUserUIInterfaceEntry& arEntry);

    BSScrapArray<InventoryUserUIInterfaceEntry>* pTempInv;
};

struct StoreAllMiscTransfer {
    int lambda_93da2d36_op_call(InventoryUserUIInterfaceEntry& arEntry);

    ContainerMenu* pMenu;
};

class ContainerMenuBase {
public:
    virtual ~ContainerMenuBase();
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
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void UpdateList(bool abPlayer, bool abReset);
    virtual void Unk1F();
    virtual void UpdateEncumbrance(bool abPlayer);

    char pad08[0x18];
    Scaleform::GFx::Value menuObj;
    char pad40[0x1c0];
    ItemListPart playerItems;
};

class ContainerMenu : public ContainerMenuBase {
protected:
    void StoreAllMiscItems();
};

// src: PC_PDB_2019 0x1412662f0
void ContainerMenu::StoreAllMiscItems()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
    BSScrapArray<InventoryUserUIInterfaceEntry> tempInv;
    {
        StoreAllMiscCollect collect = { &tempInv };
        InventoryUserUIInterfaceEntry* it = !playerItems.uiSize ? 0 : playerItems.pData;
        InventoryUserUIInterfaceEntry* itEnd = !playerItems.uiSize ? 0 : playerItems.pData + playerItems.uiSize;
        for (; it != itEnd; ++it) {
            if (playerItems.bStop || !collect.lambda_418c70d6_op_call(*it))
                break;
        }
    }
    {
        StoreAllMiscTransfer transfer = { this };
        InventoryUserUIInterfaceEntry* it = tempInv.begin();
        InventoryUserUIInterfaceEntry* itEnd = tempInv.end();
        for (; it != itEnd; ++it) {
            if (transfer.lambda_93da2d36_op_call(*it) != 1)
                break;
        }
    }
    InventoryUpdateData_bSuppressInventoryUpdateMessages = false;
    UpdateEncumbrance(false);
    UpdateEncumbrance(true);
    menuObj.SetMember(DAT_142d86750, Scaleform::GFx::Value(false));
    menuObj.Invoke(DAT_142d1aa30);
    UpdateList(false, false);
    UpdateList(true, false);
}
}   // namespace f4m_1412662f0

// @f4 0x141267570
// <lambda_f62d03b7f42933e8113b09dfc5275c2a>::operator()   containermenu.cpp:994
namespace f4m_141267580 {
struct GFxValue;
struct InventoryHandle;
struct InspectedForm;

extern uint32_t hPlayer;
extern void* DAT_1458d4980;
extern void* pPlayer_f;
extern void* DAT_1459d7070;

void** InterfaceStrings_QContainerMenu();
void InventoryInterface_Handle_ctor(InventoryHandle* handle, uint32_t* refHandle, void* form);
bool BGSInventoryInterface_IsValidHandle(InventoryHandle* handle);
uint32_t BGSInventoryInterface_FindFeaturedItemStack(void* mgr, InventoryHandle* handle);
bool Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
void BSGFxShaderFXTarget_SetBackgroundEnabled(void* target, bool visible);
void Inventory3DManager_DisableRendering(void* component, void** menuName);
void* TESObjectREFR_GetHandle(void* mgr, uint32_t* refHandle);
void ExamineMenu_ShowInspectMenu(void* mgr, InventoryHandle* handle, uint32_t index, bool arg4, bool arg5, bool arg6);
void BGSInventoryInterface_SetPlayerHasTakenStack(void* mgr, InventoryHandle* handle, uint32_t index);
InspectedForm* BGSKeywordForm_GetFormAsKeywordForm(void* form);
void BobbleheadCollected_NotifyOfBobbleheadCollected();
void InventoryInterface_Handle_dtor(InventoryHandle* handle);

struct GFxValue {
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    void* pObjectInterface;
    uint32_t type;
    union {
        bool bValue;
        void* pData;
    } value;

    GFxValue(bool b) : pObjectInterface(0), type(2) {
        value.bValue = b;
    }

    ~GFxValue() {
        if (IsManagedValue()) {
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
        }
    }

    bool IsManagedValue() const {
        return (type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (type & VTC_TypeMask) == 0x0A;
    }

    bool SetMember(const char* name, const GFxValue& val) {
        return Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
};

struct InventoryHandle {
    uint32_t handleData;

    InventoryHandle() {}

    ~InventoryHandle() {
        InventoryInterface_Handle_dtor(this);
    }
};

struct KeywordFormInterface {
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(void* keyword, uint32_t unused);
};

struct InspectedForm {
    void* primaryBase;
    KeywordFormInterface keywordForm;
};

struct FeaturedItemMenu {
    uint8_t pad00[0x20];
    GFxValue menuObj;
    uint8_t pad38[0x18];
    void* menuName;
    uint8_t pad58[0x110];
    void* subTargetA;
    void* subTargetB;
    uint8_t pad178[0x128];
    uint8_t extraComponent[8];

    bool IsCurrentMenu() const {
        return menuName == *InterfaceStrings_QContainerMenu();
    }
};

struct InspectFeaturedItemContext {
    bool* flagA;
    bool* flagB;
    FeaturedItemMenu* menu;
    void** itemForm;
};

// src: STRING "inspectingFeaturedItem"
void InspectFeaturedItem(InspectFeaturedItemContext* ctx) {
    if (!*ctx->flagA || !*ctx->flagB) {
        return;
    }

    if (!ctx->menu->IsCurrentMenu()) {
        return;
    }

    InventoryHandle invHandle;
    uint32_t refHandle = hPlayer;
    InventoryInterface_Handle_ctor(&invHandle, &refHandle, *ctx->itemForm);

    if (BGSInventoryInterface_IsValidHandle(&invHandle)) {
        uint32_t index = BGSInventoryInterface_FindFeaturedItemStack(DAT_1458d4980, &invHandle);
        if (index < 0xFFFFFFFFu) {
            ctx->menu->menuObj.SetMember("visible", false);
            BSGFxShaderFXTarget_SetBackgroundEnabled(ctx->menu->subTargetA, false);
            BSGFxShaderFXTarget_SetBackgroundEnabled(ctx->menu->subTargetB, false);
            Inventory3DManager_DisableRendering(ctx->menu->extraComponent, &ctx->menu->menuName);
            ctx->menu->menuObj.SetMember("inspectingFeaturedItem", true);

            void* target = TESObjectREFR_GetHandle(pPlayer_f, &refHandle);
            ExamineMenu_ShowInspectMenu(target, &invHandle, index, true, true, true);
            BGSInventoryInterface_SetPlayerHasTakenStack(DAT_1458d4980, &invHandle, index);

            InspectedForm* form = BGSKeywordForm_GetFormAsKeywordForm(*ctx->itemForm);
            if (form && form->keywordForm.HasKeyword(DAT_1459d7070, 0)) {
                BobbleheadCollected_NotifyOfBobbleheadCollected();
            }
        }
    }
}
}   // namespace f4m_141267580

// @f4 0x141267f50
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::ConstructItems<InventoryUserUIInterfaceEntry const &>   bstarray.inl:1352
namespace f4m_141267f60 {
struct EntryName;
struct EntryList;

void InventoryInterface_Handle_ctor_2(EntryName* name, const EntryName* other);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArray_CopyTo(const EntryList* from, EntryList* to);

struct EntryName
{
    void* data;

    EntryName(const EntryName& other) { InventoryInterface_Handle_ctor_2(this, &other); }
};

struct EntryListAllocator
{
    uint32_t capacity;
    void* storage;
};

struct EntryList
{
    EntryListAllocator allocator;
    BSTArrayBase base;

    EntryList(const EntryList& other)
    {
        allocator.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
        BSTArray_CopyTo(&other, this);
    }
};

struct NamedEntry
{
    EntryName name;
    EntryList list;

    NamedEntry(const NamedEntry& other) : name(other.name), list(other.list) {}
};

struct NamedEntryArray
{
    void* unk00;
    NamedEntry* data;
    uint32_t capacity;
    uint32_t size;

    void BSTArray_ConstructItems(uint32_t index, uint32_t count, const NamedEntry& value);
};

void NamedEntryArray::BSTArray_ConstructItems(uint32_t index, uint32_t count, const NamedEntry& value)
{
    NamedEntry* entry = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (entry) NamedEntry(value);
        ++entry;
    }
}
}   // namespace f4m_141267f60

// @f4 0x141268940
// TESObjectREFR::ForEachInventoryItem<nsContainerMenu::BatteryCollector>   tesobjectrefr.h:1004
namespace f4m_141268950 {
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
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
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
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_141268950

// @f4 0x141268f10
// nsContainerMenu::ValidFunc::ValidFunc   containermenu.cpp:196
namespace f4m_141268f20 {
// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class Actor;
enum DETECTION_PRIORITY { DETECTION_NORMAL=3 };
class Actor : public TESObjectREFR {
public:
    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};
inline Actor* AsActor(TESObjectREFR* reference) { return reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0; }
extern Actor* pPlayer_f;enum ContainerMenuMode { CONTAINER_NORMAL=0 };
class ContainerMenuBase {
public:
    class IValidFunc {
    public:
        virtual ~IValidFunc();
        BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hInventoryRef;
        ContainerMenuBase& rMenu;
        IValidFunc(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > handle, ContainerMenuBase& menu)
            : hInventoryRef(handle), rMenu(menu) {}
    };
};
namespace nsContainerMenu {
class ValidFunc : public ContainerMenuBase::IValidFunc {
public:
    ContainerMenuMode eMode;
    int iDetectionLevel;
    ValidFunc(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode);
    virtual ~ValidFunc();
};
// src: PC_PDB_2019 0x141268f20
ValidFunc::ValidFunc(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode)
    : IValidFunc(ahInventoryRef, arMenu), eMode(aeMode)
{
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(ahInventoryRef, reference);
    int level = 0;
    if (reference.m_pObject) {
        Actor* actor = AsActor(reference.m_pObject);
        if (actor) level = actor->RequestDetectionLevel(pPlayer_f, DETECTION_NORMAL);
    }
    iDetectionLevel = level;
}
}
}   // namespace f4m_141268f20

// @f4 0x1412698c0
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1412698d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1412698d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

namespace InventoryInterface {

class Handle;

}

// InventoryInterface::Handle::Handle(const Handle&).  src: PC_PDB_2019 0x1401a3480
void InventoryInterface_Handle_ctor_2(InventoryInterface::Handle* handle, const InventoryInterface::Handle& aruiCopy);

namespace InventoryInterface {

// A counted handle to an inventory item.  src: PC_PDB_2019 InventoryInterface::Handle
class Handle {
public:
    Handle(const Handle& aruiCopy) { InventoryInterface_Handle_ctor_2(this, aruiCopy); }

    uint32_t uiHandle;
};

}

// The allocator of a BSTSmallArray with room for 8 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: PC_PDB_2019 BSTSmallArrayHeapAllocator<8>
struct Unknown1412698d0Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint16_t localData[4];
    };
};

// A BSTSmallArray<unsigned short, 4>.  src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown1412698d0SmallArray {
public:
    Unknown1412698d0SmallArray(const Unknown1412698d0SmallArray& aRHS)
    {
        allocator.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
        aRHS.BSTArray_CopyTo(*this);
    }

    // BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::CopyTo  src: f4decomp_symbols.json
    bool BSTArray_CopyTo(Unknown1412698d0SmallArray& arCopy) const;

    Unknown1412698d0Allocator allocator;
    BSTArrayBase base;
};

// An inventory item shown by a menu and its stack indices.  src: PC_PDB_2019 InventoryUserUIInterfaceEntry
struct InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    Unknown1412698d0SmallArray usStackIndexA;
};

static_assert(sizeof(InventoryUserUIInterfaceEntry) == 32, "InventoryUserUIInterfaceEntry");

// A BSScrapArray<InventoryUserUIInterfaceEntry>.
class Unknown1412698d0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends a copy of the entry and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1412698d0 (BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_Add(const InventoryUserUIInterfaceEntry& aValue);
};

uint32_t Unknown1412698d0Array::BSTArray_Add(const InventoryUserUIInterfaceEntry& aValue)
{
    Unknown1412698d0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(InventoryUserUIInterfaceEntry));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<InventoryUserUIInterfaceEntry*>(data) + index) InventoryUserUIInterfaceEntry(aValue);
    }
    return index;
}
}   // namespace f4m_1412698d0

// @f4 0x141269a50
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141269a60 {
// src: PC_PDB_2019 0x141269a60
// void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool abFreeMemory)
// (Game/Interface/Menus/ContainerMenu.cpp): destroys the entries (small array, then inventory handle) and, when
// asked, frees the scrap storage.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is InventoryInterface_Handle_dtor)
struct Handle
{
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_dtor();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool abFreeMemory);
}   // namespace f4m_141269a60

// @f4 0x141269b00
// TMenuFactory<ContainerMenu,&g_pContainerMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_141269b10 {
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
class ContainerMenu : public IMenu {
public:
    // ContainerMenu::ContainerMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ContainerMenu* ContainerMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pContainerMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ContainerMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ContainerMenu, &g_pContainerMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x440);  // sizeof(ContainerMenu)
    if (memory) {
        return static_cast<ContainerMenu*>(memory)->ContainerMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_141269b10

// @f4 0x141269b90
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141269ba0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void InventoryInterface_Handle_dtor();
    public:
        ~Handle() { InventoryInterface_Handle_dtor(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141269ba0
void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InventoryUserUIInterfaceEntry();
}
}   // namespace f4m_141269ba0

// @f4 0x142ac7b00
// `dynamic initializer for 'uConfirmContainerTakeAllMinimumItems''   containermenu.cpp:558
namespace f4m_142ac7b10 {
// src: PC_PDB_2019 0x142ac7b10: uConfirmContainerTakeAllMinimumItems. One definition, two functions: its dynamic initializer 0x142ac7b10 and its atexit
// destructor 0x142bf1040.
SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
}   // namespace f4m_142ac7b10

// @f4 0x142bf1030
// `dynamic atexit destructor for 'uConfirmContainerTakeAllMinimumItems''
namespace f4m_142bf1040 {
// src: PC_PDB_2019 0x142ac7b10: uConfirmContainerTakeAllMinimumItems. One definition, two functions: its dynamic initializer 0x142ac7b10 and its atexit
// destructor 0x142bf1040.
SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
}   // namespace f4m_142bf1040
