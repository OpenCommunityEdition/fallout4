#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141dcf0d0
// hclWorld::registerWithJobQueue   hclworld.cpp:118
namespace f4m_141dcf0e0 {
struct MessageObject_141dcf0e0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct HookState_141dcf0e0 {
    void* target;
    uint32_t mode;
    void* handler;
    void* context;
};

union Storage_141dcf0e0 {
    MessageObject_141dcf0e0 object;
    HookState_141dcf0e0 state;
};

extern uint32_t DAT_142e44c60;
extern void* s_clothProcessFuncs;
extern void* DAT_146565578;
extern uint8_t finishClothJob;

void hkErrStream_ctor(MessageObject_141dcf0e0* obj, char* buffer, uint32_t size);
void hkOstream_op_shift_left(MessageObject_141dcf0e0* obj, uint32_t* data);
void hkError_messageWarning(uint32_t code, char* buffer, const char* file, uint32_t line);
void hkErrStream_dtor(MessageObject_141dcf0e0* obj);
void popClothJob();
void hclFullClothJobCpu();
void hclOperatorSequenceJobCpu();
void hkJobQueue_registerJobHandler(void* arg, uint32_t size, HookState_141dcf0e0 state);

void hclWorld_registerWithJobQueue(void* arg)
{
    Storage_141dcf0e0 storage;

    if (arg == 0) {
        char buffer[512];
        hkErrStream_ctor(&storage.object, buffer, 512);
        hkOstream_op_shift_left(&storage.object, &DAT_142e44c60);
        hkError_messageWarning(0x7ffecf64, buffer, "World\\hclWorld.cpp", 0x79);
        hkErrStream_dtor(&storage.object);
    } else {
        storage.state.mode = 2;
        storage.state.context = &finishClothJob;
        storage.state.handler = (void*)popClothJob;
        storage.state.target = &s_clothProcessFuncs;

        s_clothProcessFuncs = (void*)hclFullClothJobCpu;
        DAT_146565578 = (void*)hclOperatorSequenceJobCpu;

        hkJobQueue_registerJobHandler(arg, 8, storage.state);
    }
}
}   // namespace f4m_141dcf0e0

// @f4 0x141dcf330
// hclWorld::removeClothInstance   hclworld.cpp:612
namespace f4m_141dcf340 {
class hclClothData;
class hclCollidable;
class hclAction;
class hclBuffer;
class hclTransformSet;

class hclSimClothInstance : public hkReferencedObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_collidables;  // +0xd0
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

class hclWorldListener
{
public:
    virtual ~hclWorldListener();
    virtual void clothInstanceAddedCallback(hclClothInstance* clothInstance);
    virtual void clothInstanceRemovedCallback(hclClothInstance* clothInstance);
    virtual void collidableAddedCallback(const hclCollidable* collidable);
    virtual void collidableRemovedCallback(const hclCollidable* collidable);
};

class hclWorld : public hkReferencedObject
{
public:
    void removeClothInstance(hclClothInstance* clothInstance);

    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
};

// src: PC_PDB_2019 0x141dcf340
void hclWorld::removeClothInstance(hclClothInstance* clothInstance)
{
    const int index = m_clothInstances.indexOf(clothInstance);
    m_clothInstances.removeAt(index);

    for (int i = 0; i < m_worldListeners.getSize(); i++)
    {
        m_worldListeners[i]->clothInstanceRemovedCallback(clothInstance);
    }

    for (int s = 0; s < clothInstance->m_simClothInstances.getSize(); s++)
    {
        hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[s];
        for (int c = 0; c < simClothInstance->m_collidables.getSize(); c++)
        {
            for (int i = 0; i < m_worldListeners.getSize(); i++)
            {
                m_worldListeners[i]->collidableRemovedCallback(simClothInstance->m_collidables[c]);
            }
        }
    }

    clothInstance->removeReference();
}
}   // namespace f4m_141dcf340

