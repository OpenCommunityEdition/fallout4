#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bslog.h"
#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamescriptprofiler.local.h"
#include "game/script/bgsgamevm.h"

#include <ctype.h>
#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptProfiler.cpp"

namespace GameScript { namespace {

const BSFixedString sUnknownStateC("??");
const BSFixedString sNoneC("None");

// Makes a name fit for a file: not too long, and nothing but letters, digits and underscores.
void FixupFilename(char *asFilenameBuffer, unsigned int auiStrLen) {
    if (auiStrLen >= 36) {
        asFilenameBuffer[36] = '\0';
        auiStrLen = 36;
    }
    for (unsigned int uiCurChar = 0; uiCurChar < auiStrLen; ++uiCurChar) {
        if (asFilenameBuffer[uiCurChar] != '_' && !isalnum(asFilenameBuffer[uiCurChar]))
            asFilenameBuffer[uiCurChar] = '_';
    }
}

RawProfileCallQuery::RawProfileCallQuery(const BSScript::Variable &akSelf, const BSFixedString &asScriptName, const BSFixedString &asStateName,
                                         const BSFixedString &asFunctionName)
    : kSelfVar(akSelf), sScriptName(asScriptName), sStateName(asStateName), sFunctionName(asFunctionName) {}

void RawProfileCallQuery::GetSelfVariable(BSScript::Variable &arSelf) const {
    arSelf = kSelfVar;
}

const BSFixedString &RawProfileCallQuery::GetScriptName() const {
    return sScriptName;
}

const BSFixedString &RawProfileCallQuery::GetStateName() const {
    return sStateName;
}

const BSFixedString &RawProfileCallQuery::GetFunctionName() const {
    return sFunctionName;
}

const BSFixedString sUninitializedC("<uninitialized>");

ProfileCallQueryTranslator::ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery> &akQuery)
    : kQuery(akQuery), bQueryCalled(false), sScriptName(sUninitializedC), sStateName(sUninitializedC), sFunctionName(sUninitializedC) {}

void ProfileCallQueryTranslator::GetSelfVariable(BSScript::Variable &arSelf) const {
    CallQuery();
    arSelf = kSelfVar;
}

const BSFixedString &ProfileCallQueryTranslator::GetScriptName() const {
    CallQuery();
    return sScriptName;
}

const BSFixedString &ProfileCallQueryTranslator::GetStateName() const {
    CallQuery();
    return sStateName;
}

const BSFixedString &ProfileCallQueryTranslator::GetFunctionName() const {
    CallQuery();
    return sFunctionName;
}

// Asks for the call only when something wants to know it.
void ProfileCallQueryTranslator::CallQuery() const {
    if (!bQueryCalled && kQuery) {
        bQueryCalled = true;
        BSScript::Internal::IFuncCallQuery::CallType eCallType;
        BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
        BSScrapArray<BSScript::Variable> akArgs;
        if (kQuery->GetFunctionCallInfo(eCallType, pObjType, sFunctionName, kSelfVar, akArgs)) {
            sScriptName = pObjType->QName();
            sStateName = sUnknownStateC;
        }
    }
}

}}  // namespace GameScript

namespace GameScript {

Profiler::~Profiler() {
    DropAllRunningData();
}

void Profiler::DropAllRunningData() {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    delete pGlobalProfilingLog;
    pGlobalProfilingLog = 0;
    kWatchedStacks.ClearEach(BSContainer::HashMapDeleter<unsigned int, BSLog *>());
    kWatchedScripts.ClearEach(BSContainer::HashMapDeleter<BSFixedString, BSLog *>());
    kWatchedObjects.ClearEach(BSContainer::HashMapDeleter<unsigned __int64, BSLog *>());
    WatchedStackRoots.Clear(true);
}

void Profiler::GlobalProfiling(bool abProfile) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    if (abProfile) {
        if (!pGlobalProfilingLog)
            pGlobalProfilingLog = new BSLog("Global", "Logs/Script/Profiling", false, 4, 2048);
    } else {
        delete pGlobalProfilingLog;
        pGlobalProfilingLog = 0;
    }
}

bool Profiler::IsGlobalProfiling() const {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    return pGlobalProfilingLog != 0;
}

