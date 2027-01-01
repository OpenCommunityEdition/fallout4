#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"

// @f4 0x1408aaa40
// CombatRange::SaveGame   combatdefs.cpp:52
namespace f4m_1408aaa50 {
struct ByteBuffer_1408aaa50 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct FloatPair_1408aaa50 {
    float x;             
    float y;             
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer_1408aaa50* buffer, uint32_t newSize);

void CombatRange_SaveGame(FloatPair_1408aaa50* pair, ByteBuffer_1408aaa50* buffer)
{
    uint32_t newPosition = buffer->position + 4;
    float x = pair->x;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = x;
    buffer->position = newPosition;

    newPosition += 4;
    float y = pair->y;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = y;
    buffer->position = newPosition;
}
}   // namespace f4m_1408aaa50

// @f4 0x1408aafd0
// CombatFlagsT<char>::LoadGame   combatdefs.cpp:35
namespace f4m_1408aafe0 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void CombatFlagsT_LoadGame(void* apArg1, void* apArg2)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg2, apArg1, 1, 1);
}
}   // namespace f4m_1408aafe0

// @f4 0x1408aaff0
// CombatFlagsT<short>::LoadGame   combatdefs.cpp:35
namespace f4m_1408ab000 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void CombatFlagsT_LoadGame_2(void* apArg1, void* apArg2)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg2, apArg1, 2, 2);
}
}   // namespace f4m_1408ab000

// @f4 0x1408ab010
// CombatFlagsT<int>::LoadGame   combatdefs.cpp:35
namespace f4m_1408ab020 {
class DataStream;

// Reads size bytes with the given alignment from the stream into the buffer.
void BGSLoadGameBuffer_LoadDataEndian(DataStream* stream, void* buffer, uint32_t size, uint32_t alignment);

// src: reasoned name (one instance of a typed read). Reads a 4-byte value from the stream.
void CombatFlagsT_LoadGame_3(uint32_t* value, DataStream* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, value, 4, 4);
}
}   // namespace f4m_1408ab020

// @f4 0x1408ab050
// CombatFlagsT<char>::SaveGame   combatdefs.cpp:27
namespace f4m_1408ab060 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buffer_1408ab060 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void CombatFlagsT_SaveGame(uint8_t* value, Buffer_1408ab060* self)
{
    uint32_t index = self->unk14;
    uint8_t byte = *value;
    ++index;
    if (index > self->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(self, index);
    }
    self->data[self->unk14] = byte;
    self->unk14 = index;
}
}   // namespace f4m_1408ab060

// @f4 0x1408ab0a0
// CombatFlagsT<short>::SaveGame   combatdefs.cpp:27
namespace f4m_1408ab0b0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Buffer_1408ab0b0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void CombatFlagsT_SaveGame_2(uint16_t* value, Buffer_1408ab0b0* self)
{
    uint32_t newSize = self->unk14 + 2;
    uint16_t v = *value;
    if (newSize > self->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(self, newSize);
    }
    uint32_t pos = self->unk14;
    uint8_t* data = self->data;
    *reinterpret_cast<uint16_t*>(data + pos) = v;
    self->unk14 = newSize;
}
}   // namespace f4m_1408ab0b0

// @f4 0x1408ab0f0
// CombatFlagsT<int>::SaveGame   combatdefs.cpp:27
namespace f4m_1408ab100 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatFlagsT_SaveGame_3(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1408ab100

// @f4 0x142a72180
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a72190 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a72190

// @f4 0x142a721b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a721c0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a721c0

// @f4 0x142bc5930
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5940 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc5940() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc5940
