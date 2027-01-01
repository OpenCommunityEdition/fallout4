#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class IDebugText;

class DebugTextNpcAi : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextNpcAi(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    void RenderPlayerInfo(IDebugText *apDebugText);
    void RenderCameraInfo(IDebugText *apDebugText);
    void RenderReferenceInfo(IDebugText *apDebugText);
    void RenderPackageInfo(IDebugText *apDebugText, Actor *apActor);
    void PrintInformationForScene(IDebugText *apDebugText, Actor *apActor);
    void PrintOpsMeterInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify);
    void PrintProcessListInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify);
    static const char *const pDayOfTheWeek[7];
    static const char *const PathingStatusStrings[4];
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
