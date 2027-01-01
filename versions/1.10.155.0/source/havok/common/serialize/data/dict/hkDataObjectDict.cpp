#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/util/hkvariantdatautil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.local.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

namespace hkString { void memCpy(void *, const void *, int); }

namespace {

InternedString::InternedString() : m_cachedString(0) {}

const char *InternedString::getString() const {
    return m_cachedString;
}

InternedString::InternedString(const char *apString) : m_cachedString(apString) {}

const char *InternedStringRefCounted::getString() const {
    return m_cachedString;
}

}  // namespace

hkDataClassDict::MemberInfo::MemberInfo(const hkDataClassDict::MemberInfo &arMemberInfo) : m_name(arMemberInfo.m_name) {
    m_default.i = arMemberInfo.m_default.i;
    m_type = arMemberInfo.m_type;
    m_valuePtr = arMemberInfo.m_valuePtr;
}

hkMemoryAllocator &hkDataClassDict::getAllocator() const {
    return *m_world->m_allocator;
}

InternedString hkDataClassDict::intern(const char *apString) const {
    return m_world->m_tracker->intern(apString);
}

InternedStringHandle hkDataClassDict::internClassNameHandle(const char *apString) const {
    return m_world->m_tracker->internClassNameHandle(apString);
}

hkDataWorldDict *hkDataClassDict::getWorld() const {
    return m_world;
}

int hkDataClassDict::getVersion() const {
    return m_version;
}

hkDataClassImpl *hkDataClassDict::getParent() const {
    return m_parent;
}

int hkDataClassDict::getNumDeclaredMembers() const {
    return m_memberInfo.getSize();
}

void hkDataClassDict::setVersion(int aiValue) {
    m_version = aiValue;
}

hkMemoryAllocator &hkDataObjectDict::getAllocator() {
    return *m_class->m_world->m_allocator;
}

hkDataWorldDict *hkDataObjectDict::getInnerWorld() const {
    return m_class->m_world;
}

hkDataObjectDict::MemberAccess::MemberAccess(const hkDataClassDict::MemberInfo *apMemberInfo, int aiValue) : info(apMemberInfo),
                                             index(aiValue) {}

unsigned int hkDataObjectDict::createdDuringPatching() const {
    return m_createdDuringPatching;
}

const hkDataClassImpl *hkDataObjectDict::getClass() const {
    return m_class;
}

int hkDataObjectDict::getMemberIterator() const {
    return 0;
}

unsigned int hkDataObjectDict::isValid(int aiValue) const {
    return aiValue < m_memberData.getSize() ? 1 : 0;
}

int hkDataObjectDict::getNextMember(int aiValue) const {
    return aiValue + 1;
}

InternedString hkDataObjectDict::intern(const char *apString) const {
    return m_class->m_world->m_tracker->intern(apString);
}

hkTypeManager::Type *VariableIntArrayImplementation::getType() const {
    return m_world->m_typeManager.m_builtInTypes[4];
}

int VariableIntArrayImplementation::getUnderlyingIntegerSize() const {
    return m_arrayType == 0 ? 4 : 8;
}

hkDataWorld *VariableIntArrayImplementation::getWorld() const {
    return m_world;
}

int VariableIntArrayImplementation::getSize() const {
    switch (m_arrayType) {
    case 1:
        return m_int64Array.getSize();
    case 0:
        return m_int32Array.getSize();
    }
    return 0;
}

__int64 VariableIntArrayImplementation::asInt64(int aiValue) const {
    switch (m_arrayType) {
    case 1:
        return m_int64Array[aiValue];
    case 0:
        return m_int32Array[aiValue];
    }
    return 0;
}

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

const hkDataClassImpl *VariableIntArrayImplementation::getClass() const {
    return 0;
}

int VariableIntArrayImplementation::getIntType() {
    return m_arrayType;
}

hkMemoryAllocator &VariableIntArrayImplementation::_getAllocator() const {
    return *m_world->m_allocator;
}

