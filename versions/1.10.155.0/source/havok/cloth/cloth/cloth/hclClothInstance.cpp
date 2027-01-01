#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141ddc6d0
// hclClothInstance::setBuffer   hclclothinstance.cpp:150
namespace f4m_141ddc6e0 {
class hclBuffer;

class hkReferencedObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0)
        {
            long oldValue, newValue;
            do
            {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0)
        {
            long oldValue, newValue;
            do
            {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

struct hkArray_hclBuffer
{
    hclBuffer** data;
    int size;
    int capacity;
};

class hclBuffer : public hkReferencedObject
{
public:
    uint8_t pad[240];
    unsigned int m_currentShadowIndex;
};

class hclClothInstance : public hkReferencedObject
{
public:
    const void* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    void* m_simClothInstances;
    uint8_t pad30[8];
    hkArray_hclBuffer m_buffers;
    void* m_transformSets;
    void* m_actions;

    void setBuffer(unsigned int index, hclBuffer* buffer);
};

// src: PC_PDB_2019 0x141ddc6e0
void hclClothInstance::setBuffer(unsigned int index, hclBuffer* buffer)
{
    if (buffer->memSize != 0)
    {
        long oldValue, newValue;
        do
        {
            oldValue = buffer->memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
        } while (_InterlockedCompareExchange(&buffer->memSizeAndRefCount, newValue, oldValue) != oldValue);
    }

    hclBuffer* oldBuffer = m_buffers.data[(int)index];
    if (oldBuffer != nullptr)
    {
        if (oldBuffer->memSize != 0)
        {
            long oldValue, newValue;
            do
            {
                oldValue = oldBuffer->memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&oldBuffer->memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
            {
                oldBuffer->deleteThisReferencedObject();
            }
        }
    }

    m_buffers.data[(int)index] = buffer;
    buffer->m_currentShadowIndex = index;
}
}   // namespace f4m_141ddc6e0

// @f4 0x141ddc790
// hclClothInstance::setTransformSet   hclclothinstance.cpp:164
namespace f4m_141ddc7a0 {
// Havok object model layouts  // src: PDB 1.10.155
struct hclTransformSet;

struct hclTransformSetVTable
{
    void* reserved[3];
    void (__fastcall* deleteThisReferencedObject)(hclTransformSet* self);
};

struct RefCountBits
{
    uint16_t m_refCount;
    uint16_t m_memSize;
};

union hkRefCount
{
    volatile long m_memSizeAndRefCount;
    RefCountBits m_bits;
};

struct hclTransformSet
{
    hclTransformSetVTable* vtable;  // 0x00
    hkRefCount m_count;             // 0x08
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclClothInstance
{
    void* vtable;                              // 0x00
    hkRefCount m_count;                        // 0x08
    const void* m_clothData;                   // 0x10
    unsigned int m_currentState;               // 0x18
    float m_stateTiming;                       // 0x1c
    void* m_simClothInstances[2];              // 0x20
    void* m_buffers[2];                        // 0x30
    hkArray<hclTransformSet*> m_transformSets; // 0x40
};

// hclClothInstance::setTransformSet  // src: PDB 1.10.155
void hclClothInstance_setTransformSet(hclClothInstance* self, int index, hclTransformSet* transformSet)
{
    if (transformSet->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = transformSet->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
        }
        while (_InterlockedCompareExchange(&transformSet->m_count.m_memSizeAndRefCount, updated, previous) != previous);
    }

    hclTransformSet* previousSet = self->m_transformSets.m_data[index];

    if (previousSet != nullptr && previousSet->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = previousSet->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
        }
        while (_InterlockedCompareExchange(&previousSet->m_count.m_memSizeAndRefCount, updated, previous) != previous);

        if ((uint16_t)updated == 0)
            previousSet->vtable->deleteThisReferencedObject(previousSet);
    }

    self->m_transformSets.m_data[index] = transformSet;
}
}   // namespace f4m_141ddc7a0

// @f4 0x141ddc840
// hclClothInstance::addAction   hclclothinstance.cpp:177
namespace f4m_141ddc850 {
class Shared_141ddc850
{
public:
    void* vptr;                     // 0x00
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);
extern char hkContainerHeapAllocator_s_alloc;

struct PtrArray_141ddc850
{
    Shared_141ddc850** data;    // 0x00
    uint32_t pad08;
    uint32_t capacityAndFlags;  // 0x0c
};

struct Owner_141ddc850
{
    char pad00[0x50];
    PtrArray_141ddc850 items;   // 0x50

    void hclClothInstance_addAction(Shared_141ddc850* item);
};

void Owner_141ddc850::hclClothInstance_addAction(Shared_141ddc850* item)
{
    item->AddRef();
    PtrArray_141ddc850* arr = &items;
    int* sizePtr = (int*)&arr->pad08;
    if (*sizePtr == (int)(arr->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 8);
    arr->data[*sizePtr] = item;
    ++*sizePtr;
}
}   // namespace f4m_141ddc850

// @f4 0x141ddc950
// hclClothInstance::getActiveSimClothIndices   hclclothinstance.cpp:89
namespace f4m_141ddc960 {
class hclOperator:public hkReferencedObject {public:
 unsigned __int64 field10; int m_type; unsigned field1c;
};
class hclSimulateOperator:public hclOperator {public:unsigned m_simClothIndex;};
class hclClothState {public:
 unsigned __int64 field00,field08,field10;
 hkArray<int,hkContainerHeapAllocator> m_operatorIndices;
 unsigned __int64 field28,field30,field38,field40,field48;
 int m_numSimCloths;
};
class hclClothData:public hkReferencedObject {public:
 unsigned __int64 field10,field18,field20,field28,field30,field38,field40;
 hkArray<hclOperator*,hkContainerHeapAllocator> m_operators;
 hkArray<hclClothState*,hkContainerHeapAllocator> m_clothStates;
};
class hclClothInstance:public hkReferencedObject {public:
 hclClothData const* m_clothData;
 void getActiveSimClothIndices(unsigned,hkArray<unsigned,hkContainerHeapAllocator>&)const;
};
// src: PC_PDB_2019 0x141ddc960
void hclClothInstance::getActiveSimClothIndices(unsigned stateIndex,hkArray<unsigned,hkContainerHeapAllocator>& simClothIndices)const{
 if(int(stateIndex)>=m_clothData->m_clothStates.getSize())return;
 hclClothState* state=m_clothData->m_clothStates[int(stateIndex)];
 if(state->m_numSimCloths<=0)return;
 for(int i=0;i<state->m_operatorIndices.getSize();++i){
  hclOperator* op=m_clothData->m_operators[state->m_operatorIndices[i]];
  if(op->m_type==1)simClothIndices.pushBack(static_cast<hclSimulateOperator*>(op)->m_simClothIndex);
 }
}
}   // namespace f4m_141ddc960

// @f4 0x141ddccf0
// hclClothInstance::_preExecuteCloth   hclclothinstance.cpp:293
namespace f4m_141ddcd00 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    void timer(const char *name) {
        if (memoryAvailable()) {
            TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void inheritIfEmpty(const hclVectorBuffer &src) {
        if (!m_numElements)
            *this = src;
    }
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    void inheritIfEmpty(const hclTriangleBuffer &src) {
        if (!m_numElements)
            *this = src;
    }
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};

class hclWorld {
  public:
    bool _reusingBuffers() const;
};
class hclClothInstance;
class hclOperatorExecutionData {
  public:
    float m_timeStep;
    hclWorld *m_world;
    hclClothInstance *m_clothInstance;
    void *m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct hclBufferUsage {
    hkUint8 m_perComponentFlags[4];
    hkBool m_trianglesRead;
};
struct hclTransformSetUsage {
    struct TransformTracker;
    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker> m_perComponentTransformTrackers;
};
class hclTransformSet : public hkReferencedObject {
  public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage &usage);
};
class hclBuffer : public hkReferencedObject {
  public:
    virtual unsigned _getRuntimeBufferSize();
    virtual void *_prepareRuntimeBuffers(void *buffer);
    virtual hkResult notifyBeginAccess(const hclBufferUsage &usage);
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    unsigned m_currentShadowIndex;
};
class hclOperator : public hkReferencedObject {
  public:
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual unsigned _getStepTempMemorySize(const hclWorld *, const hclClothInstance *) const;
    virtual void notifyPreExecution(const hclOperatorExecutionData &) const;
};
class hclClothState : public hkReferencedObject {
  public:
    struct BufferAccess {
        unsigned m_bufferIndex;
        hclBufferUsage m_bufferUsage;
        unsigned m_shadowBufferIndex;
    };
    struct TransformSetAccess {
        unsigned m_transformSetIndex;
        hclTransformSetUsage m_transformSetUsage;
    };
    hkStringPtr m_name;
    hkArray<unsigned> m_operators;
    hkArray<BufferAccess> m_usedBuffers;
    hkArray<TransformSetAccess> m_usedTransformSets;
};
class hclSimClothData;
class hclBufferDefinition;
class hclTransformSetDefinition;
class hclSimClothInstance;
class hclClothData : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkArray<const hclSimClothData *> m_simClothDatas;
    hkArray<const hclBufferDefinition *> m_bufferDefinitions;
    hkArray<const hclTransformSetDefinition *> m_transformSetDefinitions;
    hkArray<const hclOperator *> m_operators;
    hkArray<const hclClothState *> m_clothStateDatas;
};
class hclClothInstance : public hkReferencedObject {
  public:
    const hclClothData *m_clothData;
    unsigned m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance *> m_simClothInstances;
    hkArray<hclBuffer *> m_buffers;
    hkArray<hclTransformSet *> m_transformSets;

    void *_prepareTempBuffers(const hclWorld *world, void *runtimeBuffer) const;
    void _preExecuteCloth(hclOperatorExecutionData &executionData);
};

// src: PC_PDB_2019 0x141ddcd00
void hclClothInstance::_preExecuteCloth(hclOperatorExecutionData &executionData) {
    const hclClothState *state = executionData.m_clothInstance->m_clothData->m_clothStateDatas[
        executionData.m_clothInstance->m_currentState];
    executionData.m_stateTiming = 0.0f;
    hkMonitorStream::getInstance().timer("TtDisplay Prepare");
    for (int i = 0; i < state->m_usedBuffers.getSize(); ++i) {
        const unsigned bufferIndex = state->m_usedBuffers[i].m_bufferIndex;
        const unsigned shadowIndex = state->m_usedBuffers[i].m_shadowBufferIndex;
        hclBuffer *buffer = executionData.m_clothInstance->m_buffers[bufferIndex];
        if (executionData.m_onTheFlyNotifications)
            buffer->notifyBeginAccess(state->m_usedBuffers[i].m_bufferUsage);
        if (shadowIndex != bufferIndex) {
            hclBuffer *shadow = executionData.m_clothInstance->m_buffers[shadowIndex];
            buffer->m_currentShadowIndex = shadowIndex;
            shadow->m_meshFromWorld = buffer->m_meshFromWorld;
            shadow->m_worldFromMesh = buffer->m_worldFromMesh;
            shadow->m_triangles.inheritIfEmpty(buffer->m_triangles);
            shadow->m_positions.inheritIfEmpty(buffer->m_positions);
            shadow->m_normals.inheritIfEmpty(buffer->m_normals);
            shadow->m_tangents.inheritIfEmpty(buffer->m_tangents);
            shadow->m_biTangents.inheritIfEmpty(buffer->m_biTangents);
        }
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);

    for (int i = 0; i < state->m_usedTransformSets.getSize(); ++i) {
        const unsigned index = state->m_usedTransformSets[i].m_transformSetIndex;
        hclTransformSet *set = executionData.m_clothInstance->m_transformSets[index];
        if (executionData.m_onTheFlyNotifications)
            set->notifyBeginAccess(state->m_usedTransformSets[i].m_transformSetUsage);
    }
    if (executionData.m_world->_reusingBuffers())
        _prepareTempBuffers(executionData.m_world, executionData.m_runtimeBuffer);

    hkMonitorStream::getInstance().timer("TtOperator Prepare");
    const hkArray<unsigned> &operators = state->m_operators;
    for (int i = 0; i < operators.getSize(); ++i) {
        const unsigned index = operators[i];
        executionData.m_clothInstance->m_clothData->m_operators[index]->notifyPreExecution(executionData);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141ddcd00

// @f4 0x141ddd080
// hclClothInstance::_postExecuteCloth   hclclothinstance.cpp:512
namespace f4m_141ddd090 {
extern unsigned long hkMonitorStream_m_instance;   // TLS slot holding the thread's monitor stream

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    // Field names inferred from buffer allocation and timer writes.
    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

class hclVectorBuffer
{
public:
    void* m_data;
    hkUint32 uiUnknown08;   // meaning unknown: cleared when a shadow shares the data
    hkUint32 uiUnknown0C;   // meaning unknown
    hkUint64 uiUnknown10;   // meaning unknown
};

class hclTriangleBuffer
{
public:
    void* m_data;
    hkUint32 uiUnknown08;   // meaning unknown: cleared when a shadow shares the data
    hkUint32 uiUnknown0C;   // meaning unknown
};

class hclBuffer : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual hkResult UnknownVirtual38();

    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclTransformSet : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual hkResult UnknownVirtual28();
};

class hclClothState : public hkReferencedObject
{
public:
    struct BufferEntry   // name is a guess
    {
        int iBufferIdx;   // name is a guess
        hkUint32 uiUnknown04;      // meaning unknown
        hkUint32 uiUnknown08;      // meaning unknown
        int iShadowIdx;   // name is a guess
    };

    struct TransformSetAccess
    {
        int iTransformSetIdx;   // name is a guess
        hkUint32 uiUnknown04;      // meaning unknown
        hkUint64 uiUnknown08;      // meaning unknown
        hkUint64 uiUnknown10;      // meaning unknown
        hkUint64 uiUnknown18;      // meaning unknown
    };

    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkArray<BufferEntry, hkContainerHeapAllocator> bufferEntries;                // name is a guess
    hkArray<TransformSetAccess, hkContainerHeapAllocator> transformSetEntries;    // name is a guess
};

class hclClothData : public hkReferencedObject
{
public:
    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
    hkUint64 uiUnknown30;   // meaning unknown
    hkUint64 uiUnknown38;   // meaning unknown
    hkUint64 uiUnknown40;   // meaning unknown
    hkUint64 uiUnknown48;   // meaning unknown
    hkUint64 uiUnknown50;   // meaning unknown
    hkArray<hclClothState*, hkContainerHeapAllocator> clothStates;   // name is a guess
};

class hclWorld
{
public:
    void _returnBuffer(void* buffer);
    bool _reusingBuffers() const;
};

class hclSimClothInstance;
class hclAction;
class hclClothInstance;

class hclOperatorExecutionData
{
public:
    float m_timeStep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};

class hclClothInstance : public hkReferencedObject
{
public:
    void _postExecuteCloth(hclOperatorExecutionData& executionData);

    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

// src: PC_PDB_2019 0x141ddd090
void hclClothInstance::_postExecuteCloth(hclOperatorExecutionData& executionData)
{
    const hclClothState* state =
        executionData.m_clothInstance->m_clothData->clothStates[executionData.m_clothInstance->m_currentState];
    executionData.m_clothInstance->m_stateTiming = executionData.m_stateTiming;

    static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance))->recordTimer("TtDisplay Release");
    for (int i = 0; i < state->bufferEntries.getSize(); i++)
    {
        const hclClothState::BufferEntry& entry = state->bufferEntries[i];
        const int bufferIndex = entry.iBufferIdx;
        const int shadowIndex = entry.iShadowIdx;
        if (executionData.m_onTheFlyNotifications)
        {
            executionData.m_clothInstance->m_buffers[bufferIndex]->UnknownVirtual38();
        }
        executionData.m_clothInstance->m_buffers[bufferIndex]->m_currentShadowIndex = bufferIndex;

        if (bufferIndex != shadowIndex)
        {
            const hclBuffer* buffer = executionData.m_clothInstance->m_buffers[bufferIndex];
            hclBuffer* shadow = executionData.m_clothInstance->m_buffers[shadowIndex];
            if (shadow->m_triangles.m_data == buffer->m_triangles.m_data)
                shadow->m_triangles.uiUnknown08 = 0;
            if (shadow->m_positions.m_data == buffer->m_positions.m_data)
                shadow->m_positions.uiUnknown08 = 0;
            if (shadow->m_normals.m_data == buffer->m_normals.m_data)
                shadow->m_normals.uiUnknown08 = 0;
            if (shadow->m_tangents.m_data == buffer->m_tangents.m_data)
                shadow->m_tangents.uiUnknown08 = 0;
            if (shadow->m_biTangents.m_data == buffer->m_biTangents.m_data)
                shadow->m_biTangents.uiUnknown08 = 0;
        }
    }
    static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance))->recordTimer("Et");

    if (executionData.m_onTheFlyNotifications)
    {
        for (int i = 0; i < state->transformSetEntries.getSize(); i++)
        {
            const int transformSetIndex = state->transformSetEntries[i].iTransformSetIdx;
            executionData.m_clothInstance->m_transformSets[transformSetIndex]->UnknownVirtual28();
        }
    }

    if (executionData.m_world->_reusingBuffers())
    {
        static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance))->recordTimer("TtRuntime Buffers Release");
        executionData.m_world->_returnBuffer(executionData.m_runtimeBuffer);
        executionData.m_runtimeBuffer = 0;
        static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance))->recordTimer("Et");
    }
}
}   // namespace f4m_141ddd090

