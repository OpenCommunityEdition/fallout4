#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stddef.h>
#include <type_traits>
#include <cstdint>
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b37fb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b37fc0 {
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
}   // namespace f4m_140b37fc0

// @f4 0x140b38000
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b38010 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b38010 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b38010 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b38010* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b38010* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b38010** item)
{
    EntryManager140b38010* manager = DAT_1458cd0a0;
    Entry140b38010* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b38010

// @f4 0x140b38340
// LevelUpMenu::~LevelUpMenu   levelupmenu.cpp:185
namespace f4m_140b38350 {
struct LevelUpMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct LevelUpMenu
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0xc8];
    void* me0;
    unsigned char me8;
    uint8_t pade9[0x1f];
    Object5* m108;
    Object4* m110;
    Object3* m118;
    unsigned char m120;
    uint8_t pad121[0x17];
    unsigned char m138;
    uint8_t pad139[0x17];
    unsigned char m150;
    uint8_t pad151[0x17];
    unsigned char m168;
    uint8_t pad169[0x20];
    unsigned char m189;
    unsigned char m18a;
};

struct Object2
{
    uint8_t pad0[0x1e1];
    unsigned char m1e1;
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern Object2* DAT_1459d9dd0;
extern unsigned char DAT_142d1daf8[];
extern unsigned char DAT_142d1db18[];
extern unsigned char DAT_142d1dbc8[];
extern unsigned char DAT_142d1dc18[];
extern void* pSaveLoadManager;
extern void* pPlayer;
void* PerkAdded_UnregisterSink(void*);
void GameMenuBase_dtor(LevelUpMenu*);
void* BGSSaveLoadManager_QueueSaveLoadTask(void*, int);
int PlayerCharacter_GetDifficultyLevel(void*);
void* Value_ObjectInterface_ObjectRelease(void*, Object6*, void*);
void* BSScaleformExternalTexture_dtor(void*);
void* BSScaleformExternalTexture_ReleaseTexture(void*);

void LevelUpMenu_dtor(LevelUpMenu* apThis)
{
    apThis->m0 = DAT_142d1db18;
    apThis->m10 = DAT_142d1dbc8;
    apThis->me0 = DAT_142d1dc18;
    if (apThis->m18a != 0)
    {
        int result = PlayerCharacter_GetDifficultyLevel(pPlayer);
        if (result != 6)
        {
            if (apThis->m189 != 0)
            {
                DAT_1459d9dd0->m1e1 = 1;
            }
            else
            {
                BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, 1);
            }
        }
    }
    PerkAdded_UnregisterSink(&apThis->me0);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m120);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m138);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m150);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m168);
    BSScaleformExternalTexture_dtor(&apThis->m168);
    BSScaleformExternalTexture_dtor(&apThis->m150);
    BSScaleformExternalTexture_dtor(&apThis->m138);
    BSScaleformExternalTexture_dtor(&apThis->m120);
    if (apThis->m118 != 0)
    {
        apThis->m118->vf0(1);
    }
    if (apThis->m110 != 0)
    {
        apThis->m110->vf0(1);
    }
    if (apThis->m108 != 0)
    {
        apThis->m108->vf0(1);
    }
    Object6* sub = (Object6*)&apThis->me8;
    uint8_t flags = (uint8_t)(sub->m8 >> 6);
    if (flags & 1)
    {
        Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me0 = DAT_142d1daf8;
    GameMenuBase_dtor(apThis);
}
}   // namespace f4m_140b38350

// @f4 0x140b384d0
// LevelUpMenu::ProcessMessage   levelupmenu.cpp:284
namespace f4m_140b384e0 {
enum UI_MESSAGE_TYPE { kUpdate, kShow, kReshow, kHide };
enum UI_MESSAGE_RESULTS { kHandled, kIgnore, kPassOn };
class IUIMessageData;
class UIMessage {
public:
  virtual ~UIMessage();
  virtual IUIMessageData *QData();
  virtual const IUIMessageData *QData() const;
  BSFixedString menu;
  UI_MESSAGE_TYPE type;
};
class IUIMessageData : public UIMessage {};
class BSUIMessageData : public IUIMessageData {
public:
  void *string;
  BSFixedString fixedString;
  union {
    unsigned u;
    void *p;
    float f;
    bool b;
  } data;
};
class UIMessageQueue {
public:
  void AddMessage(const BSFixedString &, UI_MESSAGE_TYPE);
};
namespace InterfaceStrings {
const BSFixedString &QVignetteMenu();
const BSFixedString &QClosingAllMenus();
const BSFixedString &QLevelUpMenu();
const BSFixedString &QRefreshMenu();
} // namespace InterfaceStrings
namespace UserEvents {
enum INPUT_CONTEXT_ID { kBasicMenuNav = 1, kThumbNav = 2, kLevelupMenu = 22, kLevelupMenuPrevNext = 23 };
}
class ControlMap {
public:
  bool PopInputContext(UserEvents::INPUT_CONTEXT_ID);
  void PushInputContext(UserEvents::INPUT_CONTEXT_ID);
};
class HUDModeType;
namespace HUDMode {
const HUDModeType &QSpecialMode();
}
extern void SendHUDMessage_PopHudMode(const HUDModeType &);
extern void SendHUDMessage_PushHudMode(const HUDModeType &);
class BSSoundHandle {
public:
  unsigned soundID, state;
};
extern bool BSSoundHandle_Stop(BSSoundHandle *);
class PipboyManager {
public:
  void RaisePipboy();
};
namespace UIUtils {
void PlayMenuSound(const char *);
}
class BGSSaveLoadManager {
public:
  void BufferSceneScreenShot();
};
extern BGSSaveLoadManager *pSaveLoadManager;
extern ControlMap *DAT_1459da210;
extern UIMessageQueue *DAT_1458d0ac8;
extern PipboyManager *DAT_1459d9dd0;
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    bool Invoke(void *, Value *, const char *, const Value *, size_t, bool);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *pData;
  size_t DataAux;
  void Invoke(const char *method) {
    pObjectInterface->Invoke(pData, 0, method, 0, 0, (Type & 0x8f) == 10);
  }
};
} // namespace GFx
} // namespace Scaleform
class IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &);
  char inputState[0x18];
  Scaleform::GFx::Value menuObj;
  char movieState[0x18];
  enum { kAlwaysOpen = 1u << 1 };
  unsigned menuFlags;
};
class LevelUpMenu : public IMenu {
public:
  char displayAndTextureState[0x180 - sizeof(IMenu)];
  BSSoundHandle hPerkSound;
  bool bTexturesRegistered, bFromPipboy;
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &);
};
// src: PC_PDB_2019 0x140b384e0
UI_MESSAGE_RESULTS LevelUpMenu::ProcessMessage(UIMessage &arMessage) {
  using namespace UserEvents;
  UI_MESSAGE_RESULTS result = kPassOn;
  switch (arMessage.type) {
  case kUpdate:
    if (arMessage.menu.pData == InterfaceStrings::QLevelUpMenu().pData &&
        static_cast<BSUIMessageData *>(arMessage.QData())->fixedString.pData ==
            InterfaceStrings::QRefreshMenu().pData)
      menuObj.Invoke("InvalidateGrid");
    break;
  case kShow:
    DAT_1459da210->PushInputContext(kBasicMenuNav);
    DAT_1459da210->PushInputContext(kThumbNav);
    DAT_1459da210->PushInputContext(kLevelupMenu);
    DAT_1459da210->PushInputContext(kLevelupMenuPrevNext);
    SendHUDMessage_PushHudMode(HUDMode::QSpecialMode());
    if (arMessage.QData())
      bFromPipboy = static_cast<BSUIMessageData *>(arMessage.QData())->data.b;
    if (bFromPipboy)
      menuFlags |= kAlwaysOpen;
    else
      pSaveLoadManager->BufferSceneScreenShot();
    UIUtils::PlayMenuSound("UIPerkMenuEnter");
    break;
  case kHide: {
    UIMessageQueue *queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QVignetteMenu(), kHide);
    BSSoundHandle_Stop(&hPerkSound);
    DAT_1459da210->PopInputContext(kBasicMenuNav);
    DAT_1459da210->PopInputContext(kThumbNav);
    DAT_1459da210->PopInputContext(kLevelupMenu);
    DAT_1459da210->PopInputContext(kLevelupMenuPrevNext);
    SendHUDMessage_PopHudMode(HUDMode::QSpecialMode());
    if (DAT_1459d9dd0)
      DAT_1459d9dd0->RaisePipboy();
    if (arMessage.QData() && (static_cast<BSUIMessageData *>(arMessage.QData())->data.b ||
                              static_cast<BSUIMessageData *>(arMessage.QData())->fixedString.pData !=
                                  InterfaceStrings::QClosingAllMenus().pData))
      menuFlags &= ~kAlwaysOpen;
    else
      UIUtils::PlayMenuSound("UIPerkMenuExit");
    break;
  }
  default:
    result = IMenu::ProcessMessage(arMessage);
  }
  return result;
}
}   // namespace f4m_140b384e0

