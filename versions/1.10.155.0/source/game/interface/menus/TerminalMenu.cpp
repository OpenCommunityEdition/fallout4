#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstimer.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/holotapemenu.local.h"
#include "game/interface/menus/terminalmenu.h"
#include "game/interface/menus/terminalmenu.local.h"
#include "game/interface/pipboymanager.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

extern SettingT<GameSettingCollection> sTerminalHeader;
namespace TerminalMenuUtils { extern BGSTerminal *pTerminalObj; }
namespace InterfaceStrings { const BSFixedString &QTerminalHolotapeMenu(); }
namespace TerminalMenuUtils { bool IsCloseMenuButtonEvent(const ButtonEvent &arEvent); }
namespace TerminalMenuUtils { extern Scaleform::Ptr<Scaleform::GFx::Movie> pHolotapeMovie; }
namespace HackingGame { extern unsigned int uiNumGuesses; }
namespace HackingGame { extern Scaleform::GFx::Value TerminalMenuObj; }
namespace HackingGame { extern BSTArray<HackingGame::WordMapping> GameWordMap; }
namespace HackingGame { extern unsigned char ucFlags; }
namespace HackingGame { extern unsigned int uiCurIndex; }
namespace HackingGame { extern unsigned int uiCurWordIndex; }
namespace HackingGame { extern unsigned int uiWordSize; }
namespace HackingGame { unsigned int GetColNum(unsigned int auiIndex); }
namespace UIUtils { void CreateManagedString(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value *apDestVal, const char *apInputString); }
extern SettingT<GameSettingCollection> fTerminalHoldButtonClose;
extern BSTimer appTimer;
namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }
namespace TerminalMenuUtils { extern NiPointer<TESObjectREFR> spTerminalRef; }
namespace TerminalMenuUtils { extern BGSTerminal *pDefaultTerminalObj; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace GamePlayFormulas { unsigned int GetHackingWordLength(LOCK_LEVEL, bool); }
namespace TerminalMenuUtils { BGSNote *GetCurrentHolotape(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, unsigned int &, unsigned short &); }
namespace TerminalMenuUtils { extern NiRect<float> RenderArea; }
extern SettingT<GameSettingCollection> sStopTape;
extern SettingT<GameSettingCollection> sPlayTape;
namespace TerminalMenuUtils {
extern BGSTerminal *pTerminalObj;
}
namespace TerminalMenuUtils {
extern HolotapeMenuItemHandler holotapeMenuItemHandler;
}
namespace TerminalMenuUtils {
extern NiPointer<TESObjectREFR> spTerminalRef;
}
namespace TerminalMenuUtils {
bool CurrentlyAtTopLevel();
}
namespace TESObjectREFRDef {
template <class Functor>
class NativeLinkFunctor : public ILinkedReferenceFunctor {
public:
    NativeLinkFunctor(const Functor &arFunc) : rFunc(arFunc) {}
    virtual BSContainer::ForEachResult operator()(BGSKeyword *apKeyword, TESObjectREFR *apLinkedRef) const { return rFunc(apKeyword, apLinkedRef); }
private:
    NativeLinkFunctor &operator=(const NativeLinkFunctor &);
    const Functor &rFunc;
};
}

HolotapeMenuItemHandler::HolotapeMenuItemHandler() {}

HolotapeMenuItemHandler::~HolotapeMenuItemHandler() {}

bool HolotapeMenuItemHandler::IsItemActive() const {
    return HolotapeMenuItem.GetHolotape() != nullptr;
}

void HolotapeMenuItemHandler::SetItemText(const char *apText) {
    HolotapeMenuItem.ItemText.SetString(apText);
}

bool HolotapeMenuItemHandler::CheckActivateOptionText() {
    if (HolotapeMenuItem.ItemText.GetEquals(sStopTape.String())) {
        HolotapeMenuItem.ItemText.SetString(sPlayTape.String());
        return true;
    }
    return false;
}

TerminalRunResultsCallback::TerminalRunResultsCallback() : uiMode(0xFFFFFFFF), uiTimeout(0) {}

void TerminalRunResultsCallback::Activate(TerminalMenu::Mode aeMode) {
    uiMode = aeMode;
    uiTimeout = appTimer.QTimeMS() + 5000;
}

void TerminalRunResultsCallback::Deactivate() {
    uiMode = 0xFFFFFFFF;
    uiTimeout = 0;
}

bool TerminalRunResultsCallback::QActive() const {
    return uiTimeout != 0 && uiMode < 8;
}

bool TerminalRunResultsCallback::QExpired() const {
    return uiTimeout != 0 && appTimer.QTimeMS() >= uiTimeout;
}

bool TerminalRunResultsCallback::Save(BSStorage &arkStorage) const {
    return REFREventCallbacks::IEventCallback::Save(arkStorage);
}

void TerminalRunResultsCallback::Run() {
    RunCallbackCS.Lock();
    if (uiTimeout != 0 && uiMode < 8)
        BSUIMessageData::SendUIStringUIntMessage(InterfaceStrings::QTerminalMenu(), UIMT_USER_EVENT, sCallbackTypeC, uiMode);
    uiMode = 0xFFFFFFFF;
    uiTimeout = 0;
    RunCallbackCS.Unlock();
}

void TerminalRunResultsCallback::operator()() {
    if (uiTimeout == 0 || appTimer.QTimeMS() < uiTimeout)
        Run();
}

const BSFixedString &TerminalRunResultsCallback::GetType() const {
    return sCallbackTypeC;
}

bool TerminalRunResultsCallback::Load(const BSStorage &akStorage) {
    uiMode = 0xFFFFFFFF;
    uiTimeout = 0;
    return REFREventCallbacks::IEventCallback::Load(akStorage);
}

const BSFixedString TerminalRunResultsCallback::sCallbackTypeC("TerminalRunResults");
BSCriticalSection TerminalRunResultsCallback::RunCallbackCS;

namespace TerminalMenuUtils {

HolotapeMenuItemHandler holotapeMenuItemHandler;
BSFixedString strBackLevel("BackLevel");
BSFixedString strHolotapeActivate("HolotapeActivate");

BGSTerminal *GetTopLevel() {
    if (spTerminalRef)
        return static_cast<BGSTerminal *>(spTerminalRef->GetObjectReference());
    if (!pDefaultTerminalObj) {
        if (pPlayer->QHolotape())
            return pPlayer->QHolotape()->GetNoteTerminal();
        return 0;
    }
    return pDefaultTerminalObj;
}

void StripCarriageReturns(BSString &arString) {
    MemoryManager::AutoScrapBuffer buf(arString.QLength() + 1, 8);
    const char *psource = arString.QString();
    char *pdest = static_cast<char *>(buf.QPtr());
    for (; psource && *psource; psource++) {
        if (*psource != '\r')
            *pdest++ = *psource;
    }
    *pdest = '\0';
    arString = static_cast<char *>(buf.QPtr());
}

void PrepareTextForDisplay(BSString &arString) {
    StripCarriageReturns(arString);
    ExtraTextDisplayData *ptextextra = spTerminalRef ? spTerminalRef->QExtra().GetTextData() : nullptr;
    if (ptextextra)
        ptextextra->ReplaceTagsInString(arString);
}

unsigned int GetPasswordLength() {
    return GamePlayFormulas::GetHackingWordLength(pTerminalObj->GetHackDifficultyLockLevel(spTerminalRef),
        (static_cast<unsigned char>(spTerminalRef->GetFormID()) & 1) != 0);
}

BGSNote *GetCurrentHolotape() {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > spPointerHandle(0);
    unsigned int uiValue;
    unsigned short usValue;
    return GetCurrentHolotape(spPointerHandle, uiValue, usValue);
}

bool HasHolotapeSlot() {
    return spTerminalRef && static_cast<TESFurniture *>(spTerminalRef->GetObjectReference())->GetContainer();
}

void PlayHolotapeMovie(Scaleform::GFx::Movie &arMovie) {
    if (&arMovie)
        arMovie.AddRef();
    pHolotapeMovie = arMovie;
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalMenu(), UIMT_HIDE);
}

void StopHolotapeMovie(Scaleform::GFx::Movie &arMovie) {
    if (pHolotapeMovie == &arMovie)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalMenu(), UIMT_SHOW);
}

