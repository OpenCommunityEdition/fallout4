#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x141f43d90
// hkbBehaviorClient::hkbBehaviorClient   hkbbehaviorclient.cpp:81
namespace f4m_141f43da0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

inline hkReferencedObject::hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
{
}

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    hkRemoteObjectClientSideListener(void (*sendFunc)(hkReferencedObject*));

    void (*m_sendFunc)(hkReferencedObject*);
};

inline hkRemoteObjectClientSideListener::hkRemoteObjectClientSideListener(
    void (*sendFunc)(hkReferencedObject*))
    : m_sendFunc(sendFunc)
{
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(nullptr) {}

private:
    T* m_pntr;
};

class hkbClientCharacterState;
class hkbLinkedSymbolInfo;

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops) throw();

    unsigned char m_storage[24];
};

template <class K, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations()) {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    hkbBehaviorClient(void (*sendFunc)(hkReferencedObject*));

    hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
    hkArray<hkRemoteObjectClientSideListener*> m_listeners;
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkStringMap<int, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkStringMap<int, hkContainerHeapAllocator> m_variableNameToIdMap;
    unsigned char m_simulationState;
    unsigned char m_padding79_80[0x80 - 0x79];
    unsigned long long m_selectedCharacterId;
};

// src: PC_PDB_2019 0x141f43da0
hkbBehaviorClient::hkbBehaviorClient(void (*sendFunc)(hkReferencedObject*))
    : hkReferencedObject(),
      hkRemoteObjectClientSideListener(sendFunc),
      m_simulationState(0),
      m_selectedCharacterId(0)
{
}
}   // namespace f4m_141f43da0

// @f4 0x141f43fb0
// hkbBehaviorClient::playAll   hkbbehaviorclient.cpp:89
namespace f4m_141f43fc0 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_playAll(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 0;
    tmp.m0 = DAT_142e66840;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f43fc0

// @f4 0x141f43ff0
// hkbBehaviorClient::pauseAll   hkbbehaviorclient.cpp:96
namespace f4m_141f44000 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_pauseAll(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 1;
    tmp.m0 = DAT_142e66840;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44000

// @f4 0x141f44030
// hkbBehaviorClient::stopAll   hkbbehaviorclient.cpp:103
namespace f4m_141f44040 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_stopAll(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 3;
    tmp.m0 = DAT_142e66840;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44040

// @f4 0x141f44080
// hkbBehaviorClient::accumulateMotionAll   hkbbehaviorclient.cpp:115
namespace f4m_141f44090 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_accumulateMotionAll(Object* apArg1, unsigned char apArg2)
{
    StackObj20 tmp;
    tmp.m0 = DAT_142e66840;
    tmp.m8 = 0xffff0001;
    tmp.m10 = (apArg2 == 0) + 4;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44090

// @f4 0x141f440e0
// hkbBehaviorClient::enqueueEvent   hkbbehaviorclient.cpp:127
namespace f4m_141f440f0 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66890[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*, Object*);

void hkbBehaviorClient_enqueueEvent(Object2* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    tmp.m10 = apArg2;
    tmp.m0 = DAT_142e66890;
    int value = apArg3->m0;
    tmp.m8 = 0xffff0001;
    tmp.m18 = 0;
    tmp.m1c = value;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp, apArg3);
}
}   // namespace f4m_141f440f0

// @f4 0x141f44130
// hkbBehaviorClient::enqueueEventForAll   hkbbehaviorclient.cpp:139
namespace f4m_141f44140 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142e66890[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_enqueueEventForAll(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m0 = DAT_142e66890;
    int value = apArg2->m0;
    tmp.m10 = 0;
    tmp.m18 = 1;
    tmp.m1c = value;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44140

// @f4 0x141f441a0
// hkbBehaviorClient::getVariableIdFromName   hkbbehaviorclient.cpp:156
namespace f4m_141f441b0 {
struct hkbNameArrayData {
    char pad[0x30];
    hkStringPtr* m_data;
    int m_size;
};
struct hkbCharacterDataHolder {
    char pad[0x68];
    hkbNameArrayData* m_data;
};
class hkbClientCharacterState {
public:
    char pad[0xa0];
    hkbCharacterDataHolder* m_holder;
};
class hkbBehaviorClient {
public:
    hkbClientCharacterState* getCharacterStateById(hkUint64 id) const;
    int getVariableIdFromName(hkUint64 characterId, const char* variableName) const;
};

struct NamePtr {
    hkUint64 m_stringAndFlag;
    const char* cString() const { return (const char*)(m_stringAndFlag & ~(hkUint64)1); }
};

static inline int namesCompare(const char* a, const char* b)
{
    if (a) {
        if (!b) return 1;
        return hkString::strCmp(a, b);
    }
    return b ? -1 : 0;
}

// src: PC_PDB_2019 0x141f441b0
int hkbBehaviorClient::getVariableIdFromName(hkUint64 characterId, const char* variableName) const
{
    hkbClientCharacterState* state = getCharacterStateById(characterId);
    if (!state || !state->m_holder) return -1;
    for (int i = 0; i < state->m_holder->m_data->m_size; ++i) {
        const NamePtr* names = (const NamePtr*)state->m_holder->m_data->m_data;
        if (namesCompare(names[i].cString(), variableName) == 0) return i;
    }
    return -1;
}
}   // namespace f4m_141f441b0

// @f4 0x141f442f0
// hkbBehaviorClient::setVariableValueWordForAll   hkbbehaviorclient.cpp:190
namespace f4m_141f44300 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;

struct StringHolder_141f44300
{
    void* unk00;                        
};

struct Object_141f44300
{
    void* vtable;                       
    uint32_t flags;                     
    uint32_t unk0c;                     
    uint64_t unk10;                     
    StringHolder_141f44300 variableName; 
    uint32_t value;                     
    uint32_t unk24;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint8_t flag;                       
    uint8_t unk41;                      
};

struct Target_141f44300
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t field10;                   
};

extern uint8_t DAT_142e668e0;

void hkStringPtr_ctor(StringHolder_141f44300* holder);
void hkStringPtr_op_assign(StringHolder_141f44300* holder, void* name);
void hkStringPtr_dtor(void*);
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer_141f449a0*,CommandData_141f449a0*);

void hkbBehaviorClient_setVariableValueWordForAll(Target_141f44300* target, void* name, const uint32_t* value, uint32_t flag)
{
    Object_141f44300 command;
    command.vtable = &DAT_142e668e0;
    command.flags = 0xffff0001;
    hkStringPtr_ctor(&command.variableName);
    command.unk10 = 0;
    command.unk41 = 1;
    hkStringPtr_op_assign(&command.variableName, name);
    command.value = *value;
    command.flag = (uint8_t)flag;
    hkRemoteObjectClientSideListener_sendObject((CommandBuffer_141f449a0*)&target->field10, (CommandData_141f449a0*)&command);
    hkStringPtr_dtor((void*)&command.variableName);
}
}   // namespace f4m_141f44300

// @f4 0x141f44390
// hkbBehaviorClient::setVariableValueQuad   hkbbehaviorclient.cpp:204
namespace f4m_141f443a0 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;
struct StringHolder_141f44300;

extern uint8_t DAT_142e668e0;

struct Target_141f443a0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct Sub_141f443a0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct Object_141f443a0
{
    void* vtable;        
    uint32_t flags;      
    uint32_t unk0c;      
    void* variable;      
    Sub_141f443a0 sub;   
    __m128 data;         
    uint8_t flag40;      
    uint8_t flag41;      

    Object_141f443a0() : vtable(reinterpret_cast<uint8_t*>(&DAT_142e668e0)), flags(0xffff0001) {}
};
void hkStringPtr_ctor(StringHolder_141f44300*);
void hkStringPtr_op_assign(StringHolder_141f44300*, void*);
void hkStringPtr_dtor(void*);
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer_141f449a0*, CommandData_141f449a0*);

