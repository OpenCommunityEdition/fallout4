#include "game/debug/debugtextpages/debugtextperformancetiming.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern int iIdleSectionCount;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextPerformanceTiming, "Timing")

DebugTextPerformanceTiming::DebugTextPerformanceTiming(TESObjectREFR *) {
}

int DebugTextPerformanceTiming::GetNumSubPages() {
    return 3 - iIdleSectionCount / 20;
}
