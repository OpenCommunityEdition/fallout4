#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsguioverlay.h"

class IBSTextWidget;

class DebugProcessMemoryProblemOverlay : public BSGUIOverlay, public BSTEventSink<MemoryManagement::PMPEvent>, public BSTSingletonSDM<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer> {
public:
    DebugProcessMemoryProblemOverlay();
    virtual void Update();
    virtual BSEventNotifyControl ProcessEvent(const MemoryManagement::PMPEvent &, BSTEventSource<MemoryManagement::PMPEvent> *);
    bool QVisible() const;
    void IncrementHideTime();
protected:
    void FadeStatus();
    void SetStatus();
    IBSTextWidget *pText;
    unsigned int uiPMPEventColor;
    const unsigned int uiredValue;
    const unsigned int uigreenValue;
    float fElapsedTime;
    bool bFinished;
    bool bBeginHide;
};
