#include "bscore/bstarray.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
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

void BGSInstanceNamingRules::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    MergeSourceA.SetSize(uiLoadVariableSizedValue);
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i) {
        const BGSInstanceNamingRules **pValue = &MergeSourceA[0];
        unsigned int uiValue = 0;
        apLoadGameBuffer->LoadFormID(uiValue);
        pValue[i] = dynamic_cast<BGSInstanceNamingRules *>(TESForm::GetFormByNumericID(uiValue));
    }
}
