#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141dced50
// hclWorld::Options::Options   hclworld.cpp:54
namespace f4m_141dced60 {
// A small object whose first byte is a flag.
struct FlagByte
{
    unsigned char flag;
};

// src: reasoned name (sets the flag and returns the object).
FlagByte* hclWorld_Options_ctor(FlagByte* self)
{
    self->flag = 1;
    return self;
}
}   // namespace f4m_141dced60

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

// @f4 0x141dcf1b0
// hclWorld::addClothInstance   hclworld.cpp:587
namespace f4m_141dcf1c0 {
class hclCollidable;
class hclAction;
class hclSimClothInstance { public: const hkArray<hclCollidable*>& getCollidables() const { return *reinterpret_cast<const hkArray<hclCollidable*>*>(reinterpret_cast<const char*>(this)+0xd0); } };
class hclClothInstance : public hkReferencedObject { public: const void* m_clothData; unsigned m_currentState; float m_stateTiming; hkArray<hclSimClothInstance*> m_simClothInstances; };
class hclWorldListener { public: virtual ~hclWorldListener(); virtual void clothInstanceAdded(hclClothInstance*)=0; virtual void clothInstanceRemoved(hclClothInstance*)=0; virtual void collidableAdded(hclCollidable*)=0; };
class hclWorld : public hkReferencedObject {
    hkArray<hclClothInstance*> m_clothInstances;
    hkArray<const hclCollidable*> m_worldCollidables;
    hkArray<const hclAction*> m_actions;
    hkArray<hclWorldListener*> m_worldListeners;
public: void addClothInstance(hclClothInstance*);
};
// src: PC_PDB_2019 0x141dcf1c0
void hclWorld::addClothInstance(hclClothInstance* clothInstance) {
    clothInstance->addReference();
    m_clothInstances.pushBack(clothInstance);
    for (int i=0;i<clothInstance->m_simClothInstances.getSize();++i) {
        const hclSimClothInstance* sim=clothInstance->m_simClothInstances[i];
        for (int j=0;j<sim->getCollidables().getSize();++j)
            for (int k=0;k<m_worldListeners.getSize();++k)
                m_worldListeners[k]->collidableAdded(sim->getCollidables()[j]);
    }
    for (int i=0;i<m_worldListeners.getSize();++i)
        m_worldListeners[i]->clothInstanceAdded(clothInstance);
}
}   // namespace f4m_141dcf1c0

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

// @f4 0x141dcfd70
// hclWorld::finishStepMultiThreaded   hclworld.cpp:511
namespace f4m_141dcfd80 {
void hclWorld_firePostSimulateCallback();

void hclWorld_finishStepMultiThreaded(void)
{
    hclWorld_firePostSimulateCallback();
    return;
}
}   // namespace f4m_141dcfd80

// @f4 0x141dcfd80
// hclWorld::calcStepBufferSize   hclworld.cpp:221
namespace f4m_141dcfd90 {
// The cloth world.  src: Havok (hclWorld)
class hclWorld {
public:
    int calcStepBufferSize(int numThreads);

    // hclWorld::_calcBufferStrategy  // src: modding community (Buffout 4 PDB)
    void hclWorld_calcBufferStrategy(int numThreads, bool& singleBuffer, uint32_t& bufferSize);
};

// The buffer size a step needs.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int hclWorld::calcStepBufferSize(int numThreads)
{
    bool singleBuffer;
    uint32_t bufferSize;
    hclWorld_calcBufferStrategy(numThreads, singleBuffer, bufferSize);
    return bufferSize;
}
}   // namespace f4m_141dcfd90

// @f4 0x141dcfdb0
// hclWorld::addWorldListener   hclworld.cpp:669
namespace f4m_141dcfdc0 {
struct PushArray {
    void** data;
    int32_t count;
    uint32_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    PushArray arr;
};

extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

void hclWorld_addWorldListener(Owner* self, void* value) {
    PushArray* arr = &self->arr;
    if (arr->count == (int32_t)(arr->capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 8);
    }
    arr->data[arr->count] = value;
    ++arr->count;
}
}   // namespace f4m_141dcfdc0

