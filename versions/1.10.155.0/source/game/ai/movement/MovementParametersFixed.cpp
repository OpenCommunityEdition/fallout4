#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1409c3ba0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409c3bb0 {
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
}   // namespace f4m_1409c3bb0

// @f4 0x1409c3bf0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409c3c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c3c00

// @f4 0x1409c3c40
// MovementParametersFixed::MovementParametersFixed   movementparametersfixed.cpp:29
namespace f4m_1409c3c50 {
// src: PC_PDB_2019 0x1409c3c50 (class layout from the same build)
extern char DAT_142d10ad8[];   // MovementParametersFixed's vtable

class MovementParametersFixed
{
public:
    MovementParametersFixed();

    void* vtable;                    // 00 (IMovementParameters)
    uint32_t unk08;                  // 08 (IMovementParameters)
    uint32_t pad0C;                  // 0C
    NiPoint3 MaxRotationSpeedMult;   // 10
    float fMaxSpeed;                 // 1C
    float fAcceleration;             // 20
    float fDeceleration;             // 24
    float fAngleAcceleration;        // 28
    uint32_t hActor;                 // 2C
};

MovementParametersFixed::MovementParametersFixed()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_142d10ad8;
    MaxRotationSpeedMult.x = -1.0f;
    MaxRotationSpeedMult.y = -1.0f;
    MaxRotationSpeedMult.z = -1.0f;
    fMaxSpeed = -1.0f;
    fAcceleration = -1.0f;
    fDeceleration = -1.0f;
    fAngleAcceleration = -1.0f;
    hActor = 0;
}
}   // namespace f4m_1409c3c50

// @f4 0x1409c3c90
// MovementParametersFixed::~MovementParametersFixed   movementparametersfixed.cpp:34
namespace f4m_1409c3ca0 {
// The destructor of IMovementParameters: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMovementParameters {
public:
    virtual ~IMovementParameters();
};

IMovementParameters::~IMovementParameters()
{
}
}   // namespace f4m_1409c3ca0

// @f4 0x1409c3cb0
// MovementParametersFixed::MovementParametersFixed   movementparametersfixed.cpp:51
namespace f4m_1409c3cc0 {
struct Position
{
    float x;
    float y;
    float z;
};

struct MovementLimits
{
    float speed;
    float acceleration;
    float turnSpeed;
    float tolerance;
};

struct MovementParameters
{
    const void* const* vtable;
    uint32_t references;
};

struct MovementParametersFixed : MovementParameters
{
    Position destination;
    MovementLimits limits;
    uint32_t movementFlags;
};

extern const void* const DAT_142d10ad8[];

MovementParametersFixed* MovementParametersFixed_ctor(MovementParametersFixed* parameters,
                                      const uint32_t& flags, float speed, float acceleration,
                                      float turnSpeed, const Position& destination, float tolerance)
{
    parameters->references = 0;
    parameters->vtable = DAT_142d10ad8;
    parameters->destination = destination;
    parameters->limits.speed = speed;
    parameters->limits.acceleration = acceleration;
    parameters->limits.turnSpeed = turnSpeed;
    parameters->limits.tolerance = tolerance;
    parameters->movementFlags = flags;
    return parameters;
}
}   // namespace f4m_1409c3cc0

// @f4 0x1409c3d10
// MovementParametersFixed::GetMaxSpeed   movementparametersfixed.cpp:64
namespace f4m_1409c3d20 {
// Looks the form up by its id and stores it in the out pointer.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* key, void** object);

// Measures the target sub-object at the given parameter.  src: reasoned name
extern "C" float IMovementState_NormalizeSpeed(void* target, float parameter);

// The value reported when the form is missing.  src: reasoned name
extern "C" const float DAT_142c48d60;

// The reference header every form carries at +0x20: the deleting virtual and the
// reference count.  src: reasoned name (shared release code)
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    FormHandleHeader header;  // +0x20
    char pad30[0x128 - 0x30];
    char target;              // +0x128
};

// The holder: the lookup key and the parameter handed to the measurement.
struct Holder {
    char pad1c[0x1c];
    float parameter;  // +0x1c
    char pad20[0x2c - 0x20];
    uint32_t key;     // +0x2c
};

// Measures the found form and drops the temporary reference.
float MovementParametersFixed_GetMaxSpeed(Holder* self)
{
    FormRef* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->key, (void**)&resolved);

    FormRef* form = resolved;

    if (form != 0) {
        float value = IMovementState_NormalizeSpeed(&form->target, self->parameter);
        form->header.Release();
        return value;
    }

    return DAT_142c48d60;
}
}   // namespace f4m_1409c3d20

// @f4 0x1409c3da0
// MovementParametersFixed::GetAcceleration   movementparametersfixed.cpp:75
namespace f4m_1409c3db0 {
extern float DAT_142c49180;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float MovementParametersFixed_GetAcceleration()
{
    return DAT_142c49180;
}
}   // namespace f4m_1409c3db0

// @f4 0x1409c3db0
// MovementParametersFixed::GetDeceleration   movementparametersfixed.cpp:80
namespace f4m_1409c3dc0 {
extern float DAT_142c49180;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float MovementParametersFixed_GetDeceleration()
{
    return DAT_142c49180;
}
}   // namespace f4m_1409c3dc0

// @f4 0x1409c3dc0
// MovementParametersFixed::GetRotationSpeedMult   movementparametersfixed.cpp:85
namespace f4m_1409c3dd0 {
// src: REASONED copies the observed fields in order.
void CopyDword10To0And14To4And18To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[4];
    dest[1] = src[5];
    dest[2] = src[6];
}
}   // namespace f4m_1409c3dd0

