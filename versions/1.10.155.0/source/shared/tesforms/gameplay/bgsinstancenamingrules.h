#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgslocalizedstring.h"

class BGSInstanceNamingRules;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;

class BGSInstanceNamingRules : public TESForm {
public:
    class RuleData {
        friend class BGSInstanceNamingRules;
        friend class BSTArray<BGSInstanceNamingRules::RuleData>;

    public:
        enum Operator {
            OP_GTE,
            OP_GT,
            OP_LTE,
            OP_LT,
            OP_EQ,
            OP_COUNT,
        };
    private:
        RuleData(const BGSInstanceNamingRules::RuleData &arFile);
    public:
        RuleData(TESFile &arFile);
        RuleData();
        void *SavePropertyDataChunkStart() { return &fCompareVal; }
        unsigned int SavePropertyDataChunkSize() const { return 6; }
        void ClearPropertyData() {
            fCompareVal = 0.0f;
            ucPropertyBridgeArrayIndex = 255;
            ucOperator = 0;
        }
        BGSInstanceNamingRules::RuleData::Operator QOp() const {
            return static_cast<BGSInstanceNamingRules::RuleData::Operator>(ucOperator);
        }
        BGSKeywordForm &QKeywordList();
    private:
        BGSInstanceNamingRules::RuleData &operator=(const BGSInstanceNamingRules::RuleData &arCopy);
    public:
        static const unsigned short usDefaultIndexVal = 10000;
    private:
        BGSLocalizedString strText;
        BGSKeywordForm KeywordList;
        float fCompareVal;
        unsigned char ucPropertyBridgeArrayIndex;
        unsigned char ucOperator;
        unsigned short usIndex;
        bool bRevert;
    };
    class RuleSet : public BSTArray<BGSInstanceNamingRules::RuleData> {
    public:
        unsigned int InsertNewData(unsigned short ausNewDataIndex);
    };
    BGSInstanceNamingRules();
    virtual void InitializeData();
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void Copy(TESForm *apCopy);
    static void Export();
    ENUM_FORM_ID QFormType() const { return eType; }
    bool GenerateName(const TESBoundObject &arObj, TBO_InstanceData *apInstanceData, BSString &arOut) const;
    void MergeWith(const BGSInstanceNamingRules &arSourceForm);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);

    template <class Functor>
    void ForEachRuleSet(const Functor &arFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < uiNumPieces; ++i)
            eresult = arFunctor(pRuleSetA[i]);
    }

    static const unsigned int uiNumPieces = 10;
    static const unsigned int uiTypeID = INNR_ID;
private:
    ENUM_FORM_ID eType;
    BGSInstanceNamingRules::RuleSet pRuleSetA[10];
    BSTArray<const BGSInstanceNamingRules *> MergeSourceA;
};
