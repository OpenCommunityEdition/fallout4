#include "bscore/bstarray.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/tesobject.h"

extern BGSSaveLoadGame *pSaveLoadGame;

void BGSInstanceNamingRules::InitializeData() {
    ClearData();
}

void BGSInstanceNamingRules::InitItemImpl() {
    if (!GetInitialized()) {
        ForEachRuleSet([this](BGSInstanceNamingRules::RuleSet &arRuleSet) -> BSContainer::ForEachResult {
            arRuleSet.ForEach([&](BGSInstanceNamingRules::RuleData &arRuleData) -> BSContainer::ForEachResult {
                arRuleData.KeywordList.InitComponent(this);
                return BSContainer::Continue;
            });
            return BSContainer::Continue;
        });
    }
}

void BGSInstanceNamingRules::ClearData() {
    eType = NO_FORM;
    ForEachRuleSet([](BGSInstanceNamingRules::RuleSet &arRuleSet) -> BSContainer::ForEachResult { arRuleSet.Clear(true); return BSContainer::Continue; });
}

BGSInstanceNamingRules::RuleData::RuleData() : usIndex(usDefaultIndexVal), bRevert(false) {
    ClearPropertyData();
}

BGSInstanceNamingRules::RuleData::RuleData(TESFile &arFile) {
    ucPropertyBridgeArrayIndex = 255;
    ucOperator = 0;
    usIndex = 10000;
    bRevert = false;
    fCompareVal = 0.0f;
    strText.LoadChunk(arFile);
}

BGSInstanceNamingRules::RuleData &BGSInstanceNamingRules::RuleData::operator=(const BGSInstanceNamingRules::RuleData &arCopy) {
    strText = arCopy.strText;
    KeywordList.CopyComponent(const_cast<BGSKeywordForm *>(&arCopy.KeywordList));
    fCompareVal = arCopy.fCompareVal;
    ucPropertyBridgeArrayIndex = arCopy.ucPropertyBridgeArrayIndex;
    ucOperator = arCopy.ucOperator;
    usIndex = arCopy.usIndex;
    bRevert = arCopy.bRevert;
    return *this;
}

unsigned int BGSInstanceNamingRules::RuleSet::InsertNewData(unsigned short ausNewDataIndex) {
    unsigned int i = 0;
    while (i < QSize()) {
        if ((*this)[i].usIndex > ausNewDataIndex)
            break;
        ++i;
    }
    Insert(i);
    (*this)[i].usIndex = ausNewDataIndex;
    return i;
}

bool BGSInstanceNamingRules::GenerateName(const TESBoundObject &arObj, TBO_InstanceData *apInstanceData, BSString &arOut) const {
    bool bvalidName = false;
    if (apInstanceData && arObj.GetFormType() == eType) {
        const BGSKeywordForm *pkeywordForm = apInstanceData->GetKeywordData();
        if (!pkeywordForm)
            pkeywordForm = arObj.GetFormComponentT<BGSKeywordForm>();
        if (pkeywordForm) {
            // The first rule of each set that fits adds its words.
            for (unsigned int i = 0; i < uiNumPieces; ++i) {
                bool bok = false;
                pRuleSetA[i].ForEach([&](const BGSInstanceNamingRules::RuleData &arData) -> BSContainer::ForEachResult {
                    if (arData.KeywordList.IsEmpty()) {
                        bok = true;
                    } else {
                        arData.KeywordList.ForEachKeyword([&](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                            bok = pkeywordForm->HasKeyword(apKeyword, apInstanceData);
                            return bok ? BSContainer::Continue : BSContainer::Stop;
                        });
                    }

                    if (bok) {
                        const BGSMod::Property::BridgeI *pbridge = TESBoundObject::GetPropertyBridge(static_cast<unsigned char>(eType));
                        if (pbridge && arData.ucPropertyBridgeArrayIndex < pbridge->GetPropertyCount()) {
                            bok = false;
                            BGSMod::Filter::Value rdestFilterValue(0);
                            if (pbridge->GetPropertyValue(arData.ucPropertyBridgeArrayIndex, *apInstanceData, rdestFilterValue)) {
                                float fvalue = rdestFilterValue.eOP == BGSMod::Filter::OP_FLOAT ? static_cast<float>(rdestFilterValue) :
                                                                                                    static_cast<int>(rdestFilterValue);
                                switch (arData.QOp()) {
                                case RuleData::OP_GTE:
                                    bok = fvalue >= arData.fCompareVal;
                                    break;
                                case RuleData::OP_GT:
                                    bok = fvalue > arData.fCompareVal;
                                    break;
                                case RuleData::OP_LTE:
                                    bok = fvalue <= arData.fCompareVal;
                                    break;
                                case RuleData::OP_LT:
                                    bok = fvalue < arData.fCompareVal;
                                    break;
                                case RuleData::OP_EQ:
                                    bok = fvalue == arData.fCompareVal;
                                    break;
                                }
                            }
                        }
                    }

                    if (bok) {
                        // An asterisk stands for the name of the object itself.
                        const char *ptext = arData.strText.QString();
                        if (ptext && *ptext == '*')
                            ptext = TESFullName::GetFullName(&arObj);

                        bok = false;
                        for (const char *pchar = ptext; !bok && pchar && *pchar; ++pchar)
                            bok = *pchar == ' ' || *pchar == '-';

                        if (bok) {
                            if (arOut.QLength())
                                arOut += " ";
                            arOut += ptext;
                            bvalidName = true;
                        }
                        return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
    return bvalidName;
}

void BGSInstanceNamingRules::MergeWith(const BGSInstanceNamingRules &arSourceForm) {
    for (unsigned int uiruleset = 0; uiruleset < uiNumPieces; ++uiruleset) {
        arSourceForm.pRuleSetA[uiruleset].ForEach([&](const BGSInstanceNamingRules::RuleData &arSourceData) -> BSContainer::ForEachResult {
            unsigned int uiindex = pRuleSetA[uiruleset].InsertNewData(arSourceData.usIndex);
            if (uiindex < pRuleSetA[uiruleset].QSize()) {
                pRuleSetA[uiruleset][uiindex] = arSourceData;
                pRuleSetA[uiruleset][uiindex].bRevert = true;
            }
            return BSContainer::Continue;
        });
    }

    if (!pSaveLoadGame->GetSaveGameLoading()) {
        MergeSourceA.Add(&arSourceForm);
        AddChange(CHANGE_INR_MERGE_TARGET);
    }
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

void BGSInstanceNamingRules::InitLoadGame(BGSLoadFormBuffer *) {
    MergeSourceA.ForEach([this](const BGSInstanceNamingRules *apMergeSource) -> BSContainer::ForEachResult {
        if (apMergeSource)
            MergeWith(*apMergeSource);
        return BSContainer::Continue;
    });
}

void BGSInstanceNamingRules::Revert(BGSLoadFormBuffer *) {
    ForEachRuleSet([](BGSInstanceNamingRules::RuleSet &arRuleSet) -> BSContainer::ForEachResult {
        arRuleSet.ConditionalRemove([](const BGSInstanceNamingRules::RuleData &arRuleData, bool &arbRemove) -> BSContainer::ForEachResult { arbRemove = arRuleData.bRevert; return BSContainer::Continue; });
        return BSContainer::Continue;
    });
    MergeSourceA.Clear(true);
}
