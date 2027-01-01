#include "bscore/bstarray.h"
#include "shared/radiant_story/bgsstorymanagerquestnode.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"
#include "shared/tesforms/character/tesquest.h"

BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestNode::AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) {
    return aVisitor.VisitQuestNode(*this, true);
}

BGSStoryManagerTreeForm *BGSStoryManagerQuestNode::GetChild(unsigned int uiIndex) const {
    return Children[uiIndex];
}