void Profiler::RegisterStackForProfile(unsigned int auiStackID) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    BSLog *pLog;
    if (!kWatchedStacks.GetAt(auiStackID, pLog) || !pLog) {
        char sLogNameBuffer[260];
        BSsprintf(sLogNameBuffer, sizeof(sLogNameBuffer), "Stack_%u", auiStackID);
        FixupFilename(sLogNameBuffer, static_cast<unsigned int>(BSstrlen(sLogNameBuffer)));
        pLog = new BSLog(sLogNameBuffer, "Logs/Script/Profiling", false, 4, 2048);
        kWatchedStacks.SetAt(auiStackID, pLog);

        BSStaticStringT<37> sBuffer;
        sBuffer.SPrintF("%I64u^START^%u", ktimer.GetHighPrecisionTickCountMicroseconds(), auiStackID);
        pLog->WriteEntry(sBuffer.QString(), false);
    }
}

void Profiler::UnregisterStackForProfile(unsigned int auiStackID) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    BSLog *pLog;
    if (kWatchedStacks.GetAt(auiStackID, pLog)) {
        if (pLog) {
            BSStaticStringT<36> sBuffer;
            sBuffer.SPrintF("%I64u^DONE^%u", ktimer.GetHighPrecisionTickCountMicroseconds(), auiStackID);
            pLog->WriteEntry(sBuffer.QString(), false);
            delete pLog;
        }
        kWatchedStacks.Remove(auiStackID);
    }
}

void Profiler::RegisterStackRootForProfile(const BSFixedString &aScriptName, unsigned __int64 aObject) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    AddUnique(WatchedStackRoots, StackRootInfo(aScriptName, aObject));
}

void Profiler::UnregisterStackRootForProfile(const BSFixedString &aScriptName, unsigned __int64 aObject) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    WatchedStackRoots.ConditionalRemove([&aScriptName, aObject](const StackRootInfo &arRoot, bool &arbRemove) -> BSContainer::ForEachResult {
        arbRemove = arRoot.First == aScriptName && arRoot.Second == aObject;
        return arbRemove ? BSContainer::Stop : BSContainer::Continue;
    });
}

void Profiler::RegisterScriptForProfile(const BSFixedString &asScriptName) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    BSLog *pLog;
    if (!kWatchedScripts.GetAt(asScriptName, pLog) || !pLog) {
        char sLogNameBuffer[260];
        BSsprintf(sLogNameBuffer, sizeof(sLogNameBuffer), "Script_%s", static_cast<const char *>(asScriptName));
        FixupFilename(sLogNameBuffer, static_cast<unsigned int>(BSstrlen(sLogNameBuffer)));
        pLog = new BSLog(sLogNameBuffer, "Logs/Script/Profiling", false, 4, 2048);
        kWatchedScripts.SetAt(asScriptName, pLog);
    }
}

void Profiler::UnregisterScriptForProfile(const BSFixedString &asScriptName) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    BSLog *pLog;
    if (kWatchedScripts.GetAt(asScriptName, pLog)) {
        delete pLog;
        kWatchedScripts.Remove(asScriptName);
    }
}

void Profiler::RegisterObjectForProfile(unsigned __int64 ahCObj) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    if (ahCObj != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        BSAutoLock<BSSpinLock> kLock(kDataLock);
        BSLog *pLog;
        if (!kWatchedObjects.GetAt(ahCObj, pLog) || !pLog) {
            BSFixedString sObjName;
            pVM->GetObjectHandlePolicy().ConvertHandleToString(ahCObj, sObjName);

            unsigned int uiBufferSize = static_cast<unsigned int>(BSstrlen(static_cast<const char *>(sObjName))) + 5;
            char *sBuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
            BSsprintf(sBuffer, uiBufferSize, "Obj_%s", static_cast<const char *>(sObjName));
            FixupFilename(sBuffer, uiBufferSize - 1);

            pLog = new BSLog(sBuffer, "Logs/Script/Profiling", false, 4, 2048);
            kWatchedObjects.SetAt(ahCObj, pLog);
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(sBuffer);
        }
    }
}

void Profiler::UnregisterObjectForProfile(unsigned __int64 ahCObj) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    BSLog *pLog;
    if (kWatchedObjects.GetAt(ahCObj, pLog)) {
        delete pLog;
        kWatchedObjects.Remove(ahCObj);
    }
}