int ByteArrayImplementation::asInt(int aiValue) const {
    return m_data[aiValue];
}

__int64 ByteArrayImplementation::asInt64(int aiValue) const {
    return m_data[aiValue];
}

void ByteArrayImplementation::setInt(int aiValue, int aiValue2) {
    m_data[aiValue] = static_cast<unsigned char>(aiValue2);
}

void ByteArrayImplementation::setInt64(int aiValue, __int64 aiValue2) {
    m_data[aiValue] = static_cast<unsigned char>(aiValue2);
}

hkResult ByteArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    arStridedBasicArray.m_type = hkClassMember::TYPE_UINT8;
    arStridedBasicArray.m_size = m_data.getSize();
    unsigned char *pValue = &m_data[0];
    arStridedBasicArray.m_tupleSize = 1;
    arStridedBasicArray.m_data = pValue;
    arStridedBasicArray.m_stride = 1;
    return hkResult(HK_SUCCESS);
}

ArrayOfTuplesImplementation::View::View(ArrayOfTuplesImplementation *apArrayOfTuplesImplementation, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_owner = apArrayOfTuplesImplementation;
    m_baseIndex = aiValue;
}

hkTypeManager::Type *ArrayOfTuplesImplementation::View::getType() const {
    return m_owner->getType()->getParent();
}

hkDataWorld *ArrayOfTuplesImplementation::View::getWorld() const {
    return m_owner->getWorld();
}

void ArrayOfTuplesImplementation::View::clear() {
    m_owner->m_impl->clear();
}

void ArrayOfTuplesImplementation::View::reserve(int aiValue) {}

void ArrayOfTuplesImplementation::View::setSize(int aiValue) {}

int ArrayOfTuplesImplementation::View::getSize() const {
    return m_owner->getType()->getTupleSize();
}

hkResult ArrayOfTuplesImplementation::View::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

