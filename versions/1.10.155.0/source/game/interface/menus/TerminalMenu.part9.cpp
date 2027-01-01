// @f4 0x140bc78d0
// TerminalMenu::AdvanceMovie   terminalmenu.cpp:2493
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSScaleformExternalTexture.h"
#include "BSTArray_inst.h"
#include "Scaleform_GFx_Value.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

template <class T> class NiPointer;
template <> class NiPointer<TESObjectREFR> {
public:
  TESObjectREFR *m_pObject;
  TESObjectREFR *get() const { return m_pObject; }
  operator bool() const { return m_pObject != 0; }
};
class TESBoundObject : public TESForm {};
class TESFurniture : public TESBoundObject {};
class BGSTerminal : public TESFurniture {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BGSNote : public TESForm {
public:
  char noteComponents[0xf0 - sizeof(TESForm)];
  BSFixedString ProgramFile;
  unsigned __int64 uiNoteFormID;
  enum NoteType : char { Sound = 1, Program = 2, Terminal = 3 };
  NoteType cType;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xa40 - sizeof(Actor)];
  BGSNote *pCurrHolotape;
};
class TerminalRunResultsCallback {
public:
  char eventCallback[16];
  unsigned uiMode;
  unsigned __int64 uiTimeout;
};
class GameMenuBase {
public:
  virtual ~GameMenuBase();
  char menuState[0xe0 - sizeof(void *)];
};
class NiAVObject;
class TerminalMenu : public GameMenuBase {
public:
  enum Mode { Hacking = 1, Login = 2, Browse = 3, PlayHolotape = 6 };
  Scaleform::GFx::Value gfxMenuElements[6];
  struct ListItem;
  BSTArray<ListItem, BSTArrayHeapAllocator> MenuItemList;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> CulledObjectsA;
  BSTArray<BGSTerminal *, BSTArrayHeapAllocator> HistoryA;
  char LastSelectionMap[48];
  // The event callback is a single pointer and its timeout identifies the concrete callback type.
  TerminalRunResultsCallback *spTerminalRunResultsCallback;
  BSScaleformExternalTexture DisplayImage;
  char hCharScrollLoop[8];
  Mode eMode;
  unsigned __int64 uiSoundMark, uiResponseTextTimeout, uiLoginTextTimeout;
  bool bAutoEjectHolotapeOnExit, CancelPressRegistered, AutoLoadHolotape;
  virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};
class BGSListForm;
class BGSLocalizedString;
class TESContainer;

extern void UIUtils_PlayMenuSound(char const *apSoundNameA);
extern void HackingGame_Update(unsigned __int64 auiTime);
extern bool TerminalMenu_IsTextAnimating(TerminalMenu *self);
extern void TerminalMenu_SetResponseText(TerminalMenu *self, char const *apText, unsigned int auiHowLongMS);
extern void TerminalMenu_SetMode(TerminalMenu *self, TerminalMenu::Mode aeNewMode);
extern BGSNote *TerminalMenuUtils_GetCurrentHolotape(RefHandle &arhHolotapeOriginalRef, unsigned int &aruiCurrentHolotapeBaseID,
                              unsigned short &arusCurrentHolotapeRefID);
extern BGSTerminal *BGSNote_GetNoteTerminal(BGSNote const *self);
extern BGSTerminal *TerminalMenuUtils_GetTopLevel();
extern int BGSListForm_GetItemIndex(BGSListForm const *self, TESForm const *apForm);
extern void MiscStatManager_SetStat(int aeType, BSFixedString const &astrID, char const *apDisplayName, int aiValue,
                          bool abShowIfZero);
