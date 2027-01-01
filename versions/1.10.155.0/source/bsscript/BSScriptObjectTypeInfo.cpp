#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptobjecttypeinfo.local.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript { namespace {

InitObjectMembersFunctor::InitObjectMembersFunctor(Variable *apMembers) {
    pNextMember = apMembers;
}

MemberHashBuilderFunctor::MemberHashBuilderFunctor(unsigned int auiBaseIndex,
                                                   BSTScrapHashMap<BSFixedString, unsigned int> &arMemberVariableHash) :
                                                   rMemberVariableHash(arMemberVariableHash), uiNextIndex(auiBaseIndex) {}

BSContainer::ForEachResult MemberArrayBuilderFunctor::operator()(const BSFixedString &arFixedString, const TypeInfo &arTypeInfo,
                                                               unsigned int auiValue, bool abValue) {
    MemberVariableArray.Add(arFixedString);
    return BSContainer::Continue;
}

}}  // namespace BSScript

namespace BSScript {

TypeInfo::RawType ObjectTypeInfo::GetRawType() const {
    return TypeInfo::OBJECT;
}

bool ObjectTypeInfo::GetVariableInitialValue(const BSFixedString &asName, Variable &arInitialValue, bool abCheckValid) const {
    return GetVariableInitialValue(GetVariableIndex(asName), arInitialValue, abCheckValid);
}

bool ObjectTypeInfo::GetNameForVariable(BSFixedString &arOutName, unsigned int auiMemberIndex) const {
    const ObjectTypeInfo::VariableInfo *pVariableFromIndex = GetVariableFromIndex(auiMemberIndex);
    if (pVariableFromIndex)
        arOutName = *reinterpret_cast<const BSFixedString *>(pVariableFromIndex);
    return pVariableFromIndex != 0;
}

void ObjectTypeInfo::MergePropertyGroups(BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>,
                                         BSTArrayHeapAllocator> &arkMergedGroupInfos,
                                         ObjectTypeInfo::ParentTraversalOrder aeTraverseParents) const {
    arkMergedGroupInfos.Clear(true);
    MergePropertyGroupsImpl(arkMergedGroupInfos, aeTraverseParents);
}

}  // namespace BSScript