// @f4 0x140b38710
// LevelUpMenu::PreDisplay   levelupmenu.cpp:357
namespace f4m_140b38720 {
void LevelUpMenu_InitTextures();

void LevelUpMenu_PreDisplay(void)
{
    LevelUpMenu_InitTextures();
    return;
}
}   // namespace f4m_140b38720

// @f4 0x140b38720
// LevelUpMenu::AdvanceMovie   levelupmenu.cpp:427
namespace f4m_140b38730 {
void IMenu_AdvanceMovie();
char* BSScaleformExternalTexture_QGamebryoTexture(char*);
void Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LevelUpMenu_AdvanceMovie(char* arg0)
{
    IMenu_AdvanceMovie();
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x188));
    if (value2 == 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0xF0));
        uint32_t value4 = value3 & 0x8f;
        if (value4 == 0xA) {
            char* result5 = BSScaleformExternalTexture_QGamebryoTexture((arg0 + 0x120));
            if (result5 != 0) {
                char* result6 = BSScaleformExternalTexture_QGamebryoTexture((arg0 + 0x138));
                if (result6 != 0) {
                    char* result7 = BSScaleformExternalTexture_QGamebryoTexture((arg0 + 0x150));
                    if (result7 != 0) {
                        char* result8 = BSScaleformExternalTexture_QGamebryoTexture((arg0 + 0x168));
                        if (result8 != 0) {
                            uint32_t value9 = *reinterpret_cast<uint32_t*>((arg0 + 0xF0));
                            char* value10 = *reinterpret_cast<char**>((arg0 + 0xF8));
                            char* value11 = *reinterpret_cast<char**>((arg0 + 0xE8));
                            uint32_t value12 = value9 & 0x8f;
                            bool value13 = value12 == 0xA;
                            Value_ObjectInterface_Invoke(value11, value10, 0, "onTexturesRegistered", 0, 0, value13);
                            *reinterpret_cast<uint8_t*>((arg0 + 0x188)) = 1;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140b38730

// @f4 0x140b387f0
// LevelUpMenu::MapCodeObjectFunctions   levelupmenu.cpp:211
namespace f4m_140b38800 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LevelUpMenu_MapCodeObjectFunctions(char* arg0)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "RegisterPerkGridComponents", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "PlaySound", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "PlayZoomSound", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "PlayPerkSound", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "StopPerkSound", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "GetPerkInfoByRank", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "GetXPInfo", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "SelectPerk", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "onGridAddedToStage", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "CloseMenu", 9);
}
}   // namespace f4m_140b38800

// @f4 0x140b38c30
// LevelUpMenu::ShouldHandleEvent   levelupmenu.cpp:497
namespace f4m_140b38c40 {
struct TargetStruct
{
    uint8_t unk00[0xe0];
    uint32_t unkE0;
    uint8_t unkE4[0x94];
    uint8_t unk178;
};

extern "C" bool LevelUpMenu_ShouldHandleEvent(TargetStruct* self)
{
    if ((self->unkE0 & 0x8F) == 0xA)
    {
        if (self->unk178 != 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140b38c40

// @f4 0x140b38c60
// LevelUpMenu::HandleEvent   levelupmenu.cpp:505
namespace f4m_140b38c70 {
struct InputEvent {
    std::aligned_storage<0x24, 4>::type eventState;
    uint32_t response;
    uint32_t device;
    uint32_t code;
    uint32_t type;
    uint32_t control;
    float x;
    float y;
};

struct InputReceiver {
    void LevelUpMenu_HandleEvent(InputEvent* event);
};

struct InputController {
    std::aligned_storage<0x10, 8>::type controllerState;
    InputReceiver receiver;
};

void LevelUpMenu_ZoomGrid(InputController* controller, float value);
void LevelUpMenu_OnLeftStickInput(InputController* controller, float x, float y);

inline InputController* GetController(InputReceiver* receiver)
{
    return reinterpret_cast<InputController*>(
        reinterpret_cast<uint8_t*>(receiver) - offsetof(InputController, receiver));
}

void InputReceiver::LevelUpMenu_HandleEvent(InputEvent* event)
{
    if (event->type == 12)
        LevelUpMenu_ZoomGrid(GetController(this), event->y);
    if (event->type == 11)
        LevelUpMenu_OnLeftStickInput(GetController(this), event->x, event->y);
    event->response = 2;
}
}   // namespace f4m_140b38c70

// @f4 0x140b38f40
// LevelUpMenu::ProcessEvent   levelupmenu.cpp:553
namespace f4m_140b38f50 {
void Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* TESObjectREFR_pPlayerRefr;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t LevelUpMenu_ProcessEvent(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = TESObjectREFR_pPlayerRefr;
        if (value1 == value2) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 - 0xB8));
            char* value4 = *reinterpret_cast<char**>((arg0 - 0xB0));
            char* value5 = *reinterpret_cast<char**>((arg0 - 0xC0));
            uint32_t value6 = value3 & 0x8f;
            bool value7 = value6 == 0xA;
            Value_ObjectInterface_Invoke(value5, value4, 0, "InvalidateGrid", 0, 0, value7);
        }
    }
    return 0;
}
}   // namespace f4m_140b38f50

// @f4 0x140b39590
// LevelUpMenu::SelectPerk   levelupmenu.cpp:489
namespace f4m_140b395a0 {
// The UI manager singleton and its per-frame byte.  src: reasoned name
extern "C" void* pPlayer;

// String constants addressed by their image addresses.  src: the executable's literals
extern "C" char DAT_142d1dfc0[];
extern "C" char DAT_142d1e008[];
extern "C" char DAT_142d1e028[];

// Per-frame UI bookkeeping.  src: traced callee
extern "C" void PlayerCharacter_SelectPerk(void* ui);

// Reads a named value into the out slot.  src: traced callee
union PerkPayload {
    uint32_t value32;  // +0x10
    uint64_t value64;  // +0x10
    void* object;      // +0x10
};

struct PerkValue {
    void* first;       // +0x00
    int32_t type;      // +0x08
    int32_t pad0c;     // +0x0c
    PerkPayload payload;  // +0x10
};

extern "C" void Value_ObjectInterface_SetMember(void* manager, void* table, const char* name,
                              PerkValue* value, bool firstRank);

// Releases the value's payload when it owns one.  src: traced callee
extern "C" void Value_ObjectInterface_ObjectRelease(void* owner, PerkValue* value, uint64_t payload);

// Pushes a menu name to the UI.  src: traced callee
extern "C" void UIUtils_PlayMenuSound(const char* menu);

// The perk-selection menu state.  src: reasoned name
struct PerkMenu {
    char pad000[0x20];
    void* field20;      // +0x20
    uint32_t field28;   // +0x28
    char pad2c[4];
    void* field30;      // +0x30
    char pad038[0x152];
    uint8_t field18a;   // +0x18a
};

// Selects the perk menu screen and publishes the perk count to it.
// src: reasoned name ("perkCount", "UIPerkMenuChoosePerk")
void LevelUpMenu_SelectPerk(PerkMenu* self, void* unused, int32_t firstRank)
{
    PlayerCharacter_SelectPerk(pPlayer);

    void* ui = pPlayer;
    uint8_t count = *reinterpret_cast<uint8_t*>(static_cast<char*>(ui) + 0xcf1);
    bool first = (self->field28 & 0x8f) == 0xa;

    PerkValue value;
    value.first = NULL;
    value.type = 4;
    value.payload.value32 = count;

    Value_ObjectInterface_SetMember(self->field20, self->field30, DAT_142d1dfc0, &value, first);

    uint8_t flags = static_cast<uint8_t>(static_cast<uint32_t>(value.type) >> 6);
    if ((flags & 1) != 0)
        Value_ObjectInterface_ObjectRelease(value.first, &value, value.payload.value64);

    const char* menu = firstRank == 0 ? DAT_142d1e008 : DAT_142d1e028;
    UIUtils_PlayMenuSound(menu);

    self->field18a = 1;
}
}   // namespace f4m_140b395a0

// @f4 0x140b398c0
// LevelUpMenu::PlayPerkSound   levelupmenu.cpp:562
namespace f4m_140b398d0 {
// Stops the object's sound handle (+0x180) and, when the form id names a form of type 0x5f, rebuilds the handle from
// that form's sound data (+0x88 -> +0x20) through the audio manager and plays it. Real names unknown.

struct TESForm140b398d0
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
    char unk1b[0x88 - 0x1b];
    struct SoundData140b398d0* sound;   // 88
};

struct SoundData140b398d0
{
    char unk00[0x20];
    char descriptor[0x10];   // 20
};

TESForm140b398d0* TESForm_GetFormByNumericID(uint32_t formID);   // LookupFormByID

struct BSSoundHandle140b398d0
{
    void BSSoundHandle_Stop();   // stop
    void BSSoundHandle_Play();   // play
};

struct AudioManager140b398d0
{
    void BSAudioManager_GetSoundHandle(BSSoundHandle140b398d0* handle, void* descriptor, float volume, uint32_t flags, void* extra);
};
AudioManager140b398d0* BSAudioManager_QInstance();

struct SoundOwner140b398d0
{
    void LevelUpMenu_PlayPerkSound(uint32_t formID);

    char unk000[0x180];
    BSSoundHandle140b398d0 handle;   // 180
};

void SoundOwner140b398d0::LevelUpMenu_PlayPerkSound(uint32_t formID)
{
    SoundData140b398d0* sound = 0;
    TESForm140b398d0* form = TESForm_GetFormByNumericID(formID);
    if (form && form->formType == 0x5f)
        sound = form->sound;
    handle.BSSoundHandle_Stop();
    if (sound) {
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, sound->descriptor, 0.0f, 0x10, 0);
        handle.BSSoundHandle_Play();
    }
}
}   // namespace f4m_140b398d0