const float *ArrayOfTuplesImplementation::View::asVec(int aiValue) const {
    return m_owner->m_impl->asVec(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setVec(int aiValue, const float *apValue) {
    m_owner->m_impl->setVec(aiValue + m_baseIndex, apValue);
}

const char *ArrayOfTuplesImplementation::View::asString(int aiValue) const {
    return m_owner->m_impl->asString(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setString(int aiValue, const char *apString) {
    m_owner->m_impl->setString(aiValue + m_baseIndex, apString);
}

float ArrayOfTuplesImplementation::View::asReal(int aiValue) const {
    return m_owner->m_impl->asReal(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setReal(int aiValue, float afValue) {
    m_owner->m_impl->setReal(aiValue + m_baseIndex, afValue);
}

int ArrayOfTuplesImplementation::View::asInt(int aiValue) const {
    return m_owner->m_impl->asInt(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setInt(int aiValue, int aiValue2) {
    m_owner->m_impl->setInt(aiValue + m_baseIndex, aiValue2);
}

__int64 ArrayOfTuplesImplementation::View::asInt64(int aiValue) const {
    return m_owner->m_impl->asInt64(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setInt64(int aiValue, __int64 aiValue2) {
    m_owner->m_impl->setInt64(aiValue + m_baseIndex, aiValue2);
}

hkDataObjectImpl *ArrayOfTuplesImplementation::View::asObject(int aiValue) const {
    return m_owner->m_impl->asObject(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setObject(int aiValue, hkDataObjectImpl *apDataObjectImpl) {
    m_owner->m_impl->setObject(aiValue + m_baseIndex, apDataObjectImpl);
}

hkDataArrayImpl *ArrayOfTuplesImplementation::View::asArray(int aiValue) const {
    return m_owner->m_impl->asArray(aiValue + m_baseIndex);
}

void ArrayOfTuplesImplementation::View::setArray(int aiValue, hkDataArrayImpl *apDataArrayImpl) {
    m_owner->m_impl->setArray(aiValue + m_baseIndex, apDataArrayImpl);
}

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict *apDataWorldDict, hkDataArrayImpl *apDataArrayImpl, int aiValue) :
                                                         m_world(apDataWorldDict), m_impl(apDataArrayImpl), m_tupleCount(aiValue),
                                                         m_swizzle(0) {
    if (apDataArrayImpl)
        ++apDataArrayImpl->m_count;
}

ArrayOfTuplesImplementation::~ArrayOfTuplesImplementation() {
    hkDataArrayImpl *pImpl = m_impl;
    if (pImpl) {
        --pImpl->m_count;
        if (pImpl->m_count == 0)
            delete pImpl;
    }
    ArrayOfTuplesImplementation *pSwizzle = m_swizzle;
    if (pSwizzle) {
        --pSwizzle->m_count;
        if (pSwizzle->m_count == 0)
            delete pSwizzle;
    }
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

hkTypeManager::Type *ArrayOfTuplesImplementation::getType() const {
    hkTypeManager::Type *pType = m_impl->getType();
    return m_world->getTypeManager().makeTuple(pType, m_tupleCount);
}

hkDataWorld *ArrayOfTuplesImplementation::getWorld() const {
    return m_world;
}

void ArrayOfTuplesImplementation::clear() {
    m_impl->clear();
}

void ArrayOfTuplesImplementation::reserve(int aiValue) {
    m_impl->reserve(m_tupleCount * aiValue);
}

void ArrayOfTuplesImplementation::setSize(int aiValue) {
    m_impl->setSize(m_tupleCount * aiValue);
}

int ArrayOfTuplesImplementation::getSize() const {
    return m_impl->getSize() / m_tupleCount;
}

hkResult ArrayOfTuplesImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

float RealArrayImplementation::asReal(int aiValue) const {
    return m_data[aiValue];
}

void RealArrayImplementation::setReal(int aiValue, float afValue) {
    m_data[aiValue] = afValue;
}

hkResult RealArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    arStridedBasicArray.m_data = &m_data[0];
    int iSize = m_data.getSize();
    arStridedBasicArray.m_stride = 4;
    arStridedBasicArray.m_size = iSize;
    arStridedBasicArray.m_type = hkClassMember::TYPE_REAL;
    arStridedBasicArray.m_tupleSize = 1;
    return hkResult(HK_SUCCESS);
}

RealArrayView::RealArrayView(hkDataWorldDict *apDataWorldDict, float *apValue, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_world = apDataWorldDict;
    m_data = apValue;
    m_size = aiValue;
}

float RealArrayView::asReal(int aiValue) const {
    return m_data[aiValue];
}

void RealArrayView::setReal(int aiValue, float afValue) {
    m_data[aiValue] = afValue;
}

hkTypeManager::Type *RealArrayView::getType() const {
    return m_world->getTypeManager().m_builtInTypes[3];
}

hkDataWorld *RealArrayView::getWorld() const {
    return m_world;
}

int RealArrayView::getSize() const {
    return m_size;
}

const hkDataClassImpl *RealArrayView::getClass() const {
    return 0;
}

void RealArrayView::reserve(int aiValue) {}

void RealArrayView::setSize(int aiValue) {}

void RealArrayView::clear() {}

hkResult RealArrayView::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    arStridedBasicArray.m_data = m_data;
    int iSize = m_size;
    arStridedBasicArray.m_stride = 4;
    arStridedBasicArray.m_size = iSize;
    arStridedBasicArray.m_tupleSize = 1;
    arStridedBasicArray.m_type = hkClassMember::TYPE_REAL;
    return hkResult(HK_SUCCESS);
}

void RealArrayView::setAll(const float *apValue, int aiValue) {
    hkString::memCpy(m_data, apValue, aiValue * 4);
}

VecArrayImplementation::VecArrayImplementation(hkDataWorldDict *apDataWorldDict, hkTypeManager::Type *apType) : m_world(apDataWorldDict),
                                               m_type(apType) {}

hkMemoryAllocator &VecArrayImplementation::getAllocator() const {
    return *m_world->m_allocator;
}

const float *VecArrayImplementation::asVec(int aiValue) const {
    return &m_data[m_type->getTupleSize() * aiValue];
}

hkTypeManager::Type *VecArrayImplementation::getType() const {
    return m_type;
}

hkDataWorld *VecArrayImplementation::getWorld() const {
    return m_world;
}

const hkDataClassImpl *VecArrayImplementation::getClass() const {
    return 0;
}

void VecArrayImplementation::clear() {
    m_data.clear();
}

int VecArrayImplementation::getSize() const {
    return m_data.getSize() / m_type->getTupleSize();
}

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

hkDataObjectImpl *PointerArrayImplementation::asObject(int aiValue) const {
    return m_data[aiValue];
}

hkResult PointerArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

const char *CstringArrayImplementation::asString(int aiValue) const {
    return m_data[aiValue];
}

hkResult CstringArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

void ArrayArrayImplementation::clear() {
    for (int i = 0; i < m_data.getSize(); ++i) {
        hkDataArrayImpl *pDataArrayImpl = m_data[i];
        if (pDataArrayImpl) {
            --pDataArrayImpl->m_count;
            if (pDataArrayImpl->m_count == 0)
                delete pDataArrayImpl;
        }
    }
}

hkResult ArrayArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

hkMemoryAllocator &StructArrayImplementation::getAllocator() {
    return *m_world->m_allocator;
}

InternedString StructArrayImplementation::intern(const char *apString) const {
    return m_class->m_world->m_tracker->intern(apString);
}

hkResult StructArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

int StructArrayImplementation::addMember(const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle) {
    return _addMember(*reinterpret_cast<const hkDataClassDict::MemberInfo *>(ap_hkDataObject_MemberHandle), getSize());
}

StructArrayImplementation::Object::Object(StructArrayImplementation *apStructArrayImplementation, int aiValue) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_impl = apStructArrayImplementation;
    m_index = aiValue;
}

const hkDataClassImpl *StructArrayImplementation::Object::getClass() const {
    return m_impl->getClass();
}

int StructArrayImplementation::Object::getMemberIterator() const {
    return 0;
}

unsigned int StructArrayImplementation::Object::isValid(int aiValue) const {
    return aiValue < m_impl->m_memberData.getSize() ? 1 : 0;
}

int StructArrayImplementation::Object::getNextMember(int aiValue) const {
    return aiValue + 1;
}

InternedString StructArrayImplementation::Object::intern(const char *apString) const {
    return m_impl->m_class->m_world->m_tracker->intern(apString);
}

void StructArrayImplementation::Object::selfDestruct() {}

void StructArrayImplementation::Object::destroy() {}

unsigned int StructArrayImplementation::Object::createdDuringPatching() const {
    return 0;
}

void StructArrayImplementation::Object::destroyMember(const char *apString) {}

const hkDataClassImpl *StructArrayImplementation::getClass() const {
    return m_class;
}

hkTypeManager::Type *StructArrayImplementation::getType() const {
    return m_type;
}

hkDataWorld *StructArrayImplementation::getWorld() const {
    return m_world;
}

void StructArrayImplementation::clear() {
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->clear();
    m_size = 0;
}

void StructArrayImplementation::reserve(int aiValue) {
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->reserve(aiValue);
}

void StructArrayImplementation::setSize(int aiValue) {
    m_size = aiValue;
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->setSize(aiValue);
}

int StructArrayImplementation::getSize() const {
    return m_size;
}

hkDataObjectDict *hkDataWorldDict::ObjectTracker::getTopLevelObject() {
    return m_topLevelObject;
}

hkDataWorldDict::~hkDataWorldDict() {
    hkDataWorldDict::ObjectTracker *pTracker = m_tracker;
    delete pTracker;
}

hkEnum<hkDataWorld::DataWorldType, int> hkDataWorldDict::getType() const {
    return hkEnum<hkDataWorld::DataWorldType, int>(hkDataWorld::TYPE_DICTIONARY);
}

void hkDataWorldDict::findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &arArray) const {
    m_tracker->findTrackedClasses(arArray);
}
