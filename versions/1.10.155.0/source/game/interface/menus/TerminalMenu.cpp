#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/terminalmenu.h"
#include "game/interface/menus/terminalmenu.local.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace HackingGame { extern unsigned char ucFlags; }
extern BSTimer appTimer;
namespace TerminalMenuUtils { extern Scaleform::Ptr<Scaleform::GFx::Movie> pHolotapeMovie; }
namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }
namespace TerminalMenuUtils { extern NiPointer<TESObjectREFR> spTerminalRef; }
namespace TerminalMenuUtils { extern BGSTerminal *pDefaultTerminalObj; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace TerminalMenuUtils { extern BGSTerminal *pTerminalObj; }
namespace GamePlayFormulas { unsigned int GetHackingWordLength(LOCK_LEVEL, bool); }
namespace TerminalMenuUtils { BGSNote *GetCurrentHolotape(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, unsigned int &, unsigned short &); }
namespace TerminalMenuUtils { extern NiRect<float> RenderArea; }

HolotapeMenuItemHandler::HolotapeMenuItemHandler() {}

HolotapeMenuItemHandler::~HolotapeMenuItemHandler() {}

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

namespace TerminalMenuUtils {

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

void StopHolotapeMovie(Scaleform::GFx::Movie &arMovie) {
    if (pHolotapeMovie == &arMovie)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalMenu(), UIMT_SHOW);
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

bool GetStarted() {
    return (ucFlags & 1) != 0;
}

void SetStarted(bool abSetting) {
    if (abSetting)
        ucFlags |= 1;
    else
        ucFlags &= ~0x1;
}

void SetPositionDirty(bool abSetting) {
    if (abSetting)
        ucFlags |= 2;
    else
        ucFlags &= ~0x2;
}

void SetLockedOut(bool abSetting) {
    if (abSetting)
        ucFlags |= 4;
    else
        ucFlags &= ~0x4;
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

unsigned int GetColNum(unsigned int auiIndex) {
    if (auiIndex < 384)
        return static_cast<unsigned int>(static_cast<__int64>(static_cast<float>(auiIndex) * 0.0026041667f * 2.0f));
    return 0xFFFFFFFF;
}

}  // namespace HackingGame

bool TerminalMenu::HackingIsActive() const {
    return eMode == TMM_HACK && (HackingGame::ucFlags & 1) != 0 && (HackingGame::ucFlags & 4) == 0;
}

void TerminalMenu::SwapMovies(Scaleform::GFx::Movie &arMovieToAdd, Scaleform::GFx::Movie &arMovieToRemove) {
    arMovieToAdd.SetVisible(true);
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(Get3DRendererName());
    if (pByName)
        pByName->SetViewport(arMovieToAdd, TerminalMenuUtils::RenderArea);
    arMovieToRemove.SetVisible(false);
}

void TerminalMenuButtons::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("BackLevel", 10);
    MapCodeMethodToASFunction("HolotapeActivate", 13);
}