// @f4 0x140b39ad0
// PerkAccumulatorFunc::PerkAccumulatorFunc   levelupmenu.cpp:618
namespace f4m_140b39ae0 {
struct Task
{
    uint8_t unknown000[0x10];
    uint64_t state;
};

struct Object
{
    void* unknown000;
    Task task;
};

void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

Object* PerkAccumulatorFunc_ctor(Object* object, void* source)
{
    Task* task = &object->task;
    object->unknown000 = source;
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return object;
}
}   // namespace f4m_140b39ae0

// @f4 0x140b39b10
// PerkAccumulatorFunc::operator()   levelupmenu.cpp:622
namespace f4m_140b39b20 {
template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {};

class TESObjectREFR;

class BGSPerk {
public:
    uint8_t pad00[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x06];
    uint8_t formType;
    uint8_t pad1b[0x41];
    uint8_t unk5c;

    bool IsDeleted() const { return (formFlags & 0x20) != 0; }
    bool IsPerkAttainable(TESObjectREFR* refr) const;
    bool GetIsPlayable() const;
};

extern "C" TESObjectREFR* pPlayer;

template <class T, class Alloc>
uint32_t SortedFind(const BSTArray<T, Alloc>& arr, const T& val);

class PipboyPerksData {
public:
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& outPerk, uint32_t& curRank, uint32_t& maxRank);
};

class PerkAccumulatorFunc {
public:
    uint8_t pad00[0x08];
    BSTArray<const BGSPerk*, BSTArrayHeapAllocator> processed;

protected:
    void CreatePerkObject(const BGSPerk* perk, uint32_t curRank, uint32_t maxRank, bool hasRank);
    void MarkPerkChainProcessed(const BGSPerk* perk);

public:
    uint32_t Visit(const BGSPerk* perk);
};

uint32_t PerkAccumulatorFunc::Visit(const BGSPerk* form) {
    if (!form->IsDeleted() && form->formType == 0x5f) {
        bool shouldAdd;
        {
            const BGSPerk* key = form;
            shouldAdd = form->IsPerkAttainable(pPlayer) &&
                        form->unk5c == 0 &&
                        SortedFind(this->processed, key) == static_cast<uint32_t>(-1);
        }
        if (shouldAdd) {
            uint32_t curRank = 0;
            uint32_t maxRank = 0;
            const BGSPerk* outPerk = nullptr;
            PipboyPerksData::GetPerkRankInfo(form, outPerk, curRank, maxRank);
            bool hasRank = (curRank != 0);
            if (outPerk->GetIsPlayable()) {
                CreatePerkObject(outPerk, curRank, maxRank, hasRank);
            }
            MarkPerkChainProcessed(outPerk);
        }
    }
    return 1;
}
}   // namespace f4m_140b39b20

