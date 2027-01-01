#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <math.h>
#include <intrin.h>

// @f4 0x140bd3c80
// VATSMenu::HandleMenuButton   vatsmenu.cpp:3834
namespace f4m_140bd3c90 {
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_HIDE = 4 };

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

extern UI* DAT_1458d0898;

namespace InterfaceStrings
{
const BSFixedString& QVATSMenu();
}

class BSUIMessageData
{
public:
    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiValue);
};

namespace VANS
{
void SetShowEffect(bool abShow);
}

namespace VATSMenuPrivate
{
bool CanShowMenu();
}

class IDEvent
{
public:
    char pad00[0x38];
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;           // 0x38
    float fHeldDownSecs;    // 0x3c
};

extern float DAT_14372e138;

class VATSMenu
{
public:
    static void HandleMenuButton(const ButtonEvent& arButtonEvent);

protected:
    static void OpenMenu();
};

// src: PC_PDB_2019 0x140bd3c90
void VATSMenu::HandleMenuButton(const ButtonEvent& arButtonEvent)
{
    UI* ui = DAT_1458d0898;
    if (!ui->GetMenuOpen(InterfaceStrings::QVATSMenu()) && VATSMenuPrivate::CanShowMenu())
    {
        if (arButtonEvent.fValue != 0.0f && arButtonEvent.fHeldDownSecs >= DAT_14372e138)
        {
            BSUIMessageData::SendUIMessage(InterfaceStrings::QVATSMenu(), (UI_MESSAGE_TYPE)1, 4);
            VANS::SetShowEffect(true);
        }
        else if (arButtonEvent.fValue == 0.0f && arButtonEvent.fHeldDownSecs >= 0.0f)
        {
            OpenMenu();
        }
    }
}
}   // namespace f4m_140bd3c90

// @f4 0x140bd3d40
// VATSMenu::HandleEvent   vatsmenu.cpp:3855
namespace f4m_140bd3d50 {
// BSFixedString constructor from a C string.
void BSFixedString_ctor(BSFixedString* str, const char* text);
// Releases the static "ZoomIn" string at exit.
void QZoomIn_2_destroy_ZoomInStr();
int atexit_f(void (*func)());

extern uint32_t DAT_145a673a8;
extern BSFixedString DAT_145a673a0;

struct MenuStateQuery;
bool BSInputDeviceManager_QUsingGamepad(MenuStateQuery* query);
extern MenuStateQuery* DAT_145a5f668;

struct CursorState;
void MenuCursor_CenterCursor(CursorState* cursor);
extern CursorState* DAT_145a67210;

struct InputQueue;
void UI_RefreshCursor(InputQueue* queue);
extern InputQueue* DAT_1458d0898;

struct InputEvent {
    virtual ~InputEvent();
    virtual void Unk01();
    virtual const BSFixedString* GetControlID();

    void* unk08;
    void* unk10;
    void* unk18;
    int unk20;
    int deviceType;
    void* unk28;
    void* unk30;
    float x;
    float y;
};

struct ViewNotifier {
    virtual ~ViewNotifier();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
};

struct ViewOwner {
    void VATSMenuPrivate_VatsMenuObj_SetMenuState(int mode);

    // Deep fields of an otherwise unknown object.
    ViewNotifier* Notifier() { return reinterpret_cast<ViewNotifier*>(reinterpret_cast<char*>(this) + 0xb0); }
    int PendingState() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x230); }
    int Mode() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1238); }
};

struct ZoomHandler {
    void VATSMenu_HandleEvent(InputEvent* event);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t flags;
    uint32_t unk4c;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    ViewOwner* owner;
};

// Handles the "ZoomIn" control: clears or sets the zoom flags from the event values.
void ZoomHandler::VATSMenu_HandleEvent(InputEvent* event)
{
    owner->Notifier()->Unk08();
    if (event->deviceType == 2)
        return;
    if (!(DAT_145a673a8 & 1)) {
        DAT_145a673a8 |= 1;
        BSFixedString_ctor(&DAT_145a673a0, "ZoomIn");
        atexit_f(QZoomIn_2_destroy_ZoomInStr);
    }
    if (event->GetControlID()->pData != DAT_145a673a0.pData)
        return;
    if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668))
        return;
    if (owner->Mode() != 4)
        return;
    if (event->x != 0.0f && event->y == 0.0f) {
        flags &= ~0x10404u;
    } else if (event->x == 0.0f && event->y >= 0.0f) {
        flags |= 0x10404;
        MenuCursor_CenterCursor(DAT_145a67210);
        if (owner->PendingState() != 0)
            owner->VATSMenuPrivate_VatsMenuObj_SetMenuState(3);
    }
    UI_RefreshCursor(DAT_1458d0898);
}
}   // namespace f4m_140bd3d50

