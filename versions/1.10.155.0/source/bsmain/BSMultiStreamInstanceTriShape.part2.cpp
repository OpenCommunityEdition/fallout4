#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x141cc31c0
// BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape   bsmultistreaminstancetrishape.cpp:120
namespace f4m_141cc31d0 {
// src: PC_PDB_2019 0x141cc31d0
void BSTArrayHeapAllocator_ctor(void* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* base);      // BSTArrayBase::BSTArrayBase

struct Renderer_145c08f08
{
    struct VTable
    {
        void* slots[45];
        unsigned int (*Slot45)(Renderer_145c08f08* self, void* shape, unsigned int maxInstances); // +0x168
    };
    VTable* vtbl;
};
extern Renderer_145c08f08* IRendererResourceManager_pInstance;

class BSTriShape
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();
    char pad08[0x150];
    unsigned char ucType; // +0x158
    char pad159[0x17];
};

class BSInstanceTriShape : public BSTriShape
{
public:
    BSInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount)
        : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount) {}
};

struct Array_141cc31d0
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array_141cc31d0()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiMaxInstances);
    virtual ~BSMultiStreamInstanceTriShape();
    Array_141cc31d0 kStreams;     // +0x170
    unsigned int uiField188;
    unsigned int uiMaxInstances;  // +0x18c
    unsigned int uiField190;
    void* pField198;
    void* pField1a0;
    unsigned int uiField1a8;
};

BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiMaxInstances)
    : BSInstanceTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount),
      uiField188(0), uiMaxInstances(0), uiField190(0), pField198(0), pField1a0(0), uiField1a8(0)
{
    ucType = 10;
    uiMaxInstances = IRendererResourceManager_pInstance->vtbl->Slot45(IRendererResourceManager_pInstance, this, auiMaxInstances);
}
}   // namespace f4m_141cc31d0

// @f4 0x141cc3260
// BSMultiStreamInstanceTriShape::~BSMultiStreamInstanceTriShape   bsmultistreaminstancetrishape.cpp:166
namespace f4m_141cc3270 {
// Stand-ins for engine types whose full definitions live in other units.
// src: PC_PDB_2019 0x141cc3270

extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTriShape_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);

extern "C" unsigned int DAT_1438cce00;
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" MemoryManager DAT_1438cc980;

class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
};

// The global attachment manager; its detach method sits at vtable slot 41.
struct AttachManager {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40();
    virtual void DetachInstance(void*);
};
extern "C" AttachManager* IRendererResourceManager_pInstance;

struct InstanceGroup : NiRefObject {
    char reserved[0x38];
    void* attachNode;
};

struct InstanceGroupArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~InstanceGroupArray() {
        if (allocator.data) {
            allocator.Deallocate();
            uint32_t& count = base.size; count = 0;
        }
        if (allocator.data) {
            allocator.Deallocate();
            uint32_t& count = base.size; count = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class BSTriShape {
public:
    virtual ~BSTriShape();
    char shapeData[0x168];
};

class BSInstanceTriShape : public BSTriShape {};

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    virtual ~BSMultiStreamInstanceTriShape();

private:
    InstanceGroupArray groups;
    char rest[0x28];
};

// src: PC_PDB_2019 0x141cc3270
BSMultiStreamInstanceTriShape::~BSMultiStreamInstanceTriShape() {
    for (uint32_t i = 0; i < groups.base.size; ++i) {
        InstanceGroup* group = static_cast<InstanceGroup**>(groups.allocator.data)[i];
        if (!group)
            continue;
        IRendererResourceManager_pInstance->DetachInstance(group->attachNode);
        group->NiRefObject::~NiRefObject();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(group, false);
    }
}
}   // namespace f4m_141cc3270

// @f4 0x141cc3660
// BSMultiStreamInstanceTriShape::AddGroup   bsmultistreaminstancetrishape.cpp:390
namespace f4m_141cc3670 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    unsigned int Find(const T& target) const {
        unsigned int found = ~0u;
        for (unsigned int i = 0; i < count.size && found == ~0u; ++i) {
            if (static_cast<T*>(allocator.data)[i] == target)
                found = i;
        }
        return found;
    }

    unsigned int Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(value);
        return index;
    }
};

class NiObject {
public:
    virtual ~NiObject();
    uint32_t refCount;
};

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, unsigned short*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    unsigned int AddGroup(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

// src: PC_PDB_2019 0x141cc3670
unsigned int BSMultiStreamInstanceTriShape::AddGroup(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData)
{
    InstanceGroup* group = new InstanceGroup(arGroupHeader.BoundCenter, arGroupHeader.BoundExtent, true,
        uiNumTrianglesPerInstance * arGroupHeader.uiInstanceCount, arGroupHeader.uiInstanceCount,
        apfInstanceData, arGroupHeader.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    unsigned int index = GroupsA.Find(0);
    if (index == ~0u)
        index = GroupsA.Add(group);
    else
        GroupsA[index] = group;
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
    ++uiActiveGroupCount;
    return index;
}
}   // namespace f4m_141cc3670

// @f4 0x141cc3bb0
// BSMultiStreamInstanceTriShape::AddGroup   bsmultistreaminstancetrishape.cpp:296
namespace f4m_141cc3bc0 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    unsigned int Find(const T& target) const {
        unsigned int found = ~0u;
        for (unsigned int i = 0; i < count.size && found == ~0u; ++i) {
            if (static_cast<T*>(allocator.data)[i] == target)
                found = i;
        }
        return found;
    }

    unsigned int Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(value);
        return index;
    }
};