// @f4 0x140b39bf0
// PerkAccumulatorFunc::CreatePerkObject   levelupmenu.cpp:656
namespace f4m_140b39c00 {
class ActorValueInfo;
class BGSPerk : public TESForm {
public:
  char formComponents[0x38];
  struct PerkData {
    bool trait;
    signed char level, numRanks;
    bool playable, hidden;
  } Data;
  void GetSPECIALForPerk(ActorValueInfo *&, unsigned &) const;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
};
class PlayerCharacter {
public:
  char referenceBases[0x58];
  ActorValueOwner values;
};
extern PlayerCharacter *pPlayer;
extern bool DAT_14377e058;
namespace UIUtils {
unsigned GetSPECIALIndex(const ActorValueInfo *);
}
namespace Scaleform {
class RefCountVImpl {
public:
  void AddRef();
};
namespace GFx {
class Movie;
class Value {
public:
  class ObjectInterface {
  public:
    virtual ~ObjectInterface();
    Movie *movieRoot;
    void ObjectRelease(Value *, void *);
    bool GetElement(void *, unsigned, Value *) const;
    bool SetElement(void *, unsigned, const Value &);
    bool SetMember(void *, const char *, const Value &, bool);
  };
  enum { Undefined = 0, Null = 1, Boolean = 2, Int = 3, Array = 9, DisplayObject = 10, TypeMask = 0x8f };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  union {
    int integer;
    bool boolean;
    void *object;
  } mValue;
  size_t DataAux;
  Value() : pObjectInterface(0), Type(Undefined) {}
  Value(int n) : pObjectInterface(0), Type(Int) { mValue.integer = n; }
  Value(bool b) : pObjectInterface(0), Type(Boolean) { mValue.boolean = b; }
  bool IsManaged(unsigned bit) const { return ((Type >> bit) & 1) != 0; }
  void SetUndefined() {
    if (IsManaged(6)) {
      pObjectInterface->ObjectRelease(this, mValue.object);
      pObjectInterface = 0;
    }
    Type = Undefined;
  }
  ~Value() { SetUndefined(); }
  unsigned GetType() const { return Type & TypeMask; }
  bool SetMember(const char *name, const Value &value) {
    return pObjectInterface->SetMember(mValue.object, name, value, GetType() == DisplayObject);
  }
  void GetElement(unsigned index, Value &result) const {
    pObjectInterface->GetElement(mValue.object, index, &result);
  }
  void SetElement(unsigned index, const Value &value) {
    pObjectInterface->SetElement(mValue.object, index, value);
  }
};
class Movie : public RefCountVImpl {
public:
  void CreateArray(Value *);
  void Release();
};
} // namespace GFx
template <class T> class Ptr {
public:
  T *ptr;
  Ptr(T *p) : ptr(p) {
    if (p)
      p->AddRef();
  }
  ~Ptr() {
    if (ptr)
      ptr->Release();
  }
};
} // namespace Scaleform
typedef Scaleform::GFx::Value Value;
typedef Scaleform::GFx::Movie Movie;
extern void GFx_Movie_CreateObject(Movie *, Value *, const char *, const Value *, unsigned);
class PerkAccumulatorFunc {
  Value &rPerkObjArray;
  struct PerkArray : BSTArrayHeapAllocator, BSTArrayBase {
  } ProcessedPerksA;

protected:
  void PopulateItem(Movie &, Value &, const BGSPerk *, unsigned, unsigned, bool);
  void CreatePerkObject(const BGSPerk *, unsigned, unsigned, bool) throw();
};
// src: PC_PDB_2019 0x140b39c00
void PerkAccumulatorFunc::CreatePerkObject(const BGSPerk *apPerk, unsigned auiCurrRank, unsigned auiMaxRank,
                                           bool abPlayerOwned) throw() {
  if (!apPerk)
    return;
  ActorValueInfo *pSPECIALInfo = 0;
  unsigned specialValue = 0;
  Value newItemObj;
  Scaleform::Ptr<Movie> movie(rPerkObjArray.pObjectInterface->movieRoot);
  apPerk->GetSPECIALForPerk(pSPECIALInfo, specialValue);
  GFx_Movie_CreateObject(movie.ptr, &newItemObj, 0, 0, 0);
  Value arrayElem;
  if (pSPECIALInfo) {
    PopulateItem(*movie.ptr, newItemObj, apPerk, auiCurrRank, auiMaxRank, abPlayerOwned);
    unsigned row = DAT_14377e058 ? apPerk->Data.level : specialValue;
    rPerkObjArray.GetElement(row, arrayElem);
    if (arrayElem.GetType() <= Value::Null) {
      movie.ptr->CreateArray(&arrayElem);
      rPerkObjArray.SetElement(row, arrayElem);
    }
    if (arrayElem.GetType() == Value::Array) {
      unsigned SPECIALColumn = UIUtils::GetSPECIALIndex(pSPECIALInfo);
      if (SPECIALColumn != ~0u) {
        if (!row) {
          const int displayRank = static_cast<int>(pPlayer->values.GetBaseActorValue(*pSPECIALInfo));
          newItemObj.SetMember("displayRank", displayRank);
          newItemObj.SetMember("displayMaxRank", Value(10));
          newItemObj.SetMember("owned", true);
        }
        arrayElem.SetElement(SPECIALColumn, newItemObj);
      } else
        newItemObj.SetUndefined();
    }
  }
}
}   // namespace f4m_140b39c00

