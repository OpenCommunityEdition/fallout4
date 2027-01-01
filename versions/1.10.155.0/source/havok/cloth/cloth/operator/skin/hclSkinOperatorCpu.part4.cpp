#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e36b00
// hclSkinOperator::~hclSkinOperator   hclskinoperatorcpu.cpp:33
namespace f4m_141e36b10 {
// src: checked FO4 array-release reference. Destructor identities follow RTTI hclSkinOperator, hclOperator, hkBaseObject; field offsets and element strides recovered from target.
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}~Array(){Clear(hkContainerHeapAllocator_s_alloc);}};
struct Record64{float field0,field4,field8,fieldc,field10,field14,field18,field1c,field20,field24,field28,field2c,field30,field34,field38,field3c;};struct String{const char* value;void hkStringPtr_dtor();~String(){hkStringPtr_dtor();}};
struct hkBaseObject{virtual ~hkBaseObject(){}};struct hclOperator:hkBaseObject{unsigned short field8,fielda;unsigned fieldc;String name;unsigned field18,field1c;virtual ~hclOperator(){}};
struct hclSkinOperator:hclOperator{Array<unsigned short> array20,array30;Array<Record64> array40;Array<unsigned short> array50;virtual ~hclSkinOperator();};hclSkinOperator::~hclSkinOperator(){}
}   // namespace f4m_141e36b10

// @f4 0x141e36de0
// hclSkinOperator::executeCpu_linear   hclskinoperatorcpu.cpp:58
namespace f4m_141e36df0 {
extern "C" char hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

struct SkinningMatrixAllocator
{
    hkMemoryAllocator& get(const void*) const { return reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc); }
};

class SkinningMatrixArray : public hkArray<hkMatrix4f, SkinningMatrixAllocator>
{
public:
    explicit SkinningMatrixArray(int capacity)
        : hkArray<hkMatrix4f, SkinningMatrixAllocator>(capacity ? hkAllocateStack<hkMatrix4f>(capacity) : 0, 0,
                                                      capacity),
          m_stackData(begin()), m_stackCapacity(capacity)
    {}

    __forceinline ~SkinningMatrixArray() { hkDeallocateStack(m_stackData, m_stackCapacity); }

private:
    hkMatrix4f* m_stackData;
    int m_stackCapacity;
};

class hkMonitorStream
{
public:
    static inline hkMonitorStream& getInstance();

    void addTimerCommand(const char* command)
    {
        char* end = m_end;
        if (end < m_capacityMinusPadding)
        {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(end);
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = end + sizeof(TimerCommand);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusPadding;
};

extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream_m_instance.getData();
}

class hclWorld;
class LinearBlendSkinning;
struct hclDualQuaternion;

class hclBuffer : public hkReferencedObject
{
public:
    hclBuffer();
    virtual ~hclBuffer();

    const hkMatrix4f& getWorldToBuffer() const { return m_worldToBuffer; }

private:
    struct VectorChannel
    {
        void* m_data;
        int m_size;
        hkUint8 m_stride;
        hkUint32 m_flags;
    };

    struct IndexChannel
    {
        void* m_data;
        int m_size;
        hkUint16 m_stride;
    };

    VectorChannel m_positions;
    IndexChannel m_indices;
    VectorChannel m_normals;
    VectorChannel m_tangents;
    VectorChannel m_bitangents;
    hkMatrix4f m_bufferToWorld;
    hkMatrix4f m_worldToBuffer;
    hkUint32 m_bufferFlags;
};

class hclTransformSet : public hkReferencedObject
{
public:
    hkArrayBase<hkMatrix4f> m_transforms;
};

struct hclSkinningParameters;

class hclSkinOperator : public hkReferencedObject
{
public:
    struct BoneInfluence;

    void executeCpu_linear(const hclBuffer& inputBuffer, const hclTransformSet& transformSet,
                           const hclBuffer& outputBuffer, const hclWorld* world) const;

    template <class Skinning>
    void executeCpu(hclSkinningParameters& parameters, const hclBuffer& inputBuffer,
                    const hclTransformSet& transformSet, const hclBuffer& outputBuffer, const hclWorld* world) const;

private:
    void buildCompositeMatrices(hkArrayBase<hkMatrix4f>& composites, const hclTransformSet& transformSet,
                                const hclBuffer& outputBuffer) const;

