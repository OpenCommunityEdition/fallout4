#pragma once
#include "bscore/bstarray.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"

class BGSStoryManagerTreeForm;
class BSTArrayHeapAllocator;

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    BGSStoryManagerBranchNode();
    virtual ~BGSStoryManagerBranchNode();
    void AddChild(BGSStoryManagerNodeBase * apChild, int aiAtIndex, bool abUpdatePointers);
    bool RemoveChild(BGSStoryManagerNodeBase * apChild, bool abUpdatePointers);
    const BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator> &QChildren() const { return Children; }
    virtual unsigned int QChildCount() const { return Children.QSize(); }
    virtual BGSStoryManagerTreeForm *GetChild(unsigned int uiIndex) const { return Children.GetAt(uiIndex); }
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor & aVisitor);
    virtual unsigned int GetQuestsStarted() const;
protected:
    BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator> Children;  // 0x48
};