// @f4 0x140b39ef0
// PerkAccumulatorFunc::PopulateItem   levelupmenu.cpp:709
namespace f4m_140b39f00 {
struct Object_140b39f00 { const char* text; };
struct MovieInterface_140b39f00 {void* methods; void* movie;};
struct MovieValue_140b39f00;
void Value_ObjectInterface_SetMember(MovieInterface_140b39f00*, void*, const char*, const MovieValue_140b39f00*, bool);
void Value_ObjectInterface_ObjectRelease(MovieInterface_140b39f00*, MovieValue_140b39f00*, void*);
struct MovieValue_140b39f00 {
    MovieInterface_140b39f00* objectInterface;
    enum Type_140b39f00 { Int = 3, Undefined = 0, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* movieState;
    MovieValue_140b39f00() : objectInterface(0), type(Undefined) {}
    explicit MovieValue_140b39f00(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue_140b39f00(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit MovieValue_140b39f00(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue_140b39f00(int32_t v) : objectInterface(0), type(Int) { data.integer = v; }
    explicit MovieValue_140b39f00(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Set(const char* name, MovieValue_140b39f00& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};


struct Object2_140b39f00;
struct Player_140b39f00 { unsigned char actorState[0xcf1]; bool previewNextRank; };
extern Player_140b39f00* pPlayer;
struct Perk_140b39f00;
struct PerkMethods_140b39f00 { void* formMethods[58]; const char* (*unk1d0)(Perk_140b39f00*); };
struct FullName_140b39f00;
struct NameMethods_140b39f00 { void* methods[8]; const char* (*unk40)(FullName_140b39f00*); };
struct FullName_140b39f00 { NameMethods_140b39f00* methods; Object_140b39f00 name; };
struct Conditions_140b39f00 { void* head; };
struct Perk_140b39f00 {
    PerkMethods_140b39f00* methods;
    void* files;
    uint32_t flags, formID;
    uint64_t recordType;
    FullName_140b39f00 name;
    char perkComponents[0x29];
    int8_t level;
    char perkFlags[6];
    Conditions_140b39f00 conditions;
    char perkEntries[0x18];
    Perk_140b39f00* next;
};
struct String_140b39f00 {
    char* data;
    uint16_t length, capacity;
    String_140b39f00() : data(0), length(0), capacity(0) {}
    uint32_t Size() const { return length == 0xffff ? static_cast<uint32_t>(strlen(data)) : length; }
};
bool TESCondition_IsTrue(Conditions_140b39f00*, Player_140b39f00*, void*);
uint16_t Actor_GetLevel(Player_140b39f00*);
void BGSPerk_BuildDescriptionString(Perk_140b39f00*, String_140b39f00*);
void UIUtils_CreateManagedString(Object2_140b39f00*, MovieValue_140b39f00*, const char*);

struct Heap_140b39f00;
extern Heap_140b39f00 DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(Heap_140b39f00*,uint32_t*);
void MemoryManager_Deallocate(Heap_140b39f00*,void*,bool);
template<class T> inline void SetProperty_140b39f00(MovieValue_140b39f00& object, const char* name, T input) {
    MovieValue_140b39f00 value(input);
    object.Set(name, value);
    value.Release();
}
inline void FreeText_140b39f00(char* data) {
    if (data) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    }
}

void PerkAccumulatorFunc_PopulateItem(void* menu, Object2_140b39f00* movie, MovieValue_140b39f00* display, Perk_140b39f00* first, uint32_t rank, uint32_t maxRank, bool owned) {
    if (!first) return;
    Perk_140b39f00* shown = first;
    uint32_t displayRank = rank;
    if (rank != maxRank && (!rank || pPlayer->previewNextRank)) ++displayRank;
    for (uint32_t i=0; rank; ++i) {
        Perk_140b39f00* next = shown->next;
        if (!next || next == first || i >= displayRank - 1) break;
        shown = next;
    }
    SetProperty_140b39f00(*display, "clipName", first->formID);
    SetProperty_140b39f00(*display, "level", static_cast<uint32_t>(first->level));
    SetProperty_140b39f00(*display, "hasRequirements", shown->conditions.head != 0);
    bool available;
    if (!TESCondition_IsTrue(&shown->conditions, pPlayer, 0)) available = false;
    else {
        int8_t required = shown->level;
        available = required <= Actor_GetLevel(pPlayer) && rank < maxRank;
    }
    SetProperty_140b39f00(*display, "available", available);
    String_140b39f00 description;
    BGSPerk_BuildDescriptionString(shown, &description);
    if (description.Size()) {
        MovieValue_140b39f00 text;
        UIUtils_CreateManagedString(movie, &text, description.data ? description.data : "");
        display->Set("description", text);
        text.Release();
    }
    const char* name = shown->name.methods->unk40(&shown->name);
    if (!name || !*name) name = shown->methods->unk1d0(shown);
    SetProperty_140b39f00(*display, "text", name);
    SetProperty_140b39f00(*display, "rank", static_cast<int32_t>(rank));
    SetProperty_140b39f00(*display, "maxRank", static_cast<int32_t>(maxRank));
    SetProperty_140b39f00(*display, "displayRank", static_cast<int32_t>(rank));
    SetProperty_140b39f00(*display, "displayMaxRank", static_cast<int32_t>(maxRank));
    SetProperty_140b39f00(*display, "owned", owned);
    FreeText_140b39f00(description.data);
}
}   // namespace f4m_140b39f00

// @f4 0x140b3a430
// PerkAccumulatorFunc::MarkPerkChainProcessed   levelupmenu.cpp:754
namespace f4m_140b3a440 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b3a440Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& base, const Unknown140b3a440Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// A perk; perks of one chain link through pNextPerk.  src: PC_PDB_2019 (class BGSPerk)
class BGSPerk {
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
    uint64_t Data;
    uint64_t PerkConditions;
    uint64_t PerkEntries;
    uint64_t unk70;
    uint64_t unk78;
    BGSPerk* pNextPerk;
};

// A sorted BSTArray<const BGSPerk*> on the heap allocator.
class Unknown140b3a440Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Orders two perks by address: 1, -1 or 0.
    static int32_t Compare(const BGSPerk* a, const BGSPerk* b)
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }

    // The index of item, or the index it would be inserted at.
    uint32_t GetSortedIndex(const BGSPerk* item) const
    {
        uint32_t index = 0xffffffff;
        if (size == 0) {
            index = 0;
        } else {
            int32_t low = 0;
            int32_t high = size - 1;
            while (low <= high && index == 0xffffffff) {
                uint32_t mid = low + ((high - low) >> 1);
                const BGSPerk* midItem = static_cast<const BGSPerk* const*>(data)[mid];
                int32_t result = Compare(item, midItem);
                if (result < 0) {
                    high = mid - 1;
                } else if (result > 0) {
                    low = mid + 1;
                } else {
                    index = mid;
                }
            }
            if (index == 0xffffffff) {
                index = low;
            }
        }
        return index;
    }

    void InsertSorted(const BGSPerk* const& item)
    {
        uint32_t index = GetSortedIndex(item);
        if (index != 0xffffffff) {
            Unknown140b3a440Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            bool inserted = BSTArrayBase_InsertUninitialized(*this, functor, data, capacity, index, sizeof(const BGSPerk*));
            functor.vtable = DAT_142c496c8;
            if (inserted) {
                new (static_cast<const BGSPerk**>(data) + index) const BGSPerk*(item);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
class Value;
}
}

// Collects the perks for the level-up menu.  src: PC_PDB_2019 0x140b3a440 (class layout)
class PerkAccumulatorFunc {
protected:
    void MarkPerkChainProcessed(const BGSPerk* apPerk);

    Scaleform::GFx::Value& rPerkObjArray;
    Unknown140b3a440Array ProcessedPerksA;
};

// src: PC_PDB_2019 0x140b3a440
void PerkAccumulatorFunc::MarkPerkChainProcessed(const BGSPerk* apPerk)
{
    const BGSPerk* pPerk = apPerk;
    do {
        if (!pPerk) {
            break;
        }
        ProcessedPerksA.InsertSorted(pPerk);
        pPerk = pPerk->pNextPerk;
    } while (pPerk && pPerk != apPerk);
}
}   // namespace f4m_140b3a440

// @f4 0x140b3a5f0
// nsLevelUpMenu::TriggerLevelUpSound   levelupmenu.cpp:83
namespace f4m_140b3a600 {
extern unsigned char nsLevelUpMenu_ShouldPlayLevelUpSound;

void nsLevelUpMenu_TriggerLevelUpSound()
{
    nsLevelUpMenu_ShouldPlayLevelUpSound = 1;
}
}   // namespace f4m_140b3a600

// @f4 0x140b3a600
// nsLevelUpMenu::ShowMenu   levelupmenu.cpp:88
namespace f4m_140b3a610 {
extern "C" void* InterfaceStrings_QWorkshopMenu();
extern "C" bool UI_GetMenuOpen(void* self, void* arg);
extern "C" void* InterfaceStrings_QVignetteMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, uint32_t flag);
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" void BSUIMessageData_SendUIBoolMessage(void* self, uint32_t a, uint32_t b);
extern "C" void UIUtils_PlayMenuSound(const char* name);
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458e2a30;
extern "C" void* DAT_1458d0ac8;
extern "C" uint8_t nsLevelUpMenu_ShouldPlayLevelUpSound;
extern "C" uint8_t DAT_145a67388;

extern "C" void nsLevelUpMenu_ShowMenu(uint8_t flag)
{
    if (flag == 0) {
        void* rbx = DAT_1458d0898;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x1e0) > 0) {
            return;
        }
        void* rax = DAT_1458e2a30;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x40) != 0) {
            return;
        }
        void* r = InterfaceStrings_QWorkshopMenu();
        if (UI_GetMenuOpen(rbx, r)) {
            return;
        }
    }
    void* rbx2 = DAT_1458d0ac8;
    void* r2 = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(rbx2, r2, 1);
    void* r3 = InterfaceStrings_QLevelUpMenu();
    BSUIMessageData_SendUIBoolMessage(r3, 1, flag);
    if (nsLevelUpMenu_ShouldPlayLevelUpSound != 0) {
        UIUtils_PlayMenuSound("MUSSpecialSuccess");
        nsLevelUpMenu_ShouldPlayLevelUpSound = 0;
    }
    DAT_145a67388 = 0;
}
}   // namespace f4m_140b3a610

// @f4 0x140b3a6b0
// nsLevelUpMenu::OnLevelUpMessageDisplayed   levelupmenu.cpp:138
namespace f4m_140b3a6c0 {
class BSFixedString;
class IPromptMenuRequest;

namespace InterfaceStrings
{
    const BSFixedString& QWorkshopMenu() throw();
    const BSFixedString& QExamineMenu() throw();
    const BSFixedString& QDialogueMenu() throw();
    const BSFixedString& QPowerArmorModMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();

