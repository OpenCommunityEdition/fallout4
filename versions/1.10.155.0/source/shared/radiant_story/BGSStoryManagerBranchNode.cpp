#include "bscore/bstarray.h"
#include "shared/radiant_story/bgsstorymanagerbranchnode.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"

void BGSStoryManagerBranchNode::ClearData() {
    BGSStoryManagerNodeBase::ClearData();
}

BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerBranchNode::AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) {
    return aVisitor.VisitBranchNode(*this);
}

void BGSStoryManagerBranchNode::InitItemImpl() {
    BGSStoryManagerNodeBase::InitItemImpl();
    SetInitialized(true);
}

unsigned int BGSStoryManagerBranchNode::GetQuestsStarted() const {
    unsigned int uiValue = 0;
    for (unsigned int i = 0; i < Children.QSize(); ++i) {
        unsigned int uiQuestsStarted = Children[i]->GetQuestsStarted();
        uiValue += uiQuestsStarted;
    }
    return uiValue;
}
