#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class TESImageSpaceModifier;
class UIBlurManager;
struct BlurEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace DefaultObjectsReadyEvent { struct Event; }

class UIBlurManager : public BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<DefaultObjectsReadyEvent::Event>, public BSTEventSink<BlurEvent> {
public:
    UIBlurManager();
    virtual ~UIBlurManager();
    virtual BSEventNotifyControl ProcessEvent(const BlurEvent &, BSTEventSource<BlurEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const DefaultObjectsReadyEvent::Event &, BSTEventSource<DefaultObjectsReadyEvent::Event> *);
    bool QBlurActive() const;
    void StartSaveGame();
    void EndSaveGame();
protected:
    void IncrementBlurCount();
    void DecrementBlurCount();
    TESImageSpaceModifier * pBlurEffect;  // 0x18
    unsigned int uiBlurCount;  // 0x20
};