// @f4 0x140bd4420
// VANS::SetShowEffect   vatsmenu.cpp:213
namespace f4m_140bd4430 {
class ActorValueInfo;

struct Block64 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7;
};

class ActorValue {
public:
    Block64 b000, b040, b080, b0C0, b100, b140, b180, b1C0, b200;
    uint64_t unk240, unk248, unk250, unk258, unk260;
    ActorValueInfo* pVANS;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class MagicItem;
class Actor;

class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void VFunc08();
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abNoHitEffectArt, Actor* apTarget, float afEffectiveness, bool abHostileEffectivenessOnly, float afMagnitudeOverride, Actor* apCause);

    void InterruptCast(bool abRefund);
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class MagicTarget {
public:
    bool IsSpellTarget(MagicItem* apSpell);
};

class ActorBase {
public:
    virtual ~ActorBase();
    virtual void VF001(); virtual void VF002(); virtual void VF003(); virtual void VF004();
    virtual void VF005(); virtual void VF006(); virtual void VF007(); virtual void VF008();
    virtual void VF009(); virtual void VF010(); virtual void VF011(); virtual void VF012();
    virtual void VF013(); virtual void VF014(); virtual void VF015(); virtual void VF016();
    virtual void VF017(); virtual void VF018(); virtual void VF019(); virtual void VF020();
    virtual void VF021(); virtual void VF022(); virtual void VF023(); virtual void VF024();
    virtual void VF025(); virtual void VF026(); virtual void VF027(); virtual void VF028();
    virtual void VF029(); virtual void VF030(); virtual void VF031(); virtual void VF032();
    virtual void VF033(); virtual void VF034(); virtual void VF035(); virtual void VF036();
    virtual void VF037(); virtual void VF038(); virtual void VF039(); virtual void VF040();
    virtual void VF041(); virtual void VF042(); virtual void VF043(); virtual void VF044();
    virtual void VF045(); virtual void VF046(); virtual void VF047(); virtual void VF048();
    virtual void VF049(); virtual void VF050(); virtual void VF051(); virtual void VF052();
    virtual void VF053(); virtual void VF054(); virtual void VF055(); virtual void VF056();
    virtual void VF057(); virtual void VF058(); virtual void VF059(); virtual void VF060();
    virtual void VF061(); virtual void VF062(); virtual void VF063(); virtual void VF064();
    virtual void VF065(); virtual void VF066(); virtual void VF067(); virtual void VF068();
    virtual void VF069(); virtual void VF070(); virtual void VF071(); virtual void VF072();
    virtual void VF073(); virtual void VF074(); virtual void VF075(); virtual void VF076();
    virtual void VF077(); virtual void VF078(); virtual void VF079(); virtual void VF080();
    virtual void VF081(); virtual void VF082(); virtual void VF083(); virtual void VF084();
    virtual void VF085(); virtual void VF086(); virtual void VF087(); virtual void VF088();
    virtual void VF089(); virtual void VF090(); virtual void VF091(); virtual void VF092();
    virtual void VF093(); virtual void VF094(); virtual void VF095(); virtual void VF096();
    virtual void VF097(); virtual void VF098(); virtual void VF099(); virtual void VF100();
    virtual void VF101(); virtual void VF102(); virtual void VF103(); virtual void VF104();
    virtual void VF105(); virtual void VF106(); virtual void VF107(); virtual void VF108();
    virtual void VF109(); virtual void VF110(); virtual void VF111(); virtual void VF112();
    virtual void VF113(); virtual void VF114(); virtual void VF115(); virtual void VF116();
    virtual void VF117(); virtual void VF118(); virtual void VF119(); virtual void VF120();
    virtual void VF121(); virtual void VF122(); virtual void VF123();
    virtual MagicCaster* GetMagicCaster(int aeSource);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class Actor : public ActorBase, public ActorValueOwner {
public:
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8;
    uint64_t unkE0, unkE8, unkF0, unkF8, unk100, unk108;
    MagicTarget kMagicTarget;
};

extern MagicItem* DAT_1459dc370;
extern Actor* pPlayer_f;

namespace VANS {

// src: PC_PDB_2019 0x140bd4430
void SetShowEffect(bool abShow) {
    MagicItem* pSpell = DAT_1459dc370;
    MagicCaster* pCaster = pPlayer_f->GetMagicCaster(2);
    if (pSpell && pCaster) {
        Actor* pPlayer = pPlayer_f;
        const ActorValueInfo& rAV = *BSTSingletonImplicit<ActorValue>::QInstance().pVANS;
        if (pPlayer->GetActorValue(rAV) != 0.0f) {
            if (!pPlayer_f->kMagicTarget.IsSpellTarget(pSpell) && abShow) {
                pCaster->CastSpellImmediate(pSpell, false, pPlayer_f, 1.0f, false, 0.0f, 0);
            } else if (!abShow) {
                pCaster->InterruptCast(false);
            }
        }
    }
}

} // namespace VANS
}   // namespace f4m_140bd4430

