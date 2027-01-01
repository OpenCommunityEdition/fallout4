#pragma once
#include "shared/ai/tesconditiondef.h"
#include "shared/ai/tesconditionitem.h"

class Actor;
class BGSPackageDataList;
class BGSStoryEvent;
class TESCondition;
class TESConditionItem;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESQuest;
struct ConditionCheckParams;
namespace BGSMod { namespace Template { class Item; }}

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR * arRhs);
    ConditionCheckParams(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef, const TESForm * apScopeForm);
    ConditionCheckParams(const ConditionCheckParams & arRhs) :
        pActionRef(arRhs.pActionRef),
        pTargetRef(arRhs.pTargetRef),
        pScopeQuest(arRhs.pScopeQuest),
        pScopeEvent(arRhs.pScopeEvent),
        pScopeActor(arRhs.pScopeActor),
        pRunningPackageData(arRhs.pRunningPackageData),
        pObjectTemplateItem(arRhs.pObjectTemplateItem),
        uiExtraFormCount(arRhs.uiExtraFormCount),
        bOutDispFailure(arRhs.bOutDispFailure) {
        pExtraForms[0] = arRhs.pExtraForms[0];
        pExtraForms[1] = arRhs.pExtraForms[1];
        pExtraForms[2] = arRhs.pExtraForms[2];
        pExtraForms[3] = arRhs.pExtraForms[3];
        pExtraForms[4] = arRhs.pExtraForms[4];
    }
    ConditionCheckParams();
    void InitFromForm(const TESForm * apScopeForm);
    void Clear();
    void ClearExtraForms();
    void AddExtraForm(const TESForm * apForm);
    const ConditionCheckParams & operator=(const ConditionCheckParams & arSource);
    TESObjectREFR * pActionRef;  // 0x0
    TESObjectREFR * pTargetRef;  // 0x8
    const TESQuest * pScopeQuest;  // 0x10
    const BGSStoryEvent * pScopeEvent;  // 0x18
    Actor * pScopeActor;  // 0x20
    const BGSPackageDataList * pRunningPackageData;  // 0x28
    BGSMod::Template::Item * pObjectTemplateItem;  // 0x30
private:
    const TESForm * pExtraForms[5];  // 0x38
    unsigned int uiExtraFormCount;  // 0x60
public:
    bool bOutDispFailure;  // 0x64
};

class TESCondition {
public:
    class ScriptScopeData {
        ScriptScopeData(const TESCondition::ScriptScopeData & arData);
    public:
        ScriptScopeData(ConditionCheckParams & arData);
        ~ScriptScopeData();
    private:
        TESCondition::ScriptScopeData & operator=(const TESCondition::ScriptScopeData &);
        const TESQuest * pOldQuest;  // 0x0
        const BGSStoryEvent * pOldEvent;  // 0x8
        Actor * pOldActor;  // 0x10
        const BGSPackageDataList * pOldPackageData;  // 0x18
    };
    TESCondition();
    ~TESCondition();
    void Load(TESFile * apFile);
    void InitItem(TESForm * apOwner);
    void LoadCompact(TESFile * apFile);
    void Copy(const TESCondition * apCopy, TESForm * apOwner);
    bool Compare(const TESCondition * apCompare) const;
    void AddConditionItem(TESConditionItem * apCondItem);
    void AddConditionItemAtIndex(TESConditionItem * apCondItem, int aiIndex);
private:
    void RemoveConditionItem(int apCondItem);
public:
    void RemoveConditionItem(TESConditionItem * apCondItem);
    bool MoveConditionItem(TESConditionItem * apCondItem, bool abDown);
    void ClearAllConditionItems();
    void ForceTrailingAnd();
    bool IsTrue(ConditionCheckParams & aParamData) const;
    bool IsTrue(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef) const;

    // True if all items are; those with the "or" flag form a block with the next one, of which one must be true.
    template <class Functor>
    bool IsTrue(ConditionCheckParams &aParamData, const Functor &arIsTrueFunc) const {
        const TESConditionItem *pitem = pHead;
        bool bretval = true;
        aParamData.bOutDispFailure = false;
        if (pitem) {
            ScriptScopeData scopeData(aParamData);
            bool bblockval = false;
            bool borblock = false;
            while (pitem) {
                if (!borblock) {
                    bblockval = arIsTrueFunc(*pitem, aParamData);
                    if (pitem->GetOr())
                        borblock = true;
                    else
                        bretval &= bblockval;
                } else {
                    if (!bblockval)
                        bblockval = arIsTrueFunc(*pitem, aParamData);
                    if (!pitem->GetOr()) {
                        borblock = false;
                        bretval &= bblockval;
                    }
                }
                if (!(borblock | bretval))
                    break;
                pitem = pitem->QNext();
            }
            if (borblock)
                bretval &= bblockval;
        }
        return bretval;
    }
    bool IsTrueForAllButFunction(ConditionCheckParams & aParamData, unsigned int aiFunction) const;
    static const char * GetComparisonConditionSymbol(ENUM_COMPARISON_CONDITION aiComp);
    static bool CheckValue(ENUM_COMPARISON_CONDITION aiCondition, float afVal1, float afVal2);
    bool IsEmpty() const { return pHead == 0; }
    const TESConditionItem *const GetConditionItems() const { return pHead; }
protected:
    TESConditionItem * GetConditions() { return pHead; }
private:
    const TESConditionItem * const GetConditionItem(int aiIndex) const;
public:
    static const char * ComparisonConditionSymbols[6];
private:
    TESConditionItem * pHead;  // 0x0
};
