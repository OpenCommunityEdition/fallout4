#pragma once
#include "shared/ai/tescondition.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"

class BGSStoryManagerBranchNode;
class BGSStoryManagerNodeBase;
class TESFile;

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    virtual unsigned int GetQuestsStarted() const = 0;
    BGSStoryManagerNodeBase() { InitializeData(); }
    virtual ~BGSStoryManagerNodeBase() { ClearData(); }
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool QIsRandom() const { return (iFlags & 1) ? true : false; }
    void SetIsRandom(bool);
    bool QWarnIfNoChildQuestStarted() const { return (iFlags & 2) ? true : false; }
    void SetWarnIfNoChildQuestStarted(bool);
    bool QFlagSet(unsigned int aiFlag) const { return (iFlags & (1 << aiFlag)) ? true : false; }
    void SetFlag(unsigned int aiFlag, bool abVal) {
        if (abVal)
            iFlags |= 1 << aiFlag;
        else
            iFlags &= ~(1 << aiFlag);
    }
    unsigned int QMaxQuests() const { return iMaxQuests; }
    void SetParent(BGSStoryManagerBranchNode *apParent) { pParent = apParent; }
    void SetPrevSibling(BGSStoryManagerNodeBase *apSibling) { pPrevSibling = apSibling; }
    BGSStoryManagerBranchNode *QParent() const { return pParent; }
    BGSStoryManagerNodeBase * QPrevSibling() const;
    virtual TESCondition *QConditions() { return &Conditions; }
protected:
    BGSStoryManagerBranchNode * pParent;  // 0x28
    BGSStoryManagerNodeBase * pPrevSibling;  // 0x30
    unsigned int iMaxQuests;  // 0x38
    unsigned int iFlags;  // 0x3c
    TESCondition Conditions;  // 0x40
#ifdef BETAVERSION
public:
    unsigned int FindScopeEvent() const;
#endif
};
