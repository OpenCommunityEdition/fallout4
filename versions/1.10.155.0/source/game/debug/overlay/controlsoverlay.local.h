#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"

class IBSGraphWidget;
class IBSTextWidget;

class ControlsOverlay : public BasicOverlay {
public:
    struct ControlSchemeData {
        IBSGraphWidget *pMagnitudeGraph;
        BSTArray<BSTPoint2<float> > BaseMagnitudeHistory;
        BSTArray<BSTPoint2<float> > ProcessedMagnitudeHistory;
    };
    ControlsOverlay();
    virtual ~ControlsOverlay();
    virtual void Update();
    static const BSFixedString NameS;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const float fHistorySec;
    static const unsigned int uiLookPosNumFrames;
    IBSGraphWidget *pLookPosGraph;
    BSTArray<BSTPoint2<float> > LookPosHistory;
    IBSTextWidget *pInputText;
    BSTArray<ControlSchemeData> SchemeData;
    const unsigned int uiNumControlSchemes;
};
