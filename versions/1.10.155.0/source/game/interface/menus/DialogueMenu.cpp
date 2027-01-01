#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <cmath>

// @f4 0x14126b0d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126b0e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126b0e0

// @f4 0x14126b120
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126b130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14126b130

// @f4 0x14126b170
// DialogueMenu::DialogueMenu   dialoguemenu.cpp:81
namespace f4m_14126b180 {
class BSScaleformManager;
class BSInputEnableManager;
class HUDModeType;
class MenuCursor;
class UIMessage;
class IMenu;

extern void BSTEventSource_RegisterSink(void *self, void *pSink);
extern void BSTValueEventSource_BroadcastEvent(void *self);
extern bool BSScaleformManager_LoadMovie(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager *self, void *arpNewLayer,
                          char const *asDebugName);
extern bool Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);
extern class HUDModeType const &HUDMode_QDialogueMode();
extern void SendHUDMessage_SetHUDMode(class HUDModeType const &arHUDMode, bool aPush);
extern void MenuCursor_ForceCenterCursor(MenuCursor *self);
extern void TESAudio_ActivateCategoryDucking(int aeType);
extern char *BSTGlobalEvent_EventSource_ctor(void *, void *);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *object;
  unsigned __int64 dataAux;
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return Value_ObjectInterface_Invoke(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class SWFToCodeFunctionHandler {
  unsigned refCount;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool enabled;

public:
  virtual ~BSInputEventUser();
};
class BSFixedString {
  const char *value;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;
  void *uiMovie;
  BSFixedString menuName;
  BSFixedString menuPath;
  unsigned menuFlags;
  unsigned inputState, platform;
  unsigned char depthPriority;
  int inputContext;
};
class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget();
};
template <class T> struct OwnedPtr {
  T *ptr;
  OwnedPtr() : ptr(0) {}
};
class GameMenuBase : public IMenu {
protected:
  GameMenuBase();
  BSTArrayHeapAllocator shaderTargetsAllocator;
  BSTArrayBase shaderTargets;
  BSGFxShaderFXTarget *shaderTarget;
  char effects[80];
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
template <class T> class BSTValueRequestEvent {};
class ShowingDialogueSpeechChallengeAnim;
extern char *DAT_1458cec18;
extern char *DAT_145a65390;
extern char DAT_145a65560[];
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T>> {
public:
  bool value, engaged;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } DataLock;
  BSTValueEventSource();
};
template <>
__forceinline BSTValueEventSource<
    ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource()
    : value(false), engaged(true) {
  if (!DAT_145a65390)
    DAT_145a65390 = BSTGlobalEvent_EventSource_ctor(DAT_145a65560, DAT_1458cec18 + 16);
  BSTEventSource_RegisterSink(DAT_145a65390 + 16, this);
  BSTValueEventSource_BroadcastEvent(this);
}

class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
public:
  char state[0x38];
  BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();
};
class BSInputEnableLayer;
struct BSInputEnableLayerPtr {
  BSInputEnableLayer *ptr;
  BSInputEnableLayerPtr() : ptr(0) {}
};

extern BSScaleformManager *DAT_1458de410;
extern BSInputEnableManager *DAT_1458d0780;
extern bool DAT_143805f68;
extern MenuCursor *DAT_145a67210;

class DialogueMenu : public GameMenuBase {
public:
  DialogueMenu(const UIMessage &);
  virtual ~DialogueMenu();

protected:
  void UpdateInputContext();

public:
  void SetIsLookingAtPlayer(bool abLooking) {
    if (IsLookingAtPlayer != abLooking) {
      IsLookingAtPlayer = abLooking;
      menuObj.Invoke(abLooking ? "EnableMenu" : "DisableMenu");
      SendHUDMessage_SetHUDMode(HUDMode_QDialogueMode(), IsLookingAtPlayer);
      UpdateInputContext();
    }
  }
  OwnedPtr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
  OwnedPtr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
  BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent CurrentPerkVB;
  BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
  BSInputEnableLayerPtr spInputLayer;
  int CurrentContext;
  bool IsLookingAtPlayer;
  bool AreButtonsShown;
};

// src: PC_PDB_2019 0x14126b180
DialogueMenu::DialogueMenu(const UIMessage &)
    : CurrentContext(34), IsLookingAtPlayer(false), AreButtonsShown(false) {
  menuFlags |= 0x18800;
  BSScaleformManager_LoadMovie(DAT_1458de410, *this, &uiMovie, "DialogueMenu",
                "root1.Menu_mc", 1, 0.0f);
  BSInputEnableManager_AllocateNewLayer(DAT_1458d0780, &spInputLayer, "DialogueMenu Input Layer");
  SetIsLookingAtPlayer(true);
  if (DAT_143805f68)
    MenuCursor_ForceCenterCursor(DAT_145a67210);
  TESAudio_ActivateCategoryDucking(2);
}
}   // namespace f4m_14126b180

// @f4 0x14126b340
// DialogueMenu::~DialogueMenu   dialoguemenu.cpp:101
namespace f4m_14126b350 {
class SWFToCodeFunctionHandler {
  unsigned refs;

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

protected:
  virtual ~GameMenuBase();
};

class BSFixedString {
  const char *data;

public:
  ~BSFixedString() throw();
};

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
  virtual int ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
template <class E> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<E> *pSink) throw();
};
template <class E> class GlobalEvent {
public:
  char singletonState[16];
  BSTEventSource<E> source;
};

class HUDPerkVaultBoySwfDisplayEvent {
public:
  BSFixedString swfName;
  char eventData[0x10];
};
extern GlobalEvent<HUDPerkVaultBoySwfDisplayEvent> *DAT_145a65198;

template <class E> class BSTValueEventSink : public BSTEventSink<E> {
  __declspec(align(8)) char value[sizeof(E)];
  bool present;
  char lock[0x10];

public:
  virtual int ProcessEvent(const E &, BSTEventSource<E> *);
  ~BSTValueEventSink() throw() {
    if (DAT_145a65198)
      DAT_145a65198->source.UnregisterSink(this);
    if (present) {
      reinterpret_cast<E *>(value)->~E();
      present = false;
    }
  }
};

extern void BSTValueEventSource_dtor(void *self) throw();
class ShowingDialogueSpeechChallengeAnim;
template <class T> class BSTValueEventSource {
  char state[0x18];

public:
  ~BSTValueEventSource() throw() { BSTValueEventSource_dtor(this); }
};

class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
class BSInputEnableLayer;
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *self) throw();
class BSInputEnableLayer {
public:
  unsigned DecRef() throw() { return BSInputEnableLayer_DecRef(this); }
  static __forceinline void operator delete(void *ptr) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), ptr, false);
  }
};
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && !p->DecRef())
      delete p;
  }
  BSTSmartPointer &operator=(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      ptr = p;
      if (old && !old->DecRef())
        delete old;
    }
    return *this;
  }
};

class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget();
};

template <class T> struct OwnedPtr {
  T *ptr;
  ~OwnedPtr() throw() {
    if (ptr)
      delete ptr;
  }
};