void hkbBehaviorClient_setVariableValueQuad(Target_141f443a0* target, void* variable, void* context, const __m128* data, uint8_t flag)
{
    Object_141f443a0 command;
    hkStringPtr_ctor(reinterpret_cast<StringHolder_141f44300*>(&command.sub));
    command.variable = variable;
    command.flag41 = 0;
    hkStringPtr_op_assign(reinterpret_cast<StringHolder_141f44300*>(&command.sub), context);
    command.data = *data;
    command.flag40 = flag;
    hkRemoteObjectClientSideListener_sendObject(reinterpret_cast<CommandBuffer_141f449a0*>(&target->unk10), reinterpret_cast<CommandData_141f449a0*>(&command));
    hkStringPtr_dtor(&command.sub);
}
}   // namespace f4m_141f443a0

// @f4 0x141f44990
// hkbBehaviorClient::setLocalTimeOfClipGenerator   hkbbehaviorclient.cpp:251
namespace f4m_141f449a0 {
struct CommandBuffer_141f449a0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct CommandData_141f449a0
{
    void* vtable;              
    uint32_t unk08;            
    uint32_t unk0c;            
    void* generator;           
    float time;                
    uint16_t clipIndex;        
    uint16_t unk1e;            
};

extern void* DAT_142e66908;

void hkRemoteObjectClientSideListener_sendObject(CommandBuffer_141f449a0* buffer, CommandData_141f449a0* data);

void hkbBehaviorClient_setLocalTimeOfClipGenerator(CommandBuffer_141f449a0* buffer, void* generator, uint16_t clipIndex, float time)
{
    CommandData_141f449a0 data;
    data.vtable = &DAT_142e66908;
    data.unk08 = 0xffff0001;
    data.generator = generator;
    data.time = time;
    data.clipIndex = clipIndex;
    hkRemoteObjectClientSideListener_sendObject(buffer + 1, &data);
}
}   // namespace f4m_141f449a0

