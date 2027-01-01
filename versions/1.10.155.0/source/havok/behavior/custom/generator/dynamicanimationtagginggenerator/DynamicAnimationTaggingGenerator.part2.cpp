#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f770a0
// DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator   dynamicanimationtagginggenerator.cpp:24
namespace f4m_141f770b0 {
// Minimal stand-ins for Havok generator types; fields sit at their exact offsets.
struct GeneratorPartitionInfoStandIn {
    unsigned char bytes[0x28];
};

struct GeneratorStandIn {
    const void* vtable;                           // 0x00
    unsigned char pad08[0x28];                    // 0x08
    uint64_t flags;                               // 0x30
    unsigned char pad38[0x18];                    // 0x38
    GeneratorPartitionInfoStandIn partitionInfo;  // 0x50
    uint64_t field78;                             // 0x78
    unsigned char pad80[0x10];                    // 0x80
    GeneratorStandIn* defaultGenerator;           // 0x90
};

extern "C" {
void* hkbNode_ctor(GeneratorStandIn* node, int nodeType);
void* hkbGeneratorPartitionInfo_ctor(GeneratorPartitionInfoStandIn* partitionInfo);
extern const unsigned char DAT_142dc2218[];  // hkbGenerator vftable
extern const unsigned char DAT_142ea6f38[];  // DynamicAnimationTaggingGenerator vftable
}

GeneratorStandIn* DynamicAnimationTaggingGenerator_ctor(GeneratorStandIn* self) {
    hkbNode_ctor(self, 0x15);
    self->vtable = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&self->partitionInfo);
    self->field78 = 0;
    self->flags |= 1;
    self->vtable = DAT_142ea6f38;
    self->defaultGenerator = nullptr;
    return self;
}
}   // namespace f4m_141f770b0

// @f4 0x141f77100
// DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator   dynamicanimationtagginggenerator.cpp:33
namespace f4m_141f77110 {
// src: PC_PDB_2019 0x141f77110
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    char m_partitionData[0x40];
};

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeVirtual();
    char m_pad08[0x28];
    uint64_t m_flags;
    char m_pad38[0x0b];
    uint8_t m_nodeType;
    char m_pad44[0x0c];
};

class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag)
        : hkbNode(flag), m_partitionInfo()
    {
        m_flags |= 1;
    }
    virtual void generatorVirtual();
    hkbGeneratorPartitionInfo m_partitionInfo;
};

class DynamicAnimationTaggingGenerator : public hkbGenerator {
public:
    DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag);
    virtual void taggingVirtual();
    void* m_pDefaultGenerator;
};

DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
    if (flag.m_finishing) {
        m_nodeType = 0x15;
    }
}
}   // namespace f4m_141f77110

// @f4 0x141f77150
// DynamicAnimationTaggingGenerator::cloneNode   dynamicanimationtagginggenerator.cpp:54
namespace f4m_141f77160 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DynamicAnimationTaggingGenerator_ctor_2(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f77160(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? DynamicAnimationTaggingGenerator_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f77160

// @f4 0x141f771a0
// DynamicAnimationTaggingGenerator::getMaxNumChildren   dynamicanimationtagginggenerator.cpp:61
namespace f4m_141f771b0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool DynamicAnimationTaggingGenerator_getMaxNumChildren(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141f771b0

// @f4 0x141f771c0
// DynamicAnimationTaggingGenerator::getChildren   dynamicanimationtagginggenerator.cpp:70
namespace f4m_141f771d0 {
// src: PC_PDB_2019 0x141f771d0
// DynamicAnimationTaggingGenerator::getChildren (Havok/Behavior/Custom/Generator/DynamicAnimationTaggingGenerator):
// reports the default generator as the node's only child.

class hkMemoryAllocator;
class hkbNode;
class hkbGenerator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc (src: Havok)

// src: Havok (hkResult)
struct hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i) {
            new (t + i) T();
        }
    }
};

// src: Havok (hkbNodeChildInfo, reduced)
struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeInfo(0), m_childIndex(0), m_isGenerator(false), m_isActive(false) {}

    hkbNode* m_node;            // 00
    void* m_nodeInfo;           // 08
    short m_childIndex;         // 10
    bool m_isGenerator;         // 12
    bool m_isActive;            // 13
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>, reduced)
template <class T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline void setSize(int n)   // HK_FORCE_INLINE in Havok
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkbNode, reduced)
class hkbNode
{
public:
    // src: PC_PDB_2019 (hkbNode::ChildrenInfo)
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;   // 00
    };

    virtual ~hkbNode();
};

// src: PC_PDB_2019 (hkbGenerator, reduced)
class hkbGenerator : public hkbNode
{
public:
    char m_generatorData[0x88];   // 08 (hkbGenerator body, not used here)
};

// src: PC_PDB_2019 (DynamicAnimationTaggingGenerator)
class DynamicAnimationTaggingGenerator : public hkbGenerator
{
public:
    virtual void getChildren(int, hkbNode::ChildrenInfo& arChildrenInfo);

    hkbGenerator* m_pDefaultGenerator;   // 90
};

void DynamicAnimationTaggingGenerator::getChildren(int, hkbNode::ChildrenInfo& arChildrenInfo)
{
    if (m_pDefaultGenerator) {
        arChildrenInfo.m_childInfos.setSize(1);
        arChildrenInfo.m_childInfos[0].m_node = m_pDefaultGenerator;
        arChildrenInfo.m_childInfos[0].m_isGenerator = true;
    }
}
}   // namespace f4m_141f771d0

