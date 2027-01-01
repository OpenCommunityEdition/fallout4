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
    HUDQuickContainer(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDQuickContainer();
private:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    void PopulateItemList(const QuickContainerStateData & arState);
    void RefreshRolloverIconsFromMappings();
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;  // 0xf8
    BSGFxShaderFXTarget BracketPairHolder_mc;  // 0x1a8
    BSGFxShaderFXTarget ListItems_mc;  // 0x258
    ButtonHintBar ButtonHintbar_mc;  // 0x308
    BSGFxObject ItemDataA;  // 0x3e0
    ButtonHintData AButton;  // 0x418
    ButtonHintData XButton;  // 0x4b0
    ButtonHintData YButton;  // 0x548
    BSTSmallArray<BSGFxObject, 5> ItemDataPoolA;  // 0x5e0
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;  // 0x708
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;  // 0x7e0
};
