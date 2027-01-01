#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

extern const hkClass hkBitFieldClass;
extern const hkClass hkOffsetBitFieldClass;
extern const hkClass hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
extern const hkClass hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
extern const hkClass hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
extern const hkClass hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
extern const hkTypeInfo hkBitFieldTypeInfo;
extern const hkTypeInfo hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorTypeInfo;
extern const hkTypeInfo hkOffsetBitFieldTypeInfo;
extern const hkTypeInfo hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorTypeInfo;

const hkClass hkBitFieldClass(
    "hkBitField",
    &hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass,
    sizeof(hkBitField),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    2);

const hkClass &hkBitField::staticClass() {
    return hkBitFieldClass;
}

static void finishLoadedObjecthkBitField(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkBitField(f);
}

static void cleanupLoadedObjecthkBitField(void *p) {
    static_cast<hkBitField *>(p)->~hkBitField();
}

const hkTypeInfo hkBitFieldTypeInfo(
    "hkBitField",
    "!hkBitField",
    finishLoadedObjecthkBitField,
    cleanupLoadedObjecthkBitField,
    0,
    sizeof(hkBitField));

const hkClass hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass("hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, sizeof(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::Members), 1, 0, 0, 0, 0);
const hkClass hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass("hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, sizeof(hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members[] = {
    { "words", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "numBits", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass("hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, sizeof(hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members), 2, 0, 0, 0, 0);

static void finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >(f);
}

static void cleanupLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator(void *p) {
    static_cast<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > *>(p)->~hkBitFieldStorage();
}

const hkTypeInfo hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorTypeInfo(
    "hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator",
    "!hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typename",
    finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator,
    cleanupLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator,
    0,
    sizeof(hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >));

const hkClass hkOffsetBitFieldClass(
    "hkOffsetBitField",
    &hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass,
    sizeof(hkOffsetBitField),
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

const hkClass &hkOffsetBitField::staticClass() {
    return hkOffsetBitFieldClass;
}

static void finishLoadedObjecthkOffsetBitField(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkOffsetBitField(f);
}

static void cleanupLoadedObjecthkOffsetBitField(void *p) {
    static_cast<hkOffsetBitField *>(p)->~hkOffsetBitField();
}

const hkTypeInfo hkOffsetBitFieldTypeInfo(
    "hkOffsetBitField",
    "!hkOffsetBitField",
    finishLoadedObjecthkOffsetBitField,
    cleanupLoadedObjecthkOffsetBitField,
    0,
    sizeof(hkOffsetBitField));

const hkInternalClassMember hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members[] = {
    { "words", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "offset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass("hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, sizeof(hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members), 2, 0, 0, 0, 0);

static void finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >(f);
}

static void cleanupLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator(void *p) {
    static_cast<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > *>(p)->~hkOffsetBitFieldStorage();
}

const hkTypeInfo hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorTypeInfo(
    "hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator",
    "!hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typename",
    finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator,
    cleanupLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator,
    0,
    sizeof(hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >));
