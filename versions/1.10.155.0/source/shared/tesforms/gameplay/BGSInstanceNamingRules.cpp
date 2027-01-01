#include "shared/fileio/tesfile.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"

void BGSInstanceNamingRules::InitializeData() {
    ClearData();
}

BGSInstanceNamingRules::RuleData::RuleData() {
    ucPropertyBridgeArrayIndex = 255;
    ucOperator = 0;
    usIndex = 10000;
    bRevert = false;
    fCompareVal = 0.0f;
}

BGSInstanceNamingRules::RuleData::RuleData(TESFile &arFile) {
    ucPropertyBridgeArrayIndex = 255;
    ucOperator = 0;
    usIndex = 10000;
    bRevert = false;
    fCompareVal = 0.0f;
    strText.LoadChunk(arFile);
}
