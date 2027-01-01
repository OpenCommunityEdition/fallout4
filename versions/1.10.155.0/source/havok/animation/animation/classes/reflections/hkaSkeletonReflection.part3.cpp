#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3bb0
// hkaSkeleton::staticClass   hkaskeletonreflection.cpp:179
namespace f4m_1419b3bc0 {
extern unsigned char hkaSkeletonClass_f[];

void* hkaSkeleton_staticClass()
{
    return hkaSkeletonClass_f;
}
}   // namespace f4m_1419b3bc0

// @f4 0x1419b3bc0
// hkaSkeleton::LocalFrameOnBone::staticClass   hkaskeletonreflection.cpp:65
namespace f4m_1419b3bd0 {
extern unsigned char hkaSkeletonLocalFrameOnBoneClass_f[];

void* hkaSkeleton_LocalFrameOnBone_staticClass()
{
    return hkaSkeletonLocalFrameOnBoneClass_f;
}
}   // namespace f4m_1419b3bd0

// @f4 0x1419b3bd0
// hkaSkeleton::Partition::staticClass   hkaskeletonreflection.cpp:118
namespace f4m_1419b3be0 {
extern unsigned char hkaSkeletonPartitionClass_f[];

void* hkaSkeleton_Partition_staticClass()
{
    return hkaSkeletonPartitionClass_f;
}
}   // namespace f4m_1419b3be0

// @f4 0x1419b3be0
// finishLoadedObjecthkaSkeletonLocalFrameOnBone   hkaskeletonreflection.cpp:72
namespace f4m_1419b3bf0 {
void finishLoadedObjecthkaSkeletonLocalFrameOnBone_f()
{
}
}   // namespace f4m_1419b3bf0

// @f4 0x1419b3bf0
// cleanupLoadedObjecthkaSkeletonLocalFrameOnBone   hkaskeletonreflection.cpp:78
namespace f4m_1419b3c00 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419b3c00 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419b3c00();
};

hkRefPtr_1419b3c00::~hkRefPtr_1419b3c00() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419b3c00

// @f4 0x1419b3c60
// finishLoadedObjecthkaSkeletonPartition   hkaskeletonreflection.cpp:125
namespace f4m_1419b3c70 {
void hkStringPtr_ctor(void* object);

void finishLoadedObjecthkaSkeletonPartition_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor(object);
}
}   // namespace f4m_1419b3c70

// @f4 0x1419b3c80
// cleanupLoadedObjecthkaSkeletonPartition   hkaskeletonreflection.cpp:131
namespace f4m_1419b3c90 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkaSkeletonPartition_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_1419b3c90

// @f4 0x1419b3c90
// finishLoadedObjecthkaSkeleton   hkaskeletonreflection.cpp:186
namespace f4m_1419b3ca0 {
extern void* DAT_142dbec88;

void hkStringPtr_ctor(void* p);

void finishLoadedObjecthkaSkeleton_f(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142dbec88;
        hkStringPtr_ctor((char*)self + 0x10);
    }
}
}   // namespace f4m_1419b3ca0

// @f4 0x1419b3cc0
// cleanupLoadedObjecthkaSkeleton   hkaskeletonreflection.cpp:192
namespace f4m_1419b3cd0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaSkeleton_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b3cd0

// @f4 0x1419b3cd0
// getVtablehkaSkeleton   hkaskeletonreflection.cpp:196
namespace f4m_1419b3ce0 {
// src: PC_PDB_2019 0x1419b3ce0

class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f = hkFinishLoadedObjectFlag());
    void* m_data;
};

class hkaSkeleton {
public:
    virtual void* getClass();
    int m_referenceCount;
    hkStringPtr m_name;
    unsigned char m_unk18[0x70];
};

void* getVtablehkaSkeleton()
{
    hkaSkeleton u;
    return *(void**)&u;
}
}   // namespace f4m_1419b3ce0

// @f4 0x1419b3dc0
// hkaSkeleton::Partition::Partition   hkaskeleton.h:72
namespace f4m_1419b3dd0 {
void hkStringPtr_ctor(void*);

void* hkaSkeleton_Partition_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_1419b3dd0

// @f4 0x142ae4bd0
// `dynamic initializer for 'hkaSkeletonClass''   hkaskeletonreflection.cpp:176
namespace f4m_142ae4be0 {
extern unsigned char hkaSkeletonClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaSkeletonClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaSkeletonClass()
{
    hkClass_ctor(hkaSkeletonClass_f, "hkaSkeleton", hkReferencedObjectClass_f, 136, 0, 0, 0, 0, hkaSkeletonClass_Members, 8, 0, 0, 0, 5);
}
}   // namespace f4m_142ae4be0

// @f4 0x142ae4c40
// `dynamic initializer for 'hkaSkeletonLocalFrameOnBoneClass''   hkaskeletonreflection.cpp:62
namespace f4m_142ae4c50 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaSkeletonLocalFrameOnBoneClass_f;
extern hkClassMember const hkaSkeleton_LocalFrameOnBoneClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaSkeletonLocalFrameOnBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaSkeletonLocalFrameOnBone()
{
    hkClass_ctor(&hkaSkeletonLocalFrameOnBoneClass_f, "hkaSkeletonLocalFrameOnBone", 0, 0x10, 0, 0, 0, 0, hkaSkeleton_LocalFrameOnBoneClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4c50

// @f4 0x142ae4ca0
// `dynamic initializer for 'hkaSkeletonPartitionClass''   hkaskeletonreflection.cpp:115
namespace f4m_142ae4cb0 {
extern unsigned char hkaSkeleton_PartitionClass_Members[];
extern unsigned char hkaSkeletonPartitionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaSkeletonPartitionClass()
{
    hkClass_ctor(hkaSkeletonPartitionClass_f, "hkaSkeletonPartition", 0, 16, 0, 0, 0, 0, hkaSkeleton_PartitionClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae4cb0

// @f4 0x142ae4d10
// `dynamic initializer for 'hkaSkeletonTypeInfo''   hkaskeletonreflection.cpp:218
namespace f4m_142ae4d20 {
extern const char* hkaSkeletonTypeInfo_f;
extern const char* DAT_145b08f88;
extern void* DAT_145b08f90;
extern void* DAT_145b08f98;
extern void* DAT_145b08fa0;
extern unsigned __int64 DAT_145b08fa8;
void* getVtablehkaSkeleton_f();
void finishLoadedObjecthkaSkeleton_f(void* apObject);
void cleanupLoadedObjecthkaSkeleton_f(void* apObject);

void init_hkaSkeletonTypeInfo()
{
	void* pType = getVtablehkaSkeleton_f();
	hkaSkeletonTypeInfo_f = "hkaSkeleton";
	DAT_145b08f88 = "!hkaSkeleton";
	DAT_145b08f90 = finishLoadedObjecthkaSkeleton_f;
	DAT_145b08f98 = cleanupLoadedObjecthkaSkeleton_f;
	DAT_145b08fa0 = pType;
	DAT_145b08fa8 = 0x88;
}
}   // namespace f4m_142ae4d20
