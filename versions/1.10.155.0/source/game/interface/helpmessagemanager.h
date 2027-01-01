#pragma once
#include <float.h>
#include <limits.h>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bsfixedstring.h"

class BGSLoadGameBuffer;
class BGSMessage;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class ControlsRemappedEvent;
class HelpMessageManager;
class InputEvent;
template <class T> class BSTEventSource;
template <class T> class BSTOptional;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class HelpMessageManager : public BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver,
        public BSTEventSink<ControlsRemappedEvent> {
public:
    class Data {
        friend class HelpMessageManager;

    public:
        Data()
            : pMessageForm(nullptr), fDuration(FLT_MAX), fInterval(FLT_MAX), fTimeElapsed(0.0f), uiShowingsLeft(UINT_MAX), iGroup(NO_GROUP),
              bActive(true), bGenerateCompletionEvent(true) {}

        Data(const BGSMessage *apMsg, const BSFixedString &arEvent, float afDuration, float afInterval, int aiMaxTimes,
             const BSFixedString &arContext, int aiGroup);
        void GetConvertedDescriptionFromMessageForm();
        bool operator==(const BGSMessage *arString) const { return pMessageForm == arString; }
        bool operator==(const BSFixedString &arString) const { return strEvent == arString; }
        bool IsInContext() const;
        unsigned int QMessageConversionFailures() const { return uiMessageConversionFailures; }
    protected:
        HelpMessageManager::Data &operator=(const HelpMessageManager::Data &);
        void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
        void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    private:
        const BGSMessage *pMessageForm;
        BSFixedString strEvent;
        BSFixedString strMsg;
        BSFixedString strContext;
        float fDuration;
        float fInterval;
        float fTimeElapsed;
        unsigned int uiShowingsLeft;
        unsigned int uiMessageConversionFailures;
        int iGroup;
        bool bActive;
        bool bGenerateCompletionEvent;
    };
    HelpMessageManager() : uiCurrentMessageIndex(UINT_MAX), iCurrentMessageGroup(NO_GROUP), QueueRefreshDescriptions(false) {}
    void AddHelpMessage(const BGSMessage *apMessage, const BSFixedString &arEvent, float afDuration, float afInterval, int aiMaxTimes,
                        const BSFixedString &arContext, int aiGroup);
    void ResetHelpMessage(const BSFixedString &arEvent);
    void DeactivateHelpMessage(const BGSMessage *apMessage);
    void ClearHelpMessages();
    void UpdateHelpMessages(BSTOptional<BSFixedString> &arOutMessage);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
protected:
    virtual void PerformInputProcessing(const InputEvent *apQueueHead);
    void ShowHelpMessage(unsigned int auiIndex);
    void EndCurrentShowing();
    void DeactivateMessageIndex(unsigned int auiIndex);

    template <class T>
    unsigned int FindDataAndPreventCompletionEvent(const T &arKey) {
        BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
        unsigned int uiIndex = Find(ActiveArray, arKey);
        if (uiIndex < ActiveArray.QSize())
            ActiveArray[uiIndex].bGenerateCompletionEvent = false;
        return uiIndex;
    }

private:
    virtual BSEventNotifyControl ProcessEvent(const ControlsRemappedEvent &, BSTEventSource<ControlsRemappedEvent> *);
public:
    static const int NO_GROUP = 0;
private:
    BSTArray<HelpMessageManager::Data> ActiveArray;
    unsigned int uiCurrentMessageIndex;
    int iCurrentMessageGroup;
    BSSpinLock HelpMessageArrayLock;
    bool QueueRefreshDescriptions;
};