// @f4 0x141f449e0
// hkbBehaviorClient::setNodeProperty   hkbbehaviorclient.cpp:310
namespace f4m_141f449f0 {
// src: PC_PDB_2019 0x141f449f0 (hkbBehaviorClient::setNodeProperty, 2019 development symbols).
// src: executable data/rtti: 0x142e66958 (command vftable), 0x142ea27c0 ("m_"), 0x14382a4c8 (temp allocator).
extern "C" char DAT_142e66958[];
extern "C" const char DAT_142ea27c0[];
extern "C" void hkStringPtr_ctor(void* self);
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void hkStringPtr_op_assign(void* self, char const* text);
extern "C" void hkStringBuf_ctor(void* self, char const* text);
extern "C" unsigned int hkStringBuf_startsWith(void* self, char const* prefix);
extern "C" void hkStringBuf_chompStart(void* self, int count);
extern "C" void hkRemoteObjectClientSideListener_sendObject(void* self, void* object);

class hkbVariableValue {
public:
    int m_value;
};

struct StringBufStorage {
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    unsigned char m_inline[0x80];
};

struct TempAllocatorVTable {
    void* reserved[4];
    void (*bufFree)(void* self, void* block, int size);
};

struct TempAllocatorObject {
    TempAllocatorVTable* vtable;
};

extern "C" TempAllocatorObject hkContainerTempAllocator_s_alloc;

struct CommandStorage {
    void* m_vtable;
    unsigned int m_refCount;
    unsigned __int64 m_characterId;
    void* m_nodeName;
    void* m_propertyName;
    int m_propertyValue;
};

struct ListenerSlot {
    unsigned char m_unused;
};

class hkbBehaviorClient {
public:
    // src: PC_PDB_2019 0x141f449f0
    void setNodeProperty(unsigned __int64 characterId, char const* nodeName, char const* propertyName, hkbVariableValue propertyValue);

private:
    unsigned char m_padding[0x10];
    ListenerSlot m_listener;
};

void hkbBehaviorClient::setNodeProperty(unsigned __int64 characterId, char const* nodeName, char const* propertyName, hkbVariableValue propertyValue)
{
    CommandStorage cmd;
    cmd.m_vtable = DAT_142e66958;
    cmd.m_refCount = 0xffff0001u;

    StringBufStorage trimmedPropertyName;
    hkStringPtr_ctor(&cmd.m_nodeName);
    hkStringPtr_ctor(&cmd.m_propertyName);
    hkStringBuf_ctor(&trimmedPropertyName, propertyName);
    if (hkStringBuf_startsWith(&trimmedPropertyName, DAT_142ea27c0))
        hkStringBuf_chompStart(&trimmedPropertyName, 2);

    cmd.m_characterId = characterId;
    hkStringPtr_op_assign(&cmd.m_nodeName, nodeName);
    hkStringPtr_op_assign(&cmd.m_propertyName, trimmedPropertyName.m_data);
    int trimmedCapacity = trimmedPropertyName.m_capacityAndFlags;
    cmd.m_propertyValue = propertyValue.m_value;
    trimmedPropertyName.m_size = 0;
    if (trimmedCapacity >= 0)
        hkContainerTempAllocator_s_alloc.vtable->bufFree(&hkContainerTempAllocator_s_alloc, trimmedPropertyName.m_data, trimmedCapacity & 0x3fffffff);

    hkRemoteObjectClientSideListener_sendObject(&m_listener, &cmd);
    hkStringPtr_dtor(&cmd.m_propertyName);
    hkStringPtr_dtor(&cmd.m_nodeName);
}
}   // namespace f4m_141f449f0

// @f4 0x141f44b00
// hkbBehaviorClient::addListener   hkbbehaviorclient.cpp:347
namespace f4m_141f44b10 {
struct PtrArray_141f44b10 {
    void** data;        
    uint32_t size;      
    uint32_t capacity;  
};

struct PtrArrayOwner_141f44b10 {
    uint8_t unk00[0x30];
    PtrArray_141f44b10 array;  
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PtrArray_141f44b10* array, uint32_t allocatorTag);

void hkbBehaviorClient_addListener(PtrArrayOwner_141f44b10* owner, void* value)
{
    PtrArray_141f44b10* array = &owner->array;

    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace f4m_141f44b10

// @f4 0x141f44bd0
// hkbBehaviorClient::getCharacterStateByIndex   hkbbehaviorclient.cpp:367
namespace f4m_141f44be0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbClientCharacterState;

class hkbBehaviorClient
{
public:
    hkbClientCharacterState* hkbBehaviorClient_getCharacterStateByIndex(int index) const;

    uint8_t unknown000[0x20];
    hkbClientCharacterState** characterStates;
    int characterStateCount;
};

hkbClientCharacterState* hkbBehaviorClient::hkbBehaviorClient_getCharacterStateByIndex(int index) const
{
    if (characterStateCount > index)
        return characterStates[index];
    return nullptr;
}
}   // namespace f4m_141f44be0

// @f4 0x141f44bf0
// hkbBehaviorClient::getCharacterStateById   hkbbehaviorclient.cpp:379
namespace f4m_141f44c00 {
struct Object_141f44c00 {
    uint8_t unk00[0x70];
    void* key;             
};

struct Table_141f44c00 {
    uint8_t unk00[0x20];
    Object_141f44c00** entries;  
    int32_t count;              
};

Object_141f44c00* hkbBehaviorClient_getCharacterStateById(Table_141f44c00* table, void* key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        Object_141f44c00** entry = table->entries;
        do
        {
            if ((*entry)->key == key)
                return table->entries[index];
            ++i;
            ++index;
            ++entry;
        } while (i < count);
    }
    return 0;
}
}   // namespace f4m_141f44c00