class ControlMap;
class PlayerControls;
class HUDModeType;
extern ControlMap *DAT_1459da210;
extern PlayerControls *DAT_1459da218;
extern bool ControlMap_PopInputContext(ControlMap *self, int aeContext) throw();
extern HUDModeType const &HUDMode_QDialogueMode() throw();
extern void SendHUDMessage_PopHudMode(HUDModeType const &arHUDMode) throw();
extern void TESAudio_DisableCategoryDucking(int aeType) throw();
extern void PlayerControls_SetCameraAutoRotation(PlayerControls *self, float aDirectionX, float aDirectionY) throw();

class DialogueMenu : public GameMenuBase {
public:
  virtual ~DialogueMenu();

  OwnedPtr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
  OwnedPtr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
  BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
  BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
  BSTSmartPointer<BSInputEnableLayer> spInputLayer;
  int CurrentContext;
  bool IsLookingAtPlayer;
  bool AreButtonsShown;
};

// src: PC_PDB_2019 0x14126b350
DialogueMenu::~DialogueMenu() {
  if (DAT_1459da210 && CurrentContext != 34)
    ControlMap_PopInputContext(DAT_1459da210, CurrentContext);
  SendHUDMessage_PopHudMode(HUDMode_QDialogueMode());
  spInputLayer = 0;
  TESAudio_DisableCategoryDucking(2);
  if (DAT_1459da218)
    PlayerControls_SetCameraAutoRotation(DAT_1459da218, 0.0f, 0.0f);
}
}   // namespace f4m_14126b350

// @f4 0x14126b500
// DialogueMenu::ProcessMessage   dialoguemenu.cpp:123
namespace f4m_14126b510 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };

    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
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
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        unsigned int UIValue;
        const char* pString;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// The names of the game's menus and UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QDialogueMenu();
    const BSFixedString& QDialogueLookingAtSpeaker();
    const BSFixedString& QDialogueSetButtonText();
    const BSFixedString& QDialogueShowButtons();
    const BSFixedString& QDialogueHideButtons();
}
// src: PC_PDB_2019 (bound name)
void** GetDialogueInDialogueCameraString();

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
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

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
class DynamicMemoryManagementPol;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The data of a dialogue menu event.  src: reasoned (the fields the menu reads)
class DialogueMenuEventData : public IUIMessageData {
public:
    uint8_t buttonIndex;          // +18
    BSString buttonText;          // +20
    BSFixedString eventName;      // +30
    uint8_t difficulty;           // +38
    bool value;                   // +39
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

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

class BSGFxShaderFXTarget;

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The dialogue menu.  src: PC_PDB_2019 (class name and layout)
class DialogueMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    // src: PC_PDB_2019 (bound names)
    void SetIsLookingAtSpeaker(bool looking);
protected:
    void SetClipColorByDifficulty(BSGFxShaderFXTarget& clip, unsigned char difficulty, bool value);
    void UpdateInputContext();
public:
    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];   // +E0
    uint8_t pad100[0x64];
    bool IsLookingAtPlayer;                                       // +164
    bool AreButtonsShown;                                         // +165
};

// Handles the dialogue menu's own events: the speaker look, a button's text and colour, the button help shown or
// hidden, and the dialogue camera; other messages go to the base menu.
// src: PC_PDB_2019 0x14126b510
UI_MESSAGE_RESULTS DialogueMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    if (arMessage.eType != kMessage_UserEvent) {
        result = IMenu::ProcessMessage(arMessage);
    } else if (arMessage.QData() && arMessage.Menu == InterfaceStrings::QDialogueMenu()) {
        MemoryContextScope context(0x42);
        DialogueMenuEventData* data = static_cast<DialogueMenuEventData*>(arMessage.QData());
        if (data->eventName == InterfaceStrings::QDialogueLookingAtSpeaker()) {
            SetIsLookingAtSpeaker(data->value);
        } else if (data->eventName == InterfaceStrings::QDialogueSetButtonText()) {
            SetClipColorByDifficulty(*DialogueButtonObjs[data->buttonIndex], data->difficulty, data->value);
            Scaleform::GFx::Value args[2] = { static_cast<unsigned int>(data->buttonIndex), data->buttonText.c_str() };
            menuObj.Invoke("SetButtonText", 0, args, 2);
        } else if (data->eventName == InterfaceStrings::QDialogueShowButtons()) {
            menuObj.Invoke("ShowButtonHelp");
            AreButtonsShown = true;
            UpdateInputContext();
        } else if (data->eventName == InterfaceStrings::QDialogueHideButtons()) {
            menuObj.Invoke("HideButtonHelp");
            AreButtonsShown = false;
            UpdateInputContext();
        } else if (data->eventName.data == *GetDialogueInDialogueCameraString()) {
            UpdateInputContext();
        }
    }
    return result;
}
}   // namespace f4m_14126b510

// @f4 0x14126b770
// DialogueMenu::ShouldHandleEvent   dialoguemenu.cpp:382
namespace f4m_14126b780 {
struct Object_14126b780;
bool IMenu_ShouldHandleEvent(Object_14126b780* object, void* item); // base check
bool BSInputDeviceManager_QUsingGamepad(void* manager);

extern void* DAT_145a5f668;

// An entry whose kind sits at 0x10.
struct Item_14126b780
{
    uint8_t  unk00[0x10];
    uint32_t kind; // 0x10
};

struct Object_14126b780
{
    bool DialogueMenu_ShouldHandleEvent(Item_14126b780* item);
};

bool Object_14126b780::DialogueMenu_ShouldHandleEvent(Item_14126b780* item)
{
    return IMenu_ShouldHandleEvent(this, item) || (item->kind == 2 && !BSInputDeviceManager_QUsingGamepad(DAT_145a5f668));
}
}   // namespace f4m_14126b780

// @f4 0x14126b8b0
// DialogueMenu::HandleEvent   dialoguemenu.cpp:412
namespace f4m_14126b8c0 {
class BSFixedString;
class TESCamera;

class TESCameraState {
public:
    virtual ~TESCameraState();
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

private:
    TESCamera* camera;
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    explicit BSTSmartPointer(T* object) : ptr(object) {
        if (object)
            object->IncRef();
    }
    T* get() const { return ptr; }
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }

private:
    T* ptr;
};

class PlayerCamera {
public:
    unsigned char cameraData[0x28];
    BSTSmartPointer<TESCameraState> currentState;
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menuName);
};

namespace InterfaceStrings {
const BSFixedString& QCursorMenu();
}

class PlayerControls {
public:
    void SetCameraAutoRotation(float yaw, float pitch);
};

extern PlayerCamera* DAT_1458ceb28;
extern UI* DAT_1458d0898;
extern PlayerControls* DAT_1459da218;
extern unsigned int DAT_146541f70;
extern unsigned int DAT_146541f74;
extern SettingT<INISettingCollection> bUseDialogueCursor;
extern SettingT<INISettingCollection> fDialogueScreenDivider;
extern SettingT<INISettingCollection> fDialogueScreenBottomDivider;
extern SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed;

class CursorMoveEvent {
public:
    enum HandledState { kUnhandled, kHandled };

    unsigned char inputEventData[0x24];
    mutable HandledState handled;
    unsigned char idEventData[0x10];
    int x;
    int y;
};

class BSWFToCodeFunctionHandler {
public:
    virtual ~BSWFToCodeFunctionHandler();

private:
    unsigned char handlerData[8];
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const CursorMoveEvent* event);
};

