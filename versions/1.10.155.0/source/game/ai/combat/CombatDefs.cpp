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

// @f4 0x1408aa9a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408aa9b0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408aa9b0

// @f4 0x1408aa9f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408aaa00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408aaa00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408aaa00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408aaa00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1408aaa00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1408aaa00** item)
{
    EntryManager1408aaa00* manager = DAT_1458cd0a0;
    Entry1408aaa00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408aaa00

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

// @f4 0x1408aaad0
// CombatRange::LoadGame   combatdefs.cpp:60
namespace f4m_1408aaae0 {
// src: reasoned name. Two 32-bit values written out together.
struct TwoWords {
    uint32_t first;   // 00
    uint32_t second;  // 04
};

void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t count);  // writes the data

// src: reasoned name (one instance of a save template). Writes both 4-byte values to the stream.
void CombatRange_LoadGame(TwoWords* values, void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &values->first, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &values->second, 4, 4);
}
}   // namespace f4m_1408aaae0

// @f4 0x1408aacb0
// <lambda_acce4c98c03bf798d07e3d421ed25fd6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408aacc0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_acce4c98_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408aacc0

// @f4 0x1408aad30
// <lambda_14119b384cc9419f13e8658873b51e0a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408aad40 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_14119b38_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408aad40

// @f4 0x1408aadc0
// <lambda_28eb6bba1a2b924809b16fe98ed7234b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408aadd0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_28eb6bba_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408aadd0

// @f4 0x1408aade0
// <lambda_28eb6bba1a2b924809b16fe98ed7234b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408aadf0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_28eb6bba(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408aadf0

// @f4 0x1408aae30
// <lambda_1b5d0ce59048c32c4103c1735ab7fa04>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408aae40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1b5d0ce5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408aae40

// @f4 0x1408aae80
// <lambda_1b5d0ce59048c32c4103c1735ab7fa04>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408aae90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1b5d0ce5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408aae90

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

// @f4 0x1408ab030
// CombatFlagsT<short>::QFlags   combatdefs.h:43
namespace f4m_1408ab040 {
// src: reasoned name. An object with a uint16_t field at +0x0.
struct FieldHolder_u16_0 {
    uint16_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint16_t CombatFlagsT_QFlags(const FieldHolder_u16_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408ab040

// @f4 0x1408ab040
// CombatFlagsT<int>::QFlags   combatdefs.h:43
namespace f4m_1408ab050 {
// src: reasoned name. An object with a uint32_t field at +0x0.
struct FieldHolder_u32_0 {
    uint32_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatFlagsT_QFlags_2(const FieldHolder_u32_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408ab050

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

// @f4 0x142a721c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a721d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a721d0

// @f4 0x142a721d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a721e0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a721e0

// @f4 0x142a721e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a721f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a721f0

// @f4 0x142a721f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a72200 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a72200

// @f4 0x142a72210
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a72220 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a72220

// @f4 0x142a72230
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a72240 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a72240

// @f4 0x142a72240
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a72250 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a72250

// @f4 0x142a72260
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a72270 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a72270

// @f4 0x142a72280
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a72290 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a72290

// @f4 0x142a722a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a722b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a722b0

// @f4 0x142a722c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a722d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5cdb4;
extern float DAT_145a5cdb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5cdb4 = fBS2HkScaleSC_f;
	DAT_145a5cdb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a722d0

// @f4 0x142a722f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a72300 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5cda4;
extern float DAT_145a5cda8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5cda4 = fHk2BSScaleSC;
	DAT_145a5cda8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a72300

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

// @f4 0x142bc5990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc59a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc59a0

// @f4 0x142bc59a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc59b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc59b0

// @f4 0x142bc59b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc59c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc59c0
