#pragma once
#include <memory>
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BGSPerk;
class BSFixedString;
class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class ButtonEvent;
class InputEvent;
class PerkAccumulatorFunc;
class TESForm;
class ThumbstickEvent;
class UIMessage;
template <class T> class BSTEventSource;
namespace PerkAdded { struct Event; }
namespace Scaleform { namespace GFx { class Movie; class Value; }}

class LevelUpMenu : public GameMenuBase, public BSTEventSink<PerkAdded::Event> {
public:
    LevelUpMenu(const UIMessage &);
    virtual ~LevelUpMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void PreDisplay();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    void HandleUserEvent(const BSFixedString &);
    virtual BSEventNotifyControl ProcessEvent(const PerkAdded::Event &, BSTEventSource<PerkAdded::Event> *);
protected:
    void InitTextures();
    void PopulateGrid();
    void SelectPerk(unsigned int auiPerkID, unsigned int auiRank);
    void OnLeftStickInput(float afXVal, float afYVal);
    void ZoomGrid(float afZoomVal);
    void PlayPerkSound(unsigned int auiFormID);
    void StopPerkSound();
    void GetPerkDescByRank(unsigned int aPerkID, unsigned int aRankToShow, Scaleform::GFx::Value *apReturnObj);
private:
    Scaleform::GFx::Value GridObj;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pInfoCard_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pSelectionRect_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pXPMeter_mc;
    BSScaleformExternalTexture GridTopTexture;
    BSScaleformExternalTexture GridBottomTexture;
    BSScaleformExternalTexture OverlayTopTexture;
    BSScaleformExternalTexture OverlayBottomTexture;
    BSSoundHandle hPerkSound;
    bool bTexturesRegistered;
    bool bFromPipboy;
    bool bPerkAdded;
    float fMousePrevX;
    float fMousePrevY;
};

class PerkAccumulatorFunc {
protected:
    PerkAccumulatorFunc(const PerkAccumulatorFunc &arPerkArray);
public:
    PerkAccumulatorFunc(Scaleform::GFx::Value &arPerkArray);
    BSContainer::ForEachResult operator()(TESForm *apForm);
protected:
    void CreatePerkObject(const BGSPerk *apPerk, unsigned int auiCurrRank, unsigned int auiMaxRank, bool abPlayerOwned);
    void PopulateItem(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arItemObj, const BGSPerk *apBasePerk,
                      unsigned int auiCurrRank, unsigned int auiMaxRank, bool abPlayerOwned);
    void MarkPerkChainProcessed(const BGSPerk *apPerk);
    PerkAccumulatorFunc & operator=(const PerkAccumulatorFunc &);
    Scaleform::GFx::Value &rPerkObjArray;
    BSTArray<const BGSPerk *, BSTArrayHeapAllocator> ProcessedPerksA;
};
