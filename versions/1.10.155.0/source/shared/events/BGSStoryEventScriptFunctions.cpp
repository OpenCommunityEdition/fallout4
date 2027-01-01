#include "shared/events/bgsstoryeventscriptfunctions.h"

extern const char *pEventDataFunctionNames[4];

const char *BGSStoryEventScriptFunctions::QFunctionName(BGSStoryEventScriptFunctions::FUNCTION aeFunction) {
    return pEventDataFunctionNames[aeFunction];
}