class IMenu : public BSWFToCodeFunctionHandler, public BSInputEventUser {
private:
    unsigned char menuData[0x148];
};

class DialogueMenu : public IMenu {
public:
    virtual void HandleEvent(const CursorMoveEvent* event);

private:
    unsigned int activeInputContext;
    bool isLookingAtSpeaker;
    bool useCursor;
};

// src: PC_PDB_2019 0x14126b8c0
void DialogueMenu::HandleEvent(const CursorMoveEvent* event) {
    const BSTSmartPointer<TESCameraState> cameraState(DAT_1458ceb28->currentState.get());
    bool cursorMenuOpen = false;
    if (useCursor && bUseDialogueCursor.uValue.b) {
        UI* ui = DAT_1458d0898;
        cursorMenuOpen = ui->GetMenuOpen(InterfaceStrings::QCursorMenu());
    }
    if (cursorMenuOpen) {
        const unsigned int width = DAT_146541f70;
        const float divider = fDialogueScreenDivider.uValue.f;
        const int side = static_cast<int>(width * divider);
        const int x = event->x;
        float horizontal;
        if (x <= side)
            horizontal = static_cast<float>(side - x) / static_cast<float>(side) * -1.0f;
        else if (x >= static_cast<int>(width) - side)
            horizontal = static_cast<float>(x - static_cast<int>(width) + side) / static_cast<float>(side);
        else
            horizontal = 0.0f;
        const float yaw = fDialogueMaxCursorLookSpeed.uValue.f * horizontal;

        const unsigned int height = DAT_146541f74;
        const int top = static_cast<int>(height * divider);
        const int bottom = static_cast<int>(height * fDialogueScreenBottomDivider.uValue.f);
        const int y = event->y;
        float vertical = 0.0f;
        if (y <= top)
            vertical = static_cast<float>(top - y) / static_cast<float>(top);
        else if (y >= static_cast<int>(height) - bottom)
            vertical =
                static_cast<float>(y - static_cast<int>(height) + bottom) / static_cast<float>(bottom) * -1.0f;
        const float pitch = fDialogueMaxCursorLookSpeed.uValue.f * vertical;
        DAT_1459da218->SetCameraAutoRotation(yaw, pitch);
    } else {
        DAT_1459da218->SetCameraAutoRotation(0.0f, 0.0f);
    }
    event->handled = CursorMoveEvent::kHandled;
}
}   // namespace f4m_14126b8c0

// @f4 0x14126ba70
// DialogueMenu::MapCodeObjectFunctions   dialoguemenu.cpp:278
namespace f4m_14126ba80 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void DialogueMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "registerObjects", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onButtonRelease", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "OnSpeechChallengeAnimComplete", 2);
}
}   // namespace f4m_14126ba80

// @f4 0x14126bac0
// DialogueMenu::Call   dialoguemenu.cpp:288
namespace f4m_14126bad0 {

namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value
class Value {
public:
    class ObjectInterface;

    enum ValueType {
        VT_UInt = 4,
        VTC_TypeMask = 0x8f
    };

    union ValueUnion {
        uint32_t UInt;
        void* pData;
    };

    bool IsUInt() const { return (Type & VTC_TypeMask) == VT_UInt; }
    uint32_t GetUInt() const { return mValue.UInt; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A call from a Flash movie into the game.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler::Params
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };
};

}
}

// A display object of a menu movie with shader effects.  src: PC_PDB_2019 BSGFxShaderFXTarget
class BSGFxShaderFXTarget;

// src: f4decomp_symbols.json (BSGFxObject::make_unique_ptr)
class BSGFxObject {
public:
    template <class T, class V>
    static void make_unique_ptr(std::unique_ptr<T>& arPtr, V& arValue);
};

enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {
};

// Runs the topics of the current conversation.  src: f4decomp_symbols.json (MenuTopicManager::OnMenuButtonPress)
class MenuTopicManager {
public:
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType);
};

extern MenuTopicManager* DAT_1458ceb30;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14126bad0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSGFxShaderFXTarget*> on the heap allocator.
struct Unknown14126bad0Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(BSGFxShaderFXTarget* item)
    {
        Unknown14126bad0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSGFxShaderFXTarget*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<BSGFxShaderFXTarget**>(data) + index) BSGFxShaderFXTarget*(item);
    }
};

// The base of every menu (only the fields of GameMenuBase this function reaches are typed).  src: PC_PDB_2019 IMenu
class IMenu {
public:
    void* vtable;
    void* SWFToCodeFunctionHandlerData;
    void* BSInputEventUserVtable;
    bool bInputEventHandlingEnabled;
    Scaleform::GFx::Value MenuObj;
    void* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// src: PC_PDB_2019 GameMenuBase
class GameMenuBase : public IMenu {
public:
    Unknown14126bad0Array ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    void* pButtonHintBar_mc;
    uint8_t CachedColorFXInfosA[0x18];
    uint8_t CachedBackgroundFXInfosA[0x18];
    void* CachedQuadsLock;
    const char* MenuHUDMode;
    bool MenuHUDModeSet;
};

// The conversation menu.  src: PC_PDB_2019 DialogueMenu
class DialogueMenu : public GameMenuBase {
public:
    void Call(const Scaleform::GFx::FunctionHandler::Params& params);

protected:
    void OnSpeechChallengeAnimComplete();
    void SetClipColorByDifficulty(BSGFxShaderFXTarget& arTarget, uint8_t aucDifficulty, bool abSelected);

public:

    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
    std::unique_ptr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
};

// Handles the calls of the dialogue movie: 0 registers the four buttons and the speech challenge animation, 1 presses
// a response button, 2 ends the speech challenge animation.  src: PC_PDB_2019 0x14126bad0
void DialogueMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 5) {
            std::unique_ptr<BSGFxShaderFXTarget>* button = DialogueButtonObjs;
            for (uint32_t i = 0; i < 4; ++button, ++i) {
                BSGFxObject::make_unique_ptr(*button, params.pArgs[i]);
                SetClipColorByDifficulty(**button, 0, false);
                ShaderFXObjectsA.Add(button->get());
            }
            BSGFxObject::make_unique_ptr(SpeechChallengeAnimObj, params.pArgs[4]);
            SetClipColorByDifficulty(*SpeechChallengeAnimObj, 0, false);
            ShaderFXObjectsA.Add(SpeechChallengeAnimObj.get());
        }
        break;
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < 4) {
            DAT_1458ceb30->OnMenuButtonPress(static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(params.pArgs[0].GetUInt()));
        }
        break;
    case 2:
        OnSpeechChallengeAnimComplete();
        break;
    }
}
}   // namespace f4m_14126bad0