// @f4 0x141dcf4e0
// hclWorld::registerWorldCollidable   hclworld.cpp:639
namespace f4m_141dcf4f0 {
// Havok's reference-counted base: the reference count in the low 16 bits, the memory size in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		if (getMemorySizeAndFlags() != 0) {
			long oldValue;
			long newValue;
			do {
				oldValue = m_memSizeAndRefCount;
				newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
			} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
		}
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, void* a_array, int a_elementSize);

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum { CAPACITY_MASK = 0x3FFFFFFF };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	int indexOf(const T& a_value) const
	{
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == a_value) {
				return i;
			}
		}
		return -1;
	}

	void pushBack(const T& a_value)
	{
		if (m_size == getCapacity()) {
			hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(T));
		}
		m_data[m_size] = a_value;
		m_size++;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

class hkObjectListener
{
public:
	virtual ~hkObjectListener();
	virtual void unk08();
	virtual void unk10();
	virtual void objectAdded(hkReferencedObject* a_object);
};

class hkObjectSet
{
public:
	virtual ~hkObjectSet();

	void hclWorld_registerWorldCollidable(hkReferencedObject* a_object);

	uint64_t unk08;                         // 08
	uint64_t unk10;                         // 10
	uint64_t unk18;                         // 18
	hkArray<hkReferencedObject*> m_objects;  // 20
	uint64_t unk30;                         // 30
	uint64_t unk38;                         // 38
	hkArray<hkObjectListener*> m_listeners;  // 40
};

void hkObjectSet::hclWorld_registerWorldCollidable(hkReferencedObject* a_object)
{
	if (m_objects.indexOf(a_object) >= 0) {
		return;
	}
	a_object->addReference();
	m_objects.pushBack(a_object);
	for (int i = 0; i < m_listeners.m_size; ++i) {
		m_listeners.m_data[i]->objectAdded(a_object);
	}
}
}   // namespace f4m_141dcf4f0

// @f4 0x141dcf5d0
// hclWorld::unregisterWorldCollidable   hclworld.cpp:653
namespace f4m_141dcf5e0 {
// A reference-counted object: the word at 08 holds the reference count (low half) and the memory size (high half);
// objects with no memory size are not counted.
struct CountedEntry {
    virtual ~CountedEntry();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();  // 18

    union RefWord {
        uint32_t raw;
        struct {
            uint32_t referenceCount : 16;
            uint32_t memSize : 16;
        } bits;
    };

    void RemoveReference()
    {
        if (refWord.bits.memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = static_cast<long>(refWord.raw);
                RefWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.referenceCount = word.bits.referenceCount - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&refWord.raw), newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                DeleteThis();
            }
        }
    }

    RefWord refWord;  // 08
};

// Told about every entry its owner drops.
struct EntryListener {
    virtual ~EntryListener();
    virtual void unk08();
    virtual void unk10();
    virtual void OnEntryAdded(CountedEntry* entry);    // 18
    virtual void OnEntryRemoved(CountedEntry* entry);  // 20
};

// A growable array: data, size, and the capacity with two flag bits on top.
template <typename T>
struct PointerArray {
    T* data;                   // 00
    int32_t size;              // 08
    int32_t capacityAndFlags;  // 0C

    int32_t IndexOf(const T& item, int32_t start = 0, int32_t end = -1) const
    {
        if (end < 0) {
            end = size;
        }
        for (int32_t i = start; i < end; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return -1;
    }

    // Removes the element at index; the last element takes its place.
    void RemoveAt(int32_t index)
    {
        --size;
        if (size != index) {
            CopyOne(data + index, data + size);
        }
    }

    static void CopyOne(void* dst, const void* src)
    {
        const uint64_t* from = static_cast<const uint64_t*>(src);
        uint64_t* to = static_cast<uint64_t*>(dst);
        for (int32_t i = 0; i < 1; ++i) {
            to[i] = from[i];
        }
    }
};

struct EntryOwner {
    void* unk00;                            // 00
    void* unk08;                            // 08
    void* unk10;                            // 10
    void* unk18;                            // 18
    PointerArray<CountedEntry*> entries;    // 20
    void* unk30;                            // 30
    void* unk38;                            // 38
    PointerArray<EntryListener*> listeners; // 40