// @f4 0x141f772a0
// DynamicAnimationTaggingGenerator::isValid   dynamicanimationtagginggenerator.cpp:84
namespace f4m_141f772b0 {
struct Obj { uint8_t unknown0[0x90]; void* f90; };
void hkStringPtr_op_assign(void* ctx, const char* msg);
int hkStringPtr_getLength(void* ctx);
// Warns when no default generator is set, then reports whether the context is empty.
bool DynamicAnimationTaggingGenerator_isValid(Obj* a, void* b, void* ctx)
{
    if (!a->f90)
        hkStringPtr_op_assign(ctx, "Default Generator not set.");
    return hkStringPtr_getLength(ctx) == 0;
}
}   // namespace f4m_141f772b0

// @f4 0x141f772e0
// DynamicAnimationTaggingGenerator::generate   dynamicanimationtagginggenerator.cpp:100
namespace f4m_141f772f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;   // TLS slot of the thread's monitor stream
extern const char DAT_142c630d0[];    // timer end command

class hkbContext;
class hkbGeneratorOutput;

class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& from, hkbGeneratorOutput& to);
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;

        void setTime() { m_time0 = (unsigned int)__rdtsc(); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() const { return m_end < m_capacityMinusEpsilon; }
    char* getEnd() { return m_end; }
    void setEnd(char* end) { m_end = end; }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = command;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusEpsilon;
};

class DynamicAnimationTaggingGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};

// src: PC_PDB_2019 0x141f772f0
void DynamicAnimationTaggingGenerator::generate(const hkbContext&, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float) const
{
    hkMonitorStream::getInstance().timerCommand("TtDynamicAnimationTaggingGenerator::generate");

    const hkbGeneratorOutput* childOutput = activeChildrenOutput[0];
    if (&output != childOutput && childOutput != 0)
        hkbGeneratorOutputUtils::copyGeneratorOutput(*childOutput, output);

    hkMonitorStream::getInstance().timerCommand(DAT_142c630d0);
}
}   // namespace f4m_141f772f0

// @f4 0x141f77390
// DynamicAnimationTaggingGenerator::canRecycleOutput   dynamicanimationtagginggenerator.cpp:114
namespace f4m_141f773a0 {
class DynamicAnimationTaggingGenerator;

bool DynamicAnimationTaggingGenerator_canRecycleOutput(const DynamicAnimationTaggingGenerator*)
{
    return true;
}
}   // namespace f4m_141f773a0

// @f4 0x141f773a0
// DynamicAnimationTaggingGenerator::updateSync   dynamicanimationtagginggenerator.cpp:120
namespace f4m_141f773b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" SubObj* hkbGeneratorSyncInfo_ctor(void* mem);
extern "C" void hkString_memCpy(SubObj* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(Host* self);

void DynamicAnimationTaggingGenerator_updateSync(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = hkbBehaviorGraph_getNodeClone(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? hkbGeneratorSyncInfo_ctor(mem) : 0;
        }
        SubObj* dst = self->obj78;
        hkString_memCpy(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        hkbGenerator_updateSync(self);
    }
}
}   // namespace f4m_141f773b0

// @f4 0x141f77450
// DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator   dynamicanimationtagginggenerator.cpp:47
namespace f4m_141f77460 {
// hkbGenerator vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142dc2218[];
// DynamicAnimationTaggingGenerator vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142ea6f38[];

// hkbNode::hkbNode  // src: PDB 1.10.155
extern void hkbNode_ctor_2(void *arThis, const void *arToCopy);
// hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo  // src: PDB 1.10.155
extern void hkbGeneratorPartitionInfo_ctor(void *arPartitionInfo);

struct hkbGenerator;

// src: PDB 1.10.155
struct hkbGeneratorPartitionInfo
{
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    __int16 m_numBones;
    __int16 m_numMaxPartitions;
};

// src: PDB 1.10.155
struct DynamicAnimationTaggingGenerator
{
    const void *__vftable;                        // 0x00
    unsigned char _pad0[0x30 - 0x08];             // 0x08
    unsigned __int64 m_userData;                  // 0x30
    unsigned char _pad1[0x50 - 0x38];             // 0x38
    hkbGeneratorPartitionInfo m_partitionInfo;    // 0x50
    void *m_syncInfo;                             // 0x78
    unsigned char _pad2[0x90 - 0x80];             // 0x80
    hkbGenerator *m_pDefaultGenerator;            // 0x90
};

// DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator  // src: PDB 1.10.155
DynamicAnimationTaggingGenerator *DynamicAnimationTaggingGenerator_ctor_2(
    DynamicAnimationTaggingGenerator *this_,
    const DynamicAnimationTaggingGenerator *arToCopy)
{
    hkbNode_ctor_2(this_, arToCopy);
    this_->__vftable = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&this_->m_partitionInfo);
    this_->__vftable = DAT_142ea6f38;
    this_->m_syncInfo = nullptr;
    hkbGenerator *defaultGenerator = arToCopy->m_pDefaultGenerator;
    this_->m_userData |= 1;
    this_->m_pDefaultGenerator = defaultGenerator;
    return this_;
}
}   // namespace f4m_141f77460

// @f4 0x141f774c0
// DynamicAnimationTaggingGenerator::operator new   dynamicanimationtagginggenerator.h:29
namespace f4m_141f774d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* DynamicAnimationTaggingGenerator_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f774d0

// @f4 0x141f774f0
// DynamicAnimationTaggingGenerator::operator delete   dynamicanimationtagginggenerator.h:29
namespace f4m_141f77500 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void DynamicAnimationTaggingGenerator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f77500

// @f4 0x141f77540
// DynamicAnimationTaggingGenerator::`scalar deleting destructor'
namespace f4m_141f77550 {
void hkbGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI DynamicAnimationTaggingGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteDynamicAnimationTaggingGenerator(void* object, uint32_t flags) {
    hkbGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f77550