// @f4 0x14126bc70
// DialogueMenu::SetIsLookingAtSpeaker   dialoguemenu.cpp:185
namespace f4m_14126bc80 {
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

// A HUD mode.  src: modding community (Buffout 4 PDB)
struct HUDModeType;

namespace HUDMode {
// HUDMode::QDialogueMode  // src: modding community (Buffout 4 PDB)
HUDModeType& HUDMode_QDialogueMode();
}

namespace SendHUDMessage {
// SendHUDMessage::SetHUDMode  // src: modding community (Buffout 4 PDB)
void SendHUDMessage_SetHUDMode(HUDModeType& mode, bool on);
}

// The dialogue menu.  src: RTTI
class DialogueMenu {
public:
    // DialogueMenu::SetIsLookingAtSpeaker  // src: modding community (Buffout 4 PDB)
    void SetIsLookingAtSpeaker(bool looking);
    // DialogueMenu::UpdateInputContext  // src: modding community (Buffout 4 PDB)
    void DialogueMenu_UpdateInputContext();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    uint8_t pad040[0x124];  // src: reasoned (the flag is at +0x164)
    bool isLookingAtSpeaker;
};

// The menu is usable only while the player looks at the speaker; the dialogue HUD mode follows it.
void DialogueMenu::SetIsLookingAtSpeaker(bool looking)
{
    if (isLookingAtSpeaker != looking) {
        isLookingAtSpeaker = looking;
        menuObj.Invoke(looking ? "EnableMenu" : "DisableMenu", 0, 0, 0);
        SendHUDMessage::SendHUDMessage_SetHUDMode(HUDMode::HUDMode_QDialogueMode(), isLookingAtSpeaker);
        DialogueMenu_UpdateInputContext();
    }
}
}   // namespace f4m_14126bc80

// @f4 0x14126bd00
// DialogueMenu::SetClipColorByDifficulty   dialoguemenu.cpp:325
namespace f4m_14126bd10 {
struct ColorEffect;

extern uint32_t DAT_143805f80;
extern uint32_t DAT_143805f98;
extern uint32_t DAT_143805fb0;
extern uint32_t DAT_143806010;
extern uint32_t DAT_143806028;
extern uint32_t DAT_143806040;
extern uint32_t DAT_1438060a0;
extern uint32_t DAT_1438060b8;
extern uint32_t DAT_1438060d0;

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(ColorEffect* effect, uint32_t preset, float strength);
void BSGFxShaderFXTarget_CreateAndSetFiltersToColor(ColorEffect* effect, uint32_t red, uint32_t green, uint32_t blue, float strength);

struct EffectController
{
    void DialogueMenu_SetClipColorByDifficulty(ColorEffect* effect, uint8_t palette, bool dimmed);
};

void EffectController::DialogueMenu_SetClipColorByDifficulty(ColorEffect* effect, uint8_t palette, bool dimmed)
{
    const float strength = dimmed ? 0.4f : 1.0f;
    switch (palette)
    {
        case 0:
            return BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(effect, 2, strength);
        case 1:
        case 4:
        case 5:
            BSGFxShaderFXTarget_CreateAndSetFiltersToColor(effect, DAT_143805f80, DAT_143805f98, DAT_143805fb0, strength);
            break;
        case 2:
        case 6:
            BSGFxShaderFXTarget_CreateAndSetFiltersToColor(effect, DAT_143806010, DAT_143806028, DAT_143806040, strength);
            break;
        case 3:
        case 7:
            BSGFxShaderFXTarget_CreateAndSetFiltersToColor(effect, DAT_1438060a0, DAT_1438060b8, DAT_1438060d0, strength);
            break;
    }
}
}   // namespace f4m_14126bd10

// @f4 0x14126bef0
// DialogueMenu::OnSpeechChallengeAnimComplete   dialoguemenu.cpp:243
namespace f4m_14126bf00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_14126bf00
{
    explicit BSAutoLock_14126bf00(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_14126bf00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct State_14126bf00
{
    void BSTValueEventSource_BroadcastEvent() throw();

    char pad00[8];
    union
    {
        struct
        {
            uint8_t flagA;      // 0x08
            uint8_t flagB;      // 0x09
        };
        uint16_t flags;
    };
    char pad0a[2];
    BSSpinLock lock;            // 0x0c
};

class Owner_14126bf00
{
public:
    void DialogueMenu_OnSpeechChallengeAnimComplete();

    char pad00[0x140];
    State_14126bf00 state;      // 0x140
};

void Owner_14126bf00::DialogueMenu_OnSpeechChallengeAnimComplete()
{
    State_14126bf00* s = &state;
    BSAutoLock_14126bf00 guard(&s->lock);
    if (s->flagB)
        s->flagA = 0;
    else
        { s->flagA = 0; s->flagB = 1; }
    s->BSTValueEventSource_BroadcastEvent();
}
}   // namespace f4m_14126bf00

// @f4 0x14126bf70
// DialogueMenu::AdvanceMovie   dialoguemenu.cpp:253
namespace f4m_14126bf80 {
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
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

// A handle to a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// What the HUD's perk Vault Boy is asked to show.  src: PC_PDB_2019 (class name); layout src: reasoned (the copy the
// dialogue menu makes)
class HUDPerkVaultBoySwfDisplayEvent {
public:
    BSFixedString swfName;            // +00
    BSSoundHandle soundHandle;        // +08
    bool queueEvent;                  // +10
    bool replaceQueue;                // +11
    bool playSpeechChallengeAnim;     // +12
};

// A value that may be missing.  src: PC_PDB_2019 (class name BSTOptional); layout src: reasoned
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage.buffer) T(*other);
            hasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (hasValue) {
            (**this).~T();
        }
    }
    bool HasValue() const { return hasValue; }
    T& operator*() { return *reinterpret_cast<T*>(storage.buffer); }
    const T& operator*() const { return *reinterpret_cast<const T*>(storage.buffer); }

    union {
        char buffer[sizeof(T)];
        uint64_t align;
    } storage;
    bool hasValue;
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();
    // The latest value and whether it arrived since the last look.  src: reasoned
    struct ValueData {
        BSTOptional<T> value;         // +00
        bool changed;                 // +20
    };
    // Takes the latest value and clears its arrival.  src: reasoned
    ValueData TakeData()
    {
        BSAutoLock<BSSpinLock> locker(dataLock);
        ValueData result(data);
        data.changed = false;
        return result;
    }

    ValueData data;                   // +08
    BSSpinLock dataLock;              // +30
};

// Whether the dialogue menu shows the speech challenge animation.  src: PC_PDB_2019 (class name)
class ShowingDialogueSpeechChallengeAnim;

// Sends value events of one kind.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    bool SetValueIfDifferent(const bool& value);
    uint8_t pad00[0x18];
};

class BSInputEnableLayer;
class BSGFxShaderFXTarget;

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The dialogue menu.  src: PC_PDB_2019 (class name and layout)
class DialogueMenu : public GameMenuBase {
protected:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
public:
    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];                     // +E0
    std::unique_ptr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;                    // +100
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;                // +108
    BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;  // +140
    void* spInputLayer;                                                             // +158
    unsigned int CurrentContext;                                                    // +160
    bool IsLookingAtPlayer;                                                         // +164
    bool AreButtonsShown;                                                           // +165
};

// Advances the dialogue menu's movie, then takes the latest perk display event; when one has arrived that asks for
// the speech challenge animation, plays it with its sound and reports that it is showing.
// src: PC_PDB_2019 0x14126bf80
void DialogueMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ValueData perkEvent = CurrentPerkVB.TakeData();
    if (perkEvent.changed && perkEvent.value.HasValue()) {
        HUDPerkVaultBoySwfDisplayEvent displayEvent = *perkEvent.value;
        if (displayEvent.playSpeechChallengeAnim) {
            menuObj.Invoke("PlaySpeechChallengeAnim");
            UIUtils::PlayMenuSound("UISpeechChallengePass");
            bool showing = true;
            ShowingSpeechChallenge.SetValueIfDifferent(showing);
        }
    }
}
}   // namespace f4m_14126bf80