    void hclWorld_unregisterWorldCollidable(CountedEntry* entry);
};

// Drops the entry (the last one takes its slot), tells every listener, then releases the owner's reference.
void EntryOwner::hclWorld_unregisterWorldCollidable(CountedEntry* entry)
{
    int32_t index = entries.IndexOf(entry);
    if (index >= 0) {
        entries.RemoveAt(index);
        for (int32_t i = 0; i < listeners.size; ++i) {
            listeners.data[i]->OnEntryRemoved(entry);
        }
        entry->RemoveReference();
    }
}
}   // namespace f4m_141dcf5e0

// @f4 0x141dcf6d0
// hclWorld::addClothJobs   hclworld.cpp:518
namespace f4m_141dcf6e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*, float);
};

extern int hkMonitorStream_m_instance;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142e44ce8[];
extern unsigned char DAT_142e44d00[];
extern unsigned char DAT_142e44d20[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hclWorld_allocateBuffers(Object3*, void*, int);
void hclWorld_fullClothInitStep(Object3*, void*, float, bool, void*, void*);

void hclWorld_addClothJobs(Object3* apArg1, void* apArg2, int apArg3, float apArg4, void* apArg5, void* apArg6)
{
    Object* result = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        (&value2->m0)[0] = (const char*)DAT_142e44ce8;
        (&value2->m8)[0] = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hclWorld_allocateBuffers(apArg1, apArg5, apArg3);
    Object* result3 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result3->m8 < (void*)result3->m18)
    {
        Object2* value5 = result3->m8;
        (&value5->m0)[0] = (const char*)DAT_142e44d00;
        (&value5->m8)[0] = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
    int i = 0;
    if (apArg1->m48 > i)
    {
        uint8_t* offset = 0;
        do
        {
            Object4* sub = (Object4*)(*(void**)((uint8_t*)apArg1->m40 + (uint64_t)(intptr_t)offset));
            sub->vf5(apArg1, apArg4);
            offset = offset + 8;
            i = i + 1;
        } while (i < apArg1->m48);
    }
    Object* result5 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    const char* et = (const char*)DAT_142c630d0;
    if ((void*)result5->m8 < (void*)result5->m18)
    {
        Object2* value12 = result5->m8;
        (&value12->m0)[0] = et;
        (&value12->m8)[0] = (int)__rdtsc();
        result5->m8 = (Object2*)&value12->m10;
    }
    Object* result6 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result6->m8 < (void*)result6->m18)
    {
        Object2* value14 = result6->m8;
        (&value14->m0)[0] = (const char*)DAT_142e44d20;
        (&value14->m8)[0] = (int)__rdtsc();
        result6->m8 = (Object2*)&value14->m10;
    }
    hclWorld_fullClothInitStep(apArg1, apArg2, apArg4, false, apArg5, apArg6);
    Object* result7 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result7->m8 < (void*)result7->m18)
    {
        Object2* value16 = result7->m8;
        (&value16->m0)[0] = et;
        (&value16->m8)[0] = (int)__rdtsc();
        result7->m8 = (Object2*)&value16->m10;
    }
    Object* result8 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result8->m8 < (void*)result8->m18)
    {
        Object2* value18 = result8->m8;
        (&value18->m0)[0] = et;
        (&value18->m8)[0] = (int)__rdtsc();
        result8->m8 = (Object2*)&value18->m10;
    }
}
}   // namespace f4m_141dcf6e0

