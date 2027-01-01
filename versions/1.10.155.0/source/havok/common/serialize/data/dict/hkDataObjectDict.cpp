#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.local.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

namespace {

const char *InternedStringRefCounted::getString() const {
    return m_cachedString;
}

}  // namespace

hkDataClassDict::MemberInfo::MemberInfo(const hkDataClassDict::MemberInfo &arMemberInfo) : m_name(arMemberInfo.m_name) {
    m_default.i = arMemberInfo.m_default.i;
    m_type = arMemberInfo.m_type;
    m_valuePtr = arMemberInfo.m_valuePtr;
}

hkDataObjectDict::MemberAccess::MemberAccess(const hkDataClassDict::MemberInfo *apMemberInfo, int aiValue) : info(apMemberInfo), index(aiValue) {}

hkMemoryAllocator &VariableIntArrayImplementation::_getAllocator() const {
    return *m_world->m_allocator;
}

ArrayOfTuplesImplementation::View::View(ArrayOfTuplesImplementation *apArrayOfTuplesImplementation, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_owner = apArrayOfTuplesImplementation;
    m_baseIndex = aiValue;
}

RealArrayView::RealArrayView(hkDataWorldDict *apDataWorldDict, float *apValue, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_world = apDataWorldDict;
    m_data = apValue;
    m_size = aiValue;
}

int VecArrayImplementation::_getNumReal() const {
    return m_type->getTupleSize();
}

StructArrayImplementation::Object::Object(StructArrayImplementation *apStructArrayImplementation, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_impl = apStructArrayImplementation;
    m_index = aiValue;
}

hkDataObjectDict *hkDataWorldDict::ObjectTracker::getTopLevelObject() {
    return m_topLevelObject;
}