// @f4 0x141f44c30
// hkbBehaviorClient::clearCharacters   hkbbehaviorclient.cpp:392
namespace f4m_141f44c40 {
struct HkRefObject {
    void* vtable;
    uint32_t refCount;
    uint32_t reserved;
};

struct HkCharacter {
    void* vtable;
    uint32_t refCount;
    uint32_t reserved;
    unsigned char pad[0x70 - 0x10];
    uint64_t characterId;
    uint64_t selectedId;
};

struct HkListener {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void characterRemoved(void* client, uint64_t id, uint64_t selected) = 0;
    virtual void slot3() = 0;
};

class hkbBehaviorClient {
public:
    void clearCharacters();
private:
    unsigned char base[0x20];
    HkCharacter** m_characters;
    int m_charCount;
    int m_charCapacity;
    HkListener** m_listeners;
    int m_listenerCount;
    int m_listenerCapacity;
    unsigned char tail[0x88 - 0x40];
};

// src: PC_PDB_2019 0x141f44c40
void hkbBehaviorClient::clearCharacters()
{
    const intptr_t numCharacters = m_charCount;
    intptr_t i;
    int j;
    HkCharacter* character;
    HkListener* listener;

    for (i = 0; i < numCharacters; ++i) {
        character = m_characters[i];
        int* const countPtr = &m_listenerCount;
        for (j = 0; j < *countPtr; ++j) {
            listener = m_listeners[j];
            listener->characterRemoved(this, character->characterId, character->selectedId & ~1ull);
        }
    }

    HkCharacter** const slots = m_characters;
    const int lastIndex = m_charCount - 1;
    intptr_t k = lastIndex;
    for (; k >= 0; --k) {
        HkCharacter** const slot = &slots[k];
        character = *slot;
        if (character != nullptr && *(uint16_t*)((char*)character + 0xA) != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = *(uint32_t*)&character->refCount;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&character->refCount,
                                                          (long)newValue, (long)oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                void** vtable = *(void***)character;
                ((void (*)(void*))vtable[3])(character);
            }
        }
        *slot = nullptr;
    }
    m_charCount = 0;
}
}   // namespace f4m_141f44c40

// @f4 0x141f44d50
// hkbBehaviorClient::showCharacter   hkbbehaviorclient.cpp:414
namespace f4m_141f44d60 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;

struct CharacterControlCommand141f44d60_141f44d60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
};

struct ControlCommandSource141f44d60_141f44d60 {
    char unk00[16];
    uint64_t unk10;
};

struct CommandDescriptor141f44d60_141f44d60 {
    void* vtable;
    int32_t type;
    void* target;
    bool enabled;
};

extern uint8_t DAT_142e66868;
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer_141f449a0*,CommandData_141f449a0*);

void hkbBehaviorClient_showCharacter(ControlCommandSource141f44d60_141f44d60* source, void* out)
{
    CommandDescriptor141f44d60_141f44d60 descriptor;
    descriptor.vtable = &DAT_142e66868;
    descriptor.type = -65535;
    descriptor.target = out;
    descriptor.enabled = true;
    hkRemoteObjectClientSideListener_sendObject((CommandBuffer_141f449a0*)&source->unk10, (CommandData_141f449a0*)&descriptor);
}
}   // namespace f4m_141f44d60

// @f4 0x141f44d90
// hkbBehaviorClient::hideCharacter   hkbbehaviorclient.cpp:425
namespace f4m_141f44da0 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;

struct CommandObject_141f44da0 {
    char pad00[0x10];
    void* unk10;
};

extern uint8_t DAT_142e66868;
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer_141f449a0*,CommandData_141f449a0*);

void hkbBehaviorClient_hideCharacter(CommandObject_141f44da0* obj, void* arg)
{
    struct Local_141f44da0 {
        void* vtable;
        uint32_t field08;
        uint32_t field0c;
        void* arg;
        uint8_t field18;
    } local;

    local.vtable = &DAT_142e66868;
    local.field08 = 0xffff0001;
    local.arg = arg;
    local.field18 = 0;

    void* target = (char*)obj + 0x10;
    hkRemoteObjectClientSideListener_sendObject((CommandBuffer_141f449a0*)target, (CommandData_141f449a0*)&local);
}
}   // namespace f4m_141f44da0

// @f4 0x141f44dd0
// hkbBehaviorClient::selectCharacter   hkbbehaviorclient.cpp:436
namespace f4m_141f44de0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkReferencedObject
{
public:
    virtual void unknown000();
};

class hkbSetSelectedCharacterCommand : public hkReferencedObject
{
public:
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    uint64_t characterId;
};

class hkRemoteObjectClientSideListener
{
public:
    uint8_t unknown000[0x10];
    void sendObject(hkReferencedObject* object);
};

class hkbBehaviorClient
{
public:
    uint8_t unknown000[0x10];
    hkRemoteObjectClientSideListener listener;
};

void hkbBehaviorClient_selectCharacter(hkbBehaviorClient* object, uint64_t characterId)
{
    hkbSetSelectedCharacterCommand command;
    command.unknown008 = 0xffff0001;
    command.characterId = characterId;
    object->listener.sendObject(&command);
}
}   // namespace f4m_141f44de0