// @f4 0x141dcf8d0
// hclWorld::addValidClothJobs   hclworld.cpp:552
namespace f4m_141dcf8e0 {
extern "C" {
extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const char DAT_142e44ce8[];
extern const char DAT_142e44d00[];
extern const char DAT_142e44d20[];
extern void* (*imp_TlsGetValue)(uint32_t index);
}

struct TraceEntry_141dcf8e0
{
    const char* name;             
    uint32_t stamp;               
};

struct TraceBuffer_141dcf8e0
{
    void* unk00;                  
    TraceEntry_141dcf8e0* cursor; 
    void* unk10;                  
    TraceEntry_141dcf8e0* limit;  
};

static inline void AddTrace_141dcf8e0(const char* name)
{
    TraceBuffer_141dcf8e0* buffer = (TraceBuffer_141dcf8e0*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry_141dcf8e0* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        entry->stamp = (uint32_t)__rdtsc();
        buffer->cursor = entry + 1;
    }
}

static inline void AddTraceMid_141dcf8e0(const char* name)
{
    TraceBuffer_141dcf8e0* buffer = (TraceBuffer_141dcf8e0*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry_141dcf8e0* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        uint32_t stamp = (uint32_t)__rdtsc();
        entry->stamp = stamp;
        buffer->cursor = entry + 1;
    }
}

struct HclWorld_141dcf8e0;

struct Job_141dcf8e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(HclWorld_141dcf8e0* world, float value);
};

struct HclWorld_141dcf8e0
{
    uint8_t unk00[0x40];          
    Job_141dcf8e0** jobs;         
    int32_t jobCount;             
};

extern "C" void hclWorld_allocateBuffers(HclWorld_141dcf8e0* world, void* context, int32_t count);
extern "C" void hclWorld_fullClothInitStep(HclWorld_141dcf8e0* world, void* queue, float value, bool flag, void* context, void* array);

void hclWorld_addValidClothJobs(HclWorld_141dcf8e0* world, void* queue, int32_t count, float value, void* context)
{
    AddTrace_141dcf8e0(DAT_142e44ce8);
    hclWorld_allocateBuffers(world, context, count);
    AddTrace_141dcf8e0(DAT_142e44d00);

    for (int32_t i = 0; i < world->jobCount; ++i)
        world->jobs[i]->unk28(world, value);

    const char* repeatedName = DAT_142c630d0;
    AddTraceMid_141dcf8e0(repeatedName);
    AddTrace_141dcf8e0(DAT_142e44d20);
    hclWorld_fullClothInitStep(world, queue, value, true, context, 0);
    AddTrace_141dcf8e0(repeatedName);
    AddTrace_141dcf8e0(repeatedName);
}
}   // namespace f4m_141dcf8e0

// @f4 0x141dcfad0
// hclWorld::stepSingleThreaded   hclworld.cpp:443
namespace f4m_141dcfae0 {
// Steps every cloth instance of the world on the calling thread: pre-simulate callbacks, then for each instance
// whose current state has operators, run the pre-execute step, every operator and the post-execute step, with
// Havok timer marks around each phase; finishes with the post-simulate callback.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;     // thread slot of the monitor stream
extern const char DAT_142e3d85c[];      // timer label of the per-instance begin mark
extern const char DAT_142c630d0[];      // timer end label

struct TimerEvent
{
    const char* label;
    uint32_t cycle;

    void SetTime() { cycle = static_cast<uint32_t>(__rdtsc()); }
};

struct ObjectTimerEvent : TimerEvent
{
    uintptr_t object;
};

struct MonitorStream
{
    char* start;
    char* next;
    char* end;
    char* limit;

    bool MemoryAvailable() const { return next < limit; }
    char* GetEnd() const { return next; }
    void SetEnd(char* position) { next = position; }