bool IsCloseMenuButtonEvent(const ButtonEvent &arEvent) {
    if (operator==(arEvent.QRawUserEvent(), UserEvents::QCancel())) {
        if (arEvent.QAnalogValue() != 0.0f) {
            if (fTerminalHoldButtonClose.uValue.f <= arEvent.QHeldDownSecs())
                return true;
        }
    }
    return false;
}

void HolotapeSelectionCallback::operator()(char acButtonPressed) {
    if (acButtonPressed < HolotapeObjectsA.QSize())
        BSUIMessageData::SendUIMessage(InterfaceStrings::QTerminalMenu(), UIMT_USER_EVENT, HolotapeObjectsA[acButtonPressed]);
}

}  // namespace TerminalMenuUtils

namespace HackingGame {

WordMapping::WordMapping(const BSFixedStringCS &arWord, unsigned int auiPosition) : strWord(arWord), uiPosition(auiPosition),
                         bRemoved(false) {}

WordBucket::WordBucket(unsigned __int64 auiID) : uiID(auiID) {}

void WordBucket::AddWord(const BSFixedStringCS &arWord) {
    DataA.Add(arWord);
}

unsigned __int64 WordBucket::QGroupID() const {
    return uiID;
}

unsigned int WordBucket::QWordCount() const {
    return DataA.QSize();
}

const BSFixedStringCS &WordBucket::QWord(unsigned int auiIndex) const {
    return DataA[auiIndex];
}

bool WordBucket::operator==(unsigned __int64 auiCompVal) const {
    return uiID == auiCompVal;
}

BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator> AllWordsMap;
BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator> GameWordMap;
BSTArray<unsigned int, BSTArrayHeapAllocator> PastGuesses;
BSTArray<unsigned int, BSTArrayHeapAllocator> UsedBonuses;

bool GetStarted() {
    return (ucFlags & 1) != 0;
}

void SetStarted(bool abSetting) {
    if (abSetting)
        ucFlags |= 1;
    else
        ucFlags &= ~0x1;
}

bool GetPositionDirty() {
    return ((ucFlags >> 1) & 1) != 0;
}

void SetPositionDirty(bool abSetting) {
    if (abSetting)
        ucFlags |= 2;
    else
        ucFlags &= ~0x2;
}

bool GetLockedOut() {
    return ((ucFlags >> 2) & 1) != 0;
}

void SetLockedOut(bool abSetting) {
    if (abSetting)
        ucFlags |= 4;
    else
        ucFlags &= ~0x4;
}

bool GetReplenishUsed() {
    return ((ucFlags >> 3) & 1) != 0;
}

void SetReplenishUsed(bool abSetting) {
    if (abSetting)
        ucFlags |= 8;
    else
        ucFlags &= ~0x8;
}

unsigned int GetBoardWidth() {
    return 39;
}

unsigned int GetNumCharsPerColumn() {
    return 192;
}

unsigned int GetNumSelectableChars() {
    return 384;
}

void ResetGuesses() {
    float fnumguesses = 4.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_HACKING_GUESSES, pPlayer, &fnumguesses);
    unsigned int count = static_cast<unsigned int>(fnumguesses);
    count = count > 5 ? 5 : count;
    uiNumGuesses = count < 1 ? 1 : count;
}

