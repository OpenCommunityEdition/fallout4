#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSStorage;
struct BSPathEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }
namespace GameScript { class PathingCallbackMgr; }
namespace GameScript { namespace Internal { class LatentPathingCallback; }}

namespace GameScript {

namespace Internal {

class LatentPathingCallback {
public:
    LatentPathingCallback(unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    LatentPathingCallback();
    void ResumeLatent(bool abResult) const;
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
private:
    unsigned int uiStackID;  // 0x0
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x8
};

}  // namespace Internal

class PathingCallbackMgr : public BSTSingletonSDM<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<BSPathEvent> {
public:
    PathingCallbackMgr();
    virtual ~PathingCallbackMgr();
    bool AddLatent(unsigned int auiUniqueID, BSScript::IVirtualMachine * apVM, unsigned int auiStackID);
    bool SaveGame(BSStorage & arkStorage) const;
    bool LoadGame(const BSStorage & akStorage);
    void DropAllRunningData();
private:
    virtual BSEventNotifyControl ProcessEvent(const BSPathEvent &, BSTEventSource<BSPathEvent> *);
    BSSpinLock kLatentCallsLock;  // 0xc
    BSTHashMap<unsigned int, GameScript::Internal::LatentPathingCallback, BSTDefaultScatterTable> LatentCalls;  // 0x18
};

}  // namespace GameScript