// @f4 0x141dcfeb0
// hclWorld::addAction   hclworld.cpp:688
namespace f4m_141dcfec0 {
extern "C" void hkArrayUtil_reserveMore(void* aTable, void* aSelf, unsigned int aStride);
extern "C" char hkContainerHeapAllocator_s_alloc[];

// A key object with a 16-bit reference count beside a flag word.
// src: reasoned name
struct Entry
{
    char pad0[8];
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// A counted array of entries.  src: reasoned name
struct EntryArray
{
    Entry** m_pData;            // +0x00
    int m_iCount;               // +0x08
    unsigned int m_uiCapacity;  // +0x0C (low 30 bits are the capacity)
};

// The owner of the array.  src: reasoned name
struct ArrayOwner
{
    char pad0[0x30];
    EntryArray m_array;  // +0x30
};

// Raises the low 16-bit count without touching the flag half.
// src: reasoned name
static __forceinline void AddRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue + 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
}

// Keeps the entry alive and appends it to the owner's array.
// src: reasoned name
void hclWorld_addAction(ArrayOwner* self, Entry* aEntry)
{
    if (*(unsigned short*)((char*)aEntry + 0x0A) != 0)
        AddRef16(&aEntry->m_uiRefAndFlags);

    EntryArray* array = &self->m_array;
    if (array->m_iCount == (int)(array->m_uiCapacity & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);
    array->m_pData[array->m_iCount] = aEntry;
    ++array->m_iCount;
}
}   // namespace f4m_141dcfec0

// @f4 0x141dcfff0
// hclWorld::triggerPreStepNotifications   hclworld.cpp:715
namespace f4m_141dd0000 {
// src: PC_PDB_2019 0x141dd0000
class hclListener {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void notifyA(void* out, const void* in);
    virtual void v5();
    virtual void notifyB(void* out, const void* in);
};

struct ItemA { int key; char v[12]; };
struct ItemB { int key; char pad[4]; char v[24]; };
struct hclEntry {
    char pad0[0x28];
    ItemA* dataA;
    int countA;
    char pad1[4];
    ItemB* dataB;
    int countB;
};

struct hclTable {
    char pad[0x58];
    hclEntry** entries;
};

struct hclInstance {
    char pad0[0x10];
    hclTable* table;
    int index;
    char pad1[0x30 - 0x1c];
    hclListener** listenersA;
    char pad2[8];
    hclListener** listenersB;
};

class hclWorld {
public:
    char pad0[0x10];
    hclInstance** instances;
    int numInstances;
    void triggerPreStepNotifications() const;
};

void hclWorld::triggerPreStepNotifications() const
{
    char outA[8];
    char outB[8];
    for (int i = 0; i < numInstances; i++) {
        hclInstance* inst = instances[i];
        hclEntry* e = inst->table->entries[inst->index];
        for (int j = 0; j < e->countA; j++) {
            inst->listenersA[e->dataA[j].key]->notifyB(outA, e->dataA[j].v);
        }
        for (int j = 0; j < e->countB; j++) {
            inst->listenersB[e->dataB[j].key]->notifyA(outB, e->dataB[j].v);
        }
    }
}
}   // namespace f4m_141dd0000

// @f4 0x141dd0110
// hclWorld::triggerPostStepNotifications   hclworld.cpp:742
namespace f4m_141dd0120 {
// src: PC_PDB_2019 0x141dd0120
// hclWorld::triggerPostStepNotifications
// Forwards a post-step notification from the active state of every cloth instance
// to that instance's actions and to its world listeners.

struct hkReferencedObject {
    void* m_vtable;
    int m_referenceCount;
    int m_padding;
};

struct hclAction;
struct hclWorldListener;
struct hclClothState;

// The table that owns the cloth states of one instance.
struct hclClothStateTable {
    char m_padding[0x58];
    hclClothState* const* m_states;
};

struct hclClothInstance : hkReferencedObject {
    hclClothStateTable* m_stateTable;          // 0x10
    int m_stateIndex;                          // 0x18
    int m_padding0;                            // 0x1c
    char m_padding1[0x10];                     // 0x20
    hclAction* const* m_actions;               // 0x30
    char m_padding2[0x8];                      // 0x38
    hclWorldListener* const* m_listeners;      // 0x40
};

struct hclClothInstanceArray {
    hclClothInstance* const* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclWorld : hkReferencedObject {
    hclClothInstanceArray m_clothInstances;    // 0x10

    void triggerPostStepNotifications() const;
};

// One entry of a state's action list: an index into the instance's action array.
struct hclActionIndex {
    int m_index;
    int m_padding[3];
};

// One entry of a state's listener list: an index into the instance's listener array.
struct hclListenerIndex {
    int m_index;
    int m_padding[7];
};

struct hclClothState {
    char m_padding0[0x28];
    hclActionIndex const* m_actionIndices;     // 0x28
    int m_numActionIndices;                    // 0x30
    int m_padding1;                            // 0x34
    hclListenerIndex const* m_listenerIndices; // 0x38
    int m_numListenerIndices;                  // 0x40
    int m_padding2;                            // 0x44
};

struct hclAction {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void postStep(void* result);       // vtable slot 7, 0x38
    virtual ~hclAction();
};

struct hclWorldListener {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void postStep(void* result);       // vtable slot 5, 0x28
    virtual ~hclWorldListener();
};

void hclWorld::triggerPostStepNotifications() const
{
    for (int i = 0; i < m_clothInstances.m_size; ++i)
    {
        const hclClothInstance* instance = m_clothInstances.m_data[i];
        const hclClothState* state = instance->m_stateTable->m_states[instance->m_stateIndex];
        for (int a = 0; a < state->m_numActionIndices; ++a)
        {
            char result;
            instance->m_actions[state->m_actionIndices[a].m_index]->postStep(&result);
        }
        for (int b = 0; b < state->m_numListenerIndices; ++b)
        {
            char result;
            instance->m_listeners[state->m_listenerIndices[b].m_index]->postStep(&result);
        }
    }
}
}   // namespace f4m_141dd0120

// @f4 0x141dd0230
// hclWorld::firePostSimulateCallback   hclworld.cpp:345
namespace f4m_141dd0240 {
struct ListenerBase_141dd0240 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* sender, float value);
};

struct Dispatcher_141dd0240 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t field30;
    uint64_t unk38;
    ListenerBase_141dd0240** listeners;
    int32_t listenerCount;
};