void SetHighlight(int auiIndexMain, const char *apSelectionMain, int auiIndexRunover, const char *apSelectionRunover) {
    Scaleform::GFx::Value params[4];
    params[0].SetNumber(auiIndexMain);
    params[1].SetString(apSelectionMain);
    params[2].SetNumber(auiIndexRunover);
    params[3].SetString(apSelectionRunover);
    TerminalMenuObj.Invoke("ShowHackingHighlight", 0, params, 4);
}

void MoveSelection(DIRECTION_VAL aeDirection) {
    unsigned int uimaxDelta;
    unsigned int uiwantDelta;
    switch (aeDirection) {
    case DV_UP:
        uimaxDelta = uiCurIndex;
        if (uimaxDelta % 192 < 12)
            return;
        uiwantDelta = 4294967284;
        break;
    case DV_RIGHT:
        uimaxDelta = uiCurIndex;
        if ((uimaxDelta + 1) % 12) {
            uiwantDelta = 1;
            if (uiCurWordIndex < GameWordMap.QSize()) {
                unsigned int uiRemaining = 11 - uimaxDelta % 12;
                uiwantDelta = GameWordMap[uiCurWordIndex].uiPosition - uimaxDelta + uiWordSize;
                if (GameWordMap[uiCurWordIndex].uiPosition - uimaxDelta + uiWordSize > uiRemaining) {
                    if (GetColNum(uimaxDelta) >= 1)
                        return;
                    uiwantDelta = uiRemaining + 181;
                }
            }
        } else {
            if (uimaxDelta >= 384)
                return;
            if (static_cast<unsigned int>(uimaxDelta * 0.0026041667f * 2.0f) >= 1)
                return;
            uiwantDelta = 181;
        }
        break;
    case DV_DOWN:
        uimaxDelta = uiCurIndex;
        if (uimaxDelta % 192 >= 180)
            return;
        uiwantDelta = 12;
        break;
    case DV_LEFT: {
        uimaxDelta = uiCurIndex;
        unsigned int uiColumn = uimaxDelta % 12;
        if (uiColumn) {
            uiwantDelta = -1;
            if (uiCurWordIndex < GameWordMap.QSize()) {
                unsigned int uiOffset = uimaxDelta - GameWordMap[uiCurWordIndex].uiPosition + 1;
                uiwantDelta = uiOffset;
                if (uiOffset <= uiColumn) {
                    uiwantDelta = -uiOffset;
                } else {
                    if (!GetColNum(uimaxDelta))
                        return;
                    uiwantDelta = -181 - uiColumn;
                }
            }
        } else {
            if (uimaxDelta < 384 && !static_cast<unsigned int>(uimaxDelta * 0.0026041667f * 2.0f))
                return;
            uiwantDelta = 4294967115;
        }
        break;
    }
    default:
        return;
    }
    if (uiwantDelta)
        uimaxDelta += uiwantDelta;
    if (uiwantDelta) {
        ucFlags |= 2;
        uiCurIndex = uimaxDelta;
    }
}

