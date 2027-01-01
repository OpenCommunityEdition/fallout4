#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class GameVM;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
struct TerminalMenuItemRunEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }
namespace GameScript { class FragmentEventHandler; class FragmentSystem; class HandlePolicy; }

namespace GameScript {

class FragmentEventHandler : public BSTSingletonSDM<GameScript::FragmentEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TerminalMenuItemRunEvent>, private BSTEventSink<TESPackageEvent>, private BSTEventSink<TESPerkEntryRunEvent>, private BSTEventSink<TESQuestStageEvent>, private BSTEventSink<TESSceneActionEvent>, private BSTEventSink<TESSceneEvent>, private BSTEventSink<TESScenePhaseEvent>, private BSTEventSink<TESTopicInfoEvent> {
    FragmentEventHandler(const GameScript::FragmentEventHandler & apGameVM);
public:
    FragmentEventHandler(GameVM * apGameVM);
    virtual ~FragmentEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    virtual BSEventNotifyControl ProcessEvent(const TESTopicInfoEvent &, BSTEventSource<TESTopicInfoEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESScenePhaseEvent &, BSTEventSource<TESScenePhaseEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSceneEvent &, BSTEventSource<TESSceneEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSceneActionEvent &, BSTEventSource<TESSceneActionEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStageEvent &, BSTEventSource<TESQuestStageEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESPerkEntryRunEvent &, BSTEventSource<TESPerkEntryRunEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESPackageEvent &, BSTEventSource<TESPackageEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TerminalMenuItemRunEvent &, BSTEventSource<TerminalMenuItemRunEvent> *);
private:
    GameScript::FragmentEventHandler & operator=(const GameScript::FragmentEventHandler &);
    GameVM & rGameVM;  // 0x48
    GameScript::FragmentSystem & rFragmentSystem;  // 0x50
    GameScript::HandlePolicy & rHandlePolicy;  // 0x58
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x60
};

}  // namespace GameScript