// @f4 0x141ddd2e0
// hclClothInstance::_prepareTempBuffers   hclclothinstance.cpp:453
namespace f4m_141ddd2f0 {
extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142e45df0[];
extern const char DAT_142c630d0[];
extern void* (*imp_TlsGetValue)(uint32_t);

struct TraceEntry_141ddd2f0
{
    const char* label;
    uint32_t ticks;
    uint32_t unk0c;
};

struct TraceBuffer_141ddd2f0
{
    uint8_t unk00[0x08];
    TraceEntry_141ddd2f0* write;
    uint8_t unk10[0x08];
    TraceEntry_141ddd2f0* end;
};

static inline void PushTrace_141ddd2f0(const char* label)
{
    TraceBuffer_141ddd2f0* trace = (TraceBuffer_141ddd2f0*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry_141ddd2f0* entry = trace->write;
    if (entry < trace->end)
    {
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        trace->write = entry + 1;
    }
}

struct ClothInstance_141ddd2f0;
struct World_141ddd2f0;
struct SourceGroup_141ddd2f0;
struct Item_141ddd2f0;

struct Link_141ddd2f0
{
    int32_t itemIndex;
    int32_t unk04;
    uint64_t unk08;
};

struct SourceGroup_141ddd2f0
{
    uint8_t unk00[0x18];
    int32_t* itemIndices;
    int32_t itemCount;
    int32_t unk24;
    Link_141ddd2f0* links;
    int32_t linkCount;
};

struct World_141ddd2f0
{
    uint8_t unk00[0x48];
    Item_141ddd2f0** items;
    uint8_t unk50[0x08];
    SourceGroup_141ddd2f0** groups;
};

struct ClothInstance_141ddd2f0
{
    uint8_t unk00[0x10];
    World_141ddd2f0* world;
    int32_t worldIndex;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    Item_141ddd2f0** externalItems;
};

struct Item_141ddd2f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint8_t* unk28(uint8_t* buffer);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual uint32_t unk50(const World_141ddd2f0* world, const ClothInstance_141ddd2f0* instance, uint8_t* buffer);
    virtual uint32_t unk58(const ClothInstance_141ddd2f0* instance);
    virtual void unk60(const ClothInstance_141ddd2f0* instance, uint8_t* buffer);
};

// src: PC_PDB_2019 0x141ddd2f0
void* hclClothInstance_prepareTempBuffers(const ClothInstance_141ddd2f0* instance, const World_141ddd2f0* world, void* buffer)
{
    PushTrace_141ddd2f0(DAT_142e45df0);

    SourceGroup_141ddd2f0* group = instance->world->groups[instance->worldIndex];
    uint8_t* cursor = static_cast<uint8_t*>(buffer);
    uint32_t largest = 0;

    for (int32_t i = 0; i < group->itemCount; ++i)
    {
        Item_141ddd2f0* item = instance->world->items[group->itemIndices[i]];
        cursor += item->unk50(world, instance, cursor);
        uint32_t value = item->unk58(instance);
        if (value > largest)
            largest = value;
    }

    for (int32_t i = 0; i < group->itemCount; ++i)
    {
        Item_141ddd2f0* item = instance->world->items[group->itemIndices[i]];
        item->unk60(instance, cursor);
    }

    cursor += largest;

    for (int32_t i = 0; i < group->linkCount; ++i)
    {
        int32_t itemIndex = *(const int32_t*)((uintptr_t)(i * 16) + (uintptr_t)group->links);
        Item_141ddd2f0* item = instance->externalItems[itemIndex];
        if (item)
            cursor = item->unk28(cursor);
    }

    PushTrace_141ddd2f0(DAT_142c630d0);
    return cursor;
}
}   // namespace f4m_141ddd2f0