class NiObject {
public:
    virtual ~NiObject();
    uint32_t refCount;
};

class BSIOStreamTraits {
public:
    unsigned int Read(void* buffer, unsigned int bytes);
};
class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, BSIStream*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    unsigned int AddGroup(BSIStream* apIStream);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

// src: PC_PDB_2019 0x141cc3bc0
unsigned int BSMultiStreamInstanceTriShape::AddGroup(BSIStream* apIStream)
{
    GroupHeader gh;
    apIStream->traits.Read(&gh, sizeof(gh));
    InstanceGroup* group = new InstanceGroup(gh.BoundCenter, gh.BoundExtent, true, gh.uiTriangleCount,
        gh.uiInstanceCount, apIStream, gh.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    unsigned int index = GroupsA.Find(0);
    if (index == ~0u)
        index = GroupsA.Add(group);
    else
        GroupsA[index] = group;
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
    ++uiActiveGroupCount;
    return index;
}
}   // namespace f4m_141cc3bc0

// @f4 0x141cc3d70
// BSMultiStreamInstanceTriShape::AddGroupQueued   bsmultistreaminstancetrishape.cpp:448
namespace f4m_141cc3d80 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    template<class A, class B, class C> void Add(A first, B second, C third) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(first, second, third);
    }
};

class NiObject {
public:
    virtual ~NiObject();
    uint32_t refCount;
};

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, unsigned short*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* handles;

        GroupAttachTask(BSMultiStreamInstanceTriShape* s, InstanceGroup* g, BSTArray<unsigned int, BSTArrayHeapAllocator>* h) :
            shape(s), group(g), handles(h) {}
    };
    void AddGroupQueued(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> BSMultiStreamInstanceTriShape_GroupAttachQueue;

// src: PC_PDB_2019 0x141cc3d80
void BSMultiStreamInstanceTriShape::AddGroupQueued(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    InstanceGroup* group = new InstanceGroup(arGroupHeader.BoundCenter, arGroupHeader.BoundExtent, true,
        uiNumTrianglesPerInstance * arGroupHeader.uiInstanceCount, arGroupHeader.uiInstanceCount,
        apfInstanceData, arGroupHeader.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Add(this, group, &arHandles);
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace f4m_141cc3d80

// @f4 0x141cc4260
// BSMultiStreamInstanceTriShape::AddGroupQueued   bsmultistreaminstancetrishape.cpp:421
namespace f4m_141cc4270 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    template<class A, class B, class C> void Add(A first, B second, C third) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(first, second, third);
    }
};

class BSIOStreamTraits {
public:
    unsigned int Read(void* buffer, unsigned int bytes);
};
class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, BSIStream*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* handles;

        GroupAttachTask(BSMultiStreamInstanceTriShape* s, InstanceGroup* g, BSTArray<unsigned int, BSTArrayHeapAllocator>* h) :
            shape(s), group(g), handles(h) {}
    };
    void AddGroupQueued(BSIStream* apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> BSMultiStreamInstanceTriShape_GroupAttachQueue;

// src: PC_PDB_2019 0x141cc4270
void BSMultiStreamInstanceTriShape::AddGroupQueued(BSIStream* apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    GroupHeader gh;
    apIStream->traits.Read(&gh, sizeof(gh));
    InstanceGroup* group = new InstanceGroup(gh.BoundCenter, gh.BoundExtent, true, gh.uiTriangleCount,
        gh.uiInstanceCount, apIStream, gh.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Add(this, group, &arHandles);
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace f4m_141cc4270

// @f4 0x141cc4d20
// BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue   bsmultistreaminstancetrishape.cpp:276
namespace f4m_141cc4d30 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};

extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" LONG NiRefObject_ms_uiObjects;
class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class NiRefObject {
public:
    virtual ~NiRefObject() { InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();
    unsigned int refCount;
};
class BSMultiBoundShape : public NiRefObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) float center[3];
    __declspec(align(16)) float halfExtents[3];
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[41];
    void (*releaseVertexStream)(InstanceRenderer*, void*);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* IRendererResourceManager_pInstance;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
    void RemoveAt(unsigned int i) {
        unsigned int tail = this->size - i - 1;
        unsigned int moveCount = tail < 1 ? tail : 1;
        this->MoveItems(this->data, i, this->size - moveCount, moveCount, sizeof(T));
        --this->size;
    }
};

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        ~InstanceGroup() { IRendererResourceManager_pInstance->vtable->releaseVertexStream(IRendererResourceManager_pInstance, pVertexStream); }
        static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int>* handles;
    };
    static void RemoveFromGroupAttachQueue(BSTArray<unsigned int>* apHandles);
};
extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask> BSMultiStreamInstanceTriShape_GroupAttachQueue;
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;

// src: PC_PDB_2019 0x141cc4d30
void BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue(BSTArray<unsigned int>* apHandles)
{
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    for (unsigned int i = 0; i < BSMultiStreamInstanceTriShape_GroupAttachQueue.size; ++i) {
        GroupAttachTask& task = BSMultiStreamInstanceTriShape_GroupAttachQueue[i];
        if (apHandles == task.handles) {
            delete task.group;
            BSMultiStreamInstanceTriShape_GroupAttachQueue.RemoveAt(i);
            --i;
        }
    }
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace f4m_141cc4d30
