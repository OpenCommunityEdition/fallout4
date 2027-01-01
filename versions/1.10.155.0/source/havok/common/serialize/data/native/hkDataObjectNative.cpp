#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/reflection/util/hkvariantdatautil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"

namespace hkString { void memCpy(void *, const void *, int); }
namespace hkDataObjectUtil { hkTypeManager::Type *getTypeFromMemberType(hkTypeManager &, hkClassMember::Type, hkClassMember::Type, const hkClass *, int); }

hkDataClassNative::hkDataClassNative(const hkClass *apClass, hkDataWorldNative *apDataWorldNative) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_class = apClass;
    m_world = apDataWorldNative;
}

const hkDataWorld *hkDataClassNative::getWorld() const {
    return m_world;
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

hkDataArrayNative::hkDataArrayNative(hkDataWorldNative *apDataWorldNative, void *apBuffer, int aiValue, int aiValue2,
                                     hkClassMember::Type aeType, hkClassMember::Type aeType2, const hkClass *apClass, int aiValue3,
                                     void *apBuffer2) : m_world(apDataWorldNative), m_address(apBuffer), m_arraySize(aiValue),
                                     m_elementStride(aiValue2), m_nativeType(aeType), m_nativeSubType(aeType2), m_class(apClass),
                                     m_tupleCount(aiValue3), m_arrayObject(apBuffer2) {
    m_dataType = apDataWorldNative->getTypeFromMemberType(aeType, aeType2, apClass, aiValue3);
}

hkTypeManager::Type *hkDataArrayNative::getType() const {
    return m_dataType;
}

hkDataWorld *hkDataArrayNative::getWorld() const {
    return m_world;
}

void hkDataArrayNative::clear() {
    hkVariantDataUtil::clearArray(m_world->m_infoReg, m_arrayObject, m_nativeType, m_class);
}

void hkDataArrayNative::reserve(int aiValue) {
    m_address = hkVariantDataUtil::reserveArray(m_arrayObject, m_nativeType, m_class, aiValue);
}

void hkDataArrayNative::setSize(int aiValue) {
    if (aiValue != getSize())
        m_address = hkVariantDataUtil::setArraySize(m_world->m_infoReg, m_arrayObject, m_nativeType, m_class, aiValue);
}

int hkDataArrayNative::getSize() const {
    if (m_arrayObject)
        return hkVariantDataUtil::getArraySize(m_arrayObject);
    return m_arraySize;
}

int hkDataArrayNative::getUnderlyingIntegerSize() const {
    return static_cast<unsigned int>(m_nativeType - 9) > 1 ? 4 : 8;
}

const hkDataClassImpl *hkDataArrayNative::getClass() const {
    if (m_class)
        return m_world->findClass(const_cast<hkClass *>(m_class)->getName());
    return 0;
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

void hkDataArrayNative::setAll(const unsigned char *v, int n) {
    hkClassMember::Type type = hkClassMember::TYPE_UINT8;
    if (m_nativeType == hkClassMember::TYPE_BOOL) {
        type = hkClassMember::TYPE_BOOL;
    } else if (m_nativeType == hkClassMember::TYPE_CHAR)
        type = hkClassMember::TYPE_CHAR;
    if (type == m_nativeType) {
        setSize(n);
        hkString::memCpy(m_address, v, hkClassMember::getClassMemberTypeProperties(type).m_size * n);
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

hkDataObjectNative::hkDataObjectNative(const hkVariant &arVariant, hkDataWorldNative *apDataWorldNative, hkBool aBool) :
                                       m_object(*const_cast<hkVariant *>(&arVariant)), m_world(apDataWorldNative), m_hasOwnedRef(aBool) {}

hkDataObject_Handle hkDataObjectNative::getHandle() const {
    hkDataObject_Handle kDataObject_Handle;
    void *pData = m_object.getAddress();
    const hkClass *sourcePtr = &m_object.getClass();
    kDataObject_Handle.p0 = pData;
    kDataObject_Handle.p1 = const_cast<hkClass *>(const_cast<hkClass *>(sourcePtr)->hasVtable() ? 0 : sourcePtr);
    return kDataObject_Handle;
}

const hkDataClassImpl *hkDataObjectNative::getClass() const {
    if (&m_object.getClass())
        return m_world->findClass(const_cast<hkClass *>(&m_object.getClass())->getName());
    return 0;
}

unsigned int hkDataObjectNative::isSet(const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle) {
    hkClassMemberAccessor kClassMemberAccessor(m_object.getAddress(),
        reinterpret_cast<const hkClassMember *>(ap_hkDataObject_MemberHandle));
    return kClassMemberAccessor.isOk();
}

int hkDataObjectNative::getMemberIterator() const {
    return 0;
}

unsigned int hkDataObjectNative::isValid(int it) const {
    return it < const_cast<hkClass *>(&m_object.getClass())->getNumMembers();
}

int hkDataObjectNative::getNextMember(int aiValue) const {
    return aiValue + 1;
}

void hkDataObjectNative::destroy() {}

void hkDataObjectNative::assign(const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle,
                                const hkDataObject_Value &arDataObject_Value) {
    hkDataObjectImpl::assignValueImpl(this, ap_hkDataObject_MemberHandle, arDataObject_Value);
}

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

hkTypeManager::Type *hkDataWorldNative::getTypeFromMemberType(hkClassMember::Type aeType, hkClassMember::Type aeType2,
                                                              const hkClass *apClass, int aiValue) {
    return hkDataObjectUtil::getTypeFromMemberType(m_typeManager, aeType, aeType2, apClass, aiValue);
}

void hkDataWorldNative::setClassRegistry(const hkClassNameRegistry *apClassNameRegistry) {
    m_reg = apClassNameRegistry;
}

void hkDataWorldNative::setVtableRegistry(const hkVtableClassRegistry *apVtableClassRegistry) {
    m_vtable = apVtableClassRegistry;
}

void hkDataWorldNative::setContents(void *apBuffer, const hkClass &arClass) {
    m_contents.m_object = apBuffer;
    const hkClass *pClassByName = m_reg->getClassByName(arClass.getName());
    if (arClass.hasVtable())
        m_contents.m_class = hkVariantDataUtil::findMostDerivedClass(apBuffer, m_vtable, m_reg);
    else
        m_contents.m_class = pClassByName;
    if (!m_contents.m_class)
        m_contents.m_object = 0;
}

hkDataClassImpl *hkDataWorldNative::newClass(const hkDataClass::Cinfo &arCinfo) {
    return 0;
}

hkDataArrayImpl *hkDataWorldNative::newArray(hkDataObject &arDataObject, const _hkDataObject_MemberHandle *ap_hkDataObject_MemberHandle,
                                             const hkDataClass_MemberInfo &arDataClass_MemberInfo) const {
    return 0;
}
