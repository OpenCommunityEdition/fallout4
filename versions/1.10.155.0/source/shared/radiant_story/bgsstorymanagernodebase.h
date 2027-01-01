#pragma once
#include "shared/ai/tescondition.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"

class BGSStoryManagerBranchNode;
class BGSStoryManagerNodeBase;
class TESFile;

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    virtual unsigned int GetQuestsStarted() const = 0;
    BGSStoryManagerNodeBase();
    virtual ~BGSStoryManagerNodeBase();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool QIsRandom() const;
    void SetIsRandom(bool);
    bool QWarnIfNoChildQuestStarted() const;
    void SetWarnIfNoChildQuestStarted(bool);
    bool QFlagSet(unsigned int aiFlag) const;
    void SetFlag(unsigned int aiFlag, bool abVal);
    unsigned int QMaxQuests() const;
    void SetParent(BGSStoryManagerBranchNode * apParent);
    void SetPrevSibling(BGSStoryManagerNodeBase * apSibling);
    BGSStoryManagerBranchNode * QParent() const;
    BGSStoryManagerNodeBase * QPrevSibling() const;
    virtual TESCondition * QConditions();
protected:
    BGSStoryManagerBranchNode * pParent;  // 0x28
    BGSStoryManagerNodeBase * pPrevSibling;  // 0x30
    unsigned int iMaxQuests;  // 0x38
    unsigned int iFlags;  // 0x3c
    TESCondition Conditions;  // 0x40
};