// @f4 0x141f44e10
// hkbBehaviorClient::rebuildScriptsAll   hkbbehaviorclient.cpp:329
namespace f4m_141f44e20 {
extern uint64_t hkbBehaviorClient_getCharacterStateByIndex(uint64_t, uint32_t);
extern void hkbBehaviorClient_rebuildScripts(uint64_t, uint64_t);

void hkbBehaviorClient_rebuildScriptsAll(int64_t argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x28)) {
    do {
      value1 = hkbBehaviorClient_getCharacterStateByIndex((uint64_t)(argument1), (uint32_t)(value2));
      hkbBehaviorClient_rebuildScripts((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x70)));
      value2 = value2 + 1;
    } while (value2 < *(int *)(argument1 + 0x28));
  }
  return;
}
}   // namespace f4m_141f44e20

// @f4 0x141f44e60
// hkbBehaviorClient::rebuildScripts   hkbbehaviorclient.cpp:338
namespace f4m_141f44e70 {
// src: PC_PDB_2019 0x141f44e70 hkbBehaviorClient::rebuildScripts
class hkReferencedObject {
public:
  virtual void vf0();
  unsigned int m_memSizeAndRefCount;
  hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject* obj);
};
class hkbRebuildScriptsCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_characterId;
  hkbRebuildScriptsCommand(unsigned long long id) : m_characterId(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void rebuildScripts(unsigned long long characterId);
};
void hkbBehaviorClient::rebuildScripts(unsigned long long characterId)
{
  hkbRebuildScriptsCommand cmd(characterId);
  m_listener.sendObject(&cmd);
}
}   // namespace f4m_141f44e70

// @f4 0x141f44ea0
// hkbBehaviorClient::computeAabb   hkbbehaviorclient.cpp:445
namespace f4m_141f44eb0 {
// Havok types used by this function. The shared headers do not define them yet.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter slot

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(mask));
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

// Largest positive float in every lane.
extern "C" const hkVector4f DAT_143828660;

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    __m128 m_rotation;
    hkVector4f m_scale;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty()
    {
        m_min = DAT_143828660;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point)
    {
        m_min.setMin(m_min, point);
        m_max.setMax(m_max, point);
    }
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Slab allocator behind the thread local memory router; the two slow paths are
// out of line in the shipped build.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        char* next = (char*)m_cur + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            void* oldCur = m_cur;
            m_cur = next;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == (char*)m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytesIn);

private:
    void* m_vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    void* m_slabAllocator;
    void* m_largeAllocator;
    void* m_internalAllocator;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter* getInstancePtr() { return (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template <typename T>
T* hkAllocateStack(int numObjects)
{
    hkMemoryRouter* memoryRouter = hkMemoryRouter::getInstancePtr();
    return (T*)memoryRouter->stack().fastBlockAlloc(((numObjects * (int)sizeof(T)) + 127) & ~127);
}

template <typename T>
void hkDeallocateStack(T* p, int numObjects)
{
    hkMemoryRouter::getInstancePtr()->stack().fastBlockFree(p, ((numObjects * (int)sizeof(T)) + 127) & ~127);
}

class hkaSkeletonUtils
{
public:
    static void transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf& worldFromModel,
                                              const hkQsTransformf* __restrict poseModelSpace,
                                              hkQsTransformf* __restrict poseWorldSpace);
};

class hkbClientCharacterState
{
public:
    // State this call does not look at, up to the transform block.
    char m_unusedState[0xd0];

    hkQsTransformf m_worldFromModel;
    hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbBehaviorClient
{
public:
    void computeAabb(unsigned __int64 id, hkAabb& aabb);
    hkbClientCharacterState* getCharacterStateById(unsigned __int64 id) const;
};

// Bounds of the character's pose in world space.
// src: PC_PDB_2019 0x141f44eb0
void hkbBehaviorClient::computeAabb(unsigned __int64 id, hkAabb& aabb)
{
    hkbClientCharacterState* characterState = getCharacterStateById(id);

    aabb.setEmpty();
    if (characterState != nullptr)
    {
        aabb.includePoint(characterState->m_worldFromModel.m_translation);

        const int numTransforms = characterState->m_poseModelSpace.m_size;
        hkQsTransformf* poseWorldSpace = hkAllocateStack<hkQsTransformf>(numTransforms);

        hkaSkeletonUtils::transformModelPoseToWorldPose(characterState->m_poseModelSpace.m_size,
                                                        characterState->m_worldFromModel,
                                                        characterState->m_poseModelSpace.m_data,
                                                        poseWorldSpace);

        for (int i = 0; i < characterState->m_poseModelSpace.m_size; ++i)
            aabb.includePoint(poseWorldSpace[i].m_translation);

        hkDeallocateStack(poseWorldSpace, numTransforms);
    }
}
}   // namespace f4m_141f44eb0

// @f4 0x141f45020
// hkbBehaviorClient::computeWorldSpaceTransform   hkbbehaviorclient.cpp:465
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f45030 {
#define g_vectorfConstants g_vectorfConstants_f

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out);
};