// @f4 0x141ddd690
// hkArray<hclBuffer *,hkContainerHeapAllocator>::~hkArray<hclBuffer *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddd6a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd6a0

// @f4 0x141ddd6f0
// hkArray<hclSimClothInstance *,hkContainerHeapAllocator>::~hkArray<hclSimClothInstance *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddd700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd700

// @f4 0x141ddd750
// hkArray<hclTransformSet *,hkContainerHeapAllocator>::~hkArray<hclTransformSet *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddd760 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd760

// @f4 0x141ddd7e0
// hclClothInstance::operator delete   hclclothinstance.h:32
namespace f4m_141ddd7f0 {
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
void hclClothInstance_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddd7f0

// @f4 0x141ddd860
// hclClothInstance::`scalar deleting destructor'
namespace f4m_141ddd870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ClothAllocator
{
    virtual void Destroy(unsigned flags);
    virtual void* Allocate(int bytes);
    virtual void Free(void* address, int bytes);
};

struct ClothMemoryRouter
{
    void* routerState[11];
    ClothAllocator* heap;
};

struct hclClothInstance
{
    void* vtable;
    uint16_t references;
    uint16_t allocationSize;
    uint32_t flags;
    uint64_t clothState[10];

    hclClothInstance* hclClothInstance_scalar_deleting_destructor(unsigned deletionFlags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclClothInstance_dtor(hclClothInstance* cloth);

hclClothInstance* hclClothInstance::hclClothInstance_scalar_deleting_destructor(unsigned deletionFlags)
{
    hclClothInstance_dtor(this);
    if (deletionFlags & 1)
    {
        const uint16_t recordedSize = allocationSize;
        int bytes = sizeof(hclClothInstance);
        if (recordedSize != 0xffff)
            bytes = recordedSize;

        ClothMemoryRouter* router = static_cast<ClothMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, bytes);
    }
    return this;
}
}   // namespace f4m_141ddd870

// @f4 0x141ddd8c0
// hkArrayBase<hclBuffer *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddd8d0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd8d0

// @f4 0x141ddd920
// hkArrayBase<hclSimClothInstance *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddd930 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd930

// @f4 0x141ddd980
// hkArrayBase<hclTransformSet *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddd990 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd990

// @f4 0x141ddd9e0
// hkArrayBase<hclSimClothInstance *>::_pushBack   hkarray.inl:274
namespace f4m_141ddd9f0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141ddd9f0

// @f4 0x141ddda30
// hkArrayBase<hclBuffer *>::_reserve   hkarray.inl:76
namespace f4m_141ddda40 {
// The array-like object whose size field lives at offset 0xC.
struct GrowTarget {
    void* unk00;       // 0x0
    uint32_t unk08;    // 0x8
    uint32_t size;     // 0xC
};

// Grows/reallocates the backing store.  src: callee named in the pack.
int* hkArrayUtil_reserve(int* out, void* alloc, GrowTarget* obj, int count, int elemSize);

// Ensures the backing store can hold at least `count` elements; writes whether a
// reallocation happened into *out and returns out.
int* hkArrayBase_reserve(GrowTarget* obj, int* out, void* alloc, int count)
{
    int cap = (int)(obj->size & 0x3fffffff);
    if (cap < count) {
        int wanted = count;
        int doubled = cap + cap;
        if (wanted < doubled)
            wanted = doubled;
        hkArrayUtil_reserve(out, alloc, obj, wanted, 8);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_141ddda40

// @f4 0x141ddda80
// hkArrayBase<hclTransformSet *>::_reserve   hkarray.inl:76
namespace f4m_141ddda90 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141ddda90

// @f4 0x141dddad0
// hkArrayBase<hclBuffer *>::_setSize   hkarray.inl:319
namespace f4m_141dddae0 {
// src: Havok 2014 SDK (hkBaseTypes.h, hkArray.h, hkArray.inl, hkArrayUtil.h)
class hkMemoryAllocator;

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

hkResult hkArrayUtil_reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);

// Copy-constructs n plain-data items at t from tcopy.
template <typename T>
inline void constructWithCopy(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = int(0x3FFFFFFF)
    };

    int getCapacity() const { return m_capacityAndFlags & int(CAPACITY_MASK); }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Resizes the array to n entries, filling any new ones with a copy of fill.
template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    _reserve(alloc, n);
    constructWithCopy(m_data + m_size, n - m_size, fill);
    m_size = n;
}

template class hkArrayBase<void*>;
}   // namespace f4m_141dddae0

// @f4 0x141dddb60
// hkArrayBase<hclTransformSet *>::_setSize   hkarray.inl:319
namespace f4m_141dddb70 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141dddb70

// @f4 0x141dddc20
// hkArray<hclBuffer *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dddc30 {
// Allocator interface; slot 4 frees a block of the given size.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* memory, uint32_t size);
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// Array of 8-byte items: bit 31 of capacity marks storage the array does not own.
struct ItemArray
{
    uint64_t* items;
    uint32_t size;      // 0x08
    int32_t capacity;   // 0x0c
};

// Empties the array, freeing owned storage, and leaves it with no storage.
void hkArray_clearAndDeallocate(ItemArray* array)
{
    array->size = 0;
    if (array->capacity >= 0)
    {
        BlockAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(array->items, (array->capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    array->items = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141dddc30

// @f4 0x141dddc80
// hkArray<hclSimClothInstance *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dddc90 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FreeBlock();
};

void BufferStub::FreeBlock()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141dddc90

// @f4 0x141dddce0
// hkArray<hclTransformSet *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dddcf0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dddcf0

// @f4 0x141dddd90
// hkArray<hclSimClothInstance *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dddda0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141dddda0

// @f4 0x141ddddf0
// hkArray<hclBuffer *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141ddde00 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141ddde00

// @f4 0x141ddde90
// hkArray<hclTransformSet *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141dddea0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_2(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141dddea0
