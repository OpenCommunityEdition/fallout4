#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/util/hkvariantdatautil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"

int hkVariantDataUtil::calcElementSize(hkClassMember::Type aeType, const hkClass *apClass) {
    if (aeType == hkClassMember::TYPE_STRUCT)
        return apClass->getObjectSize();
    return hkClassMember::getClassMemberTypeProperties(aeType).m_size;
}

__int64 hkVariantDataUtil::getInt(hkClassMember::Type type, hkClassMember::Type subType, const void *data) {
    if (type == hkClassMember::TYPE_ENUM || type == hkClassMember::TYPE_FLAGS)
        return getInt(subType, data);
    return getInt(type, data);
}

void hkVariantDataUtil::setInt(hkClassMember::Type aeType, hkClassMember::Type aeType2, void *apBuffer, __int64 aiValue) {
    if (aeType != hkClassMember::TYPE_ENUM && aeType != hkClassMember::TYPE_FLAGS)
        setInt(aeType, apBuffer, aiValue);
    else
        setInt(aeType2, apBuffer, aiValue);
}

void hkVariantDataUtil::clearArray(const hkTypeInfoRegistry *target, void *state, hkClassMember::Type count, const hkClass *ptr) {
    if (static_cast<unsigned int *>(state)[2]) {
        deleteArray(target, count, ptr, *static_cast<unsigned int **>(state), static_cast<unsigned int *>(state)[2],
            calcElementSize(count, ptr));
        static_cast<unsigned int *>(state)[2] = 0;
    }
}

void *hkVariantDataUtil::setArraySize(const hkTypeInfoRegistry *infoReg, void *arrayIn, hkClassMember::Type type, const hkClass *cls,
    int size) {
    int oldSize = static_cast<hkArrayBase<char> *>(arrayIn)->getSize();
    if (oldSize == size)
        return const_cast<char *>(static_cast<hkArrayBase<char> *>(arrayIn)->begin());
    int eleSize = calcElementSize(type, cls);
    if (size < static_cast<hkArrayBase<char> *>(arrayIn)->getSize()) {
        deleteArray(infoReg, type, cls, &static_cast<hkArrayBase<char> *>(arrayIn)->begin()[eleSize * size], oldSize - size, eleSize);
    } else {
        if (static_cast<hkArrayBase<char> *>(arrayIn)->getCapacity() < size)
            hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, arrayIn, size, eleSize);
        newArray(infoReg, type, cls, &static_cast<hkArrayBase<char> *>(arrayIn)->begin()[eleSize * oldSize], size - oldSize, eleSize);
    }
    static_cast<hkArrayBase<char> *>(arrayIn)->setSizeUnchecked(size);
    return const_cast<char *>(static_cast<hkArrayBase<char> *>(arrayIn)->begin());
}

void *hkVariantDataUtil::reserveArray(void *array, hkClassMember::Type type, const hkClass *klass, int numElem) {
    int elemSize = calcElementSize(type, klass);
    hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, array, numElem, elemSize);
    return *static_cast<void **>(array);
}

int hkVariantDataUtil::calcNumReals(hkClassMember::Type type, int tupleSize) {
    if (tupleSize <= 0)
        tupleSize = 1;
    switch (type) {
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_HALF:
        return tupleSize;
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
        return tupleSize * 4;
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
        return tupleSize * 12;
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
        return tupleSize * 16;
    default:
        return 0;
    }
}

void hkVariantDataUtil::setPointer(const hkClass &cls, void *obj, void **dst, hkBool isReferenced) {
    if (cls.hasVtable() && isReferenced) {
        hkReferencedObject *n = static_cast<hkReferencedObject *>(obj);
        if (n)
            n->addReference();
        hkReferencedObject *o = static_cast<hkReferencedObject *>(*dst);
        if (o)
            o->removeReference();
    }
    *dst = obj;
}

unsigned __int64 hkVariantDataUtil::calcBasicElementSize(hkClassMember::Type aeType, const hkClass *apClass) {
    if (aeType != hkClassMember::TYPE_STRUCT)
        return hkClassMember::getClassMemberTypeProperties(aeType).m_size;
    return apClass->getObjectSize();
}

unsigned __int64 hkVariantDataUtil::calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass *klass,
    int tupleSize) {
    unsigned __int64 size;
    switch (type) {
    case hkClassMember::TYPE_ARRAY:
        return 16;
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
        size = calcBasicElementSize(subType, klass);
        break;
    default:
        size = calcBasicElementSize(type, klass);
        break;
    }
    if (tupleSize > 0)
        size *= tupleSize;
    return size;
}