// src: PC_PDB_2019 0x141f45030
void hkbBehaviorClient::computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out) {
  hkbClientCharacterState *state = getCharacterStateById(characterId);
  out.setIdentity();
  if (state && boneIndex < state->m_poseModelSpace.getSize())
    out.setMul(state->m_worldFromModel, state->m_poseModelSpace[boneIndex]);
}
}   // namespace f4m_141f45030
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f451b0
// hkbBehaviorClient::getNodeInternalState   hkbbehaviorclient.cpp:482
namespace f4m_141f451c0 {
struct LookupResult_141f451c0
{
    uint64_t unk00; 
    uint64_t unk08; 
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
    void* target; 
};

LookupResult_141f451c0* hkbBehaviorClient_getCharacterStateById(void* context, void* parameter, uint16_t value, void* extra);

int hkMapBase_getWithDefault(void* target, uint32_t value, int flags);

int hkbBehaviorClient_getNodeInternalState(void* context, void* parameter, uint16_t value, void* extra)
{
    LookupResult_141f451c0* result = hkbBehaviorClient_getCharacterStateById(context, parameter, value, extra);
    if (result) {
        void* target = result->target;
        uint32_t arg = value;
        return hkMapBase_getWithDefault(target, arg, 0);
    }
    return 0;
}
}   // namespace f4m_141f451c0

// @f4 0x141f45230
// hkbBehaviorClient::aiControlCancelPath   hkbbehaviorclient.cpp:504
namespace f4m_141f45240 {
// src: PC_PDB_2019 0x141f45240 hkbBehaviorClient::aiControlCancelPath
class hkReferencedObject {
public:
  virtual void vf0();
  unsigned int m_memSizeAndRefCount;
  hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject* obj);
};
class hkbAiControlCancelPathCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_id;
  hkbAiControlCancelPathCommand(unsigned long long id) : m_id(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void aiControlCancelPath(unsigned long long id);
};
void hkbBehaviorClient::aiControlCancelPath(unsigned long long id)
{
  hkbAiControlCancelPathCommand cmd(id);
  m_listener.sendObject(&cmd);
}
}   // namespace f4m_141f45240

// @f4 0x141f45270
// hkbBehaviorClient::receiveObjectCallback   hkbbehaviorclient.cpp:513
namespace f4m_141f45280 {
extern uint8_t hkbBehaviorEventsInfoClass[];
extern uint8_t hkbBehaviorGraphInternalStateInfoClass[];
extern uint8_t hkbBehaviorInfoClass[];
extern uint8_t hkbCharacterAddedInfoClass[];
extern uint8_t hkbCharacterInfoClass[];
extern uint8_t hkbCharacterSelectedInfoClass[];
extern uint8_t hkbCharacterSkinInfoClass[];
extern uint8_t hkbCharacterSteppedInfoClass[];
extern uint8_t hkbEventRaisedInfoClass[];
extern uint8_t hkbLinkedSymbolInfoClass[];
extern uint8_t hkbSimulationStateInfoClass[];
extern uint64_t hkClass_equals(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterAddedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSteppedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSkinInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleEventRaisedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorGraphInternalStateInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleSimulationStateInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleLinkedSymbolInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorEventsInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSelectedInfo(uint64_t, uint64_t);

void hkbBehaviorClient_receiveObjectCallback(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;

  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterAddedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterAddedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSteppedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSteppedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSkinInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSkinInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbEventRaisedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleEventRaisedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbSimulationStateInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleSimulationStateInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbLinkedSymbolInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleLinkedSymbolInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorGraphInternalStateInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorGraphInternalStateInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorEventsInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorEventsInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSelectedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSelectedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141f45280

// @f4 0x141f45c00
// hkbBehaviorClient::handleCharacterSteppedInfo   hkbbehaviorclient.cpp:697
namespace f4m_141f45c10 {
class hkbCharacterSteppedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  float m_deltaTime;
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64, const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern void hkString_memCpy(void *dst, const void *src, int n) throw();

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info);
};

// src: PC_PDB_2019 0x141f45c10
void hkbBehaviorClient::handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_elapsedSimulationTime += info.m_deltaTime;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    hkString_memCpy(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(), info.m_poseModelSpace.getSize() * 48);
    state->m_rigidAttachmentTransforms.setSize(info.m_rigidAttachmentTransforms.getSize());
    hkString_memCpy(state->m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.getSize() * 48);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->OnCharacterStepped(this, info.m_characterId, info.m_deltaTime);
  }
}
}   // namespace f4m_141f45c10

// @f4 0x141f46080
// hkbBehaviorClient::handleCharacterSkinInfo   hkbbehaviorclient.cpp:763
namespace f4m_141f46090 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);
extern uint64_t hkbBehaviorClient_getCharacterStateById(uint64_t, uint64_t);