    char pad00[0x1e0];
    uint32_t modalCount;        // 0x1e0
};

class BSInputEnableManager
{
public:
    bool UserEventEnabled(uint32_t flag) const throw();
};

class IPromptMenuRequest
{
public:
    virtual void Slot0();
};

namespace nsLevelUpMenu
{
    class LevelUpPromptRequest : public IPromptMenuRequest
    {
    public:
        LevelUpPromptRequest() throw();
        char data[0x28];
    };
}

namespace nsPromptMenu
{
    void ShowMenu(IPromptMenuRequest* request) throw();
}

void* AllocateDefaultAlignedBytes(size_t size) throw();

extern UI* DAT_1458d0898;
extern BSInputEnableManager* DAT_1458d0780;
extern uint32_t DAT_14372fd28;
extern bool DAT_145a67388;
extern float nsLevelUpMenu_LevelUpReminderTimer;
extern float DAT_145a67384;
extern const float DAT_142c4b194;

void nsLevelUpMenu_OnLevelUpMessageDisplayed()
{
    UI* ui = DAT_1458d0898;
    if (ui->modalCount > 0)
        return;
    if (ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        return;
    ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QExamineMenu()))
        return;
    ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QDialogueMenu()))
        return;
    ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QPowerArmorModMenu()))
        return;
    if (!DAT_1458d0780->UserEventEnabled(0x100))
        return;
    void* memory = AllocateDefaultAlignedBytes(0x30);
    nsLevelUpMenu::LevelUpPromptRequest* request = memory ? new (memory) nsLevelUpMenu::LevelUpPromptRequest() : 0;
    nsPromptMenu::ShowMenu(request);
    DAT_145a67388 = true;
    float value = (float)DAT_14372fd28 * DAT_142c4b194;
    nsLevelUpMenu_LevelUpReminderTimer = value;
    DAT_145a67384 = value;
}
}   // namespace f4m_140b3a6c0

// @f4 0x140b3a7c0
// <lambda_a330234b94ea0aafe9724c277bdf8952>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b3a7d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a330234b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a7d0

// @f4 0x140b3a840
// <lambda_161bd32392eb9f471f2235522af40b78>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b3a850 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_161bd323_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a850

// @f4 0x140b3a8c0
// <lambda_fc6a6f847f88ef192c22c8b22304fb30>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b3a8d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_fc6a6f84_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a8d0

// @f4 0x140b3a940
// <lambda_285d0edcdb086ef6f5424d1e56cbd863>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b3a950 {
// Visitor: passes each non-null object with the stored value to the manager's list at +200; returns false.

struct ObjectList
{
	void BSResource_Streamer_RescheduleEntry_4(void* a_object, uint32_t a_value);
};

struct ListManager
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	ObjectList list;  // 200
};

extern ListManager* DAT_1458d0800;

struct ValueVisitor
{
	bool lambda_285d0edc_op_call(void** a_object);

	uint32_t value;  // 00
};

bool ValueVisitor::lambda_285d0edc_op_call(void** a_object)
{
	void* object = *a_object;
	if (object)
		DAT_1458d0800->list.BSResource_Streamer_RescheduleEntry_4(object, value);
	return false;
}
}   // namespace f4m_140b3a950

// @f4 0x140b3a9c0
// <lambda_efbc73cfa69511d7f588cb83509449ec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b3a9d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_efbc73cf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a9d0

// @f4 0x140b3aa50
// <lambda_dbae1818046c0d776b4b25a9598c2422>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b3aa60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dbae1818_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b3aa60

// @f4 0x140b3aaa0
// <lambda_dbae1818046c0d776b4b25a9598c2422>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b3aab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dbae1818(ManagedObject* const& object)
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
}   // namespace f4m_140b3aab0

// @f4 0x140b3ab20
// <lambda_52eb583a0792def880206b9b3c998901>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b3ab30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_52eb583a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b3ab30

// @f4 0x140b3ab40
// <lambda_52eb583a0792def880206b9b3c998901>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b3ab50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_52eb583a(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b3ab50

// @f4 0x140b3ab70
// <lambda_f0d8dbacd28973b4db9cef0069ec9552>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b3ab80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f0d8dbac_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b3ab80

// @f4 0x140b3abc0
// <lambda_f0d8dbacd28973b4db9cef0069ec9552>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b3abd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f0d8dbac(ManagedObject* const& object)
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
}   // namespace f4m_140b3abd0

// @f4 0x140b3ac20
// <lambda_70654efe72c26bfca3186658d16df9b9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b3ac30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_70654efe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b3ac30

// @f4 0x140b3ac40
// <lambda_70654efe72c26bfca3186658d16df9b9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b3ac50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_70654efe(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b3ac50

// @f4 0x140b3ac70
// <lambda_318ec58a50f676163ea2f17e35f17c2c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b3ac80 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_318ec58a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b3ac80

// @f4 0x140b3ac90
// <lambda_318ec58a50f676163ea2f17e35f17c2c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b3aca0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_318ec58a(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b3aca0

// @f4 0x140b3ad00
// FindFirstGreaterEqualSorted<BGSPerk const *,ArrayQuickSortFunctor<BGSPerk const *>,BSTArrayHeapAllocator,BGSPerk const *>   bstarrayalg.inl:262
namespace f4m_140b3ad10 {
// src: modding community (Buffout 4 PDB)
class BGSPerk;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
template <>
class BSTArray<BGSPerk*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BGSPerk*, ArrayQuickSortFunctor<BGSPerk*>, BSTArrayHeapAllocator, BGSPerk*>(BSTArray<BGSPerk*, BSTArrayHeapAllocator>& array, BGSPerk*& key, ArrayQuickSortFunctor<BGSPerk*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BGSPerk*& item = static_cast<BGSPerk**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140b3ad10

// @f4 0x140b3ad80
// FindFirstGreaterEqualSorted<BGSPerk const *,ArrayQuickSortFunctor<BGSPerk const *>,BSTArrayHeapAllocator,BGSPerk const *>   bstarrayalg.inl:210
namespace f4m_140b3ad90 {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140b3ad90
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BGSPerk;
typedef const BGSPerk* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);



}   // namespace f4m_140b3ad90

// @f4 0x140b3ae20
// TESDataHandler::ForEachFormOfType<PerkAccumulatorFunc>   tesdatahandler.h:384
namespace f4m_140b3ae30 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int PerkAccumulatorFunc_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && PerkAccumulatorFunc_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b3ae30

// @f4 0x140b3ae90
// SortedFind<BGSPerk const *,ArrayQuickSortFunctor<BGSPerk const *>,BSTArrayHeapAllocator,BGSPerk const *>   bstarrayalg.inl:372
namespace f4m_140b3aea0 {
// src: PC_PDB_2019 0x140b3aea0
// SortedFind<BGSPerk const*,ArrayQuickSortFunctor<BGSPerk const*>,BSTArrayHeapAllocator,BGSPerk const*>
// (Game/Interface/Menus/LevelUpMenu.cpp)

class BGSPerk;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Functor, class Allocator, class V>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const BGSPerk*, ArrayQuickSortFunctor<const BGSPerk*>, BSTArrayHeapAllocator, const BGSPerk*>(const BSTArray<const BGSPerk*, BSTArrayHeapAllocator>&, const BGSPerk* const&, const ArrayQuickSortFunctor<const BGSPerk*>&);
}   // namespace f4m_140b3aea0

// @f4 0x140b3af30
// SortedFind<BGSPerk const *,BSTArrayHeapAllocator>   bstarrayalg.inl:381
namespace f4m_140b3af40 {
// src: PC_PDB_2019 0x140b01e70
// SortedFind<BGSPerk const*,ArrayQuickSortFunctor<BGSPerk const*>,BSTArrayHeapAllocator,BGSPerk const*>
// (Game/Interface/Menus/BarterMenu.cpp)

class BGSPerk;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    ArrayQuickSortFunctor<T> functor;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, functor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const BGSPerk*, BSTArrayHeapAllocator>(const BSTArray<const BGSPerk*, BSTArrayHeapAllocator>&, const BGSPerk* const&);
}   // namespace f4m_140b3af40

// @f4 0x140b3afd0
// SortedInsert<BGSPerk const *,ArrayQuickSortFunctor<BGSPerk const *>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140b3afe0 {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_f(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140b3afe0

// @f4 0x140b3b010
// SortedInsert<BGSPerk const *,BSTArrayHeapAllocator>   bstarrayalg.inl:346
namespace f4m_140b3b020 {
class BGSPerk;
typedef const BGSPerk* PerkPointer;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140b3b020
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<PerkPointer, BSTArrayHeapAllocator>&, const PerkPointer&);
}   // namespace f4m_140b3b020