extern void MiscStatManager_SendStatUpdateEvent(BSFixedString const &astrID);
extern BSFixedString const &BGSNote_GetNoteProgram(BGSNote const *self);
extern char const *BSstristr(char const *apString1, char const *apString2);
extern void HolotapeMenu_ShowHolotapeInTerminal(BSFixedString const &astrHolotapePath);
extern void PlayerCharacter_PlayHolotape(PlayerCharacter *self, BGSNote *apHolotape);
extern void BGSLocalizedString_SetString(BGSLocalizedString *self, char const *apData);
extern void TerminalRunResultsCallback_Run(TerminalRunResultsCallback *self);
extern bool PlayerCharacter_IsHolotapePlaying(PlayerCharacter const *self, BGSNote *apHolotape);
extern bool BGSLocalizedString_GetEquals(BGSLocalizedString const *self, char const *apOtherString);
extern void TerminalMenu_PopulateList(TerminalMenu *self);
extern TESContainer *TESFurniture_GetContainer(const TESFurniture *self);
extern bool TerminalMenuUtils_CurrentlyAtTopLevel();
extern void BSUIMessageData_SendUIStringMessage(BSFixedString const &arMenuName, int aeType, BSFixedString const &arFixedString);
extern void BSFixedString_ctor(BSFixedString *, const char *);
extern unsigned __int64 DAT_145b5b6d8;
extern const char *DAT_143731bb8, *DAT_143731b70, *DAT_143731b58;
extern BGSTerminal *TerminalMenuUtils_pTerminalObj, *TerminalMenuUtils_pDefaultTerminalObj;
extern BGSListForm *DAT_1459da5f0;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape, tmButtons, thButtonState;
extern BGSLocalizedString TerminalMenuUtils_holotapeMenuItemHandler;
extern PlayerCharacter *pPlayer;
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern bool TerminalMenuUtils_bHolotapeButtonEnabled;
extern unsigned DAT_145a68f70;
extern void AdvanceMovie_56_destroy_tmButtons(), AdvanceMovie_56_destroy_thButtonState();
// The tail call forwards the entire 64-bit timestamp, although the base method declares a 32-bit time.
extern void IMenu_AdvanceMovie(GameMenuBase *, float, unsigned __int64);

static __forceinline BGSNote *currentHolotape() {
  RefHandle handle;
  unsigned baseID;
  unsigned short refID;
  return TerminalMenuUtils_GetCurrentHolotape(handle, baseID, refID);
}

static __forceinline BGSTerminal *GetBaseObject(const TESObjectREFR *ref) {
  return static_cast<BGSTerminal *>(ref->data.pObjectReference);
}

static __forceinline BGSTerminal *topLevel() {
  BGSTerminal *top = 0;
  if (TerminalMenuUtils_spTerminalRef)
    top = GetBaseObject(TerminalMenuUtils_spTerminalRef.get());
  else if (TerminalMenuUtils_pDefaultTerminalObj)
    top = TerminalMenuUtils_pDefaultTerminalObj;
  else if (BGSNote *tape = pPlayer->pCurrHolotape)
    top = BGSNote_GetNoteTerminal(tape);
  return top;
}

