#pragma once
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/menus/buttonbarmenu.h"

class ControlsRemappedEvent;
class QuickContainerStateEvent;
struct QuickContainerStateData;
namespace Scaleform { namespace GFx { class Value; }}

class HUDQuickContainer : public HUDComponentBase {
public:
    typedef BSTSmallArray<BSGFxObject, 5> ItemDataArray;
    HUDQuickContainer(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDQuickContainer();
private:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    void PopulateItemList(const QuickContainerStateData &arState);
    void RefreshRolloverIconsFromMappings();
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;
    BSGFxShaderFXTarget BracketPairHolder_mc;
    BSGFxShaderFXTarget ListItems_mc;
    ButtonHintBar ButtonHintbar_mc;
    BSGFxObject ItemDataA;
    ButtonHintData AButton;
    ButtonHintData XButton;
    ButtonHintData YButton;
    BSTSmallArray<BSGFxObject, 5> ItemDataPoolA;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;
};