    static MonitorStream* Get() { return static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void Mark(const char* label)
    {
        if (MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(GetEnd());
            event->label = label;
            event->SetTime();
            SetEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclOperator;
struct hclWorld;
struct hclClothInstance;

struct hclClothState
{
    char data00[0x18];
    int32_t* operatorIndices;   // 0x18
    int32_t operatorCount;      // 0x20
};

struct hclClothData
{
    char data00[0x10];
    uintptr_t name;             // 0x10 string pointer, low bit flags ownership
    char data18[0x30];
    hclOperator** operators;    // 0x48
    int32_t operatorCount;      // 0x50
    hclClothState** states;     // 0x58
};

struct hclOperatorExecutionData
{
    float timestep;                 // 0x00
    hclWorld* world;                // 0x08
    hclClothInstance* instance;     // 0x10
    void* buffer;                   // 0x18
    bool simulateOnly;              // 0x20
    int32_t operatorOffset;         // 0x24
};

struct hclOperatorDispatcher
{
    static void hclOperatorDispatcher_dispatchCpu(const hclOperator* op, const hclOperatorExecutionData& data);
};

struct hclClothInstance
{
    void* vtable;                   // 0x00
    uint64_t data08;                // 0x08
    hclClothData* clothData;        // 0x10
    int32_t currentState;           // 0x18

    void hclClothInstance_preExecuteCloth(hclOperatorExecutionData& data);   // pre-execute
    void hclClothInstance_postExecuteCloth(hclOperatorExecutionData& data);   // post-execute
};

struct hclWorldStepListener
{
    virtual ~hclWorldStepListener();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void PreSimulate(hclWorld* world, float timestep);
};

struct hclWorld
{
    void* vtable;                           // 0x00
    uint64_t data08;                        // 0x08
    hclClothInstance** instances;           // 0x10
    int32_t instanceCount;                  // 0x18
    char data1c[0x24];
    hclWorldStepListener** listeners;       // 0x40
    int32_t listenerCount;                  // 0x48
    char data4c[0x4d];
    bool simulateOnly;                      // 0x99

    void hclWorld_allocateBuffers(void* buffer, int32_t threadCount);   // allocate buffers
    void* hclWorld_getNextAvailableBuffer();                                  // next available buffer
    void hclWorld_firePostSimulateCallback(float timestep);                     // fire post-simulate callback
    void hclWorld_stepSingleThreaded(float timestep, void* buffer);
};

void hclWorld::hclWorld_stepSingleThreaded(float timestep, void* buffer)
{
    hclWorld_allocateBuffers(buffer, 1);
    for (int32_t i = 0; i < listenerCount; ++i)
        listeners[i]->PreSimulate(this, timestep);

    const int32_t count = instanceCount;
    for (int64_t index = 0; index < count; ++index) {
        hclClothInstance* instance = instances[index];
        if (instance->clothData->states[instance->currentState]->operatorCount == 0)
            continue;

        hclOperatorExecutionData data;
        data.timestep = timestep;
        data.operatorOffset = 0;
        data.instance = instance;
        data.world = this;
        data.buffer = hclWorld_getNextAvailableBuffer();
        data.simulateOnly = simulateOnly;

        hclClothData* cloth = instance->clothData;
        const hclClothState* state = cloth->states[instance->currentState];
        if (MonitorStream::Get()->MemoryAvailable()) {
            ObjectTimerEvent* event = reinterpret_cast<ObjectTimerEvent*>(MonitorStream::Get()->GetEnd());
            event->label = DAT_142e3d85c;
            event->object = instance->clothData->name & ~static_cast<uintptr_t>(1);
            const uint64_t ticks = __rdtsc();
            const unsigned long slot = hkMonitorStream_m_instance;
            event->cycle = static_cast<uint32_t>(ticks);
            static_cast<MonitorStream*>(TlsGetValue(slot))->SetEnd(reinterpret_cast<char*>(event + 1));
        }
        instance->hclClothInstance_preExecuteCloth(data);

        MonitorStream::Get()->Mark("TtExecute Operators");
        for (int32_t op = 0; op < state->operatorCount; ++op)
            hclOperatorDispatcher::hclOperatorDispatcher_dispatchCpu(cloth->operators[state->operatorIndices[op]], data);
        MonitorStream* stream = MonitorStream::Get();
        if (stream->MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(stream->GetEnd());
            event->label = DAT_142c630d0;
            const uint32_t cycle = static_cast<uint32_t>(__rdtsc());
            stream->SetEnd(reinterpret_cast<char*>(event + 1));
            event->cycle = cycle;
        }

        instance->hclClothInstance_postExecuteCloth(data);
        MonitorStream::Get()->Mark(DAT_142c630d0);
    }
    return hclWorld_firePostSimulateCallback(timestep);
}
}   // namespace f4m_141dcfae0

// @f4 0x141dcfd60
// hclWorld::startStepMultiThreaded   hclworld.cpp:504
namespace f4m_141dcfd70 {
void hclWorld_addClothJobs();

void hclWorld_startStepMultiThreaded(void)
{
    hclWorld_addClothJobs();
    return;
}
}   // namespace f4m_141dcfd70

// @f4 0x141dd02b0
// hclWorld::_getNextAvailableBuffer   hclworld.cpp:264
namespace f4m_141dd02c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Pool_141dd02c0
{
    char pad00[0x50];
    void** items;               // 0x50
    int count;                  // 0x58
    char pad5c[4];
    char* used;                 // 0x60
    char pad68[8];
    char lock[0x28];            // 0x70
};

void* hclWorld_getNextAvailableBuffer(Pool_141dd02c0* pool)
{
    EnterCriticalSection(pool->lock);
    int i = 0;
    for (int64_t n = 0; n < pool->count; ++n, ++i)
    {
        if (!pool->used[n])
        {
            int64_t slot = i;
            pool->used[slot] = 1;
            LeaveCriticalSection(pool->lock);
            return pool->items[slot];
        }
    }
    LeaveCriticalSection(pool->lock);
    return 0;
}
}   // namespace f4m_141dd02c0

// @f4 0x141dd03f0
// hclWorld::allocateBuffers   hclworld.cpp:230
namespace f4m_141dd0400 {
class hclClothInstance;
class hclCollidable;
class hclAction;
class hclWorldListener;

class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
    hkArray<void*, hkContainerHeapAllocator> m_buffers;
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;

private:
    void _calcBufferStrategy(int maxNumThreads, bool& reuseBuffers, hkUint32& totalBufferSize) const;
    void allocateBuffers(void* runtimeBuffer, int maxNumThreads);
};

class hclClothInstance
{
public:
    void* _prepareTempBuffers(const hclWorld* world, void* buffer) const;
};

// src: PC_PDB_2019 0x141dd0400
void hclWorld::allocateBuffers(void* runtimeBuffer, int maxNumThreads)
{
    hkUint32 totalBufferSize;
    {
        bool reuseBuffers;
        _calcBufferStrategy(maxNumThreads, reuseBuffers, totalBufferSize);

        if (!reuseBuffers)
        {
            m_buffers.clear();
            for (int i = 0; i < m_clothInstances.getSize(); i++)
            {
                runtimeBuffer = m_clothInstances[i]->_prepareTempBuffers(this, runtimeBuffer);
            }
            return;
        }
    }

    m_buffers.setSize(maxNumThreads, nullptr);
    m_bufferInUse.setSize(maxNumThreads, false);

    const hkUint32 bufferSize = totalBufferSize;
    for (int i = 0; i < maxNumThreads; i++)
    {
        m_buffers[i] = static_cast<char*>(runtimeBuffer) + (i * bufferSize) / maxNumThreads;
    }
}
}   // namespace f4m_141dd0400

// @f4 0x141dd06f0
// hclWorld::_fullClothInitStep   hclworld.cpp:355
#pragma push_macro("HK_NULL")
namespace f4m_141dd0700 {
// Havok Cloth world step: queues one full-cloth job per cloth instance.

class hkJobQueue;
class hclWorld;
class hclClothInstance;
class hclClothData;
class hclClothState;
class hclSimClothData;
class hclBufferDefinition;
class hclTransformSetDefinition;
class hclOperator;
class hclCollidable;
class hclAction;
class hclWorldListener;
struct hclFullClothJob;

#ifndef HK_NULL
#  define HK_NULL 0
#endif

// src: Havok 2013 hkCriticalSection.h (the Win32 critical section, 40 bytes)
__declspec(align(8)) class hkCriticalSection
{
public:
    void* m_criticalSection[5];
};

// src: Havok 2013 hkJobQueue.h
enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS,
    HK_JOB_TYPE_COLLIDE,
    HK_JOB_TYPE_COLLISION_QUERY,
    HK_JOB_TYPE_RAYCAST_QUERY,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
    HK_JOB_TYPE_ANIMATION_MAPPING,
    HK_JOB_TYPE_BEHAVIOR,
    HK_JOB_TYPE_CLOTH,
};

// src: Havok 2013 hkJobQueue.h
enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED,
};

// src: PC_PDB_2019 0x141dd0700
enum hclJobSubType
{
    CLOTH_JOB_FULLCLOTH,
    CLOTH_JOB_OPERATOR_SEQUENCE,
    CLOTH_JOB_END,
};

// src: PDB 1.10.155
class hclOperatorExecutionData
{
public:
    float m_timeStep;                    // 0x00
    hclWorld* m_world;                   // 0x08
    hclClothInstance* m_clothInstance;   // 0x10
    void* m_runtimeBuffer;               // 0x18
    hkBool m_onTheFlyNotifications;      // 0x20
    float m_stateTiming;                 // 0x24
};

// src: PDB 1.10.155
struct hkJob
{
    hkJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : m_jobSubType((unsigned char)jobSubType),
          m_jobType((unsigned char)jobType),
          m_jobSpuType((unsigned char)jobSpuType),
          m_size(size),
          m_threadAffinity(-1)
    {
    }

