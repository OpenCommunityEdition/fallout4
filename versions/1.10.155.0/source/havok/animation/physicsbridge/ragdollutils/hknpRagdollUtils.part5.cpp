#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1419c3410
// hknpRagdollUtils::matchBoneToBody   hknpragdollutils.cpp:236
namespace f4m_1419c3420 {
// src: PC_PDB_2019 0x1419c3420
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

namespace hkString {
    int strCmp(const char* a, const char* b);
}

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    __forceinline const char* cString() const {
        return (const char*)((unsigned long long)m_stringAndFlag & ~1ULL);
    }
};

struct hkaBone {
    hkStringPtr m_name;
    bool m_lockTranslation;
};

class hkaSkeleton {
public:
    unsigned char m_f00[0x28];
    hkaBone* m_bones;
    int m_numBones;
};

struct hknpBodyCinfo {
    unsigned char m_f00[0x20];
    hkStringPtr m_name;
    unsigned char m_f28[0x38];
};

class hknpPhysicsSystemData {
public:
    unsigned char m_f00[0x40];
    hknpBodyCinfo* m_bodies;
    int m_numBodies;
};

namespace hknpRagdollUtils {
    hkResult matchBoneToBody(const hkaSkeleton* skeleton, const hknpPhysicsSystemData* systemData,
                             hkArray<int, hkContainerHeapAllocator>& boneToBodyOut) {
        int numBones = skeleton->m_numBones;
        int cap = boneToBodyOut.m_capacityAndFlags & 0x3fffffff;
        if (cap < numBones) {
            int cap2 = cap * 2;
            int newCap = (numBones < cap2) ? cap2 : numBones;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, &boneToBodyOut, newCap, 4);
        }
        int oldSize = boneToBodyOut.m_size;
        int diff = numBones - oldSize;
        int* dst = boneToBodyOut.m_data + oldSize;
        for (int k = 0; k < diff; ++k) {
            dst[k] = -1;
        }
        boneToBodyOut.m_size = numBones;

        for (int i = 0; i < skeleton->m_numBones; ++i) {
            for (int j = 0; j < systemData->m_numBodies; ++j) {
                const char* bodyName = systemData->m_bodies[j].m_name.cString();
                const char* boneName = skeleton->m_bones[i].m_name.cString();
                int cmp;
                if (boneName) {
                    if (bodyName) {
                        cmp = hkString::strCmp(boneName, bodyName);
                    } else {
                        cmp = 1;
                    }
                } else {
                    cmp = bodyName ? -1 : 0;
                }
                if (cmp == 0) {
                    boneToBodyOut.m_data[i] = j;
                    break;
                }
            }
        }
        hkResult res;
        res.m_enum = (boneToBodyOut.m_size <= 0) ? 1 : 0;
        return res;
    }
}
}   // namespace f4m_1419c3420

// @f4 0x1419c3560
// hknpRagdollUtils::getNumMatchingBodies   hknpragdollutils.cpp:256
namespace f4m_1419c3570 {
extern unsigned char DAT_142de9dd8[];
extern unsigned char DAT_142de9e60[];
int hkString_strCmp(__int64, __int64);
void hkError_messageWarning(int, __int64, __int64, int);
void hkErrStream_ctor(__int64, __int64, int);
void hkErrStream_dtor(__int64);
__int64 hkOstream_op_shift_left(__int64, __int64);
void hkOstream_op_shift_left_2(__int64, __int64);

int hknpRagdollUtils_getNumMatchingBodies(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 unused1[3];
        __int64 second;
        __int64 unused2[63];
    } locals;
    unsigned int result;
    unsigned int index;
    __int64 ptr;
    int value;
    __int64 cursor;
    unsigned int index2;
    unsigned char flag;
    __int64 index3;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    unsigned int value7;
    __int64 value8;
    result = 0;
    index = 0;
    ptr = obj2;
    value = result;
    if (*(int*)((char*)obj + 0x30) > (int)result) {
        cursor = 0;
        do {
            index2 = 0;
            flag = 0;
            if (*(int*)((char*)ptr + 0x48) > (int)index2) {
                index3 = 0;
                do {
                    ptr2 = *(__int64*)((char*)ptr + 0x40);
                    value2 = *(__int64*)((char*)obj + 0x28);
                    value3 = *(__int64*)((char*)ptr2 + index3 + 32);
                    value4 = *(__int64*)((char*)cursor + value2);
                    value5 = value3 & -2;
                    value6 = value4 & -2;
                    if (value6 != 0) {
                        if (value5 == 0) goto done;
                        value7 = hkString_strCmp(value6, value5);
                    } else {
                        value7 = value5 != 0 ? -1 : 0;
                    }
                    if (value7 == 0) {
                        if (flag != 0) {
                            hkErrStream_ctor((__int64)&locals, (__int64)&locals.second, 512);
                            value8 = (int)index2;
                            hkOstream_op_shift_left_2(hkOstream_op_shift_left((__int64)&locals, (__int64)DAT_142de9e60), ((value8 + (value8 << 1)) << 5) + *(__int64*)((char*)ptr + 0x40) + 32);
                            hkError_messageWarning((unsigned int)-1413834582, (__int64)&locals.second, (__int64)DAT_142de9dd8, 269);
                            hkErrStream_dtor((__int64)&locals);
                            goto done;
                        }
                        flag = 1;
                        ++index;
                    }
                    done:
                    ++index2;
                    index3 += 96;
                } while ((int)index2 < *(int*)((char*)ptr + 0x48));
                result = value;
            }
            ++result;
            cursor += 16;
            value = result;
        } while ((int)result < *(int*)((char*)obj + 0x30));
        result = index;
    }
    return result;
}
}   // namespace f4m_1419c3570

