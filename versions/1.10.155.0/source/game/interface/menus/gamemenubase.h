#pragma once
#include <memory>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "game/interface/hud/hudmodes.h"

class BSFixedString;
class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class ButtonHintBar;
class HUDModeType;
struct UIShaderFXInfo;
template <class T> class NiRect;

class ControlsRemappedEvent : public BSTValueEvent<bool> {
public:
    ControlsRemappedEvent(bool aValue) : BSTValueEvent(aValue) {}
    ControlsRemappedEvent(BSTValueEventFlag) {}
};

class GameMenuBase : public IMenu {
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arColorFXInfosA, BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arBackgroundFXInfosA) const;
protected:
    GameMenuBase();
    virtual ~GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget & arParentObject, const char * apButtonBarPath, HUDColorTypes aeColorType);
    void SetMenuHUDMode(const HUDModeType & arHUDModeType);
    void ClearMenuHUDMode();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString &);
    virtual void SetViewportRect(const NiRect<float> & arViewportRect);
private:
    virtual void SetIsTopButtonBar(bool abIsTopButtonBar);
    virtual void OnMenuDisplayStateChanged();
    void UpdateButtonBarVisibility();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
protected:
    BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x70
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pFilterHolder;  // 0x88
    std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar> > pButtonHintBar_mc;  // 0x90
private:
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> CachedColorFXInfosA;  // 0x98
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> CachedBackgroundFXInfosA;  // 0xb0
    BSReadWriteLock CachedQuadsLock;  // 0xc8
    BSTOptional<HUDModeType> MenuHUDMode;  // 0xd0
};