// @f4 0x140bd9c30
// VATSMenuPrivate::VatsMenuObj::HandleEvent   vatsmenu.cpp:3362
namespace f4m_140bd9c40 {
class BSFixedString {
public:
  const char *pString;
  BSFixedString(const char *) throw();
  bool operator==(const BSFixedString &arRHS) const throw() { return pString == arRHS.pString; }
};

namespace UserEvents {
const BSFixedString &QClick() throw();
const BSFixedString &QNextTarget() throw();
const BSFixedString &QPrevTarget() throw();
const BSFixedString &QZoomIn() throw();
const BSFixedString &QNextPart() throw();
const BSFixedString &QPrevPart() throw();
const BSFixedString &QPick() throw();
const BSFixedString &QAccept() throw();
const BSFixedString &QActivate() throw();
const BSFixedString &QApplyCritical() throw();
} // namespace UserEvents

extern unsigned DAT_145a66d78;
extern BSFixedString DAT_145a66d70;
extern void QCancel_2_destroy_CancelStr() throw();
static inline const BSFixedString &QCancel() throw() {
  if (!(DAT_145a66d78 & 1)) {
    DAT_145a66d78 |= 1;
    new (&DAT_145a66d70) BSFixedString("Cancel");
    atexit(QCancel_2_destroy_CancelStr);
  }
  return DAT_145a66d70;
}

class InputEvent {
public:
  virtual ~InputEvent() throw();
  virtual bool HasIDCode() const throw();
  virtual const BSFixedString &QUserEvent() const throw();
  int eDeviceType;
  int pad0c;
  int eEventType;
  int pad14;
  InputEvent *pNext;
  char pad20[8];
};

class ButtonEvent : public InputEvent {
public:
  BSFixedString strUserEvent;
  int iIDCode;
  int pad34;
  float fValue;
  float fHeldDownSecs;
  bool IsDown() const throw() { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
  bool IsUp() const throw() { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }
};

class VATS {
public:
  void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback, bool abForceQuitNow) throw();
};
extern VATS *DAT_1458e2a30;

struct CursorState {
  char pad[0x28];
  int iCursorPosY;
};
extern CursorState *DAT_145a67210;
extern unsigned int DAT_146541f6c;

struct MenuStateInfo {
  int eKind;
  char pad[20];
};
extern MenuStateInfo MenuStates[];

class MenuBase {
public:
  virtual void v0() throw();
  char pad[0xa8];
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser() throw();
  virtual bool ShouldHandleEvent(const InputEvent *apEvent) throw();
  virtual void HandleEvent(const ButtonEvent *apEvent) throw();
  char pad8[0x8];
};

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {};
namespace VATSMenuPrivate {
enum MenuStateIndex { STATE_3 = 3, STATE_4 = 4, STATE_5 = 5 };
class VatsMenuObj : public MenuBase, public BSInputEventUser {
public:
  char pad0c0[0x220 - 0xc0];
  PointerArray TargetsA;
  char pad238[0x1230 - 0x238];
  unsigned int uiHeadingTargetIndex;
  unsigned int uiSelectedPartIndex;
  int eStateIndex;
  char pad123c[0x15cd - 0x123c];
  bool bCancelHeld;

