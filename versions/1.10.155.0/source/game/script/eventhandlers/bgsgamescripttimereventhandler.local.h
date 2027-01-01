#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscrapfunction.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamevm.h"

namespace BSScript {
class Object;
}

namespace GameScript {
namespace Internal {
class ScriptTimer;
}}

namespace GameScript {

namespace Internal {

class ScriptTimer : public BSIntrusiveRefCounted {
    ScriptTimer(const ScriptTimer &);
public:
    ScriptTimer(unsigned int auiTargetTime, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject)
        : uiTargetTime(auiTargetTime), uiTimerID(auiTimerID), pObject(apObject) {}

    template <class TimeConversion>
    void DumpToLogIfMatches(const char *apLinePrefix, const char *apType, const char *apUnits, unsigned __int64 aObject,
                            const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger, const TimeConversion &aTimeConversion) const {
        if (pObject && pObject->GetHandle() == aObject) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *pObject)) {
                arLogger.PostError(
                    [apLinePrefix, apType, apUnits, &aTimeConversion, this](BSFixedString &arMessage) {
                        const float fConvertedTime = aTimeConversion(uiTargetTime);

                        char pObjectName[1024];
                        pObject->CastToString(pObjectName, sizeof(pObjectName), false);

                        BSStaticStringT<1024> buffer;
                        buffer.SPrintF("%s%s %s timer (ID %u) with %.2f %s left", apLinePrefix, pObjectName, apType, uiTimerID,
                                       fConvertedTime, apUnits);
                        arMessage << buffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_INFO);
            }
        }
    }

private:
    ScriptTimer &operator=(const ScriptTimer &);
public:
    unsigned int uiTargetTime;
    unsigned int uiTimerID;
    BSTSmartPointer<BSScript::Object> pObject;
};

}  // namespace Internal

namespace {

class FindTimerItemWithObjectAndIDFunctor {
    FindTimerItemWithObjectAndIDFunctor(const FindTimerItemWithObjectAndIDFunctor &);
public:
    FindTimerItemWithObjectAndIDFunctor(unsigned int, const BSScript::Object &);

    bool operator()(const BSTSmartPointer<Internal::ScriptTimer> &apItem) const {
        bool bObjectMatches = apItem->pObject == &TargetObj && apItem->uiTimerID == uiTimerID;
        bFound = bFound || bObjectMatches;
        return bObjectMatches;
    }

    bool QFound() const;
private:
    FindTimerItemWithObjectAndIDFunctor &operator=(const FindTimerItemWithObjectAndIDFunctor &);
    const BSScript::Object &TargetObj;
    const unsigned int uiTimerID;
    mutable bool bFound;
};

class RemoveTimerItemWithObjectFunctor {
    RemoveTimerItemWithObjectFunctor(const RemoveTimerItemWithObjectFunctor &);
public:
    RemoveTimerItemWithObjectFunctor(const BSScript::Object &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Internal::ScriptTimer> &, bool &) const;
private:
    RemoveTimerItemWithObjectFunctor &operator=(const RemoveTimerItemWithObjectFunctor &);
    const BSScript::Object &TargetObj;
};

class ScriptTimerRelayFunctor {
    ScriptTimerRelayFunctor(const ScriptTimerRelayFunctor &);
public:
    ScriptTimerRelayFunctor(const BSScript::Object &aTargetObject,
                            const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aRelayFunctor,
                            bool aIsGameTime)
        : TargetObject(aTargetObject), RelayFunctor(aRelayFunctor), IsGameTime(aIsGameTime) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<Internal::ScriptTimer> &apTimer) {
        BSContainer::ForEachResult eRetVal = BSContainer::Continue;
        if (apTimer && apTimer->pObject == &TargetObject) {
            float fTimeLeft;
            if (IsGameTime) {
                const unsigned int uiGameTimeLeft = apTimer->uiTargetTime - GameVM::QInstance().GetCurrentVMGameTime();
                const float fTimeInDays = uiGameTimeLeft * 0.001f;
                fTimeLeft = fTimeInDays * 24.0f;
            } else {
                const unsigned int uiRealTimeLeft = apTimer->uiTargetTime - GameVM::QInstance().GetCurrentVMTime();
                fTimeLeft = uiRealTimeLeft * 0.001f;
            }
            eRetVal = RelayFunctor.Functor(apTimer->uiTimerID, fTimeLeft);
        }
        return eRetVal;
    }

private:
    ScriptTimerRelayFunctor &operator=(const ScriptTimerRelayFunctor &);
    const BSScript::Object &TargetObject;
    const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &RelayFunctor;
    bool IsGameTime;
};

}  // namespace

}  // namespace GameScript