void Profiler::HandleObjectMove(unsigned __int64 holdHandle, unsigned __int64 hnewHandle) {
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    BSLog *pLog;
    if (kWatchedObjects.GetAt(holdHandle, pLog)) {
        if (pLog)
            kWatchedObjects.SetAt(hnewHandle, pLog);
        kWatchedObjects.Remove(holdHandle);
    }
}

void Profiler::VMPaused(bool aPaused) {
    char *sLogLine = 0;
    const char *pTagString = aPaused ? "VM_PAUSE" : "VM_RESUME";

    // the line is made for the first log that wants it
    auto logEvent = [&sLogLine, &pTagString, this](BSLog *apLog) {
        if (!sLogLine) {
            unsigned int uiBufferSize = static_cast<unsigned int>(BSstrlen(pTagString)) + 22;
            sLogLine = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
            BSsprintf(sLogLine, uiBufferSize, "%I64u^%s", ktimer.GetHighPrecisionTickCountMicroseconds(), pTagString);
        }
        apLog->WriteEntry(sLogLine, false);
    };

    {
        BSAutoLock<BSSpinLock> kLock(kDataLock);
        if (pGlobalProfilingLog)
            logEvent(pGlobalProfilingLog);

        kWatchedStacks.ForEach([&logEvent](unsigned int, BSLog *apLog) -> BSContainer::ForEachResult {
            if (apLog)
                logEvent(apLog);
            return BSContainer::Continue;
        });
        kWatchedScripts.ForEach([&logEvent](const BSFixedString &, BSLog *apLog) -> BSContainer::ForEachResult {
            if (apLog)
                logEvent(apLog);
            return BSContainer::Continue;
        });
        kWatchedObjects.ForEach([&logEvent](unsigned __int64, BSLog *apLog) -> BSContainer::ForEachResult {
            if (apLog)
                logEvent(apLog);
            return BSContainer::Continue;
        });
    }

    if (sLogLine)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(sLogLine);
}

void Profiler::StackFramePushQueued(unsigned int aStackID, unsigned int aFrameNumber,
                                    const BSTSmartPointer<BSScript::Internal::IFuncCallQuery> &aFuncCallQuery) {
    ProfileCallQueryTranslator translator(aFuncCallQuery);
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    if (aFrameNumber == 0 && MatchesStackRoots(translator))
        RegisterStackForProfile(aStackID);
    EvaluateStackMessage("QUEUE_PUSH", aStackID, aFrameNumber, &translator);
}

void Profiler::StackFramePushed(unsigned int aStackID, unsigned int aFrameNumber, const BSScript::Variable &aSelf,
                                const BSFixedString &aScriptName, const BSFixedString &aStateName, const BSFixedString &aFunctionName) {
    RawProfileCallQuery query(aSelf, aScriptName, aStateName, aFunctionName);
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    if (aFrameNumber == 0 && MatchesStackRoots(query))
        RegisterStackForProfile(aStackID);
    EvaluateStackMessage("PUSH", aStackID, aFrameNumber, &query);
}

void Profiler::StackFramePopQueued(unsigned int auiStackID, unsigned int auiFrameNumber, const BSScript::Variable &akSelf,
                                   const BSFixedString &asScriptName, const BSFixedString &asStateName, const BSFixedString &asFunctionName) {
    RawProfileCallQuery kQuery(akSelf, asScriptName, asStateName, asFunctionName);
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    EvaluateStackMessage("QUEUE_POP", auiStackID, auiFrameNumber, &kQuery);
}

void Profiler::StackFramePopped(unsigned int auiStackID, unsigned int auiFrameNumber, const BSScript::Variable &akSelf,
                                const BSFixedString &asScriptName, const BSFixedString &asStateName, const BSFixedString &asFunctionName) {
    RawProfileCallQuery kQuery(akSelf, asScriptName, asStateName, asFunctionName);
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    EvaluateStackMessage("POP", auiStackID, auiFrameNumber, &kQuery);

    // the stack is done with its first frame
    BSLog *pLog;
    if (auiFrameNumber == 0 && kWatchedStacks.GetAt(auiStackID, pLog)) {
        kWatchedStacks.Remove(auiStackID);
        delete pLog;
    }
}