  virtual void HandleEvent(const ButtonEvent *apEvent) throw();
  void CancelTargetSelect() throw();
  void QueueAction() throw();
  void SetMenuState(MenuStateIndex aeState) throw();
  void ExecuteCritical() throw();
  void StartPlayback() throw();
  void CycleBodyPart(bool aDirection) throw();
  void CycleTarget(bool abDirection) throw();

private:
  bool MousePickTarget() throw();
};

// src: PC_PDB_2019 0x140bd9c40
void VatsMenuObj::HandleEvent(const ButtonEvent *apEvent) throw() {
  if (MenuStates[eStateIndex].eKind == 1)
    return;
  if (!(apEvent->IsDown() || apEvent->IsUp()))
    return;
  const BSFixedString &userEvent = apEvent->QUserEvent();
  bool bDown = apEvent->IsDown();
  if (userEvent == QCancel()) {
    if (bCancelHeld) {
      if (eStateIndex == 5)
        DAT_1458e2a30->QuitVATSPlayback(true, false, false);
      else if ((unsigned)(eStateIndex - 3) <= 1)
        CancelTargetSelect();
    }
    bCancelHeld = bDown;
  } else if (apEvent->IsUp() && userEvent == UserEvents::QClick() && (unsigned)(eStateIndex - 3) <= 1) {
    if (!MousePickTarget()) {
      float fRatio = (float)DAT_145a67210->iCursorPosY / (float)DAT_146541f6c;
      if (fRatio < 0.9f)
        QueueAction();
    }
  } else if (bDown) {
    if (userEvent == UserEvents::QNextTarget() || userEvent == UserEvents::QPrevTarget()) {
      if (uiHeadingTargetIndex != (unsigned)-1)
        CycleTarget(userEvent == UserEvents::QNextTarget());
    } else if (userEvent == UserEvents::QZoomIn()) {
      if (TargetsA.size != 0 && (unsigned)(eStateIndex - 3) <= 1)
        SetMenuState((MenuStateIndex)((eStateIndex == 3) + 3));
    } else if (userEvent == UserEvents::QNextPart() || userEvent == UserEvents::QPrevPart()) {
      CycleBodyPart(userEvent == UserEvents::QNextPart());
    } else if (userEvent == UserEvents::QPick()) {
      if ((unsigned)(eStateIndex - 3) <= 1) {
        QueueAction();
        SetMenuState(STATE_3);
      }
    } else if (userEvent == UserEvents::QAccept() || apEvent->strUserEvent == UserEvents::QActivate()) {
      StartPlayback();
    } else if (userEvent == UserEvents::QApplyCritical()) {
      ExecuteCritical();
    }
  }
}
} // namespace VATSMenuPrivate
}   // namespace f4m_140bd9c40

// @f4 0x140bd9f80
// VATSMenuPrivate::VatsMenuObj::HandleEvent   vatsmenu.cpp:3348
namespace f4m_140bd9f90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x1c];
    int m24; // +0x24
    uint8_t pad28[0x10];
    float m38; // +0x38
    float m3c; // +0x3c
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1470];
    unsigned char m1470; // +0x1470
    uint8_t pad1471[0xf];
    unsigned char m1480; // +0x1480
    uint8_t pad1481[0x7];
    float m1488; // +0x1488
    uint8_t pad148c[0x90];
    unsigned char m151c; // +0x151c
};

extern float DAT_143782e08;
extern int DAT_145a591e8;
extern int DAT_145a68ff8;
extern void* DAT_145a591e0;
extern void* DAT_145a68ff0;
void* VATSMenuPrivate_ThumbstickInputHandler_Process(void*, float, float);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QLook_2_destroy_LookStr();
void QChangePart_2_destroy_ChangePartStr();

