#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/util/hkvariantdatautil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.local.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

struct _hkDataObject_MemberHandle;
hkDataArrayImpl *hkDataArrayDict_create(hkDataWorldDict *, hkTypeManager::Type *, int);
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

int hkDataClassDict::getNumMembers() const {
    hkDataClassDict *child = m_parent.val();
    int total = m_memberInfo.getSize();
    while (child) {
        total += child->m_memberInfo.getSize();
        child = child->m_parent.val();
    }
    return total;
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

hkDataObject_Handle hkDataObjectDict::getHandle() const {
    hkDataObject_Handle kDataObject_Handle;
    kDataObject_Handle.p0 = const_cast<hkDataObjectDict *>(this);
    kDataObject_Handle.p1 = 0;
    return kDataObject_Handle;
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

hkDataObjectImpl *hkDataObjectDict::asObject(const _hkDataObject_MemberHandle *key) {
    MemberAccess kMemberAccess = _readAccess(key, hkTypeManager::SUB_TYPE_CLASS);
    __int64 index = kMemberAccess.index;
    return static_cast<hkDataObjectImpl *>(m_memberData[index].m_value.p);
}

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle *handle, int valueIn) {
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);
    hkTypeManager::SubType subType = mem.info->m_type->getSubType();
    MemberData *data = &m_memberData[mem.index];
    switch (subType) {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        data->m_value.i = valueIn;
        break;
    case hkTypeManager::SUB_TYPE_REAL:
        data->m_value.r = valueIn;
        break;
    }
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

void VariableIntArrayImplementation::reserve(int n) {
    switch (m_arrayType) {
    case 0:
        m_int32Array._reserve(*m_world->m_allocator, n);
        break;
    case 1:
        m_int64Array._reserve(*m_world->m_allocator, n);
        break;
    }
}

hkResult VariableIntArrayImplementation::asStridedBasicArray(hkStridedBasicArray &result) {
    hkResult kResult;
    if (!m_arrayType) {
        result.m_type = hkClassMember::TYPE_INT32;
        result.m_size = m_int32Array.getSize();
        result.m_data = m_int32Array.begin();
        result.m_stride = 4;
    } else {
        result.m_type = hkClassMember::TYPE_INT64;
        result.m_size = m_int64Array.getSize();
        result.m_data = m_int64Array.begin();
        result.m_stride = 8;
    }
    result.m_tupleSize = 1;
    kResult.m_enum = HK_SUCCESS;
    return kResult;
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

int VariableIntArrayImplementation::asInt(int i) const {
    switch (m_arrayType) {
    case 0:
        return m_int32Array[i];
    case 1:
        return m_int64Array[i];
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

hkHalf VariableIntArrayImplementation::asHalf(int i) const {
    hkHalf kHalf;
    kHalf.setStorage(m_int32Array[i]);
    return kHalf;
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

void VariableIntArrayImplementation::setAll(const unsigned short *in, int size) {
    if (m_arrayType) {
        m_arrayType = 0;
        m_int64Array._clearAndDeallocate(*m_world->m_allocator);
    }
    m_int32Array._setSize(*m_world->m_allocator, size, 0);
    for (int i = 0; i < size; ++i)
        setInt(i, in[i]);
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

void ArrayOfTuplesImplementation::View::setAll(const unsigned char *data, int count) {
    unsigned int offset = 0;
    __int64 i = 0;
    while (i < count) {
        hkDataArrayImpl *vobj = m_owner->m_impl;
        vobj->setInt(m_baseIndex + offset, data[i]);
        ++i;
        ++offset;
    }
}

void ArrayOfTuplesImplementation::View::setAll(const float *values, int count) {
    for (int i = 0; i < count; ++i) {
        hkDataArrayImpl *sink = m_owner->m_impl;
        sink->setReal(m_baseIndex + i, values[i]);
    }
}

void ArrayOfTuplesImplementation::View::setAll(const int *values, int count) {
    for (int i = 0; i < count; ++i)
        m_owner->m_impl->setInt(m_baseIndex + i, values[i]);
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

hkDataClassImpl *ArrayOfTuplesImplementation::getClass() const {
    hkTypeManager::Type *header = getType();
    if (header->getSubType() == hkTypeManager::SUB_TYPE_CLASS)
        return m_world->findClass(header->getTypeName());
    return 0;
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

void RealArrayImplementation::setAll(const float *vals, int n) {
    m_data._setSize(*m_world->m_allocator, n);
    hkString::memCpy(m_data.begin(), vals, static_cast<unsigned __int64>(n) * 4);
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

void VecArrayImplementation::setVec(int index, const float *val) {
    int n = m_type->getTupleSize();
    for (int i = 0; i < n; ++i)
        m_data[index * n + i] = val[i];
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

void VecArrayImplementation::setAll(const float *data, int size) {
    int tupleSize = m_type->getTupleSize();
    m_data._setSize(*m_world->m_allocator, tupleSize * size, 0.0f);
    hkString::memCpy(const_cast<float *>(m_data.begin()), data, static_cast<unsigned __int64>(tupleSize * size) * 4);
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

hkResult VecArrayImplementation::asStridedBasicArray(hkStridedBasicArray &info) {
    hkResult kResult;
    info.m_data = m_data.begin();
    int total = m_data.getSize();
    info.m_size = total / m_type->getTupleSize();
    info.m_stride = m_type->getTupleSize() << 2;
    info.m_type = hkClassMember::TYPE_REAL;
    info.m_tupleSize = m_type->getTupleSize();
    kResult.m_enum = HK_SUCCESS;
    return kResult;
}

int VecArrayImplementation::_getNumReal() const {
    return m_type->getTupleSize();
}

hkDataObjectImpl *PointerArrayImplementation::asObject(int aiValue) const {
    return m_data[aiValue];
}

void PointerArrayImplementation::setObject(int index, hkDataObjectImpl *object) {
    if (object)
        ++object->m_count;
    hkDataObjectImpl *old = m_data[index];
    if (old && !--old->m_count)
        delete old;
    m_data[index] = object;
}

hkResult PointerArrayImplementation::asStridedBasicArray(hkStridedBasicArray &arStridedBasicArray) {
    return hkResult(HK_FAILURE);
}

const char *CstringArrayImplementation::asString(int aiValue) const {
    return m_data[aiValue];
}

void CstringArrayImplementation::setString(int aIndex, const char *apValue) {
    hkString::strFree(m_data[aIndex]);
    m_data[aIndex] = apValue ? hkString::strDup(apValue) : 0;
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

void ArrayArrayImplementation::setArray(int index, hkDataArrayImpl *impl) {
    if (impl)
        ++impl->m_count;
    hkDataArrayImpl *old = m_data[index];
    if (old) {
        if (!--old->m_count)
            delete old;
    }
    m_data[index] = impl;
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

hkDataObject_Handle StructArrayImplementation::Object::getHandle() const {
    hkDataObject_Handle cursor;
    cursor.p0 = const_cast<Object *>(this);
    cursor.p1 = 0;
    return cursor;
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

const char *StructArrayImplementation::Object::asString(const _hkDataObject_MemberHandle *name) {
    int property = m_impl->_findOrAdd(name);
    return m_impl->m_memberData[property].m_values->asString(m_index);
}

float StructArrayImplementation::Object::asReal(const _hkDataObject_MemberHandle *name) {
    int property = m_impl->_findOrAdd(name);
    return m_impl->m_memberData[property].m_values->asReal(m_index);
}

void StructArrayImplementation::Object::assign(const _hkDataObject_MemberHandle *unused, const hkDataObject_Value &out) {
    m_impl->m_memberData[m_impl->_findOrAdd(unused)].m_values->set(m_index, out);
}

void StructArrayImplementation::Object::assign(const _hkDataObject_MemberHandle *unused, hkHalf options) {
    m_impl->m_memberData[m_impl->_findOrAdd(unused)].m_values->setHalf(m_index, options);
}

void StructArrayImplementation::Object::assign(const _hkDataObject_MemberHandle *unused, signed char flag) {
    m_impl->m_memberData[m_impl->_findOrAdd(unused)].m_values->setInt(m_index, flag);
}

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

hkDataWorldDict::ObjectTracker::ObjectTracker(hkMemoryAllocator *allocator) : m_allocator(allocator), m_topLevelObject(0) {
}

void hkDataWorldDict::ObjectTracker::retrackDerivedClass(hkDataClassDict *oldParent, hkDataClassDict *klass) {
    if (oldParent) {
        int index = m_derivedFromParent.getFirstIndex(oldParent);
        if (index != -1) {
            const hkSerializeMultiMap<hkDataClassDict *, hkDataClassDict *, hkPointerMap<hkDataClassDict *, int,
                hkContainerHeapAllocator> >::Value *entries = m_derivedFromParent.m_valueChain.begin();
            do {
                if (m_derivedFromParent.m_valueChain[index].value == klass) {
                    m_derivedFromParent.removeByIndex(oldParent, index);
                    break;
                }
                index = m_derivedFromParent.m_valueChain[index].next;
            } while (index != -1);
        }
    }
    hkDataClassDict *parent = static_cast<hkDataClassDict *>(klass->getParent());
    if (parent)
        m_derivedFromParent.insert(parent, *reinterpret_cast<hkDataClassDict *const *>(&klass));
}

hkDataObjectDict *hkDataWorldDict::ObjectTracker::getTopLevelObject() {
    return m_topLevelObject;
}

hkDataWorldDict::~hkDataWorldDict() {
    hkDataWorldDict::ObjectTracker *pTracker = m_tracker;
    delete pTracker;
}

hkDataArrayImpl *hkDataWorldDict::newArray(hkDataObject &obj, const _hkDataObject_MemberHandle *handle,
    const hkDataClass_MemberInfo &minfo) const {
    hkTypeManager::Type *type = minfo.m_type;
    hkDataArrayImpl *a;
    if (type->getSubType() == hkTypeManager::SUB_TYPE_TUPLE) {
        int tupleSize = type->getTupleSize();
        a = hkDataArrayDict_create(const_cast<hkDataWorldDict *>(this), type->getParent(), tupleSize);
    } else {
        a = hkDataArrayDict_create(const_cast<hkDataWorldDict *>(this), type->getParent(), 0);
    }
    const hkDataObjectImpl *impl = obj.getImplementation();
    hkDataArray arr(a);
    const_cast<hkDataObjectImpl *>(impl)->assign(handle, const_cast<hkDataArrayImpl *>(arr.getImplementation()));
    return a;
}

hkEnum<hkDataWorld::DataWorldType, int> hkDataWorldDict::getType() const {
    return hkEnum<hkDataWorld::DataWorldType, int>(hkDataWorld::TYPE_DICTIONARY);
}

void hkDataWorldDict::findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &arArray) const {
    m_tracker->findTrackedClasses(arArray);
}

void hkDataWorldDict::setClassVersion(hkDataClass &apArg2, int apArg3) {
    hkDataClassImpl *pDataClassImpl = apArg2.getImplementation();
    static_cast<hkDataClassDict *>(apArg2.getImplementation())->m_version = apArg3;
}
