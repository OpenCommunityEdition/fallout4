#pragma once
#include <functional>
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsscript/bsscriptevents.h"
#include "bsscript/bsscripterrorlogger.h"

class BSFixedString;

namespace PapyrusOverlayInternal {

class LogCache;

}  // namespace PapyrusOverlayInternal

class PapyrusLogDataStore : public BSTEventSink<BSScript::LogEvent>, public BSTSingletonSDM<PapyrusLogDataStore, BSTSingletonSDMOpStaticBuffer> {
    PapyrusLogDataStore(const PapyrusLogDataStore &);
public:
    PapyrusLogDataStore();
    virtual ~PapyrusLogDataStore();
    virtual BSEventNotifyControl ProcessEvent(const BSScript::LogEvent &, BSTEventSource<BSScript::LogEvent> *);
    void ForEach(const BSFixedString &asLogName,
                 const std::function<BSContainer::ForEachResult __cdecl(char const *,enum BSScript::ErrorLogger::Severity)> &aFunctor) const;
    void GetNextLog(const BSFixedString &asCurLog, BSFixedString &asNextLog) const;
    void GetPrevLog(const BSFixedString &asCurLog, BSFixedString &asPrevLog) const;
private:
    PapyrusLogDataStore &operator=(const PapyrusLogDataStore &);
    PapyrusOverlayInternal::LogCache *GetOrCreateLogCache(const BSFixedString &asLogName);
    const PapyrusOverlayInternal::LogCache *GetLogCache(const BSFixedString &asLogName) const;
    PapyrusOverlayInternal::LogCache *GetLogCache(const BSFixedString &asLogName);
    unsigned int FindLogCache(const BSFixedString &asLogName) const;
    mutable BSSpinLock DataLock;
    BSTArray<PapyrusOverlayInternal::LogCache *> LogCachesA;
};
