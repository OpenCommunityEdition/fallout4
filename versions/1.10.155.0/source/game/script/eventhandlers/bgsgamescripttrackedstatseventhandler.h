#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
struct TESTrackedStatsEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { class TrackedStatsEventHandler; }
namespace GameScript { namespace Internal { class StatsEventList; }}

namespace GameScript {

class TrackedStatsEventHandler : public BSTSingletonSDM<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESTrackedStatsEvent> {
    TrackedStatsEventHandler(const GameScript::TrackedStatsEventHandler &);
public:
    TrackedStatsEventHandler();
    virtual ~TrackedStatsEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, unsigned short aLoadedVersion, const BSStorage & aStorage, bool & arDataValid);
    bool RegisterObjForEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject, const BSFixedString & aStat, int aThreshold);
    void UnregisterObjForEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject, const BSFixedString & aStat);
    void UnregisterForAllStatEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject);
    virtual BSEventNotifyControl ProcessEvent(const TESTrackedStatsEvent &, BSTEventSource<TESTrackedStatsEvent> *);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::TrackedStatsEventHandler & operator=(const GameScript::TrackedStatsEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x10
    BSSpinLock TrackedStatsLock;  // 0x18
    BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegisteredObjects;  // 0x20
};

}  // namespace GameScript
