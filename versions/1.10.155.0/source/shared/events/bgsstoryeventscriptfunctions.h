#pragma once

class BGSStoryEvent;

class BGSStoryEventScriptFunctions {
public:
    enum FUNCTION {
        GET_IS_ID,
        IS_IN_LIST,
        GET_VALUE,
        HAS_KEYWORD,
        FUNCTION_COUNT,
    };
    static const char * QFunctionName(BGSStoryEventScriptFunctions::FUNCTION aeFunction);
    static unsigned int GetEventData(const BGSStoryEvent * apEvent, BGSStoryEventScriptFunctions::FUNCTION aeFunction, unsigned int auiMemberID, void * apData);
};