bool Profiler::MatchesStackRoots(const Internal::IProfileCallQuery &aQuery) const {
    bool bRetVal = false;
    if (WatchedStackRoots.QSize() > 0) {
        const BSFixedString ScriptName = aQuery.GetScriptName();

        BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        QGlobalScriptVM(spVM);
        const unsigned __int64 EmptyHandle = spVM->GetObjectHandlePolicy().EmptyHandle();

        BSScript::Variable Self;
        aQuery.GetSelfVariable(Self);
        BSTSmartPointer<BSScript::Object> spObj(BSScript::TypeTraits<const BSTSmartPointer<BSScript::Object> &>::ExtractFromVariable(Self, *spVM));
        const unsigned __int64 SelfHandle = spObj ? spObj->GetHandle() : EmptyHandle;

        WatchedStackRoots.ForEach([ScriptName, EmptyHandle, SelfHandle, &bRetVal](const StackRootInfo &arRoot) -> BSContainer::ForEachResult {
            if (arRoot.First == ScriptName) {
                // a root without an object stands for all of them
                bRetVal = arRoot.Second == EmptyHandle || arRoot.Second == SelfHandle;
            }
            return bRetVal ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bRetVal;
}

void Profiler::EvaluateStackMessage(const char *asPrefix, unsigned int auiStackID, unsigned int auiFrameNumber,
                                    Internal::IProfileCallQuery *apQuery) {
    char *sLogLine = 0;
    auto logEvent = [&sLogLine, &apQuery, this, &asPrefix, &auiStackID, &auiFrameNumber](BSLog *apLog) {
        if (!sLogLine) {
            BSScript::Variable Self;
            apQuery->GetSelfVariable(Self);
            CreateLogEntry(asPrefix, auiStackID, auiFrameNumber, Self, apQuery->GetScriptName(), apQuery->GetStateName(),
                           apQuery->GetFunctionName(), sLogLine);
        }
        apLog->WriteEntry(sLogLine, false);
    };

    BSLog *pLog;
    if (pGlobalProfilingLog)
        logEvent(pGlobalProfilingLog);
    if (kWatchedStacks.GetAt(auiStackID, pLog) && pLog)
        logEvent(pLog);
    if (kWatchedScripts.QSize() > 0) {
        BSFixedString sScriptName = apQuery->GetScriptName();
        if (kWatchedScripts.GetAt(sScriptName, pLog) && pLog)
            logEvent(pLog);
    }
    if (kWatchedObjects.QSize() > 0) {
        BSScript::Variable kSelf;
        apQuery->GetSelfVariable(kSelf);
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        QGlobalScriptVM(pVM);
        BSTSmartPointer<BSScript::Object> pObj(BSScript::TypeTraits<const BSTSmartPointer<BSScript::Object> &>::ExtractFromVariable(kSelf, *pVM));
        if (pObj && kWatchedObjects.GetAt(pObj->GetHandle(), pLog) && pLog)
            logEvent(pLog);
    }

    if (sLogLine)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(sLogLine);
}

void Profiler::CreateLogEntry(const char *asPrefix, unsigned int auiStackID, unsigned int auiFrameNumber, const BSScript::Variable &akSelf,
                              const BSFixedString &asScriptName, const BSFixedString &asStateName, const BSFixedString &asFunctionName,
                              char *&arpLogEntry) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    BSFixedString sObj(sNoneC);
    BSTSmartPointer<BSScript::Object> pObj(BSScript::TypeTraits<const BSTSmartPointer<BSScript::Object> &>::ExtractFromVariable(akSelf, *pVM));
    if (pObj)
        pObj->BoundCObjectToString(sObj);

    // the numbers have up to 20 and 10 digits; then the separators
    const unsigned int uiBufferSize =
        static_cast<unsigned int>(BSstrlen(asPrefix) + BSstrlen(static_cast<const char *>(sObj)) + BSstrlen(static_cast<const char *>(asScriptName)) +
                                  BSstrlen(static_cast<const char *>(asStateName)) + BSstrlen(static_cast<const char *>(asFunctionName)) + 48);
    arpLogEntry = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    BSsprintf(arpLogEntry, uiBufferSize, "%I64u^%s^%u^%u^%s^%s.%s.%s", ktimer.GetHighPrecisionTickCountMicroseconds(), asPrefix, auiStackID,
              auiFrameNumber, static_cast<const char *>(sObj), static_cast<const char *>(asScriptName), static_cast<const char *>(asStateName),
              static_cast<const char *>(asFunctionName));
}

}  // namespace GameScript