// @f4 0x140b3b0b0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [26]>   bsgfxobject.h:91
namespace f4m_140b3b0c0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b3b0c0

// @f4 0x140b3b170
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [31]>   bsgfxobject.h:91
namespace f4m_140b3b180 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_2(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b3b180

// @f4 0x140b3b230
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [43]>   bsgfxobject.h:91
namespace f4m_140b3b240 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_3(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b3b240

// @f4 0x140b3b2f0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [14]>   bsgfxobject.h:91
namespace f4m_140b3b300 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_4(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b3b300

// @f4 0x140b3b3b0
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::BSTArray<BGSPerk const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b3b3c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b3b3c0

// @f4 0x140b3b3e0
// TMenuFactory<LevelUpMenu,&g_pLevelUpMenuNameA>::TMenuFactory<LevelUpMenu,&g_pLevelUpMenuNameA>   tmenufactory.h:39
namespace f4m_140b3b3f0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LevelUpMenu creator with the UI, creating the UI on first use.  src: STRING "LevelUpMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "LevelUpMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b3b3f0

// @f4 0x140b3b440
// nsLevelUpMenu::LevelUpPromptRequest::LevelUpPromptRequest   levelupmenu.cpp:119
namespace f4m_140b3b450 {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

struct FUN_140b3b450_Layer {
    uint32_t id;
};

struct FUN_140b3b450_Object {
    void** vtable;
    uint8_t base[8];
    BSFixedString menuName;
    uint8_t value[12];
    uint8_t flag;
    uint8_t pad[3];
    FUN_140b3b450_Layer* layer;
};

void IPromptMenuRequest_ctor(FUN_140b3b450_Object* object);
void BSFixedString_op_assign(BSFixedString* destination, BSFixedString* source);
void BSFixedStringCS_op_shift_left(void* destination, void* source);
void BSInputEnableManager_AllocateNewLayer(void* manager, FUN_140b3b450_Layer** layer, const char* name);
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t layer, int first, int second, int third);
int atexit_f(void (*handler)()) throw();
void QPipboy_2_destroy_PipboyStr();

extern void* DAT_142d1dcd0[];
extern BSFixedString DAT_145a67390;
extern uint32_t DAT_145a67398;
extern void* DAT_143731360;
extern void* DAT_1458d0780;

// Constructor of the level-up prompt request: sets the menu name and input layer used while the prompt is shown.
FUN_140b3b450_Object* nsLevelUpMenu_LevelUpPromptRequest_ctor(FUN_140b3b450_Object* object)
{
    IPromptMenuRequest_ctor(object);
    object->vtable = DAT_142d1dcd0;
    object->layer = 0;
    if (!(DAT_145a67398 & 1)) {
        DAT_145a67398 |= 1;
        new (&DAT_145a67390) BSFixedString("Pipboy");
        atexit_f(QPipboy_2_destroy_PipboyStr);
    }
    BSFixedString_op_assign(&object->menuName, &DAT_145a67390);
    BSFixedStringCS_op_shift_left(object->value, DAT_143731360);
    object->flag = 1;
    BSInputEnableManager_AllocateNewLayer(DAT_1458d0780, &object->layer, "LevelUp Prompt Input Layer");
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, object->layer->id, 0x40, 0, 2);
    return object;
}
}   // namespace f4m_140b3b450

// @f4 0x140b3b500
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::~BSTArray<BGSPerk const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b3b510 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b3b510

// @f4 0x140b3b550
// nsLevelUpMenu::LevelUpPromptRequest::~LevelUpPromptRequest
namespace f4m_140b3b560 {
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSInputEnableLayer;

// BSInputEnableLayer::DecRef  // src: PDB 1.10.155
extern int BSInputEnableLayer_DecRef(BSInputEnableLayer* layer);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool release);
// IPromptMenuRequest::~IPromptMenuRequest  // src: PDB 1.10.155
extern void IPromptMenuRequest_dtor(void* self);

// Smart pointer member layout used by LevelUpPromptRequest::spInputLayer.  // src: PDB 1.10.155
struct InputLayerRef {
    BSInputEnableLayer* pPtr;
};

// nsLevelUpMenu::LevelUpPromptRequest  // src: PDB 1.10.155
struct LevelUpPromptRequest {
    char pad0[0x28];
    InputLayerRef spInputLayer;
};

// nsLevelUpMenu::LevelUpPromptRequest::~LevelUpPromptRequest  // src: PDB 1.10.155
void nsLevelUpMenu_LevelUpPromptRequest_dtor(LevelUpPromptRequest* self)
{
    BSInputEnableLayer* layer = self->spInputLayer.pPtr;
    if (layer != nullptr && BSInputEnableLayer_DecRef(layer) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, layer, false);
    }
    IPromptMenuRequest_dtor(self);
}
}   // namespace f4m_140b3b560

// @f4 0x140b3b5c0
// PerkAccumulatorFunc::~PerkAccumulatorFunc
namespace f4m_140b3b5d0 {
// The heap allocator and the element count are grouped in one subobject; the
// enclosing object carries an unrelated pointer ahead of them.
struct ArrayState {
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

struct ArrayOwner {
    void* ownerData;
    ArrayState state;
};

extern "C" void BSTArrayBase_dtor(void* obj);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: reasoned name; releases the allocator's buffer and resets the count.
void releaseArrayBuffer(ArrayOwner* self)
{
    ArrayState* state = &self->state;
    if (state->allocator.data != nullptr) {
        state->allocator.Deallocate();
        state->count = 0;
    }
    BSTArrayBase_dtor(&state->count);
    BSTArrayHeapAllocator_dtor(&state->allocator);
}
}   // namespace f4m_140b3b5d0

// @f4 0x140b3b650
// BSTEventSink<PerkAdded::Event>::`scalar deleting destructor'
namespace f4m_140b3b660 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PerkAdded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PerkAdded@@@@)
template <>
class BSTEventSink<PerkAdded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkAdded::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkAdded::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PerkAdded::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b3b660

