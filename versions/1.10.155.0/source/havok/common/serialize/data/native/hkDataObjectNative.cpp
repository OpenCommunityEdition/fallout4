#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/reflection/util/hkvariantdatautil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

namespace hkString { void memCpy(void *, const void *, int); }

hkDataClassNative::hkDataClassNative(const hkClass *apClass, hkDataWorldNative *apDataWorldNative) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_class = apClass;
    m_world = apDataWorldNative;
}

const char *hkDataClassNative::getName() const {
    return m_class->getName();
}

int hkDataClassNative::getVersion() const {
    return m_class->getDescribedVersion();
}

int hkDataClassNative::getNumDeclaredMembers() const {
    return m_class->getNumDeclaredMembers();
}

int hkDataClassNative::getDeclaredMemberIndexByName(const char *apString) const {
    return m_class->getDeclaredMemberIndexByName(apString);
}

int hkDataClassNative::getNumMembers() const {
    return m_class->getNumMembers();
}

int hkDataClassNative::getMemberIndexByName(const char *apString) const {
    return m_class->getMemberIndexByName(apString);
}

void hkDataClassNative::fillMemberInfo(const hkClassMember &arClassMember, hkDataClass_MemberInfo &arDataClass_MemberInfo) const {
    _fillMemberInfo(this, m_world, arClassMember, arDataClass_MemberInfo);
}

void hkDataClassNative::getDeclaredMemberInfo(int aiValue, hkDataClass_MemberInfo &arDataClass_MemberInfo) const {
    _fillMemberInfo(this, m_world, m_class->getDeclaredMember(aiValue), arDataClass_MemberInfo);
    arDataClass_MemberInfo.m_valuePtr = m_class->getDeclaredDefault(aiValue);
}

void hkDataClassNative::getMemberInfo(int aiValue, hkDataClass_MemberInfo &arDataClass_MemberInfo) const {
    _fillMemberInfo(this, m_world, m_class->getMember(aiValue), arDataClass_MemberInfo);
    arDataClass_MemberInfo.m_valuePtr = m_class->getDefault(aiValue);
}

hkTypeManager::Type *hkDataArrayNative::getType() const {
    return m_dataType;
}

void hkDataArrayNative::reserve(int aiValue) {
    m_address = hkVariantDataUtil::reserveArray(m_arrayObject, m_nativeType, m_class, aiValue);
}

int hkDataArrayNative::getSize() const {
    if (m_arrayObject)
        return hkVariantDataUtil::getArraySize(m_arrayObject);
    return m_arraySize;
}

void hkDataArrayNative::setAll(const hkBool *apBool, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_BOOL) {
        setSize(aiValue);
        hkString::memCpy(m_address, apBool, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_BOOL).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const char *apString, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_CHAR) {
        setSize(aiValue);
        hkString::memCpy(m_address, apString, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_CHAR).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const signed char *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_INT8) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_INT8).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const short *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_INT16) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_INT16).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const unsigned short *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_UINT16) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_UINT16).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const int *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_INT32) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_INT32).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const unsigned int *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_UINT32) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_UINT32).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const __int64 *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_INT64) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_INT64).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const unsigned __int64 *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_UINT64) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_UINT64).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const float *apValue, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_REAL) {
        setSize(aiValue);
        hkString::memCpy(m_address, apValue, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_REAL).m_size * aiValue);
    }
}

void hkDataArrayNative::setAll(const hkHalf *apHalf, int aiValue) {
    if (m_nativeType == hkClassMember::TYPE_HALF) {
        setSize(aiValue);
        hkString::memCpy(m_address, apHalf, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_HALF).m_size * aiValue);
    }
}

void hkDataArrayNative::setArray(int aiValue, hkDataArrayImpl *apDataArrayImpl) {}

unsigned int hkDataObjectNative::isSet(const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle) {
    hkClassMemberAccessor kClassMemberAccessor(m_object.getAddress(),
        reinterpret_cast<const hkClassMember *>(ap_hkDataObject_MemberHandle));
    return kClassMemberAccessor.isOk();
}

int hkDataObjectNative::getMemberIterator() const {
    return 0;
}

int hkDataObjectNative::getNextMember(int aiValue) const {
    return aiValue + 1;
}

void hkDataObjectNative::destroy() {}

void hkDataObjectNative::assign(const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle, hkDataArrayImpl *apDataArrayImpl) {}

void hkDataObjectNative::getMemberInfo(const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle,
                                       hkDataClass_MemberInfo &arDataClass_MemberInfo) {
    hkDataClassNative::_fillMemberInfo(0, m_world, *reinterpret_cast<const hkClassMember *>(ap_hkDataObject_MemberHandle),
        arDataClass_MemberInfo);
}

unsigned int hkDataObjectNative::createdDuringPatching() const {
    return 0;
}

void hkDataObjectNative::destroyMember(const char *apString) {}
