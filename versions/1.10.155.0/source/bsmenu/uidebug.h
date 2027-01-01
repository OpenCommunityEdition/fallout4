#pragma once
#include "bscore/bstcachedcalculation.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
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

// A variable for the cached result of a lambda. The name of the macro is not the original's: debug information has no macros.
//
//     UI_DEBUG_CALCULATION(spPickRef, [&]() { return TESObjectREFRPtr(hPickRef()); });
#define UI_DEBUG_CALCULATION(name, ...) auto name = ConstructCachedCalculation(__VA_ARGS__)