void hclWorld_firePostSimulateCallback(Dispatcher_141dd0240* dispatcher, float value)
{
    for (int32_t i = 0; i < dispatcher->listenerCount; ++i) {
        ListenerBase_141dd0240* listener = dispatcher->listeners[i];
        listener->unk30(dispatcher, value);
    }
}
}   // namespace f4m_141dd0240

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

// @f4 0x141dd0340
// hclWorld::_returnBuffer   hclworld.cpp:287
namespace f4m_141dd0350 {
struct SubscriberList_141dd0350 {
    uint8_t unk00[0x50];
    void** entries;
    int count;
    uint8_t unk5c[4];
    uint8_t* flags;
    uint8_t unk68[8];
    CRITICAL_SECTION lock;
};

void hclWorld_returnBuffer(SubscriberList_141dd0350* list, void* target)
{
    EnterCriticalSection(&list->lock);
    int64_t count = list->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        void** entry = list->entries;
        do {
            if (*entry == target) {
                list->flags[(int64_t)index] = 0;
                break;
            }
            ++i;
            ++index;
            entry = entry + 1;
        } while (i < count);
    }
    LeaveCriticalSection(&list->lock);
}
}   // namespace f4m_141dd0350

// @f4 0x141dd03c0
// hclWorld::_reusingBuffers   hclworld.cpp:307
namespace f4m_141dd03d0 {
struct Record_141dd03d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    int value;
};
unsigned int hclWorld_reusingBuffers(const Record_141dd03d0* record)
{
    return record->value > 0;
}
}   // namespace f4m_141dd03d0