void hkbBehaviorClient_handleCharacterSkinInfo(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int value2;
  uint64_t *value3;
  int64_t *value4;
  int64_t value5;
  uint64_t value6;
  int64_t value7;
  int64_t value8;
  uint64_t *value9;
  int value10;
  int reqBytes;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value5 = hkbBehaviorClient_getCharacterStateById((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
  if (value5 != 0) {
    value10 = 0;
    *(uint32_t *)(value5 + 0x18) = 0;
    *(uint32_t *)(value5 + 0x28) = 0;
    value1 = *(uint32_t *)(value5 + 0x1c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x20)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufFree(*(void **)(value5 + 0x10), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x20) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x10) = value6;
      *(int *)(value5 + 0x1c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x20);
    value7 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x10);
    *(int *)(value5 + 0x18) = value2;
    value8 = *(int64_t *)(argument2 + 0x18);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value8 - (int64_t)value3) + (int64_t)value9);
        value7 = value7 + -1;
        value9 = value9 + 1;
      } while (value7 != 0);
    }
    value1 = *(uint32_t *)(value5 + 0x2c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x30)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufFree(*(void **)(value5 + 0x20), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x30) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x20) = value6;
      *(int *)(value5 + 0x2c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x30);
    value8 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x20);
    *(int *)(value5 + 0x28) = value2;
    value5 = *(int64_t *)(argument2 + 0x28);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value5 - (int64_t)value3) + (int64_t)value9);
        value8 = value8 + -1;
        value9 = value9 + 1;
      } while (value8 != 0);
    }
    if (0 < *(int *)(argument1 + 0x38)) {
      value5 = 0;
      do {
        value4 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x30));
        ((Callback3V)(*(uint64_t *)(*value4 + 0x38)))((uint64_t)(value4), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
        value10 = value10 + 1;
        value5 = value5 + 8;
      } while (value10 < *(int *)(argument1 + 0x38));
    }
  }
  else {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    hkOstream_op_shift_left((uint64_t)(buffer228), (uint64_t)("Character does not exist in client."));
    hkError_messageWarning((uint64_t)(0x4fda0119), (uint64_t)(buffer208), (uint64_t)("VisualDebugger\\Client\\hkbBehaviorClient.cpp"), (uint64_t)(0x30d));
    hkErrStream_dtor((uint64_t)(buffer228));
  }
  return;
}
}   // namespace f4m_141f46090

// @f4 0x141f46f30
// hkbBehaviorClient::handleSimulationStateInfo   hkbbehaviorclient.cpp:1044
namespace f4m_141f46f40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void hkbBehaviorClient_handleSimulationStateInfo(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  int value3;

  value3 = 0;
  *(uint8_t *)(argument1 + 0x78) = *(uint8_t *)(argument2 + 0x10);
  if (0 < *(int *)(argument1 + 0x38)) {
    value2 = 0;
    do {
      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x30));
      ((Callback3V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(*(uint8_t *)(argument2 + 0x10)));
      value3 = value3 + 1;
      value2 = value2 + 8;
    } while (value3 < *(int *)(argument1 + 0x38));
  }
  return;
}
}   // namespace f4m_141f46f40

// @f4 0x141f46fa0
// hkbBehaviorClient::handleLinkedSymbolInfo   hkbbehaviorclient.cpp:1054
namespace f4m_141f46fb0 {
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    void clear();
    void insert(unsigned __int64 key, unsigned __int64 val);
    char m_storage[24];
};


class hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_variableNames;
};

class hkbBehaviorClient {
public:
    void handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info) throw();
private:
    char m_pad[0x40];
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_variableNameToIdMap;
};

// src: PC_PDB_2019 0x141f46fb0
void hkbBehaviorClient::handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info)
{
    (m_eventNameToIdMap.clear)();
    (m_variableNameToIdMap.clear)();
    m_linkedSymbolInfo = &info;
    int eventIndex = 0;
    const int long numEvents = (&m_linkedSymbolInfo->m_eventNames)[0].getSize();
    for (long long i = 0; i < numEvents; ++i, ++eventIndex)
    {
        m_eventNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_eventNames.begin()[i].cString()), eventIndex);
    }
    int variableIndex = 0;
    const long long numVariables = m_linkedSymbolInfo->m_variableNames.getSize();
    for (long long i = 0; i < numVariables; ++i, ++variableIndex)
    {
        m_variableNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_variableNames.begin()[i].cString()), variableIndex);
    }
}
}   // namespace f4m_141f46fb0

// @f4 0x141f47280
// hkbBehaviorClient::handleCharacterSelectedInfo   hkbbehaviorclient.cpp:1100
namespace f4m_141f47290 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbBehaviorClient_handleCharacterSelectedInfo(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  int value3;

  value3 = 0;
  *(uint64_t *)(argument1 + 0x80) = *(uint64_t *)(argument2 + 0x10);
  if (0 < *(int *)(argument1 + 0x38)) {
    value2 = 0;
    do {
      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x30));
      ((Callback4V)(*(uint64_t *)(*value1 + 0x50)))((uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)), (uint64_t)(*(uint32_t *)(argument2 + 0x18)));
      value3 = value3 + 1;
      value2 = value2 + 8;
    } while (value3 < *(int *)(argument1 + 0x38));
  }
  return;
}
}   // namespace f4m_141f47290

// @f4 0x141f478e0
// hkbSetNodePropertyCommand::hkbSetNodePropertyCommand   hkbvdbcommands.h:195
namespace f4m_141f478f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142e66958[];
void hkStringPtr_ctor(void*);

void* hkbSetNodePropertyCommand_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e66958;
    hkStringPtr_ctor(&apArg1->m18);
    hkStringPtr_ctor(&apArg1->m20);
    return apArg1;
}
}   // namespace f4m_141f478f0

// @f4 0x141f47940
// hkbSetWordVariableCommand::hkbSetWordVariableCommand   hkbvdbcommands.h:139
namespace f4m_141f47950 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142e668e0[];
void hkStringPtr_ctor(void*);