    __declspec(align(16)) unsigned char m_jobSubType;   // 0x00
    unsigned char m_jobType;      // 0x01
    unsigned char m_jobSpuType;   // 0x02
    unsigned short m_size;        // 0x04
    short m_threadAffinity;       // 0x06
};

// src: PDB 1.10.155
struct hclJob : hkJob
{
    hclJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : hkJob(jobType, jobSubType, size, jobSpuType)
    {
    }

    hclOperatorExecutionData m_executionData;   // 0x10
};

struct hclFullClothJob : hclJob
{
    hclFullClothJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : hclJob(jobType, jobSubType, size, jobSpuType)
    {
    }
};

// src: PDB 1.10.155
class hclClothState : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                    // 0x10
    hkArray<unsigned int, hkContainerHeapAllocator> m_operators;            // 0x18
};

// src: PDB 1.10.155
class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                                         // 0x10
    hkArray<hclSimClothData const*, hkContainerHeapAllocator> m_simClothDatas;                   // 0x18
    hkArray<hclBufferDefinition const*, hkContainerHeapAllocator> m_bufferDefinitions;           // 0x28
    hkArray<hclTransformSetDefinition const*, hkContainerHeapAllocator> m_transformSetDefinitions; // 0x38
    hkArray<hclOperator const*, hkContainerHeapAllocator> m_operators;                          // 0x48
    hkArray<hclClothState const*, hkContainerHeapAllocator> m_clothStateDatas;                   // 0x58
};

