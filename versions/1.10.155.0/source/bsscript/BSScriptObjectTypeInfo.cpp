#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptobjecttypeinfo.local.h"
#include "bssystem/bsfixedstring.h"

namespace BSScript { namespace {

InitObjectMembersFunctor::InitObjectMembersFunctor(Variable *apMembers) {
    pNextMember = apMembers;
}

MemberHashBuilderFunctor::MemberHashBuilderFunctor(unsigned int auiBaseIndex, BSTScrapHashMap<BSFixedString, unsigned int> &arMemberVariableHash) : rMemberVariableHash(arMemberVariableHash), uiNextIndex(auiBaseIndex) {}

}}  // namespace BSScript