void VATSMenuPrivate_VatsMenuObj_HandleEvent(Object3* apArg1, Object* apArg2)
{
    if ((DAT_145a68ff8 & 1) == 0)
    {
        DAT_145a68ff8 = DAT_145a68ff8 | 1;
        BSFixedString_ctor(&DAT_145a68ff0, "ChangePart");
        atexit_f(QChangePart_2_destroy_ChangePartStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 == (void*)DAT_145a68ff0)
    {
        VATSMenuPrivate_ThumbstickInputHandler_Process(&apArg1->m1470, apArg2->m38, apArg2->m3c);
        apArg2->m24 = 2;
        return;
    }
    if ((DAT_145a591e8 & 1) == 0)
    {
        DAT_145a591e8 = DAT_145a591e8 | 1;
        BSFixedString_ctor(&DAT_145a591e0, "Look");
        atexit_f(QLook_2_destroy_LookStr);
    }
    Object2* result7 = (Object2*)apArg2->vf2();
    if ((void*)result7->m0 == (void*)DAT_145a591e0)
    {
        VATSMenuPrivate_ThumbstickInputHandler_Process(&apArg1->m1480, apArg2->m38, apArg2->m3c);
        apArg1->m151c = (DAT_143782e08 <= apArg1->m1488);
        apArg2->m24 = 1;
    }
}
}   // namespace f4m_140bd9f90

// @f4 0x140bded10
// VATSMenuPrivate::TargetHeadingComparator   vatsmenu.cpp:2119
namespace f4m_140bded20 {
namespace VATSMenuPrivate {
struct TargetHeading
{
    uint32_t unk00;
    float heading;      // 0x04
};
}

// Sort comparison of the V.A.T.S. targets: smallest heading first.
int VATSMenuPrivate_TargetHeadingComparator(const VATSMenuPrivate::TargetHeading& left, const VATSMenuPrivate::TargetHeading& right)
{
    int order = 0;
    if (left.heading < right.heading)
        order = -1;
    else if (left.heading > right.heading)
        order = 1;
    return order;
}
}   // namespace f4m_140bded20

// @f4 0x140be37b0
// VATSMenuPrivate::ActionInfo::ActionInfo   vatsmenu.cpp:865
namespace f4m_140be37c0 {
float BSRandom_Float0To1();

struct NiPointerTESObjectREFR {
    void* m_pObject;
};

struct NiPointerNiAVObject {
    void* m_pObject;
};

namespace VATSMenuPrivate {
struct PartInfo {
    const void* pPart;
    NiPointerNiAVObject spPartObj;
    uint8_t pad16[28];
    unsigned int fChanceToHit;
};

struct ActionInfo {
    NiPointerTESObjectREFR spTarget;
    const void* pPart;
    NiPointerNiAVObject spAimObj;
    int eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    unsigned int fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;

    ActionInfo(int aeAction, NiPointerTESObjectREFR const& aspTarget, PartInfo const& arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost);
};
}

// src: PC_PDB_2019 0x140be37c0
VATSMenuPrivate::ActionInfo::ActionInfo(int aeAction, NiPointerTESObjectREFR const& aspTarget, VATSMenuPrivate::PartInfo const& arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost)
{
    void* target = aspTarget.m_pObject;
    spTarget.m_pObject = target;
    target = aspTarget.m_pObject;
    if (target != nullptr) {
        _InterlockedIncrement((long*)((uint8_t*)target + 0x28));
    }
    spTarget.m_pObject = target;

    pPart = arTargetPart.pPart;

    void* aim = arTargetPart.spPartObj.m_pObject;
    spAimObj.m_pObject = aim;
    aim = arTargetPart.spPartObj.m_pObject;
    if (aim != nullptr) {
        _InterlockedIncrement((long*)((uint8_t*)aim + 0x8));
    }
    spAimObj.m_pObject = aim;

    eAction = aeAction;
    uiNumRoundsToFire = auiNumRoundsToFire;
    uiLoadedAmmoCount = auiLoadedAmmoCount;
    fActionPointCost = afCost;
    fChanceToHit = arTargetPart.fChanceToHit;
    fDamageMult = 1.0f;
    bCritical = false;

    float chance = *((float*)&fChanceToHit);
    if (chance > 0.0f) {
        float roll = BSRandom_Float0To1();
        if (roll <= chance) {
            bAttackSuccess = true;
            return;
        }
    }
    bAttackSuccess = false;
}
}   // namespace f4m_140be37c0