// @f4 0x1419c36d0
// hknpRagdollUtils::optimizeInertias   hknpragdollutils.cpp:283
namespace f4m_1419c36e0 {
struct Context_1419c36e0 {
    void* handle;               
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Result_1419c36e0 {
    uint64_t unk00;             
    uint64_t unk08;             
};

void hknpRagdollUtils_ConstraintTree_ctor(Context_1419c36e0* context, void* obj);
void hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive(Result_1419c36e0* result, void* obj, void* handle, __m128* vec);
void hknpRagdollUtils_ConstraintTree_dtor(Context_1419c36e0* context);

void hknpRagdollUtils_optimizeInertias(void* obj, float value)
{
    __m128 loaded;
    __m128 vec;
    Result_1419c36e0 result;
    Context_1419c36e0 context;

    hknpRagdollUtils_ConstraintTree_ctor(&context, obj);
    loaded = _mm_load_ss(&value);
    vec = _mm_shuffle_ps(loaded, loaded, 0);
    hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive(&result, obj, context.handle, &vec);
    hknpRagdollUtils_ConstraintTree_dtor(&context);
}
}   // namespace f4m_1419c36e0

// @f4 0x1419c3730
// hknpRagdollUtils::setCollisionLayer   hknpragdollutils.cpp:289
namespace f4m_1419c3740 {
// src: Havok SDK (hknpBodyId: a 32-bit handle, 0x7fffffff = invalid)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int i) : m_serialAndIndex(i) {}

    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }

    unsigned int m_serialAndIndex;
};

template <class T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton
{
public:
    char unk00[0x28];
    hkArray<void*> m_bones;  // 28 (only the size is read)
};

// src: PC_PDB_2019 (class hknpPhysicsSystem)
class hknpPhysicsSystem
{
public:
    void disableCollisionsBetweenConstraintBodies(int systemGroup);

    char unk00[0x20];
    hkArray<hknpBodyId> m_bodyIds;  // 20
    char unk30[0x40 - 0x30];
};

// src: PC_PDB_2019 (class hknpRagdoll, 88 bytes)
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hknpBodyId getBodyOfBone(int boneIndex) const
    {
        int bodyIndex = m_boneToBodyMap[boneIndex];
        return (bodyIndex != -1) ? m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    }

    const hkaSkeleton* m_skeleton;  // 40
    hkArray<int> m_boneToBodyMap;   // 48
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 1,
    };

    void setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo, RebuildCachesMode cacheBehavior);
};

class hknpGroupCollisionFilter
{
public:
    int getNewSystemGroup() { return ++m_nextFreeSystemGroup; }

    char unk00[0x20];
    int m_nextFreeSystemGroup;  // 20
};

namespace hknpRagdollUtils
{
    void setCollisionLayer(hknpRagdoll* ragdoll, hknpWorld* world, unsigned int layer, hknpGroupCollisionFilter* collisionFilter);
}

// src: PC_PDB_2019 0x1419c3740
void hknpRagdollUtils::setCollisionLayer(hknpRagdoll* ragdoll, hknpWorld* world, unsigned int layer, hknpGroupCollisionFilter* collisionFilter)
{
    for (int b = 0; b < ragdoll->m_skeleton->m_bones.getSize(); b++) {
        hknpBodyId bodyId = ragdoll->getBodyOfBone(b);
        if (bodyId.isValid()) {
            world->setBodyCollisionFilterInfo(bodyId, layer, hknpWorld::REBUILD_COLLISION_CACHES);
        }
    }
    ragdoll->disableCollisionsBetweenConstraintBodies(collisionFilter->getNewSystemGroup());
}
}   // namespace f4m_1419c3740