// @f4 0x141dd03d0
// hclWorld::_useLockedCache   hclworld.cpp:888
namespace f4m_141dd03e0 {
// Answers whether the flag at offset 0x98 is set.
bool hclWorld_useLockedCache(const char* object)
{
    return object[0x98] != 0;
}
}   // namespace f4m_141dd03e0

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

// @f4 0x141dd0930
// hclWorld::_calcBufferStrategy   hclworld.cpp:148
namespace f4m_141dd0940 {
struct Element_141dd0940;
struct World_141dd0940;
struct Group_141dd0940;
struct A_141dd0940;

struct Item2_141dd0940
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint32_t unk20();
};

struct Element_141dd0940
{
    uint8_t unk00[0x10];                         
    A_141dd0940* a;                              
    int32_t aIndex;                              
    uint8_t unk1c[0x14];                         
    Item2_141dd0940** b;                         
};

struct GroupEntry_141dd0940
{
    int32_t index;                               
    uint8_t unk04[0xc];                          
};

struct Group_141dd0940
{
    uint8_t unk00[0x18];                         
    int32_t* firstIndices;                       
    int32_t firstCount;                          
    GroupEntry_141dd0940* secondEntries;         
    int32_t secondCount;                         
};

struct Item_141dd0940
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual uint32_t unk48(const World_141dd0940* world, Element_141dd0940* element);
    virtual void unk50();
    virtual uint32_t unk58(Element_141dd0940* element);
};

struct A_141dd0940
{
    uint8_t unk00[0x48];                         
    Item_141dd0940** itemTable;                  
    uint8_t unk50[0x8];                          
    Group_141dd0940** groupTable;                
};

struct World_141dd0940
{
    uint8_t unk00[0x10];                         
    Element_141dd0940** elements;                
    int32_t count;                               
};

void hclWorld_calcBufferStrategy(const World_141dd0940* world, int factor, bool& overflow, uint32_t& total)
{
    uint32_t maxValue = 0;
    uint32_t* totalPtr = &total;
    bool* overflowPtr = &overflow;
    *totalPtr = maxValue;
    for (int32_t i = 0; i < world->count; ++i)
    {
        uint32_t maxItem = 0;
        uint32_t sum = 0;
        Element_141dd0940* element = world->elements[i];
        Group_141dd0940* group = element->a->groupTable[element->aIndex];
        for (int32_t j = 0; j < group->firstCount; ++j)
        {
            Item_141dd0940* item = element->a->itemTable[group->firstIndices[j]];
            uint32_t value = item->unk58(element);
            if (value > maxItem)
                maxItem = value;
            sum += item->unk48(world, element);
        }
        sum += maxItem;
        for (int32_t k = 0; k < group->secondCount; ++k)
        {
            Item2_141dd0940* item2 = element->b[group->secondEntries[k].index];
            if (item2)
                sum += item2->unk20();
        }
        *totalPtr += sum;
        if (sum > maxValue)
            maxValue = sum;
    }
    uint32_t limit = maxValue * factor;
    if (*totalPtr > limit)
    {
        *totalPtr = limit;
        *overflowPtr = true;
    }
    else
    {
        *overflowPtr = false;
    }
}
}   // namespace f4m_141dd0940

// @f4 0x141dd0b10
// hclWorldListener::~hclWorldListener   hclworld.cpp:49
namespace f4m_141dd0b20 {
// src: RTTI
class hclWorldListener
{
public:
    hclWorldListener() {}
    virtual ~hclWorldListener();

