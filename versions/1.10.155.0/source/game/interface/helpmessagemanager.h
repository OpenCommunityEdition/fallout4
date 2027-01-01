#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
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

class HelpMessageManager : public BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSink<ControlsRemappedEvent> {
public:
    class Data {
    public:
        Data();
        Data(const BGSMessage * apMsg, const BSFixedString & arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString & arContext, int aiGroup);
        void GetConvertedDescriptionFromMessageForm();
        bool operator==(const BGSMessage * arString) const;
        bool operator==(const BSFixedString & arString) const;
        bool IsInContext() const;
        unsigned int QMessageConversionFailures() const;
    protected:
        HelpMessageManager::Data & operator=(const HelpMessageManager::Data &);
        void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
        void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    private:
        const BGSMessage * pMessageForm;  // 0x0
        BSFixedString strEvent;  // 0x8
        BSFixedString strMsg;  // 0x10
        BSFixedString strContext;  // 0x18
        float fDuration;  // 0x20
        float fInterval;  // 0x24
        float fTimeElapsed;  // 0x28
        unsigned int uiShowingsLeft;  // 0x2c
        unsigned int uiMessageConversionFailures;  // 0x30
        int iGroup;  // 0x34
        bool bActive;  // 0x38
        bool bGenerateCompletionEvent;  // 0x39
    };
    HelpMessageManager();
    void AddHelpMessage(const BGSMessage * apMessage, const BSFixedString & arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString & arContext, int aiGroup);
    void ResetHelpMessage(const BSFixedString & arEvent);
    void DeactivateHelpMessage(const BGSMessage * apMessage);
    void ClearHelpMessages();
    void UpdateHelpMessages(BSTOptional<BSFixedString> & arOutMessage);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
protected:
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    void ShowHelpMessage(unsigned int auiIndex);
    void EndCurrentShowing();
    void DeactivateMessageIndex(unsigned int auiIndex);
private:
    virtual BSEventNotifyControl ProcessEvent(const ControlsRemappedEvent &, BSTEventSource<ControlsRemappedEvent> *);
public:
    static const int NO_GROUP;
private:
    BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator> ActiveArray;  // 0x20
    unsigned int uiCurrentMessageIndex;  // 0x38
    int iCurrentMessageGroup;  // 0x3c
    BSSpinLock HelpMessageArrayLock;  // 0x40
    bool QueueRefreshDescriptions;  // 0x48
};
