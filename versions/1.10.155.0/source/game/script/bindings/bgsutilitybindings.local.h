#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
namespace BSPerfBudget { struct FrameCaptured; }
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

namespace {

class FrameRateReporter : public BSTEventSink<BSPerfBudget::FrameCaptured> {
public:
    FrameRateReporter(unsigned int, unsigned int, BSScript::IVirtualMachine *);
    virtual ~FrameRateReporter();
    virtual BSEventNotifyControl ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *);
private:
    static const unsigned int uiStringSizeC;
    char arOutput[1024];
    unsigned int uiCurrStringPos;
    unsigned int uiFramesRemaining;
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

class FrameRateCapture : public BSTEventSink<BSPerfBudget::FrameCaptured>, public BSTSingletonImplicit<FrameRateCapture> {
public:
    FrameRateCapture();
    void StartFrameRateCapture();
    void EndFrameRateCapture();
    float GetAverage() const;
    float QMin() const;
    float QMax() const;
    virtual BSEventNotifyControl ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *);
private:
    unsigned int uiFramesCaptured;
    float fMinFrameRate;
    float fMaxFrameRate;
    float fTotalTime;
};

class CellFootprintCapture : public BSTSingletonImplicit<CellFootprintCapture> {
public:
    CellFootprintCapture();
    BSFixedString GetCurrentMemory();
    bool OverBudget(unsigned int);
    BSFixedString GetCurrentBudget(unsigned int);
    BSFixedString GetBudgetLimit(unsigned int);
    static unsigned int GetBudgetCount();
private:
    unsigned __int64 uiBudgetTotals[21];
};

}  // namespace

}  // namespace GameScript