unsigned int ConvertCharIndex(unsigned int auiIndex) {
    unsigned int uicolNum = 0xFFFFFFFF;
    if (auiIndex < 384)
        uicolNum = static_cast<unsigned int>(auiIndex * 0.0026041667f * 2.0f);
    unsigned int uiColumn = uicolNum;
    unsigned int uiResult = 0xFFFFFFFF;
    if (auiIndex < 384)
        uiResult = static_cast<unsigned int>(auiIndex % 192 * 0.0052083335f * 16.0f);
    unsigned int uiRow = uiResult;
    return auiIndex + 7 + (uiRow * 28 - uiColumn * 172);
}

unsigned int GetRowNum(unsigned int auiIndex) {
    if (auiIndex < 384) {
        unsigned int remainder = auiIndex % 192;
        float fValue = remainder;
        fValue *= 0.0052083335f;
        fValue *= 16.0f;
        return static_cast<unsigned int>(fValue);
    }
    return -1;
}

unsigned int GetColNum(unsigned int auiIndex) {
    if (auiIndex < 384)
        return static_cast<unsigned int>(static_cast<__int64>(static_cast<float>(auiIndex) * 0.0026041667f * 2.0f));
    return 0xFFFFFFFF;
}

unsigned int CommonPositions(const char *apString1, const char *apString2) {
    unsigned int uicnt = 0;
    if (apString1 && apString2) {
        unsigned int uilen = 0;
        if (*apString1) {
            do {
                char c = apString2[uilen];
                if (!c)
                    break;
                uicnt += apString1[uilen] == c;
                ++uilen;
            } while (apString1[uilen]);
        }
    }
    return uicnt;
}

}  // namespace HackingGame

void TerminalMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("RegisterTerminalElements", 0);
    MapCodeMethodToASFunction("PlaySound", 1);
    MapCodeMethodToASFunction("ActivateScrollSound", 2);
    MapCodeMethodToASFunction("OnMenuItemSelect", 3);
    MapCodeMethodToASFunction("GetHackingBoardCharWidth", 4);
    MapCodeMethodToASFunction("GetHackingBoardCharHeight", 5);
    MapCodeMethodToASFunction("GetDisplayImageTextureName", 6);
    MapCodeMethodToASFunction("SelectHackingWord", 7);
    MapCodeMethodToASFunction("ValidateHackingWord", 8);
    MapCodeMethodToASFunction("GetStartingListPosition", 9);
    MapCodeMethodToASFunction("GetNumGuesses", 11);
    MapCodeMethodToASFunction("GetDisplayRate", 12);
    MapCodeMethodToASFunction("HolotapeActivate", 13);
}

void TerminalMenu::SetHeaderText() {
    const char *pheaderText = TerminalMenuUtils::pTerminalObj && TerminalMenuUtils::pTerminalObj->QHeaderTextOverride()
        && !BSstrempty(TerminalMenuUtils::pTerminalObj->QHeaderTextOverride()) ? TerminalMenuUtils::pTerminalObj->QHeaderTextOverride() : sTerminalHeader.String();
    MenuObj.SetMember("headerText", Scaleform::GFx::Value(pheaderText));
    SetElementVisibility(TME_HEADER_TEXT, true);
}

void TerminalMenu::PopulateList() {
    if (TerminalMenuUtils::pTerminalObj) {
        SetBodyText();
        SetDisplayImage(BSFixedString::QEmptyString());
        gfxMenuElements[TME_MENUITEM_LIST].SetMember("selectedIndex", static_cast<Scaleform::SInt32>(-1));
        Scaleform::GFx::Value entryList;
        gfxMenuElements[TME_MENUITEM_LIST].GetMember("entryList", &entryList);
        entryList.ClearElements();
        MenuItemList.Clear(true);

        const BGSTerminal *psourceTerminal = TerminalMenuUtils::pTerminalObj;
        auto populateFunc = [&](const BGSTerminal::MenuItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QConditions().IsTrue(TerminalMenuUtils::spTerminalRef, pPlayer)) {
                Scaleform::GFx::Value obj;
                pUIMovie->CreateObject(&obj);
                BSString itemtext(arItem.QItemText().QString());
                TerminalMenuUtils::PrepareTextForDisplay(itemtext);
                itemtext.SPrintF("[%s]", itemtext.QString());
                obj.SetMember("fullText", itemtext.QString());
                obj.SetMember("text", "");
                entryList.PushBack(obj);
                MenuItemList.Add(arItem, psourceTerminal);
            }
            return BSContainer::Continue;
        };
        psourceTerminal->ForEachMenuItem(populateFunc);

        // The terminals that are linked to this one add their items to the first page.
        if (TerminalMenuUtils::spTerminalRef && TerminalMenuUtils::CurrentlyAtTopLevel()) {
            auto terminalAlreadyAddedFunc = [](const ListItem &arItem, const BGSTerminal *apTerminal) {
                return arItem.pTerminal == apTerminal;
            };
            auto nativeRefFunc = [&](BGSKeyword *, TESObjectREFR *apLinkedRef) -> BSContainer::ForEachResult {
                if (apLinkedRef && !apLinkedRef->GetDisabled()) {
                    BGSNativeTerminalForm *pterminalComponent = apLinkedRef->GetObjectReference()->GetFormComponentT<BGSNativeTerminalForm>();
                    if (pterminalComponent && pterminalComponent->QTerminal()
                        && !IsInArray(MenuItemList, pterminalComponent->QTerminal(), terminalAlreadyAddedFunc)) {
                        psourceTerminal = pterminalComponent->QTerminal();
                        psourceTerminal->ForEachMenuItem(populateFunc);
                    }
                }
                return BSContainer::Continue;
            };
            TerminalMenuUtils::spTerminalRef->QExtra().ForEachLinkedRef(nativeRefFunc);
            TESObjectREFRDef::NativeLinkFunctor<decltype(nativeRefFunc)> visitor(nativeRefFunc);
            TerminalMenuUtils::spTerminalRef->QExtra().ForEachLinkedRefChild(visitor);
            if (TerminalMenuUtils::pTerminalObj && TerminalMenuUtils::holotapeMenuItemHandler.IsItemActive()) {
                psourceTerminal = TerminalMenuUtils::pTerminalObj;
                populateFunc(TerminalMenuUtils::holotapeMenuItemHandler.HolotapeMenuItem);
            }
        }
        gfxMenuElements[TME_MENUITEM_LIST].Invoke("InvalidateData", nullptr);
        SetElementVisibility(TME_MENUITEM_LIST, true);
        MenuObj.Invoke("StartTimer", nullptr);
    }
}