// @f4 0x14126c420
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>   bstvalueevent.h:332
namespace f4m_14126c430 {
// The value this source holds: one byte (layout from this constructor).
class ShowingDialogueSpeechChallengeAnim
{
public:
	unsigned char m_value;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	BSTOptional(const T& a_value) : m_hasValue(false)
	{
		new (m_storage) T(a_value);
		m_hasValue = true;
	}

	char m_storage[sizeof(T)];
	bool m_hasValue;
};

class BSReadWriteLock
{
public:
	BSReadWriteLock() : writerThread(0), lockCount(0) {}

	volatile long writerThread;
	volatile long lockCount;
};

struct ValueRequestEventSourceLayout_14126c430
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

struct HeapLayout_14126c430
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
};

extern ValueRequestEventSourceLayout_14126c430* DAT_145a65390;
extern char DAT_145a65560[];
extern HeapLayout_14126c430* DAT_1458cec18;

ValueRequestEventSourceLayout_14126c430* BSTGlobalEvent_EventSource_ctor(void* a_storage, void* a_heap);
void BSTEventSource_RegisterSink(void* a_sinks, void* a_sink);
void BSTValueEventSource_BroadcastEvent(void* a_source);

inline ValueRequestEventSourceLayout_14126c430* GetRequestSource_14126c430()
{
	if (!DAT_145a65390)
		DAT_145a65390 = BSTGlobalEvent_EventSource_ctor(DAT_145a65560, &DAT_1458cec18->m_unk10);
	return DAT_145a65390;
}

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	BSTValueEventSource(const T& a_value);
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	BSReadWriteLock m_lock;
};

