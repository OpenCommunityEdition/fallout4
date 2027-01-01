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