void* hkbSetWordVariableCommand_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e668e0;
    hkStringPtr_ctor(&apArg1->m18);
    return apArg1;
}
}   // namespace f4m_141f47950

// @f4 0x141f47d70
// hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141f47d80 {
typedef volatile long* hkAtomicLongPtr;

// A reference-counted object.  A zero memSizeAndFlags disables counting for
// objects that are not heap allocated.
class hkReferencedObject
{
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void onLastReference() = 0;

    __forceinline void addReference()
    {
        if (m_memSizeAndFlags == 0)
        {
            return;
        }
        long oldValue;
        long newValue;
        do
        {
            oldValue = *reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount);
            newValue = static_cast<long>((static_cast<unsigned long>(oldValue) & 0xffff0000ul) |
                                         ((static_cast<unsigned long>(oldValue) + 1ul) & 0xfffful));
        } while (_InterlockedCompareExchange(reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount),
                                             newValue, oldValue) != oldValue);
    }

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags == 0)
        {
            return;
        }
        long oldValue;
        long newValue;
        do
        {
            oldValue = *reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount);
            newValue = static_cast<long>((static_cast<unsigned long>(oldValue) & 0xffff0000ul) |
                                         ((static_cast<unsigned long>(oldValue) - 1ul) & 0xfffful));
        } while (_InterlockedCompareExchange(reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount),
                                             newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            onLastReference();
        }
    }

    volatile unsigned short m_referenceCount;   // +8, low half of the atomic word
    unsigned short m_memSizeAndFlags;           // +0xa, high half
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

struct hkTypeIsClass
{
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    __forceinline hkResult() {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
};

struct hkArrayUtil
{
    template <class T>
    __forceinline static void destruct(T* t, int n, hkTypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template <class T>
    __forceinline static void constructWithArray(T* t, int n, const T* src, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(src[i]);
        }
    }

    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int reqElem, int sizeElem);
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get(const void*);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArrayBase
{
public:
    __forceinline int getSize() const { return m_size; }
    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult();
    }

    __forceinline static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsClass)
    {
        int oldSize = m_size;
        int newSize = a.getSize();
        int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(alloc, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTypeIsClass());
        copy(m_data, a.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize,
                                        a.m_data + copiedSize, hkTypeIsClass());
        m_size = newSize;
        return *this;
    }

    T* m_data;                    // +0
    int m_size;                   // +8
    int m_capacityAndFlags;       // +0xc
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray& operator=(const hkArray& a)
    {
        hkArrayBase<T>::copyFromArray(Allocator::get(this), a, hkTypeIsClass());
        return *this;
    }
};

// src: PC_PDB_2019 0x141f47d80
template hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>& a);
}   // namespace f4m_141f47d80

// @f4 0x141f48450
// hkPointerMap<unsigned short,hkReferencedObject *,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141f48460 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor(uint64_t);
extern void hkMapBase_clearAndDeallocate(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_destructor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141f48460

// @f4 0x141f48520
// hkRemoteObjectClientSideListener::`scalar deleting destructor'
namespace f4m_141f48530 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142ea2748[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkRemoteObjectClientSideListener_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea2748);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141f48530

// @f4 0x141f48560
// hkbBehaviorClient::`scalar deleting destructor'
namespace f4m_141f48570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorClient_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f48570(hkObj* self, uint32_t flags) {
    hkbBehaviorClient_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f48570

// @f4 0x141f485c0
// hkbClientCharacterState::`scalar deleting destructor'
namespace f4m_141f485d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbClientCharacterState_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f485d0(hkObj* self, uint32_t flags) {
    hkbClientCharacterState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f485d0

// @f4 0x141f48ca0
// hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo> >::copyFromArray   hkarray.inl:137
namespace f4m_141f48cb0 {
struct hkResult_141f48cb0 {
    int32_t m_enum;
};

struct hkReferencedObject_141f48cb0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f48cb0 {
    const hkReferencedObject_141f48cb0* m_pntr;

    __forceinline hkRefPtr_141f48cb0(const hkRefPtr_141f48cb0& rp) {
        const hkReferencedObject_141f48cb0* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr_141f48cb0() {
        const hkReferencedObject_141f48cb0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr_141f48cb0& rp) {
        const hkReferencedObject_141f48cb0* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject_141f48cb0* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator_141f48cb0 {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult_141f48cb0* outRes, hkMemoryAllocator_141f48cb0& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase_141f48cb0 {
    hkRefPtr_141f48cb0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase_141f48cb0& copyFromArray(hkMemoryAllocator_141f48cb0& alloc, const hkArrayBase_141f48cb0& other);
};

// src: PC_PDB_2019 0x141f48cb0
hkArrayBase_141f48cb0& hkArrayBase_141f48cb0::copyFromArray(hkMemoryAllocator_141f48cb0& alloc, const hkArrayBase_141f48cb0& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult_141f48cb0 res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr_141f48cb0));
    }
    hkRefPtr_141f48cb0* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr_141f48cb0();
    }
    const hkRefPtr_141f48cb0* srcAssign = other.m_data;
    hkRefPtr_141f48cb0* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr_141f48cb0* src = other.m_data + minSize;
    hkRefPtr_141f48cb0* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr_141f48cb0(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f48cb0