template <>
BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource(const ShowingDialogueSpeechChallengeAnim& a_value) :
	m_value(a_value)
{
	BSTEventSource_RegisterSink(&GetRequestSource_14126c430()->m_sinks, this);
	BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_14126c430

// @f4 0x14126c7f0
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::ClearValue   bstvalueevent.h:392
namespace f4m_14126c800 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820_14126c800 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_BroadcastEvent(Owner_140b30820_14126c800* self);

struct Locker_140b30820_14126c800 {
    Locker_140b30820_14126c800(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_140b30820_14126c800()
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

void BSTValueEventSource_ClearValue(Owner_140b30820_14126c800* self)
{
    Locker_140b30820_14126c800 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_BroadcastEvent(self);
}
}   // namespace f4m_14126c800

// @f4 0x14126c850
// TMenuFactory<DialogueMenu,&g_pDialogueMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_14126c860 {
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
class DialogueMenu : public IMenu {
public:
    // DialogueMenu::DialogueMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    DialogueMenu* DialogueMenu_ctor(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pDialogueMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a DialogueMenu.  src: reasoned (the TMenuFactory shape; it constructs a DialogueMenu)
template <>
IMenu* TMenuFactory<DialogueMenu, &g_pDialogueMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x168);  // sizeof(DialogueMenu)
    if (memory) {
        return static_cast<DialogueMenu*>(memory)->DialogueMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_14126c860

// @f4 0x14126cbd0
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::ProcessEvent   bstvalueevent.h:437
namespace f4m_14126cbe0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10_14126cbe0 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10_14126cbe0() : valid(false) {}
    explicit ValueEvent_140b30f10_14126cbe0(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10_14126cbe0 {
    virtual ~ValueSink_140b30f10_14126cbe0();
    virtual int ProcessEvent(const ValueEvent_140b30f10_14126cbe0& event, void* source);
};

struct ValueSource_140b30f10_14126cbe0 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10_14126cbe0 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10_14126cbe0(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope_140b30f10_14126cbe0()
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
int BSTValueEventSource_ProcessEvent(ValueSource_140b30f10_14126cbe0* self, ValueSink_140b30f10_14126cbe0** sink)
{
    LockScope_140b30f10_14126cbe0 guard(&self->lock);
    ValueSink_140b30f10_14126cbe0* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10_14126cbe0(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10_14126cbe0(), 0);
    }
    return 0;
}
}   // namespace f4m_14126cbe0

// @f4 0x14126d020
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_14126d030 {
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
}   // namespace f4m_14126d030

// @f4 0x142ac7e70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac7e80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac7e80

// @f4 0x142ac7e90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac7ea0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac7ea0

// @f4 0x142ac7eb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac7ec0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac7ec0

// @f4 0x142ac7ec0
// `dynamic initializer for 'bUseDialogueCursor''   dialoguemenu.cpp:42
namespace f4m_142ac7ed0 {
// src: PC_PDB_2019 0x142ac7ed0: bUseDialogueCursor. One definition, two functions: its dynamic initializer 0x142ac7ed0 and its atexit
// destructor 0x142bf1210.
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
}   // namespace f4m_142ac7ed0

// @f4 0x142ac7f20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac7f30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac7f30

// @f4 0x142ac7f40
// `dynamic initializer for 'fDialogueMaxCursorLookSpeed''   dialoguemenu.cpp:41
namespace f4m_142ac7f50 {
// src: PC_PDB_2019 0x142ac7f50: fDialogueMaxCursorLookSpeed. One definition, two functions: its dynamic initializer 0x142ac7f50 and its atexit
// destructor 0x142bf1250.
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
}   // namespace f4m_142ac7f50

// @f4 0x142ac7fb0
// `dynamic initializer for 'fDialogueScreenBottomDivider''   dialoguemenu.cpp:40
namespace f4m_142ac7fc0 {
// src: PC_PDB_2019 0x142ac7fc0: fDialogueScreenBottomDivider. One definition, two functions: its dynamic initializer 0x142ac7fc0 and its atexit
// destructor 0x142bf1290.
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
}   // namespace f4m_142ac7fc0

// @f4 0x142ac8020
// `dynamic initializer for 'fDialogueScreenDivider''   dialoguemenu.cpp:39
namespace f4m_142ac8030 {
// src: PC_PDB_2019 0x142ac8030: fDialogueScreenDivider. One definition, two functions: its dynamic initializer 0x142ac8030 and its atexit
// destructor 0x142bf12d0.
SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);
}   // namespace f4m_142ac8030

// @f4 0x142ac8090
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac80a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac80a0

// @f4 0x142ac80b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac80c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac80c0

// @f4 0x142ac80d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac80e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac80e0

// @f4 0x142ac80f0
// `dynamic initializer for 'g_DialogueMenuFactory''   dialoguemenu.cpp:37
namespace f4m_142ac8100 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_DialogueMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "DialogueMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac8100

// @f4 0x142ac8130
// `dynamic initializer for 'iDialogueSC_Easy_GlowB''   dialoguemenu.cpp:52
namespace f4m_142ac8140 {
// src: PC_PDB_2019 0x142ac8140: iDialogueSC_Easy_GlowB. One definition, two functions: its dynamic initializer 0x142ac8140 and its atexit
// destructor 0x142bf1310.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowB("iDialogueSC_Easy_GlowB:Interface", 45);
}   // namespace f4m_142ac8140

// @f4 0x142ac8190
// `dynamic initializer for 'iDialogueSC_Easy_GlowG''   dialoguemenu.cpp:51
namespace f4m_142ac81a0 {
// src: PC_PDB_2019 0x142ac81a0: iDialogueSC_Easy_GlowG. One definition, two functions: its dynamic initializer 0x142ac81a0 and its atexit
// destructor 0x142bf1350.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowG("iDialogueSC_Easy_GlowG:Interface", 73);
}   // namespace f4m_142ac81a0

// @f4 0x142ac81f0
// `dynamic initializer for 'iDialogueSC_Easy_GlowR''   dialoguemenu.cpp:50
namespace f4m_142ac8200 {
// src: PC_PDB_2019 0x142ac8200: iDialogueSC_Easy_GlowR. One definition, two functions: its dynamic initializer 0x142ac8200 and its atexit
// destructor 0x142bf1390.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowR("iDialogueSC_Easy_GlowR:Interface", 125);
}   // namespace f4m_142ac8200

// @f4 0x142ac8250
// `dynamic initializer for 'iDialogueSC_Easy_TintB''   dialoguemenu.cpp:49
namespace f4m_142ac8260 {
// src: PC_PDB_2019 0x142ac8260: iDialogueSC_Easy_TintB. One definition, two functions: its dynamic initializer 0x142ac8260 and its atexit
// destructor 0x142bf13d0.
SettingT<INISettingCollection> iDialogueSC_Easy_TintB("iDialogueSC_Easy_TintB:Interface", 57);
}   // namespace f4m_142ac8260

// @f4 0x142ac82b0
// `dynamic initializer for 'iDialogueSC_Easy_TintG''   dialoguemenu.cpp:48
namespace f4m_142ac82c0 {
// src: PC_PDB_2019 0x142ac82c0: iDialogueSC_Easy_TintG. One definition, two functions: its dynamic initializer 0x142ac82c0 and its atexit
// destructor 0x142bf1410.
SettingT<INISettingCollection> iDialogueSC_Easy_TintG("iDialogueSC_Easy_TintG:Interface", 255);
}   // namespace f4m_142ac82c0

// @f4 0x142ac8310
// `dynamic initializer for 'iDialogueSC_Easy_TintR''   dialoguemenu.cpp:47
namespace f4m_142ac8320 {
// src: PC_PDB_2019 0x142ac8320: iDialogueSC_Easy_TintR. One definition, two functions: its dynamic initializer 0x142ac8320 and its atexit
// destructor 0x142bf1450.
SettingT<INISettingCollection> iDialogueSC_Easy_TintR("iDialogueSC_Easy_TintR:Interface", 240);
}   // namespace f4m_142ac8320

// @f4 0x142ac8370
// `dynamic initializer for 'iDialogueSC_Hard_GlowB''   dialoguemenu.cpp:66
namespace f4m_142ac8380 {
// src: PC_PDB_2019 0x142ac8380: iDialogueSC_Hard_GlowB. One definition, two functions: its dynamic initializer 0x142ac8380 and its atexit
// destructor 0x142bf1490.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowB("iDialogueSC_Hard_GlowB:Interface", 6);
}   // namespace f4m_142ac8380

// @f4 0x142ac83d0
// `dynamic initializer for 'iDialogueSC_Hard_GlowG''   dialoguemenu.cpp:65
namespace f4m_142ac83e0 {
// src: PC_PDB_2019 0x142ac83e0: iDialogueSC_Hard_GlowG. One definition, two functions: its dynamic initializer 0x142ac83e0 and its atexit
// destructor 0x142bf14d0.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowG("iDialogueSC_Hard_GlowG:Interface", 12);
}   // namespace f4m_142ac83e0

// @f4 0x142ac8430
// `dynamic initializer for 'iDialogueSC_Hard_GlowR''   dialoguemenu.cpp:64
namespace f4m_142ac8440 {
// src: PC_PDB_2019 0x142ac8440: iDialogueSC_Hard_GlowR. One definition, two functions: its dynamic initializer 0x142ac8440 and its atexit
// destructor 0x142bf1510.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowR("iDialogueSC_Hard_GlowR:Interface", 124);
}   // namespace f4m_142ac8440

// @f4 0x142ac8490
// `dynamic initializer for 'iDialogueSC_Hard_TintB''   dialoguemenu.cpp:63
namespace f4m_142ac84a0 {
// src: PC_PDB_2019 0x142ac84a0: iDialogueSC_Hard_TintB. One definition, two functions: its dynamic initializer 0x142ac84a0 and its atexit
// destructor 0x142bf1550.
SettingT<INISettingCollection> iDialogueSC_Hard_TintB("iDialogueSC_Hard_TintB:Interface", 55);
}   // namespace f4m_142ac84a0

// @f4 0x142ac84f0
// `dynamic initializer for 'iDialogueSC_Hard_TintG''   dialoguemenu.cpp:62
namespace f4m_142ac8500 {
// src: PC_PDB_2019 0x142ac8500: iDialogueSC_Hard_TintG. One definition, two functions: its dynamic initializer 0x142ac8500 and its atexit
// destructor 0x142bf1590.
SettingT<INISettingCollection> iDialogueSC_Hard_TintG("iDialogueSC_Hard_TintG:Interface", 86);
}   // namespace f4m_142ac8500

// @f4 0x142ac8550
// `dynamic initializer for 'iDialogueSC_Hard_TintR''   dialoguemenu.cpp:61
namespace f4m_142ac8560 {
// src: PC_PDB_2019 0x142ac8560: iDialogueSC_Hard_TintR. One definition, two functions: its dynamic initializer 0x142ac8560 and its atexit
// destructor 0x142bf15d0.
SettingT<INISettingCollection> iDialogueSC_Hard_TintR("iDialogueSC_Hard_TintR:Interface", 238);
}   // namespace f4m_142ac8560

// @f4 0x142ac85b0
// `dynamic initializer for 'iDialogueSC_Med_GlowB''   dialoguemenu.cpp:59
namespace f4m_142ac85c0 {
// src: PC_PDB_2019 0x142ac85c0: iDialogueSC_Med_GlowB. One definition, two functions: its dynamic initializer 0x142ac85c0 and its atexit
// destructor 0x142bf1610.
SettingT<INISettingCollection> iDialogueSC_Med_GlowB("iDialogueSC_Med_GlowB:Interface", 14);
}   // namespace f4m_142ac85c0

// @f4 0x142ac8610
// `dynamic initializer for 'iDialogueSC_Med_GlowG''   dialoguemenu.cpp:58
namespace f4m_142ac8620 {
// src: PC_PDB_2019 0x142ac8620: iDialogueSC_Med_GlowG. One definition, two functions: its dynamic initializer 0x142ac8620 and its atexit
// destructor 0x142bf1650.
SettingT<INISettingCollection> iDialogueSC_Med_GlowG("iDialogueSC_Med_GlowG:Interface", 58);
}   // namespace f4m_142ac8620

// @f4 0x142ac8670
// `dynamic initializer for 'iDialogueSC_Med_GlowR''   dialoguemenu.cpp:57
namespace f4m_142ac8680 {
// src: PC_PDB_2019 0x142ac8680: iDialogueSC_Med_GlowR. One definition, two functions: its dynamic initializer 0x142ac8680 and its atexit
// destructor 0x142bf1690.
SettingT<INISettingCollection> iDialogueSC_Med_GlowR("iDialogueSC_Med_GlowR:Interface", 139);
}   // namespace f4m_142ac8680

// @f4 0x142ac86d0
// `dynamic initializer for 'iDialogueSC_Med_TintB''   dialoguemenu.cpp:56
namespace f4m_142ac86e0 {
// src: PC_PDB_2019 0x142ac86e0: iDialogueSC_Med_TintB. One definition, two functions: its dynamic initializer 0x142ac86e0 and its atexit
// destructor 0x142bf16d0.
SettingT<INISettingCollection> iDialogueSC_Med_TintB("iDialogueSC_Med_TintB:Interface", 22);
}   // namespace f4m_142ac86e0

// @f4 0x142ac8730
// `dynamic initializer for 'iDialogueSC_Med_TintG''   dialoguemenu.cpp:55
namespace f4m_142ac8740 {
// src: PC_PDB_2019 0x142ac8740: iDialogueSC_Med_TintG. One definition, two functions: its dynamic initializer 0x142ac8740 and its atexit
// destructor 0x142bf1710.
SettingT<INISettingCollection> iDialogueSC_Med_TintG("iDialogueSC_Med_TintG:Interface", 164);
}   // namespace f4m_142ac8740

// @f4 0x142ac8790
// `dynamic initializer for 'iDialogueSC_Med_TintR''   dialoguemenu.cpp:54
namespace f4m_142ac87a0 {
// src: PC_PDB_2019 0x142ac87a0: iDialogueSC_Med_TintR. One definition, two functions: its dynamic initializer 0x142ac87a0 and its atexit
// destructor 0x142bf1750.
SettingT<INISettingCollection> iDialogueSC_Med_TintR("iDialogueSC_Med_TintR:Interface", 240);
}   // namespace f4m_142ac87a0

// @f4 0x142ac87f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac8800 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb604;
extern float DAT_145adb608;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb604 = fBS2HkScaleSC_f;
	DAT_145adb608 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac8800

// @f4 0x142ac8820
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac8830 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb5f4;
extern float DAT_145adb5f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb5f4 = fHk2BSScaleSC;
	DAT_145adb5f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac8830

// @f4 0x142bf1130
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf1140 {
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
void DestroyNiPtrArray_142bf1140() {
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
}   // namespace f4m_142bf1140

// @f4 0x142bf11c0
// `UserEvents::QMultiActivateA'::`2'::`dynamic atexit destructor for 'MultiActivateAStr''
namespace f4m_142bf11d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb610;
void BSFixedString_dtor(void *object);

void QMultiActivateA_2_destroy_MultiActivateAStr() { BSFixedString_dtor(&DAT_145adb610); }
}   // namespace f4m_142bf11d0

// @f4 0x142bf11d0
// `UserEvents::QMultiActivateB'::`2'::`dynamic atexit destructor for 'MultiActivateBStr''
namespace f4m_142bf11e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb620;
void BSFixedString_dtor(void *object);

void QMultiActivateB_2_destroy_MultiActivateBStr() { BSFixedString_dtor(&DAT_145adb620); }
}   // namespace f4m_142bf11e0

// @f4 0x142bf11e0
// `UserEvents::QMultiActivateX'::`2'::`dynamic atexit destructor for 'MultiActivateXStr''
namespace f4m_142bf11f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb630;
void BSFixedString_dtor(void *object);

void QMultiActivateX_2_destroy_MultiActivateXStr() { BSFixedString_dtor(&DAT_145adb630); }
}   // namespace f4m_142bf11f0