// @f4 0x1419c37e0
// hknpRagdollUtils::`anonymous namespace'::ConstraintTree::ConstraintTree   hknpragdollutils.cpp:316
namespace f4m_1419c37f0 {
struct HkArray;
struct Allocator;
struct Source;

// src: Havok hkResult note
struct Result {
    int32_t code;
};

void hkArrayUtil_reserve(Result* result, Allocator* allocator, HkArray* array, int32_t capacity,
                   int32_t elementSize);
void* hknpRagdollUtils_ConstraintTree_createConstraintTree(Source* source, HkArray* array);

// src: reasoned name
extern Allocator hkContainerHeapAllocator_s_alloc;

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Source {
    char unknown000[0x48];
    int32_t count;
};

// src: reasoned name
struct Collector {
    void* result;
    HkArray items;

    Collector(Source* source);
};

Collector::Collector(Source* source)
{
    int32_t count = source->count;
    int32_t capacity = 0;
    if (capacity < count) {
        int32_t doubled = capacity * 2;
        Result reserved;
        hkArrayUtil_reserve(&reserved, &hkContainerHeapAllocator_s_alloc, &items, count < doubled ? doubled : count, 8);
    }
    result = hknpRagdollUtils_ConstraintTree_createConstraintTree(source, &items);
}
}   // namespace f4m_1419c37f0

// @f4 0x1419c3860
// hknpRagdollUtils::`anonymous namespace'::ConstraintTree::~ConstraintTree   hknpragdollutils.cpp:323
namespace f4m_1419c3870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    bool pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, unsigned int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
void hknpRagdollUtils_ConstraintTreeNode_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(uint32_t);

void hknpRagdollUtils_ConstraintTree_dtor(Object* __restrict apArg1)
{
    int i = 0;
    if ((&apArg1->m10)[0] > i)
    {
        uint64_t offset = 0;
        void* constraint;
        do
        {
            constraint = (((void**)apArg1->m8))[offset];
            if (constraint)
            {
                void* value;
                value = constraint;
                Object2* tls;
                hknpRagdollUtils_ConstraintTreeNode_dtor(value);
                tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
                (&tls->m58)[0]->vf2(value, 0x30);
            }
            i++;
            offset++;
        } while (i < (&apArg1->m10)[0]);
    }
    int count = apArg1->m14;
    (&apArg1->m10)[0] = 0;
    if (0 <= count)
    {
        auto t3 = (Object4*)hkContainerHeapAllocator_s_alloc;
        auto t2 = apArg1->m8;
        (t3)->vf4((t2), (0x3fffffff & count) * 8);
    }
    (&apArg1->m8)[0] = 0;
    (&apArg1->m14)[0] = 0x80000000;
}
}   // namespace f4m_1419c3870

// @f4 0x1419c4250
// hknpRagdollUtils::`anonymous namespace'::ConstraintTreeNode::ConstraintTreeNode
namespace f4m_1419c4260 {
// src: PC_PDB_2019 0x1419c4260

struct ConstraintTreeArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ConstraintTreeArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class ConstraintTreeNode
{
public:
    ConstraintTreeNode();

private:
    unsigned char m_unknown[8];
    ConstraintTreeArray m_children;
    unsigned char m_gap[8];
    ConstraintTreeArray m_parents;
};

ConstraintTreeNode::ConstraintTreeNode()
{
}
}   // namespace f4m_1419c4260

// @f4 0x1419c4400
// hknpRagdollUtils::`anonymous namespace'::ConstraintTreeNode::~ConstraintTreeNode
namespace f4m_1419c4410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    uint8_t pad18[0x8];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hknpRagdollUtils_ConstraintTreeNode_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 4);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace f4m_1419c4410

// @f4 0x1419c4490
// hknpRagdollUtils::`anonymous namespace'::ConstraintTreeNode::operator new   hknpragdollutils.cpp:29
namespace f4m_1419c44a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpRagdollUtils_ConstraintTreeNode_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_1419c44a0

// @f4 0x1419c44c0
// hknpRagdollUtils::`anonymous namespace'::ConstraintTreeNode::operator delete   hknpragdollutils.cpp:29
namespace f4m_1419c44d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpRagdollUtils_ConstraintTreeNode_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1419c44d0

// @f4 0x1419c4520
// hknpRagdollUtils::`anonymous namespace'::ConstraintTreeNode::`scalar deleting destructor'
namespace f4m_1419c4530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollUtils_ConstraintTreeNode_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419c4530(void* self, uint32_t flags) {
    hknpRagdollUtils_ConstraintTreeNode_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1419c4530
