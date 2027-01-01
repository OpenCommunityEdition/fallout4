#pragma once
#include "bscore/bsstring.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

class BSFixedStringCS;
template <class T, int U> class DynamicMemoryManagementPol;
namespace Json { class Value; }

class FastTravelCommandResult : public PipboyCommandResult {
public:
    FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abFastTravelAllowed, const BSStringT<char, -1, DynamicMemoryManagementPol> & arFailureMessage);
    virtual void Serialize(Json::Value & serializedResult) const;
private:
    static const BSFixedStringCS FastTravelAllowedKeySC;
    static const BSFixedStringCS FailureMessageKeySC;
    bool bFastTravelAllowed;  // 0x10
    BSStringT<char, -1, DynamicMemoryManagementPol> FailureMessage;  // 0x18
};