// @f4 0x142bf11f0
// `UserEvents::QMultiActivateY'::`2'::`dynamic atexit destructor for 'MultiActivateYStr''
namespace f4m_142bf1200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb640;
void BSFixedString_dtor(void *object);

void QMultiActivateY_2_destroy_MultiActivateYStr() { BSFixedString_dtor(&DAT_145adb640); }
}   // namespace f4m_142bf1200

// @f4 0x142bf1200
// `dynamic atexit destructor for 'bUseDialogueCursor''
namespace f4m_142bf1210 {
// src: PC_PDB_2019 0x142ac7ed0: bUseDialogueCursor. One definition, two functions: its dynamic initializer 0x142ac7ed0 and its atexit
// destructor 0x142bf1210.
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
}   // namespace f4m_142bf1210

// @f4 0x142bf1240
// `dynamic atexit destructor for 'fDialogueMaxCursorLookSpeed''
namespace f4m_142bf1250 {
// src: PC_PDB_2019 0x142ac7f50: fDialogueMaxCursorLookSpeed. One definition, two functions: its dynamic initializer 0x142ac7f50 and its atexit
// destructor 0x142bf1250.
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
}   // namespace f4m_142bf1250

// @f4 0x142bf1280
// `dynamic atexit destructor for 'fDialogueScreenBottomDivider''
namespace f4m_142bf1290 {
// src: PC_PDB_2019 0x142ac7fc0: fDialogueScreenBottomDivider. One definition, two functions: its dynamic initializer 0x142ac7fc0 and its atexit
// destructor 0x142bf1290.
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
}   // namespace f4m_142bf1290

// @f4 0x142bf12c0
// `dynamic atexit destructor for 'fDialogueScreenDivider''
namespace f4m_142bf12d0 {
// src: PC_PDB_2019 0x142ac8030: fDialogueScreenDivider. One definition, two functions: its dynamic initializer 0x142ac8030 and its atexit
// destructor 0x142bf12d0.
SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);
}   // namespace f4m_142bf12d0

// @f4 0x142bf1300
// `dynamic atexit destructor for 'iDialogueSC_Easy_GlowB''
namespace f4m_142bf1310 {
// src: PC_PDB_2019 0x142ac8140: iDialogueSC_Easy_GlowB. One definition, two functions: its dynamic initializer 0x142ac8140 and its atexit
// destructor 0x142bf1310.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowB("iDialogueSC_Easy_GlowB:Interface", 45);
}   // namespace f4m_142bf1310

// @f4 0x142bf1340
// `dynamic atexit destructor for 'iDialogueSC_Easy_GlowG''
namespace f4m_142bf1350 {
// src: PC_PDB_2019 0x142ac81a0: iDialogueSC_Easy_GlowG. One definition, two functions: its dynamic initializer 0x142ac81a0 and its atexit
// destructor 0x142bf1350.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowG("iDialogueSC_Easy_GlowG:Interface", 73);
}   // namespace f4m_142bf1350

// @f4 0x142bf1380
// `dynamic atexit destructor for 'iDialogueSC_Easy_GlowR''
namespace f4m_142bf1390 {
// src: PC_PDB_2019 0x142ac8200: iDialogueSC_Easy_GlowR. One definition, two functions: its dynamic initializer 0x142ac8200 and its atexit
// destructor 0x142bf1390.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowR("iDialogueSC_Easy_GlowR:Interface", 125);
}   // namespace f4m_142bf1390

// @f4 0x142bf13c0
// `dynamic atexit destructor for 'iDialogueSC_Easy_TintB''
namespace f4m_142bf13d0 {
// src: PC_PDB_2019 0x142ac8260: iDialogueSC_Easy_TintB. One definition, two functions: its dynamic initializer 0x142ac8260 and its atexit
// destructor 0x142bf13d0.
SettingT<INISettingCollection> iDialogueSC_Easy_TintB("iDialogueSC_Easy_TintB:Interface", 57);
}   // namespace f4m_142bf13d0