// src: PDB 1.10.155
class hclClothInstance : public hkReferencedObject
{
public:
    hkBool _checkInstanceValidity() const;   // 0x141ddcbf0

    const hclClothData* m_clothData;   // 0x10
    unsigned int m_currentState;       // 0x18
    float m_stateTiming;               // 0x1c
};

// src: PDB 1.10.155
__declspec(align(8)) class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;                  // 0x10
    hkArray<hclCollidable const*, hkContainerHeapAllocator> m_worldCollidables;             // 0x20
    hkArray<hclAction const*, hkContainerHeapAllocator> m_actions;                          // 0x30
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;                  // 0x40
    hkArray<void*, hkContainerHeapAllocator> m_buffers;                                     // 0x50
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;                                  // 0x60
    hkCriticalSection m_buffersCriticalSection;                                             // 0x70
    hkBool m_useLockedCache;                                                                // 0x98
    hkBool m_onTheFlyNotifications;                                                         // 0x99

private:
    void _fullClothInitStep(hkJobQueue* jobQueue, hkReal timestep, bool onlyValid, void* buffer,
                            hkArray<hclFullClothJob, hkContainerHeapAllocator>* apOUTJobA);
};

extern const char DAT_142e44ca0[];   // "World\\hclWorld.cpp"
extern const char DAT_142e44cb8[];   // "Invalid \""
extern const char DAT_142e44cc8[];   // "\" cloth instance. Ignoring."

