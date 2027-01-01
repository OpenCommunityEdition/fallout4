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
