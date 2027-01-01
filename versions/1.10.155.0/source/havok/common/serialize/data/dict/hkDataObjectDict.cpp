#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.local.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkString { void memCpy(void *, const void *, int); }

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

void hkDataClassDict::setVersion(int aiValue) {
    m_version = aiValue;
}

hkDataObjectDict::MemberAccess::MemberAccess(const hkDataClassDict::MemberInfo *apMemberInfo, int aiValue) : info(apMemberInfo),
                                             index(aiValue) {}

void VariableIntArrayImplementation::setInt(int aiValue, int aiValue2) {
    if (m_arrayType == 0)
        m_int32Array[aiValue] = aiValue2;
    else
        setInt64(aiValue, aiValue2);
    m_assigned = true;
}

void VariableIntArrayImplementation::setInt64(int aiValue, __int64 aiValue2) {
    if (m_arrayType != 1)
        _reallocateArray();
    m_assigned = true;
    m_int64Array[aiValue] = aiValue2;
}

void VariableIntArrayImplementation::setAll(const __int64 *apValue, int aiValue) {
    setSize(aiValue);
    for (int i = 0; i < aiValue; ++i)
        setInt64(i, apValue[i]);
}

void VariableIntArrayImplementation::setAll(const unsigned __int64 *apValue, int aiValue) {
    setAll(reinterpret_cast<const __int64 *>(apValue), aiValue);
}

void VariableIntArrayImplementation::setAll(const unsigned int *apValue, int aiValue) {
    setAll(reinterpret_cast<const int *>(apValue), aiValue);
}

hkMemoryAllocator &VariableIntArrayImplementation::_getAllocator() const {
    return *m_world->m_allocator;
}

void ByteArrayImplementation::setInt(int aiValue, int aiValue2) {
    m_data[aiValue] = static_cast<unsigned char>(aiValue2);
}

void ByteArrayImplementation::setInt64(int aiValue, __int64 aiValue2) {
    m_data[aiValue] = static_cast<unsigned char>(aiValue2);
}

ArrayOfTuplesImplementation::View::View(ArrayOfTuplesImplementation *apArrayOfTuplesImplementation, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_owner = apArrayOfTuplesImplementation;
    m_baseIndex = aiValue;
}

void ArrayOfTuplesImplementation::View::reserve(int aiValue) {}

void ArrayOfTuplesImplementation::View::setSize(int aiValue) {}

void ArrayOfTuplesImplementation::View::setVec(int aiValue, const float *apValue) {
    m_owner->m_impl->setVec(aiValue + m_baseIndex, apValue);
}

void ArrayOfTuplesImplementation::View::setString(int aiValue, const char *apString) {
    m_owner->m_impl->setString(aiValue + m_baseIndex, apString);
}

void ArrayOfTuplesImplementation::View::setReal(int aiValue, float afValue) {
    m_owner->m_impl->setReal(aiValue + m_baseIndex, afValue);
}

void ArrayOfTuplesImplementation::View::setInt(int aiValue, int aiValue2) {
    m_owner->m_impl->setInt(aiValue + m_baseIndex, aiValue2);
}

void ArrayOfTuplesImplementation::View::setInt64(int aiValue, __int64 aiValue2) {
    m_owner->m_impl->setInt64(aiValue + m_baseIndex, aiValue2);
}

void ArrayOfTuplesImplementation::View::setObject(int aiValue, hkDataObjectImpl *apDataObjectImpl) {
    m_owner->m_impl->setObject(aiValue + m_baseIndex, apDataObjectImpl);
}

void ArrayOfTuplesImplementation::View::setArray(int aiValue, hkDataArrayImpl *apDataArrayImpl) {
    m_owner->m_impl->setArray(aiValue + m_baseIndex, apDataArrayImpl);
}

void ArrayOfTuplesImplementation::setImpl(hkDataArrayImpl *apDataArrayImpl) {
    if (apDataArrayImpl)
        ++apDataArrayImpl->m_count;
    hkDataArrayImpl *pImpl = m_impl;
    if (pImpl) {
        --pImpl->m_count;
        if (pImpl->m_count == 0)
            delete pImpl;
    }
    m_impl = apDataArrayImpl;
}

void ArrayOfTuplesImplementation::setSize(int aiValue) {
    m_impl->setSize(m_tupleCount * aiValue);
}

void RealArrayImplementation::setReal(int aiValue, float afValue) {
    m_data[aiValue] = afValue;
}

RealArrayView::RealArrayView(hkDataWorldDict *apDataWorldDict, float *apValue, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_world = apDataWorldDict;
    m_data = apValue;
    m_size = aiValue;
}

void RealArrayView::setReal(int aiValue, float afValue) {
    m_data[aiValue] = afValue;
}

void RealArrayView::setSize(int aiValue) {}

void RealArrayView::setAll(const float *apValue, int aiValue) {
    hkString::memCpy(m_data, apValue, aiValue * 4);
}

VecArrayImplementation::VecArrayImplementation(hkDataWorldDict *apDataWorldDict, hkTypeManager::Type *apType) : m_world(apDataWorldDict),
                                               m_type(apType) {}

void VecArrayImplementation::setAll(const hkBool *apBool, int aiValue) {}

void VecArrayImplementation::setAll(const char *apString, int aiValue) {}

void VecArrayImplementation::setAll(const signed char *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const unsigned char *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const short *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const unsigned short *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const int *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const unsigned int *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const __int64 *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const unsigned __int64 *apValue, int aiValue) {}

void VecArrayImplementation::setAll(const hkHalf *apHalf, int aiValue) {}

int VecArrayImplementation::_getNumReal() const {
    return m_type->getTupleSize();
}

StructArrayImplementation::Object::Object(StructArrayImplementation *apStructArrayImplementation, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_impl = apStructArrayImplementation;
    m_index = aiValue;
}

void StructArrayImplementation::Object::selfDestruct() {}

void StructArrayImplementation::setSize(int aiValue) {
    m_size = aiValue;
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->setSize(aiValue);
}

hkDataObjectDict *hkDataWorldDict::ObjectTracker::getTopLevelObject() {
    return m_topLevelObject;
}