// src: PC_PDB_2019 0x140bc78e0
void TerminalMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
  if (uiSoundMark && DAT_145b5b6d8 > uiSoundMark) {
    UIUtils_PlayMenuSound("UITerminalHardDriveA");
    UIUtils_PlayMenuSound("UITerminalHardDriveB");
    uiSoundMark = 0;
  }
  if (eMode == Hacking)
    HackingGame_Update(auiTime);
  else if (eMode == Login) {
    if (!uiResponseTextTimeout && !TerminalMenu_IsTextAnimating(this)) {
      if (uiLoginTextTimeout && DAT_145b5b6d8 > uiLoginTextTimeout) {
        TerminalMenu_SetResponseText(this, DAT_143731bb8, 5000);
        uiLoginTextTimeout = DAT_145b5b6d8 + 2000;
      } else if (!uiLoginTextTimeout)
        uiLoginTextTimeout = DAT_145b5b6d8 + 100;
    } else if (uiLoginTextTimeout && DAT_145b5b6d8 > uiLoginTextTimeout)
      TerminalMenu_SetMode(this, Browse);
  } else if (uiResponseTextTimeout && DAT_145b5b6d8 >= uiResponseTextTimeout &&
             (AutoLoadHolotape || !TerminalMenu_IsTextAnimating(this))) {
    TerminalMenu_SetResponseText(this, 0, 5000);
    if (eMode == PlayHolotape) {
      BGSNote *note = currentHolotape();
      if (note)
        switch (note->cType) {
        case BGSNote::Sound:
          PlayerCharacter_PlayHolotape(pPlayer, note);
          BGSLocalizedString_SetString(&TerminalMenuUtils_holotapeMenuItemHandler, DAT_143731b70);
          TerminalMenu_SetMode(this, Browse);
          break;
        case BGSNote::Program: {
          if (DAT_1459da5f0 && BGSListForm_GetItemIndex(DAT_1459da5f0, note) >= 0) {
            MiscStatManager_SetStat(7, TESTrackedEvents_strPlayedFutureRetroHolotape, TESTrackedEvents_strPlayedFutureRetroHolotape.QString(), 1, true);
            MiscStatManager_SendStatUpdateEvent(TESTrackedEvents_strPlayedFutureRetroHolotape);
          }
          const BSFixedString &program = BGSNote_GetNoteProgram(note);
          if (program.pData != BSFixedString::QEmptyString().pData &&
              BSstristr(program.QString(), ".swf")) {
            HolotapeMenu_ShowHolotapeInTerminal(program);
            TerminalMenuUtils_pTerminalObj = TerminalMenuUtils_GetTopLevel();
          }
          break;
        }
        case BGSNote::Terminal:
          TerminalMenuUtils_pTerminalObj = BGSNote_GetNoteTerminal(note);
          if (!TerminalMenuUtils_pTerminalObj)
            TerminalMenuUtils_pTerminalObj = TerminalMenuUtils_GetTopLevel();
          TerminalMenu_SetMode(this, Browse);
        }
    }
  }
  if (spTerminalRunResultsCallback->uiTimeout && DAT_145b5b6d8 >= spTerminalRunResultsCallback->uiTimeout)
    TerminalRunResultsCallback_Run(spTerminalRunResultsCallback);
  if (eMode == Browse && TerminalMenuUtils_pTerminalObj == topLevel()) {
    BGSNote *note = currentHolotape();
    if (note && !PlayerCharacter_IsHolotapePlaying(pPlayer, note) && BGSLocalizedString_GetEquals(&TerminalMenuUtils_holotapeMenuItemHandler, DAT_143731b70)) {
      BGSLocalizedString_SetString(&TerminalMenuUtils_holotapeMenuItemHandler, DAT_143731b58);
      TerminalMenu_PopulateList(this);
    }
  }
  bool showButton = TerminalMenuUtils_spTerminalRef && TESFurniture_GetContainer(GetBaseObject(TerminalMenuUtils_spTerminalRef.get())) && eMode == Browse &&
                    TerminalMenuUtils_CurrentlyAtTopLevel() && !TerminalMenu_IsTextAnimating(this);
  if (showButton ^ TerminalMenuUtils_bHolotapeButtonEnabled) {
    if (!(DAT_145a68f70 & 1)) {
      DAT_145a68f70 |= 1;
      BSFixedString_ctor(&tmButtons, "TerminalMenuButtons");
      atexit(AdvanceMovie_56_destroy_tmButtons);
    }
    if (!(DAT_145a68f70 & 2)) {
      DAT_145a68f70 |= 2;
      BSFixedString_ctor(&thButtonState, "ToggleHolotapeButtonState");
      atexit(AdvanceMovie_56_destroy_thButtonState);
    }
    BSUIMessageData_SendUIStringMessage(tmButtons, 6, thButtonState);
  }
  IMenu_AdvanceMovie(this, afTimeDelta, auiTime);
}
