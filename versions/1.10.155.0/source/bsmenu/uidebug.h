#pragma once
#include "bscore/bstcachedcalculation.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorycontexttracker.h"
#include "bssystem/bsfixedstring.h"
#endif

namespace nsUIDebug {

class UIDebugLogger_NoOp {
public:
    void SendDebugLogEvent() {}
    void ClearLogStrings() {}
};

#ifdef BETAVERSION
template <class T>
struct OverlayEventT {
    OverlayEventT(const BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> &arMessages) : pMessages(&arMessages) {}
    const BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> *pMessages;
};

template <class T>
class UIDebugLoggerT {
public:
    UIDebugLoggerT() {}

    ~UIDebugLoggerT() {
        ClearLogStrings();
        BSTGlobalEvent::Notify(T(LogStringsArena));
    }

    void SendDebugLogEvent() {
        BSTGlobalEvent::Notify(T(LogStringsArena));
        ClearLogStrings();
    }

    void ClearLogStrings() { LogStringsArena.Clear(false); }
protected:
    void AddLine(const char *apLine);
    void PrintStringArray(const char *asHeader, const char *asEmptyText, const char *asSeperator, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arkStringArray);
    BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> LogStringsArena;
};
#endif

}  // namespace nsUIDebug

#ifdef BETAVERSION
#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSMenu/UIDebug.h"

namespace nsUIDebug {

template <class T>
class DebugStringMaker : public BSStaticStringT<384> {
public:
    DebugStringMaker(const T &arVar) { ValueToString(arVar); }

private:
    void ValueToString(const T &);
};

// Below the class: inside it, the specializations of the sources would only come into being where they are used.
template <class T>
void DebugStringMaker<T>::ValueToString(const T &) {
    Set("[no debug string]");
}

template <>
void DebugStringMaker<bool>::ValueToString(const bool &arVar);
template <>
void DebugStringMaker<float>::ValueToString(const float &arVar);
template <>
void DebugStringMaker<int>::ValueToString(const int &arVar);
template <>
void DebugStringMaker<unsigned int>::ValueToString(const unsigned int &arVar);
template <>
void DebugStringMaker<const char *>::ValueToString(const char *const &arVar);
template <>
void DebugStringMaker<BSString>::ValueToString(const BSString &arVar);
template <>
void DebugStringMaker<BSFixedString>::ValueToString(const BSFixedString &arVar);
template <>
void DebugStringMaker<BSFixedStringCS>::ValueToString(const BSFixedStringCS &arVar);

template <class T>
DebugStringMaker<T> ConstructDebugStringMaker(const T &arVar) {
    return DebugStringMaker<T>(arVar);
}

// A cached calculation that writes its result to the log when it is calculated.
template <class T, class U>
class CalculationLogger {
public:
    typedef typename BSTCachedCalculation<T>::ValueType ValueType;

    CalculationLogger(const T &aFunctor, const char *apVarName, U &arLogStrings)
        : EvaluatorInstance(aFunctor), pLogger(&arLogStrings), pVarName(apVarName) {}

    ValueType &operator()() {
        AutoMemContext tempMemContext32(MC_DEBUG_SYSTEM, false, BS_FILE, 171);
        const bool logResult = !EvaluatorInstance.QHasCachedValue();
        ValueType &rResult = EvaluatorInstance();
        if (logResult) {
            BSStaticStringT<384> logstring;
            auto valstring = ConstructDebugStringMaker(rResult);
            logstring.SPrintF("%s = %s", pVarName, valstring.QString());
            pLogger->Add(std::move(logstring));
        }
        return rResult;
    }

private:
    BSTCachedCalculation<T> EvaluatorInstance;
    U *pLogger;
    const char *pVarName;
    const char *pExpression;
};

template <class T, class U>
CalculationLogger<T, U> MakeCalculationLogger(const T &aFunctor, const char *apVarName, U &arLogStrings) {
    return CalculationLogger<T, U>(aFunctor, apVarName, arLogStrings);
}

}  // namespace nsUIDebug
#endif

// A variable for the cached result of a lambda, in a class that derives from one of the loggers. The name of the macro is not the original's:
// debug information has no macros.
//
//     UI_DEBUG_CALCULATION(spPickRef, [&]() { return TESObjectREFRPtr(hPickRef()); });
#ifdef BETAVERSION
#define UI_DEBUG_CALCULATION(name, ...) auto name = nsUIDebug::MakeCalculationLogger(__VA_ARGS__, #name, LogStringsArena)
#else
#define UI_DEBUG_CALCULATION(name, ...) auto name = ConstructCachedCalculation(__VA_ARGS__)
#endif