void TerminalMenu::ActivateList(bool abActive) {
    SetElementVisibility(TME_MENUITEM_LIST, abActive);
    if (!abActive)
        gfxMenuElements[4].SetMember("disableInput", Scaleform::GFx::Value(true));
}

void TerminalMenu::SetDisplayMode(TerminalMenu::Mode aeMode) {
    Scaleform::GFx::Value param;
    switch (aeMode) {
    case TMM_HACK:
    case TMM_LIST:
        param.SetBoolean(aeMode == TMM_HACK);
        MenuObj.Invoke("SetDisplayMode", 0, &param, 1);
        break;
    }
}

void TerminalMenu::SetDisplayText(const char *apText) {
    if (apText) {
        Scaleform::GFx::Value text;
        UIUtils::CreateManagedString(*pUIMovie, &text, apText);
        MenuObj.SetMember("displayText", text);
    }
    SetElementVisibility(TME_DISPLAY_TEXT, apText != 0);
}

void TerminalMenu::PushResponseLog(const char *apText, bool abPushResponseText) {
    Scaleform::GFx::Value params[2];
    params[0].SetString(apText);
    params[1].SetBoolean(abPushResponseText);
    MenuObj.Invoke("PushResponseLog", 0, params, 2);
}

bool TerminalMenu::IsTextAnimating() {
    Scaleform::GFx::Value gfxIsTextAnimating;
    MenuObj.Invoke("IsTextAnimating", &gfxIsTextAnimating, 0, 0);
    return gfxIsTextAnimating.GetBool();
}

bool TerminalMenu::HackingIsActive() const {
    return eMode == TMM_HACK && (HackingGame::ucFlags & 1) != 0 && (HackingGame::ucFlags & 4) == 0;
}

unsigned int TerminalMenu::GetSelectedIndex() const {
    Scaleform::GFx::Value selectedIndex;
    gfxMenuElements[4].GetMember("selectedIndex", &selectedIndex);
    return selectedIndex.GetInt();
}

bool TerminalMenu::CanHandleWhenDisabled(const ButtonEvent *apEvent) {
    return operator==(apEvent->QRawUserEvent(), UserEvents::QActivate());
}

bool TerminalMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    if (PipboyManager::QInstance().QPipboyAnimating())
        return false;
    if (UI::QInstance().GetMenuOpen(InterfaceStrings::QTerminalHolotapeMenu()))
        return false;
    if (!IMenu::ShouldHandleEvent(apEvent) && (apEvent->QEventType()
        || !TerminalMenuUtils::IsCloseMenuButtonEvent(*static_cast<const ButtonEvent *>(apEvent))))
        return false;
    return true;
}

void TerminalMenu::SwapMovies(Scaleform::GFx::Movie &arMovieToAdd, Scaleform::GFx::Movie &arMovieToRemove) {
    arMovieToAdd.SetVisible(true);
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(Get3DRendererName());
    if (pByName)
        pByName->SetViewport(arMovieToAdd, TerminalMenuUtils::RenderArea);
    arMovieToRemove.SetVisible(false);
}

TerminalRunResultsCallback &TerminalMenu::QTerminalRunCallback() const {
    return *static_cast<TerminalRunResultsCallback *>(spTerminalRunResultsCallback.GetPtr());
}

void TerminalMenuButtons::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("BackLevel", 10);
    MapCodeMethodToASFunction("HolotapeActivate", 13);
}