// @f4 0x142bf1400
// `dynamic atexit destructor for 'iDialogueSC_Easy_TintG''
namespace f4m_142bf1410 {
// src: PC_PDB_2019 0x142ac82c0: iDialogueSC_Easy_TintG. One definition, two functions: its dynamic initializer 0x142ac82c0 and its atexit
// destructor 0x142bf1410.
SettingT<INISettingCollection> iDialogueSC_Easy_TintG("iDialogueSC_Easy_TintG:Interface", 255);
}   // namespace f4m_142bf1410

// @f4 0x142bf1440
// `dynamic atexit destructor for 'iDialogueSC_Easy_TintR''
namespace f4m_142bf1450 {
// src: PC_PDB_2019 0x142ac8320: iDialogueSC_Easy_TintR. One definition, two functions: its dynamic initializer 0x142ac8320 and its atexit
// destructor 0x142bf1450.
SettingT<INISettingCollection> iDialogueSC_Easy_TintR("iDialogueSC_Easy_TintR:Interface", 240);
}   // namespace f4m_142bf1450

// @f4 0x142bf1480
// `dynamic atexit destructor for 'iDialogueSC_Hard_GlowB''
namespace f4m_142bf1490 {
// src: PC_PDB_2019 0x142ac8380: iDialogueSC_Hard_GlowB. One definition, two functions: its dynamic initializer 0x142ac8380 and its atexit
// destructor 0x142bf1490.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowB("iDialogueSC_Hard_GlowB:Interface", 6);
}   // namespace f4m_142bf1490

// @f4 0x142bf14c0
// `dynamic atexit destructor for 'iDialogueSC_Hard_GlowG''
namespace f4m_142bf14d0 {
// src: PC_PDB_2019 0x142ac83e0: iDialogueSC_Hard_GlowG. One definition, two functions: its dynamic initializer 0x142ac83e0 and its atexit
// destructor 0x142bf14d0.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowG("iDialogueSC_Hard_GlowG:Interface", 12);
}   // namespace f4m_142bf14d0

// @f4 0x142bf1500
// `dynamic atexit destructor for 'iDialogueSC_Hard_GlowR''
namespace f4m_142bf1510 {
// src: PC_PDB_2019 0x142ac8440: iDialogueSC_Hard_GlowR. One definition, two functions: its dynamic initializer 0x142ac8440 and its atexit
// destructor 0x142bf1510.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowR("iDialogueSC_Hard_GlowR:Interface", 124);
}   // namespace f4m_142bf1510

// @f4 0x142bf1540
// `dynamic atexit destructor for 'iDialogueSC_Hard_TintB''
namespace f4m_142bf1550 {
// src: PC_PDB_2019 0x142ac84a0: iDialogueSC_Hard_TintB. One definition, two functions: its dynamic initializer 0x142ac84a0 and its atexit
// destructor 0x142bf1550.
SettingT<INISettingCollection> iDialogueSC_Hard_TintB("iDialogueSC_Hard_TintB:Interface", 55);
}   // namespace f4m_142bf1550

// @f4 0x142bf1580
// `dynamic atexit destructor for 'iDialogueSC_Hard_TintG''
namespace f4m_142bf1590 {
// src: PC_PDB_2019 0x142ac8500: iDialogueSC_Hard_TintG. One definition, two functions: its dynamic initializer 0x142ac8500 and its atexit
// destructor 0x142bf1590.
SettingT<INISettingCollection> iDialogueSC_Hard_TintG("iDialogueSC_Hard_TintG:Interface", 86);
}   // namespace f4m_142bf1590

// @f4 0x142bf15c0
// `dynamic atexit destructor for 'iDialogueSC_Hard_TintR''
namespace f4m_142bf15d0 {
// src: PC_PDB_2019 0x142ac8560: iDialogueSC_Hard_TintR. One definition, two functions: its dynamic initializer 0x142ac8560 and its atexit
// destructor 0x142bf15d0.
SettingT<INISettingCollection> iDialogueSC_Hard_TintR("iDialogueSC_Hard_TintR:Interface", 238);
}   // namespace f4m_142bf15d0

// @f4 0x142bf1600
// `dynamic atexit destructor for 'iDialogueSC_Med_GlowB''
namespace f4m_142bf1610 {
// src: PC_PDB_2019 0x142ac85c0: iDialogueSC_Med_GlowB. One definition, two functions: its dynamic initializer 0x142ac85c0 and its atexit
// destructor 0x142bf1610.
SettingT<INISettingCollection> iDialogueSC_Med_GlowB("iDialogueSC_Med_GlowB:Interface", 14);
}   // namespace f4m_142bf1610

// @f4 0x142bf1640
// `dynamic atexit destructor for 'iDialogueSC_Med_GlowG''
namespace f4m_142bf1650 {
// src: PC_PDB_2019 0x142ac8620: iDialogueSC_Med_GlowG. One definition, two functions: its dynamic initializer 0x142ac8620 and its atexit
// destructor 0x142bf1650.
SettingT<INISettingCollection> iDialogueSC_Med_GlowG("iDialogueSC_Med_GlowG:Interface", 58);
}   // namespace f4m_142bf1650

// @f4 0x142bf1680
// `dynamic atexit destructor for 'iDialogueSC_Med_GlowR''
namespace f4m_142bf1690 {
// src: PC_PDB_2019 0x142ac8680: iDialogueSC_Med_GlowR. One definition, two functions: its dynamic initializer 0x142ac8680 and its atexit
// destructor 0x142bf1690.
SettingT<INISettingCollection> iDialogueSC_Med_GlowR("iDialogueSC_Med_GlowR:Interface", 139);
}   // namespace f4m_142bf1690

// @f4 0x142bf16c0
// `dynamic atexit destructor for 'iDialogueSC_Med_TintB''
namespace f4m_142bf16d0 {
// src: PC_PDB_2019 0x142ac86e0: iDialogueSC_Med_TintB. One definition, two functions: its dynamic initializer 0x142ac86e0 and its atexit
// destructor 0x142bf16d0.
SettingT<INISettingCollection> iDialogueSC_Med_TintB("iDialogueSC_Med_TintB:Interface", 22);
}   // namespace f4m_142bf16d0

// @f4 0x142bf1700
// `dynamic atexit destructor for 'iDialogueSC_Med_TintG''
namespace f4m_142bf1710 {
// src: PC_PDB_2019 0x142ac8740: iDialogueSC_Med_TintG. One definition, two functions: its dynamic initializer 0x142ac8740 and its atexit
// destructor 0x142bf1710.
SettingT<INISettingCollection> iDialogueSC_Med_TintG("iDialogueSC_Med_TintG:Interface", 164);
}   // namespace f4m_142bf1710

// @f4 0x142bf1740
// `dynamic atexit destructor for 'iDialogueSC_Med_TintR''
namespace f4m_142bf1750 {
// src: PC_PDB_2019 0x142ac87a0: iDialogueSC_Med_TintR. One definition, two functions: its dynamic initializer 0x142ac87a0 and its atexit
// destructor 0x142bf1750.
SettingT<INISettingCollection> iDialogueSC_Med_TintR("iDialogueSC_Med_TintR:Interface", 240);
}   // namespace f4m_142bf1750