// @f4 0x1409c3de0
// MovementParametersFixed::GetAngleAcceleration   movementparametersfixed.cpp:90
namespace f4m_1409c3df0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" float IMovementState_NormalizeAngleAcceleration(void* self, float a);
extern "C" float DAT_142c48d60;

struct Cls_1409c3df0 {
    uint8_t unk00[0x28];
    float unk28;
    uint8_t unk2c[0x4];
};

struct RefCounted_1409c3df0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" float MovementParametersFixed_GetAngleAcceleration(Cls_1409c3df0* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->unk2c, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        float r = IMovementState_NormalizeAngleAcceleration(reinterpret_cast<uint8_t*>(ptr) + 0x128, self->unk28);
        RefCounted_1409c3df0* rc = reinterpret_cast<RefCounted_1409c3df0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1409c3df0

// @f4 0x1409c3e80
// MovementParametersFixed::GetType   movementparametersfixed.cpp:109
namespace f4m_1409c3e90 {
extern int DAT_145a5e400;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementParametersFixed_GetType()
{
    if (DAT_145a5e400 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    return DAT_145a5e400;
}
}   // namespace f4m_1409c3e90

// @f4 0x1409c3ec0
// MovementParametersFixed::Write   movementparametersfixed.cpp:115
namespace f4m_1409c3ed0 {
// The fixed movement parameters written out to a stream.  src: RTTI
struct MovementParametersFixed {
    char pad00[0x10];
    float f10;   // +0x10
    float f14;   // +0x14
    float f18;   // +0x18
    float f1c;   // +0x1c
    float f20;   // +0x20
    float f24;   // +0x24
    float f28;   // +0x28
};

// The stream the parameters are written to.  src: reasoned name
class MovementWriter {
public:
    virtual void Unused();
    virtual void Write(float value);
};

// Writes the movement parameters in their on-disk order.  src: reasoned name
void MovementParametersFixed_Write(MovementParametersFixed* self, MovementWriter* writer)
{
    writer->Write(self->f1c);
    writer->Write(self->f20);
    writer->Write(self->f24);
    writer->Write(self->f10);
    writer->Write(self->f14);
    writer->Write(self->f18);
    writer->Write(self->f28);
}
}   // namespace f4m_1409c3ed0

// @f4 0x1409c4060
// <lambda_28812ad4729b26d452fe94a0df57bb92>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409c4070 {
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
bool lambda_28812ad4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c4070

// @f4 0x1409c40e0
// <lambda_ff5bd5f3d447641006d378e260203013>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409c40f0 {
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
bool lambda_ff5bd5f3_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c40f0

// @f4 0x1409c4170
// <lambda_b2c377694b3a02fb1db5efa3c72c3773>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409c4180 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b2c37769_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409c4180

// @f4 0x1409c4190
// <lambda_b2c377694b3a02fb1db5efa3c72c3773>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409c41a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_b2c37769(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409c41a0

// @f4 0x1409c41e0
// <lambda_6ddd36ca39b6918e046da80a08ac009c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409c41f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409c41f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409c41f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409c41f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1409c41f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_6ddd36ca_op_call(void* context, Entry1409c41f0** item)
{
    EntryManager1409c41f0* manager = DAT_1438ccfd0;
    Entry1409c41f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409c41f0

// @f4 0x1409c4230
// <lambda_6ddd36ca39b6918e046da80a08ac009c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409c4240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6ddd36ca(ManagedObject* const& object)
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
}   // namespace f4m_1409c4240

// @f4 0x1409c4290
// MovementParametersFixed::`scalar deleting destructor'
namespace f4m_1409c42a0 {
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
    IMovementParameters* MovementParametersFixed_scalar_deleting_destructor(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

IMovementParameters* IMovementParameters::MovementParametersFixed_scalar_deleting_destructor(uint32_t deleteFlags)
{
    IMovementParameters::~IMovementParameters();
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1409c42a0

// @f4 0x1409c42e0
// MovementParametersFixed::GetClassType   movementparametersfixed.h:109
namespace f4m_1409c42f0 {
extern int DAT_145a5e400;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementParametersFixed_GetClassType()
{
    if (DAT_145a5e400 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    return DAT_145a5e400;
}
}   // namespace f4m_1409c42f0

// @f4 0x142a73bd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a73be0 {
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
}   // namespace f4m_142a73be0

// @f4 0x142a73c00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a73c10 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a73c10

// @f4 0x142a73c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a73c20 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a73c20

// @f4 0x142a73c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a73c30 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a73c30

// @f4 0x142a73c30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a73c40 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a73c40

// @f4 0x142a73c40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a73c50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a73c50

// @f4 0x142a73c60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a73c70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a73c70

// @f4 0x142a73c80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a73c90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a73c90

// @f4 0x142a73c90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a73ca0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a73ca0

// @f4 0x142a73cb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a73cc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a73cc0

// @f4 0x142a73cd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a73ce0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a73ce0

// @f4 0x142a73cf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a73d00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a73d00

// @f4 0x142a73d10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a73d20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5e3f4;
extern float DAT_145a5e3f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5e3f4 = fBS2HkScaleSC_f;
	DAT_145a5e3f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a73d20

// @f4 0x142a73d40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a73d50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5e3e4;
extern float DAT_145a5e3e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5e3e4 = fHk2BSScaleSC;
	DAT_145a5e3e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a73d50

// @f4 0x142bc61b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc61c0 {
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
void DestroyNiPtrArray_142bc61c0() {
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
}   // namespace f4m_142bc61c0

// @f4 0x142bc6210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc6220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc6220

// @f4 0x142bc6220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc6230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc6230

// @f4 0x142bc6230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc6240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc6240