    hkStringPtr m_name;
    int m_operatorType;
    hkArrayBase<BoneInfluence> m_boneInfluences;
    hkArrayBase<hkUint16> m_boneInfluenceStartPerVertex;
    hkArrayBase<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArrayBase<hkUint16> m_transformSubset;
    hkBool m_skinPosition;
    hkBool m_skinNormal;
    hkBool m_skinTangent;
    hkBool m_skinBitangent;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_transformSetIdx;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
    hkUint16 m_dualQuaternionMode;
    hkUint8 m_numTransformsPerSubset;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_boneInfluenceStartPerVertex;
    hclBuffer m_input;
    hclBuffer m_output;
    int m_numCompositeMatrices;
};

static_assert(sizeof(hclBuffer) == 0x110, "Cloth buffer layout");
static_assert(sizeof(hclSkinningParameters) == 0x250, "Skinning parameter layout");

__forceinline void hclSkinOperator::buildCompositeMatrices(hkArrayBase<hkMatrix4f>& composites,
                                                          const hclTransformSet& transformSet,
                                                          const hclBuffer& outputBuffer) const
{
    hkMonitorStream::getInstance().addTimerCommand("TtBuild composite matrices");
    const int numSubsets = m_transformSubset.getSize();
    if (numSubsets > 0)
    {
        composites.setSizeUnchecked(numSubsets * m_numTransformsPerSubset);
        const hkUint32 numTransforms = transformSet.m_transforms.getSize();
        const hkMatrix4f* boneFromSkinMesh = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* composite = composites.begin();
        for (hkUint32 subset = 0; subset < static_cast<hkUint32>(numSubsets); ++subset)
        {
            const hkMatrix4f* transform = transformSet.m_transforms.begin() +
                                          m_transformSubset[subset] * m_numTransformsPerSubset;
            for (hkUint32 component = 0; component < m_numTransformsPerSubset; ++component)
            {
                hkMath::prefetch128(boneFromSkinMesh + 1);
                hkMath::prefetch128(transform + 1);
                hkMath::prefetch128(composite + 1);
                if (m_transformSubset[subset] * m_numTransformsPerSubset + component < numTransforms)
                {
                    hkMatrix4f worldFromSkinMesh;
                    worldFromSkinMesh.setMulAffine(*transform, *boneFromSkinMesh);
                    composite->setMulAffine(outputBuffer.getWorldToBuffer(), worldFromSkinMesh);
                }
                ++boneFromSkinMesh;
                ++transform;
                ++composite;
            }
        }
    }
    else
    {
        const hkUint32 numTransforms = transformSet.m_transforms.getSize();
        composites.setSizeUnchecked(numTransforms);
        hkMatrix4f* composite = composites.begin();
        const hkMatrix4f* boneFromSkinMesh = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* transform = transformSet.m_transforms.begin();
        for (hkUint32 bone = 0; bone < numTransforms; ++bone)
        {
            hkMath::prefetch128(boneFromSkinMesh + 1);
            hkMath::prefetch128(transform + 1);
            hkMath::prefetch128(composite + 1);
            hkMatrix4f worldFromSkinMesh;
            worldFromSkinMesh.setMulAffine(*transform, *boneFromSkinMesh);
            composite->setMulAffine(outputBuffer.getWorldToBuffer(), worldFromSkinMesh);
            ++boneFromSkinMesh;
            ++transform;
            ++composite;
        }
    }
    hkMonitorStream::getInstance().addTimerCommand("Et");
}

// src: PC_PDB_2019 0x141e36df0
void hclSkinOperator::executeCpu_linear(const hclBuffer& inputBuffer, const hclTransformSet& transformSet,
                                        const hclBuffer& outputBuffer, const hclWorld* world) const
{
    const int numComposites = m_transformSubset.getSize() > 0
                                 ? m_transformSubset.getSize() * m_numTransformsPerSubset
                                 : transformSet.m_transforms.getSize();
    SkinningMatrixArray composites(numComposites);
    buildCompositeMatrices(composites, transformSet, outputBuffer);
    hclSkinningParameters parameters;
    parameters.m_numCompositeMatrices = numComposites;
    parameters.m_compositeMatrices = composites.begin();
    executeCpu<LinearBlendSkinning>(parameters, inputBuffer, transformSet, outputBuffer, world);
}
}   // namespace f4m_141e36df0

// @f4 0x141e5eec0
// hkLocalArray<hclDualQuaternion>::~hkLocalArray<hclDualQuaternion>   hklocalarray.h:54
namespace f4m_141e5eed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hclDualQuaternion {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hclDualQuaternion>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141e5eed0
