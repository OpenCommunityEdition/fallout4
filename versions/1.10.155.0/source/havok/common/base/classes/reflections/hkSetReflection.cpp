#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/set/hkset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkSetUint32Class;
extern const hkClass hkSetUint64Class;
extern const hkClass hkIntRealPairClass;
extern const hkClass hkSetIntFloatPairClass;
extern const hkClass hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass;
extern const hkClass hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass;
extern const hkClass hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass;
extern const hkTypeInfo hkIntRealPairTypeInfo;
extern const hkTypeInfo hkSetIntFloatPairTypeInfo;
extern const hkTypeInfo hkSetUint32TypeInfo;
extern const hkTypeInfo hkSetUint64TypeInfo;

static const hkInternalClassMember hkIntRealPairClass_Members[] = {
    {"key", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkIntRealPair, m_key), 0},
    {"value", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkIntRealPair, m_value), 0},
};

const hkClass hkIntRealPairClass(
    "hkIntRealPair",
    0,
    sizeof(hkIntRealPair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkIntRealPairClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkIntRealPair::staticClass() {
    return hkIntRealPairClass;
}

static void finishLoadedObjecthkIntRealPair(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkIntRealPair(f);
}

static void cleanupLoadedObjecthkIntRealPair(void *p) {
    static_cast<hkIntRealPair *>(p)->~hkIntRealPair();
}

const hkTypeInfo hkIntRealPairTypeInfo(
    "hkIntRealPair",
    "!hkIntRealPair",
    finishLoadedObjecthkIntRealPair,
    cleanupLoadedObjecthkIntRealPair,
    0,
    sizeof(hkIntRealPair));

const hkClass hkSetIntFloatPairClass(
    "hkSetIntFloatPair",
    &hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass,
    sizeof(hkSetIntFloatPair),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkSetIntFloatPair::staticClass() {
    return hkSetIntFloatPairClass;
}

static void finishLoadedObjecthkSetIntFloatPair(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSetIntFloatPair(f);
}

static void cleanupLoadedObjecthkSetIntFloatPair(void *p) {
    static_cast<hkSetIntFloatPair *>(p)->~hkSetIntFloatPair();
}

const hkTypeInfo hkSetIntFloatPairTypeInfo(
    "hkSetIntFloatPair",
    "!hkSetIntFloatPair",
    finishLoadedObjecthkSetIntFloatPair,
    cleanupLoadedObjecthkSetIntFloatPair,
    0,
    sizeof(hkSetIntFloatPair));

const hkClass hkSetUint32Class(
    "hkSetUint32",
    &hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass,
    sizeof(hkSetUint32),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkSetUint32::staticClass() {
    return hkSetUint32Class;
}

static void finishLoadedObjecthkSetUint32(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSetUint32(f);
}

static void cleanupLoadedObjecthkSetUint32(void *p) {
    static_cast<hkSetUint32 *>(p)->~hkSetUint32();
}

const hkTypeInfo hkSetUint32TypeInfo(
    "hkSetUint32",
    "!hkSetUint32",
    finishLoadedObjecthkSetUint32,
    cleanupLoadedObjecthkSetUint32,
    0,
    sizeof(hkSetUint32));

const hkClass hkSetUint64Class(
    "hkSetUint64",
    &hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass,
    sizeof(hkSetUint64),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkSetUint64::staticClass() {
    return hkSetUint64Class;
}

static void finishLoadedObjecthkSetUint64(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSetUint64(f);
}

static void cleanupLoadedObjecthkSetUint64(void *p) {
    static_cast<hkSetUint64 *>(p)->~hkSetUint64();
}

const hkTypeInfo hkSetUint64TypeInfo(
    "hkSetUint64",
    "!hkSetUint64",
    finishLoadedObjecthkSetUint64,
    cleanupLoadedObjecthkSetUint64,
    0,
    sizeof(hkSetUint64));

const hkClass hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass("hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair", 0, sizeof(hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> >::Members), 2, 0, 0, 0, 0);
const hkClass hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass("hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint", 0, sizeof(hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int> >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int> >::Members), 2, 0, 0, 0, 0);
const hkClass hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass("hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong", 0, 24, 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64> >::Members), 2, 0, 0, 0, 0);
