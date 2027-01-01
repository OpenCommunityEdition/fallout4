#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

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
