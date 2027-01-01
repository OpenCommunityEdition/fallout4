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
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void PreDisplay();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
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
    void GetPerkDescByRank(unsigned int aPerkID, unsigned int aRankToShow, Scaleform::GFx::Value * apReturnObj);
private:
    Scaleform::GFx::Value GridObj;  // 0xe8
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pInfoCard_mc;  // 0x108
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pSelectionRect_mc;  // 0x110
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pXPMeter_mc;  // 0x118
    BSScaleformExternalTexture GridTopTexture;  // 0x120
    BSScaleformExternalTexture GridBottomTexture;  // 0x138
    BSScaleformExternalTexture OverlayTopTexture;  // 0x150
    BSScaleformExternalTexture OverlayBottomTexture;  // 0x168
    BSSoundHandle hPerkSound;  // 0x180
    bool bTexturesRegistered;  // 0x188
    bool bFromPipboy;  // 0x189
    bool bPerkAdded;  // 0x18a
    float fMousePrevX;  // 0x18c
    float fMousePrevY;  // 0x190
};

class PerkAccumulatorFunc {
protected:
    PerkAccumulatorFunc(const PerkAccumulatorFunc & arPerkArray);
public:
    PerkAccumulatorFunc(Scaleform::GFx::Value & arPerkArray);
    BSContainer::ForEachResult operator()(TESForm * apForm);
protected:
    void CreatePerkObject(const BGSPerk * apPerk, unsigned int auiCurrRank, unsigned int auiMaxRank, bool abPlayerOwned);
    void PopulateItem(Scaleform::GFx::Movie & arMovie, Scaleform::GFx::Value & arItemObj, const BGSPerk * apBasePerk, unsigned int auiCurrRank, unsigned int auiMaxRank, bool abPlayerOwned);
    void MarkPerkChainProcessed(const BGSPerk * apPerk);
    PerkAccumulatorFunc & operator=(const PerkAccumulatorFunc &);
    Scaleform::GFx::Value & rPerkObjArray;  // 0x0
    BSTArray<const BGSPerk *, BSTArrayHeapAllocator> ProcessedPerksA;  // 0x8
};
