#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgslocalizedstring.h"

class BGSInstanceNamingRules;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class BGSInstanceNamingRules : public TESForm {
public:
    class RuleData {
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
        RuleData(const BGSInstanceNamingRules::RuleData & arFile);
    public:
        RuleData(TESFile & arFile);
        RuleData();
        void * SavePropertyDataChunkStart();
        unsigned int SavePropertyDataChunkSize() const;
        void ClearPropertyData();
        BGSInstanceNamingRules::RuleData::Operator QOp() const;
        BGSKeywordForm & QKeywordList();
    private:
        BGSInstanceNamingRules::RuleData & operator=(const BGSInstanceNamingRules::RuleData & arCopy);
    public:
        static const unsigned short usDefaultIndexVal;
    private:
        BGSLocalizedString strText;  // 0x0
        BGSKeywordForm KeywordList;  // 0x8
        float fCompareVal;  // 0x28
        unsigned char ucPropertyBridgeArrayIndex;  // 0x2c
        unsigned char ucOperator;  // 0x2d
        unsigned short usIndex;  // 0x2e
        bool bRevert;  // 0x30
    };
    class RuleSet : public BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator> {
    public:
        unsigned int InsertNewData(unsigned short ausNewDataIndex);
    };
    BGSInstanceNamingRules();
    virtual void InitializeData();
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void Copy(TESForm * apCopy);
    static void Export();
    ENUM_FORM_ID QFormType() const;
    bool GenerateName(const TESBoundObject & arObj, TBO_InstanceData * apInstanceData, BSStringT<char, -1, DynamicMemoryManagementPol> & arOut) const;
    void MergeWith(const BGSInstanceNamingRules & arSourceForm);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    static const unsigned int uiNumPieces;
    static const unsigned int uiTypeID;
private:
    ENUM_FORM_ID eType;  // 0x20
    BGSInstanceNamingRules::RuleSet pRuleSetA[10];  // 0x28
    BSTArray<const BGSInstanceNamingRules *, BSTArrayHeapAllocator> MergeSourceA;  // 0x118
};
