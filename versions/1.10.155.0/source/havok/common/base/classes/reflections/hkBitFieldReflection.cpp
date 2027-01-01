#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkBitFieldClass;
extern const hkClass hkOffsetBitFieldClass;
extern const hkClass hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
extern const hkTypeInfo hkBitFieldTypeInfo;
extern const hkTypeInfo hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorTypeInfo;
extern const hkClass hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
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