extern "C" int hkError_messageWarning(int id, const char* description, const char* file, int line);   // hkError::messageWarning
extern "C" void hkErrStream_ctor(void* stream, void* buffer, int bufferSize);                   // hkErrStream::hkErrStream
extern "C" void hkErrStream_dtor(void* stream);                                                 // hkErrStream::~hkErrStream
extern "C" void hkJobQueue_addJob(void* queue, const void* job, int priority);                   // hkJobQueue::addJob

void hclWorld::_fullClothInitStep(hkJobQueue* jobQueue, hkReal timestep, bool onlyValid, void* buffer,
                                  hkArray<hclFullClothJob, hkContainerHeapAllocator>* apOUTJobA)
{
    const int numInstances = m_clothInstances.getSize();

    for (int i = 0; i < numInstances; i++)
    {
        hclClothInstance* instance = m_clothInstances[i];

        if (onlyValid && !instance->_checkInstanceValidity())
        {
            char assertBuf[512];
            // The stream object is built and torn down by hand, so the block needs no unwinding.
            __declspec(align(8)) char streamStorage[sizeof(hkErrStream)];
            hkErrStream& ostr = *(hkErrStream*)streamStorage;
            hkErrStream_ctor(streamStorage, assertBuf, 512);
            ostr << DAT_142e44cb8 << instance->m_clothData->m_name.cString() << DAT_142e44cc8;
            hkError_messageWarning(0xabba7812, assertBuf, DAT_142e44ca0, 367);
            hkErrStream_dtor(streamStorage);
            continue;
        }

        const hclClothState* state = instance->m_clothData->m_clothStateDatas[instance->m_currentState];
        if (state->m_operators.getSize() == 0)
        {
            instance->m_stateTiming = 0.0f;
            continue;
        }

        hclOperatorExecutionData runtimeData;
        runtimeData.m_timeStep = timestep;
        runtimeData.m_world = this;
        runtimeData.m_clothInstance = instance;
        runtimeData.m_runtimeBuffer = HK_NULL;
        runtimeData.m_stateTiming = 0.0f;
        runtimeData.m_onTheFlyNotifications = m_onTheFlyNotifications;

        hclFullClothJob fullClothJob(HK_JOB_TYPE_CLOTH, CLOTH_JOB_FULLCLOTH, sizeof(hclFullClothJob),
                                     HK_JOB_SPU_TYPE_DISABLED);
        fullClothJob.m_executionData = runtimeData;

        if (apOUTJobA != HK_NULL)
        {
            apOUTJobA->pushBack(fullClothJob);
        }
        else if (jobQueue != HK_NULL)
        {
            hkJobQueue_addJob(jobQueue, &fullClothJob, 1);
        }
    }
}
}   // namespace f4m_141dd0700
#pragma pop_macro("HK_NULL")

// @f4 0x141dd19e0
// hclClothData::getName   hclclothdata.inl:11
namespace f4m_141dd19f0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt10ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141dd19f0