// @f4 0x140b3b6a0
// LevelUpMenu::`scalar deleting destructor'
namespace f4m_140b3b6b0 {
extern "C" void LevelUpMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LevelUpMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::LevelUpMenu_scalar_deleting_destructor(unsigned int flag)
{
    LevelUpMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b3b6b0

// @f4 0x140b3b6e0
// nsLevelUpMenu::LevelUpPromptRequest::`scalar deleting destructor'
namespace f4m_140b3b6f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* IPromptMenuRequest_dtor(Object*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* nsLevelUpMenu_LevelUpPromptRequest_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m28;
    if (apArg1->m28 != 0)
    {
        void* value = apArg1->m28;
        int result = BSInputEnableLayer_DecRef(apArg1->m28, apArg2);
        if (result == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    IPromptMenuRequest_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b3b6f0

// @f4 0x140b3b7a0
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b3b7b0 {
struct BGSPerk;

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array (its items need no destructor); frees the block too when
// freeMemory is set.
void BSTArray_Clear(BGSPerkPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140b3b7b0

// @f4 0x140b3b870
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140b3b880 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140b3b880

// @f4 0x140b3b8e0
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140b3b8f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140b3b8f0

// @f4 0x140b3b960
// UserEvents::QPipboy   usereventdefines.h:152
namespace f4m_140b3b970 {
extern int DAT_145a67398;
extern unsigned char DAT_145a67390[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPipboy_2_destroy_PipboyStr();

void* UserEvents_QPipboy()
{
    if ((DAT_145a67398 & 1) == 0)
    {
        DAT_145a67398 = DAT_145a67398 | 1;
        BSFixedString_ctor(DAT_145a67390, "Pipboy");
        atexit_f(QPipboy_2_destroy_PipboyStr);
    }
    return DAT_145a67390;
}
}   // namespace f4m_140b3b970

// @f4 0x140b3b9d0
// UserEvents::QZoomIn   usereventdefines.h:216
namespace f4m_140b3b9e0 {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int atexit_f(void (*handler)()) throw();
void QZoomIn_2_destroy_ZoomInStr();

extern BSFixedString DAT_145a673a0;
extern uint32_t DAT_145a673a8;

// Returns the shared "ZoomIn" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* UserEvents_QZoomIn()
{
    if (!(DAT_145a673a8 & 1)) {
        DAT_145a673a8 |= 1;
        new (&DAT_145a673a0) BSFixedString("ZoomIn");
        atexit_f(QZoomIn_2_destroy_ZoomInStr);
    }
    return &DAT_145a673a0;
}
}   // namespace f4m_140b3b9e0

// @f4 0x140b3ba30
// UserEvents::QZoomOut   usereventdefines.h:217
namespace f4m_140b3ba40 {
extern int DAT_145a673b8;
extern unsigned char DAT_145a673b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QZoomOut_2_destroy_ZoomOutStr();

void* UserEvents_QZoomOut()
{
    if ((DAT_145a673b8 & 1) == 0)
    {
        DAT_145a673b8 = DAT_145a673b8 | 1;
        BSFixedString_ctor(DAT_145a673b0, "ZoomOut");
        atexit_f(QZoomOut_2_destroy_ZoomOutStr);
    }
    return DAT_145a673b0;
}
}   // namespace f4m_140b3ba40

// @f4 0x140b3ba90
// nsLevelUpMenu::LevelUpPromptRequest::onPromptPressed   levelupmenu.cpp:130
namespace f4m_140b3baa0 {
extern void nsLevelUpMenu_ShowMenu(unsigned int value);
void nsLevelUpMenu_LevelUpPromptRequest_onPromptPressed()
{
    nsLevelUpMenu_ShowMenu(0);
}
}   // namespace f4m_140b3baa0

// @f4 0x142a84820
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a84830 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a84830

// @f4 0x142a84840
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a84850 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a84850

// @f4 0x142a84860
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a84870 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a84870

// @f4 0x142a848d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a848e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a848e0

// @f4 0x142a848f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a84900 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a84900

// @f4 0x142a84a60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a84a70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a84a70

// @f4 0x142a84a80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a84a90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a84a90

// @f4 0x142a84aa0
// `dynamic initializer for 'g_LevelUpMenuFactory''   levelupmenu.cpp:48
namespace f4m_142a84ab0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_LevelUpMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "LevelUpMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a84ab0

// @f4 0x142a84ae0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a84af0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67374;
extern float DAT_145a67378;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67374 = fBS2HkScaleSC_f;
    DAT_145a67378 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a84af0

// @f4 0x142a84b10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a84b20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67364;
extern float DAT_145a67368;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67364 = fHk2BSScaleSC;
    DAT_145a67368 = fHk2BSScaleSC;
}
}   // namespace f4m_142a84b20

// @f4 0x142bcc720
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcc730 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcc730

// @f4 0x142bcc7d0
// `UserEvents::QPipboy'::`2'::`dynamic atexit destructor for 'PipboyStr''
namespace f4m_142bcc7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67390;
void BSFixedString_dtor(void *object);

void QPipboy_2_destroy_PipboyStr() { BSFixedString_dtor(&DAT_145a67390); }
}   // namespace f4m_142bcc7e0

// @f4 0x142bcc7e0
// `UserEvents::QZoomIn'::`2'::`dynamic atexit destructor for 'ZoomInStr''
namespace f4m_142bcc7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673a0;
void BSFixedString_dtor(void *object);

void QZoomIn_2_destroy_ZoomInStr() { BSFixedString_dtor(&DAT_145a673a0); }
}   // namespace f4m_142bcc7f0

// @f4 0x142bcc7f0
// `UserEvents::QZoomOut'::`2'::`dynamic atexit destructor for 'ZoomOutStr''
namespace f4m_142bcc800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673b0;
void BSFixedString_dtor(void *object);

void QZoomOut_2_destroy_ZoomOutStr() { BSFixedString_dtor(&DAT_145a673b0); }
}   // namespace f4m_142bcc800

// @f4 0x142bcc840
// `LevelUpMenu::InitTextures'::`11'::`dynamic atexit destructor for 'bottomTextureID''
namespace f4m_142bcc850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bottomTextureID_f;
void BSFixedString_dtor(void *object);

void InitTextures_11_destroy_bottomTextureID() { BSFixedString_dtor(&bottomTextureID_f); }
}   // namespace f4m_142bcc850

// @f4 0x142bcc910
// `LevelUpMenu::InitTextures'::`17'::`dynamic atexit destructor for 'overlayBottomTextureID''
namespace f4m_142bcc920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char overlayBottomTextureID_f;
void BSFixedString_dtor(void *object);

void InitTextures_17_destroy_overlayBottomTextureID() { BSFixedString_dtor(&overlayBottomTextureID_f); }
}   // namespace f4m_142bcc920

// @f4 0x142bcc920
// `LevelUpMenu::InitTextures'::`14'::`dynamic atexit destructor for 'overlayTopTextureID''
namespace f4m_142bcc930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char overlayTopTextureID_f;
void BSFixedString_dtor(void *object);

void InitTextures_14_destroy_overlayTopTextureID() { BSFixedString_dtor(&overlayTopTextureID_f); }
}   // namespace f4m_142bcc930

// @f4 0x142bcc930
// `LevelUpMenu::HandleEvent'::`2'::`dynamic atexit destructor for 'strCurrZoomDirection''
namespace f4m_142bcc940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCurrZoomDirection_f;
void BSFixedString_dtor(void *object);

void HandleEvent_2_destroy_strCurrZoomDirection() { BSFixedString_dtor(&strCurrZoomDirection_f); }
}   // namespace f4m_142bcc940

// @f4 0x142bcc940
// `LevelUpMenu::InitTextures'::`8'::`dynamic atexit destructor for 'topTextureID''
namespace f4m_142bcc950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char topTextureID_f;
void BSFixedString_dtor(void *object);

void InitTextures_8_destroy_topTextureID() { BSFixedString_dtor(&topTextureID_f); }
}   // namespace f4m_142bcc950
