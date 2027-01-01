#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bsttuple.h"
#include "bsscript/bsscriptstack.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSLog;
template <class T, class U> struct BSTTuple;

namespace BSScript {
class Variable;
}

namespace BSScript {
namespace Internal {
class IFuncCallQuery;
}}

namespace GameScript {
class Profiler;
}

namespace GameScript {
namespace Internal {
class IProfileCallQuery;
}}

namespace GameScript {

namespace Internal {

class IProfileCallQuery {
public:
    virtual void GetSelfVariable(BSScript::Variable &) const = 0;
    virtual const BSFixedString &GetScriptName() const = 0;
    virtual const BSFixedString &GetStateName() const = 0;
    virtual const BSFixedString &GetFunctionName() const = 0;
};

}  // namespace Internal

class Profiler : public BSScript::IProfilePolicy {
public:
    typedef BSTTuple<BSFixedString, unsigned __int64> StackRootInfo;
private:
    Profiler(const Profiler &);
public:
    Profiler() : pGlobalProfilingLog(0) {}
    virtual ~Profiler();
    void DropAllRunningData();
    void GlobalProfiling(bool abProfile);
    bool IsGlobalProfiling() const;
    void RegisterStackForProfile(unsigned int auiStackID);
    void UnregisterStackForProfile(unsigned int auiStackID);
    void RegisterStackRootForProfile(const BSFixedString &aScriptName, unsigned __int64 aObject);
    void UnregisterStackRootForProfile(const BSFixedString &aScriptName, unsigned __int64 aObject);
    void RegisterScriptForProfile(const BSFixedString &asScriptName);
    void UnregisterScriptForProfile(const BSFixedString &asScriptName);
    void RegisterObjectForProfile(unsigned __int64 ahCObj);
    void UnregisterObjectForProfile(unsigned __int64 ahCObj);
    void HandleObjectMove(unsigned __int64 holdHandle, unsigned __int64 hnewHandle);
    void VMPaused(bool aPaused);
protected:
    virtual void StackFramePushQueued(unsigned int aStackID, unsigned int aFrameNumber,
                                      const BSTSmartPointer<BSScript::Internal::IFuncCallQuery> &aFuncCallQuery);
    virtual void StackFramePushed(unsigned int aStackID, unsigned int aFrameNumber, const BSScript::Variable &aSelf,
                                  const BSFixedString &aScriptName, const BSFixedString &aStateName, const BSFixedString &aFunctionName);
    virtual void StackFramePopQueued(unsigned int auiStackID, unsigned int auiFrameNumber, const BSScript::Variable &akSelf,
                                     const BSFixedString &asScriptName, const BSFixedString &asStateName,
                                     const BSFixedString &asFunctionName);
    virtual void StackFramePopped(unsigned int auiStackID, unsigned int auiFrameNumber, const BSScript::Variable &akSelf,
                                  const BSFixedString &asScriptName, const BSFixedString &asStateName, const BSFixedString &asFunctionName);
private:
    Profiler &operator=(const Profiler &);
    bool MatchesStackRoots(const Internal::IProfileCallQuery &aQuery) const;
    void EvaluateStackMessage(const char *asPrefix, unsigned int auiStackID, unsigned int auiFrameNumber,
                              Internal::IProfileCallQuery *apQuery);
    void CreateLogEntry(const char *asPrefix, unsigned int auiStackID, unsigned int auiFrameNumber, const BSScript::Variable &akSelf,
                        const BSFixedString &asScriptName, const BSFixedString &asStateName, const BSFixedString &asFunctionName,
                        char *& arpLogEntry);
    mutable BSSpinLock kDataLock;
    BSLog *pGlobalProfilingLog;
    BSTHashMap<unsigned int, BSLog *, BSTDefaultScatterTable> kWatchedStacks;
    BSTHashMap<BSFixedString, BSLog *, BSTDefaultScatterTable> kWatchedScripts;
    BSTHashMap<unsigned __int64, BSLog *, BSTDefaultScatterTable> kWatchedObjects;
    BSTArray<BSTTuple<BSFixedString, unsigned __int64>> WatchedStackRoots;
    BSTimer ktimer;
};

}  // namespace GameScript