    void hclWorldListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hclWorldListener::hclWorldListener_dtor()
{
    this->hclWorldListener::hclWorldListener();
}
}   // namespace f4m_141dd0b20

// @f4 0x141dd0b30
// _popClothJob   hclworld.cpp:38
namespace f4m_141dd0b40 {
int popClothJob(void* unused1, void* unused2, const void* source, void* destination)
{
    memcpy(destination, source, 0x100);
    return 0;
}
}   // namespace f4m_141dd0b40

// @f4 0x141dd0bd0
// _finishClothJob   hclworld.cpp:44
namespace f4m_141dd0be0 {
// Same code as 0x142302720 (matched). Original name unknown.
int finishClothJob_2(void* self) { return 1; }
}   // namespace f4m_141dd0be0

// @f4 0x141dd0d60
// hkAlgorithm::quickSortRecursive<hclClothInstance *,bool (__cdecl*)(hclClothInstance *,hclClothInstance *)>   hksort.inl:92
namespace f4m_141dd0d70 {
// src: PDB 1.10.155

void quickSortRecursive_141dd0d70(
    void** pArr,
    int d,
    int h,
    bool (*cmpLess)(void*, void*))
{
    int i, j;
    __declspec(align(16)) void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                void* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141dd0d70(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141dd0d70

// @f4 0x141dd10b0
// hkArray<hclClothInstance *,hkContainerHeapAllocator>::~hkArray<hclClothInstance *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dd10c0 {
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
}   // namespace f4m_141dd10c0

// @f4 0x141dd1110
// hkArray<hclWorldListener *,hkContainerHeapAllocator>::~hkArray<hclWorldListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dd1120 {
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
}   // namespace f4m_141dd1120

// @f4 0x141dd1170
// hkArray<hclAction const *,hkContainerHeapAllocator>::~hkArray<hclAction const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dd1180 {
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
}   // namespace f4m_141dd1180

// @f4 0x141dd11d0
// hkArray<hclCollidable const *,hkContainerHeapAllocator>::~hkArray<hclCollidable const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dd11e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd11e0

// @f4 0x141dd1300
// hclWorld::`scalar deleting destructor'
namespace f4m_141dd1310 {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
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
}   // namespace f4m_141dd1310

// @f4 0x141dd1360
// hclWorldListener::`scalar deleting destructor'
namespace f4m_141dd1370 {
void hclWorldListener_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* hclWorldListener_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    hclWorldListener_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141dd1370

// @f4 0x141dd1390
// hkArrayBase<hclClothInstance *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dd13a0 {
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
}   // namespace f4m_141dd13a0

// @f4 0x141dd13f0
// hkArrayBase<hclWorldListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dd1400 {
class Allocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void hkArrayBase_clearAndDeallocate_2(ArrayStorage *array, Allocator *allocator)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        allocator->Free(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace f4m_141dd1400

// @f4 0x141dd1450
// hkArrayBase<hclAction const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dd1460 {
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
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd1460

// @f4 0x141dd14b0
// hkArrayBase<hclCollidable const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dd14c0 {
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
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd14c0

// @f4 0x141dd1510
// hkArrayBase<hclClothInstance *>::_pushBack   hkarray.inl:274
namespace f4m_141dd1520 {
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
}   // namespace f4m_141dd1520

// @f4 0x141dd1560
// hkArrayBase<hclWorldListener *>::_pushBack   hkarray.inl:274
namespace f4m_141dd1570 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd1570

// @f4 0x141dd15b0
// hkArrayBase<hclAction const *>::_pushBack   hkarray.inl:274
namespace f4m_141dd15c0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_3(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_3(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd15c0

// @f4 0x141dd1600
// hkArrayBase<hclCollidable const *>::_pushBack   hkarray.inl:274
namespace f4m_141dd1610 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_4(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_4(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd1610

// @f4 0x141dd1650
// hkArrayBase<hclFullClothJob>::_pushBack   hkarray.inl:274
namespace f4m_141dd1660 {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4_141dd1660 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array_141dd1660 {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_pushBack_5(hkMemoryAllocator& a_allocator, const Matrix4_141dd1660& a_item);

    Matrix4_141dd1660* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array_141dd1660::hkArrayBase_pushBack_5(hkMemoryAllocator& a_allocator, const Matrix4_141dd1660& a_item)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&a_allocator, this, sizeof(Matrix4_141dd1660));
    new (m_data + m_size) Matrix4_141dd1660(a_item);
    m_size++;
}
}   // namespace f4m_141dd1660

// @f4 0x141dd16c0
// hkArrayBase<void *>::_reserve   hkarray.inl:76
namespace f4m_141dd16d0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141dd16d0

// @f4 0x141dd1710
// hkArrayBase<void *>::_setSize   hkarray.inl:319
namespace f4m_141dd1720 {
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
}   // namespace f4m_141dd1720

// @f4 0x141dd17e0
// hkArray<hclClothInstance *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dd17f0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd17f0

// @f4 0x141dd1840
// hkArray<hclWorldListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dd1850 {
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
}   // namespace f4m_141dd1850

// @f4 0x141dd18a0
// hkArray<hclAction const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dd18b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd18b0

// @f4 0x141dd1900
// hkArray<hclCollidable const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dd1910 {
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

struct PointerArray
{
    void** entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_4();
};

void PointerArray::hkArray_clearAndDeallocate_4()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        ReleaseMemory(entries, (capacity & 0x3fffffff) * sizeof(*entries));
        entries = 0;
        capacityAndFlags = INT32_MIN;
        return;
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd1910

// @f4 0x141dd1960
// hclWorldListener::clothAddedCallback   hclworldlistener.h:27
namespace f4m_141dd1970 {
class hclWorldListener;

// src: RTTI (slot 1 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_clothAddedCallback(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1970

// @f4 0x141dd1970
// hclWorldListener::clothRemovedCallback   hclworldlistener.h:30
namespace f4m_141dd1980 {
class hclWorldListener;

// src: RTTI (slot 2 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_clothRemovedCallback(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1980

// @f4 0x141dd1980
// hclWorldListener::collidableAddedCallback   hclworldlistener.h:33
namespace f4m_141dd1990 {
class hclWorldListener;

// src: RTTI (slot 3 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_collidableAddedCallback(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1990

// @f4 0x141dd1990
// hclWorldListener::collidableRemovedCallback   hclworldlistener.h:36
namespace f4m_141dd19a0 {
class hclWorldListener;

// src: RTTI (slot 4 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_collidableRemovedCallback(hclWorldListener* object)
{
}
}   // namespace f4m_141dd19a0

// @f4 0x141dd19a0
// hkArrayBase<hclClothInstance *>::getCapacity   hkarray.inl:47
namespace f4m_141dd19b0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19b0

// @f4 0x141dd19b0
// hkArrayBase<hclWorldListener *>::getCapacity   hkarray.inl:47
namespace f4m_141dd19c0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_2(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19c0

// @f4 0x141dd19c0
// hkArrayBase<hclAction const *>::getCapacity   hkarray.inl:47
namespace f4m_141dd19d0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_3(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19d0

// @f4 0x141dd19d0
// hkArrayBase<hclCollidable const *>::getCapacity   hkarray.inl:47
namespace f4m_141dd19e0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_4(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19e0

// @f4 0x141dd19e0
// hclClothData::getName   hclclothdata.inl:11
namespace f4m_141dd19f0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt10ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141dd19f0

// @f4 0x141dd19f0
// hkArrayBase<hclCollidable *>::getSize   hkarray.inl:41
namespace f4m_141dd1a00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a00

// @f4 0x141dd1a00
// hkArrayBase<hclWorldListener *>::getSize   hkarray.inl:41
namespace f4m_141dd1a10 {
struct Object_141dd1a10
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_getSize_2(const Object_141dd1a10* object)
{
    return object->value;
}
}   // namespace f4m_141dd1a10

// @f4 0x141dd1a10
// hkArrayBase<hclAction const *>::getSize   hkarray.inl:41
namespace f4m_141dd1a20 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a20

// @f4 0x141dd1a20
// hkArrayBase<hclCollidable const *>::getSize   hkarray.inl:41
namespace f4m_141dd1a30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_4(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a30

// @f4 0x141dd1a30
// hkArrayBase<hclClothState::BufferAccess>::getSize   hkarray.inl:41
namespace f4m_141dd1a40 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_5(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a40

// @f4 0x141dd1a40
// hkArrayBase<hclWorldListener *>::indexOf   hkarray.inl:236
namespace f4m_141dd1a50 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_indexOf(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1a50

// @f4 0x141dd1a80
// hkArrayBase<hclAction const *>::indexOf   hkarray.inl:236
namespace f4m_141dd1a90 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_indexOf_2(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_indexOf_2(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1a90

// @f4 0x141dd1ac0
// hkArrayBase<hclCollidable const *>::indexOf   hkarray.inl:236
namespace f4m_141dd1ad0 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_indexOf_3(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_indexOf_3(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1ad0

// @f4 0x141dd1b00
// hkJobQueue::hkJobHandlerFuncs::initProcessJobFuncs   hkjobqueue.h:296
namespace f4m_141dd1b10 {
// src: unknown (stand-in type; address 0x141dd1b10)

// A two-field record: a 64-bit value followed by a 32-bit value.
struct UnkClass_141dd1b10 {
    uint64_t unk00;
    uint32_t unk08;

    void hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs(uint64_t value, uint32_t flags);
};

static_assert(offsetof(UnkClass_141dd1b10, unk08) == 0x8, "");

// Sets the record's two fields.
void UnkClass_141dd1b10::hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs(uint64_t value, uint32_t flags) {
    unk00 = value;
    unk08 = flags;
}
}   // namespace f4m_141dd1b10

// @f4 0x141dd1b10
// hclWorldListener::postSimulationCallback   hclworldlistener.h:42
namespace f4m_141dd1b20 {
class hclWorldListener;

// src: RTTI (slot 6 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_postSimulationCallback(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1b20

// @f4 0x141dd1b20
// hclWorldListener::preSimulationCallback   hclworldlistener.h:39
namespace f4m_141dd1b30 {
class hclWorldListener;

// src: RTTI (slot 5 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_preSimulationCallback(hclWorldListener* object)
{
}
}   // namespace f4m_141dd1b30

// @f4 0x141dd1b30
// hkArray<hclClothInstance *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dd1b40 {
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
}   // namespace f4m_141dd1b40

// @f4 0x141dd1b90
// hkArray<hclWorldListener *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dd1ba0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_141dd1ba0

// @f4 0x141dd1bf0
// hkArray<hclAction const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dd1c00 {
// hkArray_pushBack_3: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_3(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_3(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_3(const uint64_t& t);
}   // namespace f4m_141dd1c00

// @f4 0x141dd1c50
// hkArray<hclCollidable const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dd1c60 {
// hkArray_pushBack_4: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_4(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_4(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_4(const uint64_t& t);
}   // namespace f4m_141dd1c60

// @f4 0x141dd1cb0
// hkArray<hclFullClothJob,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dd1cc0 {
// hkArray<hclFullClothJob, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155

extern unsigned char hkContainerHeapAllocator_s_alloc[]; // hkContainerHeapAllocator::s_alloc
void hkArrayUtil_reserveMore(const void* allocator, const void** data, int elementSize); // hkArrayUtil::_reserveMore

struct __declspec(align(16)) hclFullClothJob
{
    unsigned __int64 m_hkJob;
    unsigned __int64 m_executionData[7];
};

struct hkArrayJob
{
    hclFullClothJob* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_pushBack_5(hkArrayJob* self, const hclFullClothJob* job)
{
    if (self->m_size == (self->m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (const void**)&self->m_data, sizeof(hclFullClothJob));
    hclFullClothJob* slot = &self->m_data[self->m_size];
    if (slot != nullptr)
        *slot = *job;
    ++self->m_size;
}
}   // namespace f4m_141dd1cc0

// @f4 0x141dd1df0
// hkArray<void *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141dd1e00 {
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
}   // namespace f4m_141dd1e00
