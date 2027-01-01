#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1409fd010
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fd020 {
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
}   // namespace f4m_1409fd020

// @f4 0x1409fd060
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fd070 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409fd070 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409fd070 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409fd070* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409fd070* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409fd070** item)
{
    EntryManager1409fd070* manager = DAT_1458cd0a0;
    Entry1409fd070* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409fd070

// @f4 0x1409fd120
// PipboyCompanionService::KillSDM   pipboycompanionservice.cpp:79
namespace f4m_1409fd130 {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* DAT_145a5fe10;  // the singleton

void BSCompanionService_Shutdown(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void PipboyCompanionService_KillSDM()
{
    BSCompanionService_Shutdown(DAT_145a5fe10);
    if (DAT_145a5fe10) {
        DAT_145a5fe10->~ShutdownSingleton();
        DAT_145a5fe10 = 0;
    }
}
}   // namespace f4m_1409fd130

// @f4 0x1409fd160
// PipboyCompanionService::Update   pipboycompanionservice.cpp:87
namespace f4m_1409fd170 {
extern void* DAT_1458d0af0;
extern void* DAT_145a5fe10;

void PipboyCompanionService_ReceiveCompanionCommands(void*);
void PipboyDataManager_Update(void*);

void PipboyCompanionService_Update()
{
    PipboyDataManager_Update(DAT_1458d0af0);
    if (DAT_145a5fe10 != 0) {
        PipboyCompanionService_ReceiveCompanionCommands(DAT_145a5fe10);
    }
}
}   // namespace f4m_1409fd170

// @f4 0x1409fd190
// PipboyCompanionService::PipboyCompanionService   pipboycompanionservice.cpp:104
namespace f4m_1409fd1a0 {
struct PipboyCompanionService;
struct Object2;
struct Object3;

struct PipboyCompanionService
{
    void* m0;
    uint8_t pad8[0x190];
    void* m198;
    void* m1a0;
    volatile bool bFullSyncDone;
    uint8_t pad1a9[0x3];
    volatile int UpdateSentThisFrame;
    unsigned char* pCachedMapData;
    unsigned int pCachedMapMemorySize;
    uint8_t pad1bc[0x4];
    Object3* spLocalMapTexture;
    unsigned char SerializationBuffer;
    PipboyCompanionService();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern unsigned char DAT_142d13000[];
extern unsigned char DAT_142d13030[];
extern unsigned char DAT_142d13048[];
extern float DAT_142c4b1ac;

void* PipboyCompanionService_InitializeSettings(void*);
void* BSCompanionService_ctor(void*);
void* LocalMapRendered_RegisterSink(void*);
void* LocalMapPostRendered_RegisterSink(void*);
void* BSByteBuffer_ctor(void*, int, float, void*);
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_CreateEmpty(void*, int, int);

PipboyCompanionService::PipboyCompanionService()
{
    int name;
    int name2;

    BSCompanionService_ctor(this);
    this->m0 = DAT_142d13000;
    this->m198 = DAT_142d13030;
    this->m1a0 = DAT_142d13048;
    this->bFullSyncDone = false;
    this->UpdateSentThisFrame = 0;
    this->pCachedMapData = 0;
    this->pCachedMapMemorySize = 0;
    this->spLocalMapTexture = 0;

    void* serializationName = BSFixedString_ctor(&name, "CompanionSerializationBuffer");
    BSByteBuffer_ctor(&this->SerializationBuffer, 0x100000, DAT_142c4b1ac, serializationName);
    BSFixedString_dtor(&name);

    LocalMapRendered_RegisterSink(&this->m198);
    LocalMapPostRendered_RegisterSink(&this->m1a0);

    void* mapName = BSFixedString_ctor(&name2, "CompanionMap");
    Object2* newTexture = NiTexture_CreateEmpty(mapName, false, false);
    if (this->spLocalMapTexture != (Object3*)newTexture)
    {
        Object3* oldTexture = this->spLocalMapTexture;
        if (newTexture != 0)
        {
            _InterlockedIncrement((long*)&newTexture->m8);
        }
        this->spLocalMapTexture = (Object3*)newTexture;
        if (oldTexture != 0)
        {
            if (_InterlockedDecrement((long*)&oldTexture->m8) == 0)
            {
                oldTexture->vf1();
            }
        }
    }
    BSFixedString_dtor(&name2);
    PipboyCompanionService_InitializeSettings(this);
}
}   // namespace f4m_1409fd1a0

// @f4 0x1409fd2c0
// PipboyCompanionService::~PipboyCompanionService   pipboycompanionservice.cpp:113
namespace f4m_1409fd2d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    uint8_t pad1a8[0x18];
    Object3* m1c0; // +0x1c0
    unsigned char m1c8; // +0x1c8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d12fd0[];
extern unsigned char DAT_142d12fe8[];
extern unsigned char DAT_142d13000[];
extern unsigned char DAT_142d13030[];
extern unsigned char DAT_142d13048[];
void BSCompanionService_dtor(void*);
void LocalMapRendered_UnregisterSink(Object2*);
void LocalMapPostRendered_UnregisterSink(void*);
void BSByteBuffer_dtor(void*);

void PipboyCompanionService_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d13000;
    Object2* sub = (Object2*)&apArg1->m198;
    sub->m0 = DAT_142d13030;
    sub->m8 = DAT_142d13048;
    LocalMapRendered_UnregisterSink(sub);
    LocalMapPostRendered_UnregisterSink(&apArg1->m1a0);
    BSByteBuffer_dtor(&apArg1->m1c8);
    if (apArg1->m1c0 != 0)
    {
        Object3* value5 = apArg1->m1c0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m1c0->m8);
        if (count0 == 0)
        {
            value5->vf1();
        }
    }
    apArg1->m1a0 = DAT_142d12fe8;
    apArg1->m198 = DAT_142d12fd0;
    BSCompanionService_dtor(apArg1);
}
}   // namespace f4m_1409fd2d0

// @f4 0x1409fd6e0
// PipboyCompanionService::ProcessEvent   pipboycompanionservice.cpp:290
namespace f4m_1409fd6f0 {
extern "C" void* IRendererResourceManager_pInstance;
extern "C" char BSGraphics_gRenderTargetManager;
extern "C" void* BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(void* a, int b, int c, int d, int e);

struct Cls_1409fd6f0 {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void* PipboyCompanionService_ProcessEvent(Cls_1409fd6f0* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr28) + 0x38);
    if (p != nullptr) {
        void* obj = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x108 / 8])(obj, p);
    }
    void* q = self->ptr28;
    void* result = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x14, 0, 0, 3);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x38) = result;
    return nullptr;
}
}   // namespace f4m_1409fd6f0

// @f4 0x1409fd9e0
// PipboyCompanionService::OnClientStarted   pipboycompanionservice.cpp:195
namespace f4m_1409fd9f0 {
struct Object_1409fd9f0
{
    void PipboyCompanionService_OnClientStarted();

    uint8_t unk00[0x1A8];
    uint8_t value; // 0x1A8
};

// Sets the field at 0x1A8 to 0.
void Object_1409fd9f0::PipboyCompanionService_OnClientStarted()
{
    value = 0;
}
}   // namespace f4m_1409fd9f0

// @f4 0x1409fd9f0
// PipboyCompanionService::WriteInt   pipboycompanionservice.cpp:399
namespace f4m_1409fda00 {
// src: reasoned name (the first parameter is the unused writer). Writes the 32-bit value little-endian at the
// offset in the buffer.
void PipboyCompanionService_WriteInt(void* writer, int32_t value, uint32_t offset, uint8_t* buffer)
{
    buffer[offset] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 1] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 2] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 3] = (uint8_t)value;
}
}   // namespace f4m_1409fda00

// @f4 0x1409fda20
// PipboyCompanionService::WriteFloat   pipboycompanionservice.cpp:409
namespace f4m_1409fda30 {
// src: reasoned name (the first parameter is the unused writer). Writes the float's four bytes at the offset in the
// buffer.
void PipboyCompanionService_WriteFloat(void* writer, float value, uint32_t offset, uint8_t* buffer)
{
    const uint8_t* bytes = (const uint8_t*)&value;
    buffer[offset] = bytes[0];
    buffer[offset + 1] = bytes[1];
    buffer[offset + 2] = bytes[2];
    buffer[offset + 3] = bytes[3];
}
}   // namespace f4m_1409fda30

// @f4 0x1409fdd30
// PipboyCompanionService::InitializeSettings   pipboycompanionservice.cpp:119
namespace f4m_1409fdd40 {
// src: PC_PDB_2019 0x1409fdd40 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1436d4b40;
extern uint8_t DAT_142d12f70[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t PipboyCompanionService_SettingsVersionKeySC[];
extern uint8_t PipboyCompanionService_SettingsLangKeySC[];
uint8_t* BGSVersion_GetVersionNumber();
uint8_t* std_basic_string_op_assign(uint8_t*, uint8_t*);
uint8_t* Json_FastWriter_ctor(uint8_t*);
uint8_t* Json_Value_ctor(uint8_t*, uint8_t*);
uint8_t* Json_Value_ctor_2(uint8_t*, int32_t);
uint8_t* Json_Value_op_at(uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);
void Json_Value_dtor(uint8_t*);
void Json_Writer_dtor(uint8_t*);
void Json_Value_op_assign(uint8_t*, uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void PipboyCompanionService_InitializeSettings(uint8_t* self)
{
    uint64_t l88[5];
    uint64_t l60[6];
    uint64_t l30[5];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* r2;
    uint8_t* r3;
    uint64_t t4;
    uint8_t* r5;
    uint8_t* r6;
    uint8_t* r7;
    uint8_t* r8;
    uint64_t t9;
    uint64_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t t13;
    Json_Value_ctor_2(((uint8_t*)l30), 0);
    r0 = BSFixedStringCS_QString(PipboyCompanionService_SettingsVersionKeySC);
    r1 = BGSVersion_GetVersionNumber();
    r2 = Json_Value_ctor(((uint8_t*)l88), r1);
    r3 = Json_Value_op_at(((uint8_t*)l30), r0);
    Json_Value_op_assign(r3, r2);
    t4 = DAT_1436d4b40;
    r5 = BSFixedStringCS_QString(PipboyCompanionService_SettingsLangKeySC);
    r6 = Json_Value_ctor(((uint8_t*)l88), (uint8_t*)t4);
    r7 = Json_Value_op_at(((uint8_t*)l30), r5);
    Json_Value_op_assign(r7, r6);
    r8 = Json_FastWriter_ctor(((uint8_t*)l60));
    t9 = *(uint64_t*)(r8);
    r10 = ((uint64_t (*)(uint8_t*, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x8))(r8, ((uint8_t*)l88), ((uint8_t*)l30));
    std_basic_string_op_assign((self + 0x20), (uint8_t*)r10);
    if ((*(uint64_t*)((uint8_t*)l88 + 0x18) >= (uint64_t)0x10)) {
        t11 = *(uint64_t*)((uint8_t*)l88);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t11, false);
        v0 = (uint8_t*)t11;
    } else {
        v0 = r6;
    }
    t12 = *(uint64_t*)((uint8_t*)l60 + 0x20);
    *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l60) = (uint64_t)DAT_142d12f70;
    if ((t12 >= (uint64_t)0x10)) {
        t13 = *(uint64_t*)((uint8_t*)l60 + 0x8);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t13, false);
        v1 = (uint8_t*)t13;
    } else {
        v1 = v0;
    }
    *(uint64_t*)((uint8_t*)l60 + 0x20) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l60 + 0x18) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l60 + 0x8) = (uint8_t)0x0;
    Json_Writer_dtor(((uint8_t*)l60));
    Json_Value_dtor(((uint8_t*)l30));
}
}   // namespace f4m_1409fdd40

// @f4 0x1409fded0
// PipboyCompanionService::SendCachedMapData   pipboycompanionservice.cpp:271
namespace f4m_1409fdee0 {
struct UpdateLock
{
    long ownerThread;
    long depth;

    void Release()
    {
        long previous = depth;
        long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(UpdateLock* lock, uint32_t spinCount);
void BSCompanionConnection_QueueMessageNoCopy(void* destination, const void* source, size_t size, uint8_t alignment);

struct UpdateGuard
{
    UpdateLock* lock;

    void Enter(UpdateLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

struct BufferUpdate
{
    void* dispatch;
    uint32_t state;
    UpdateLock updateLock;
    void* destination;
    uint8_t destinationState[0x170];
    volatile bool updatesDisabled;
    uint8_t sourceState[0x1f];
    const void* source;
    uint32_t sourceSize;
};

void PipboyCompanionService_SendCachedMapData(BufferUpdate* update)
{
    if (update->source && update->sourceSize > 0)
    {
        UpdateGuard guard;
        guard.Enter(&update->updateLock);
        if (update->destination && !update->updatesDisabled)
            BSCompanionConnection_QueueMessageNoCopy(update->destination, update->source, update->sourceSize, 4);
        guard.Leave();
    }
}
}   // namespace f4m_1409fdee0

// @f4 0x1409fdf70
// <lambda_b27fc86c1b7c43ed06079cece61bf463>::operator()   bgsbasealias.h:166
namespace f4m_1409fdf80 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_b27fc86c_op_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_b27fc86c_op_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fdf80

// @f4 0x1409fdfa0
// <lambda_b27fc86c1b7c43ed06079cece61bf463>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1409fdfb0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_b27fc86c(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fdfb0

// @f4 0x1409fdfe0
// <lambda_1e69911c32a6d39463363651b25b1b50>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fdff0 {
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
bool lambda_1e69911c_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fdff0

// @f4 0x1409fe060
// <lambda_502408bc2306871821c8acfb0b8cc915>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fe070 {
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
bool lambda_502408bc_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fe070

// @f4 0x1409fe0f0
// <lambda_c90f005af4773b46ab0499eb4946b146>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fe100 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c90f005a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fe100

// @f4 0x1409fe110
// <lambda_c90f005af4773b46ab0499eb4946b146>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fe120 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c90f005a(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fe120

// @f4 0x1409fe160
// <lambda_a3556f6cd92757655bfd42b03acb5a02>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fe170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3556f6c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fe170

// @f4 0x1409fe1b0
// <lambda_a3556f6cd92757655bfd42b03acb5a02>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fe1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3556f6c(ManagedObject* const& object)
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
}   // namespace f4m_1409fe1c0

// @f4 0x1409fe400
// BSCompanionService<PipboyCompanionService>::~BSCompanionService<PipboyCompanionService>   bscompanionservice.h:60
namespace f4m_1409fe410 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* a_handle);

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980;
}

// VS2012 basic_string layout using the game heap.
struct HeapString
{
	~HeapString()
	{
		if (reserved >= 16) {
			char* block = data.ptr;
			MemoryManager::GetSingleton().Deallocate(block, false);
		}
		reserved = 15;
		size = 0;
		data.buffer[0] = 0;
	}

	union
	{
		char  buffer[16];
		char* ptr;
	} data;             // 00
	uint64_t size;      // 10
	uint64_t reserved;  // 18
};

// Owned Win32 handle.
struct ScopedHandle
{
	~ScopedHandle() { CloseHandle(handle); }

	void* handle;
};

// Synchronisation object released by address.
struct ServiceSignal
{
	~ServiceSignal() { BSThread_dtor(); }
	void BSThread_dtor() throw();
};

struct SignalA : ServiceSignal
{
	uint8_t storage[0x68];
};

struct SignalB : ServiceSignal
{
	uint8_t storage[0x60];
};

namespace OnCompanionDisconnected
{
	struct Event;
}

template <class Event>
class BSTEventSink  // src: RTTI
{
public:
	virtual ~BSTEventSink() {}
};

class PipboyCompanionService;
extern PipboyCompanionService* DAT_145a5fe10;  // the running service

// Clears the running-service pointer when the service goes away.
template <class T>
struct CompanionServiceSingleton
{
	~CompanionServiceSingleton() { DAT_145a5fe10 = 0; }
};

template <class T>
class BSCompanionService :
	public CompanionServiceSingleton<T>,
	public BSTEventSink<OnCompanionDisconnected::Event>  // src: RTTI
{
public:
	virtual ~BSCompanionService();

	uint64_t     unk08;      // 008
	uint64_t     unk10;      // 010
	uint64_t     unk18;      // 018
	HeapString   address;    // 020
	uint64_t     unk40;      // 040
	SignalA      signal48;   // 048
	SignalB      signalB0;   // 0B0
	ScopedHandle handle110;  // 110
	ScopedHandle handle118;  // 118
	SignalB      signal120;  // 120
	ScopedHandle handle180;  // 180
	ScopedHandle handle188;  // 188
};

// src: RTTI (BSCompanionService<PipboyCompanionService>) - destructor
template <>
BSCompanionService<PipboyCompanionService>::~BSCompanionService()
{
}
}   // namespace f4m_1409fe410

// @f4 0x1409fe550
// Json::FastWriter::~FastWriter   json.h:1765
namespace f4m_1409fe560 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* DAT_142d12f70[];

struct FastWriter;
void Json_Writer_dtor(FastWriter* writer);

struct ScrapString
{
    union
    {
        char buffer[16];
        char* pointer;
    } text;
    size_t size;
    size_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* memory = text.pointer;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
        }
        capacity = 15;
        size = 0;
        text.buffer[0] = 0;
    }
};

struct FastWriter
{
    const void* const* vtable;
    ScrapString document;

    void Json_FastWriter_dtor();
};

void FastWriter::Json_FastWriter_dtor()
{
    vtable = DAT_142d12f70;
    document.Tidy();
    Json_Writer_dtor(this);
}
}   // namespace f4m_1409fe560

// @f4 0x1409fe5d0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::operator=   xstring:913
namespace f4m_1409fe5e0 {
struct MemoryManager_1409f8070;

extern MemoryManager_1409f8070 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_1409f8070*,int32_t*);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
void std_basic_string_Assign_rv(void* destination, void* source);

struct StringData_1409fe5e0
{
    union
    {
        void* data;
        char inlineData[8];
    };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t capacity;
};

StringData_1409fe5e0* std_basic_string_op_assign(StringData_1409fe5e0* object, void* source)
{
    if (object != source)
    {
        if (object->capacity >= 0x10)
        {
            void* buffer = object->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((MemoryManager_1409f8070*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
        }

        object->capacity = 0xf;
        object->unk10 = 0;
        object->inlineData[0] = 0;
        std_basic_string_Assign_rv(object, source);
    }

    return object;
}
}   // namespace f4m_1409fe5e0

// @f4 0x1409fe6a0
// BSCompanionService<PipboyCompanionService>::`scalar deleting destructor'
namespace f4m_1409fe6b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSCompanionService_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSCompanionService_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409fe6b0

// @f4 0x1409fe700
// BSTEventSink<LocalMapPostRendered::Event>::`scalar deleting destructor'
namespace f4m_1409fe710 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d12fe8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d12fe8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409fe710

// @f4 0x1409fe750
// BSTEventSink<LocalMapRendered::Event>::`scalar deleting destructor'
namespace f4m_1409fe760 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d12fd0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d12fd0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409fe760

// @f4 0x1409fe7a0
// BSTEventSink<OnCompanionDisconnected::Event>::`scalar deleting destructor'
namespace f4m_1409fe7b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d12f88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142d12f88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409fe7b0

// @f4 0x1409fe7f0
// Json::FastWriter::`scalar deleting destructor'
namespace f4m_1409fe800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Json_FastWriter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Json_FastWriter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Json_FastWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409fe800

// @f4 0x1409fe850
// PipboyCompanionService::`scalar deleting destructor'
namespace f4m_1409fe860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyCompanionService_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCompanionService_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409fe860

// @f4 0x1409fe8b0
// BSCompanionService<PipboyCompanionService>::Accept   bscompanionservice.inl:95
namespace f4m_1409fe8c0 {
// addr: 0x1409fe8c0
// src: reasoned from PC_PDB_2019 0x1409fe8c0, BSCompanionService<PipboyCompanionService>::Accept

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class Connection_1409fe8c0
{
public:
    virtual ~Connection_1409fe8c0();
    virtual void UnusedSlot1();
    virtual void Renew();
};

class Listener_1409fe8c0
{
public:
    virtual ~Listener_1409fe8c0();
    virtual Connection_1409fe8c0* AcceptConnection(bool& renewed);
};

struct SpinLock_1409fe8c0
{
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff_1409fe8c0
{
    uint32_t n;
    Backoff_1409fe8c0() : n(0) {}
    void Wait()
    {
        if (n < 10000)
        {
            ++n;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct Service_1409fe8c0
{
    void* pVftable;
    uint32_t uiSingletonState;
    SpinLock_1409fe8c0 lock;
    Connection_1409fe8c0* pConnection;
    char pad20[0x20];
    Listener_1409fe8c0* pListener;
    char pad48[0x60];
    bool bShouldRun;

    static void BSCompanionService_Accept(Service_1409fe8c0* self);
};

extern "C" bool BSCompanionService_ProcessConnection(Service_1409fe8c0* self, Connection_1409fe8c0* pAccepted);

void Service_1409fe8c0::BSCompanionService_Accept(Service_1409fe8c0* self)
{
    do
    {
        bool renewed;
        Connection_1409fe8c0* pAccepted = self->pListener->AcceptConnection(renewed);

        if (renewed && self->pConnection != 0)
        {
            SpinLock_1409fe8c0& kLock = self->lock;
            const unsigned long threadId = GetCurrentThreadId();
            if (kLock.owningThread == threadId)
            {
                _InterlockedIncrement(&kLock.lockCount);
            }
            else
            {
                Backoff_1409fe8c0 kBackoff;
                while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0)
                {
                    kBackoff.Wait();
                }
                kLock.owningThread = threadId;
                _mm_mfence();
            }

            if (self->pConnection != 0)
            {
                self->pConnection->Renew();
            }

            const long count = kLock.lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                kLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock.lockCount, 0, count);
            }
            else
            {
                _InterlockedDecrement(&kLock.lockCount);
            }
        }

        if (pAccepted != 0)
        {
            if (!BSCompanionService_ProcessConnection(self, pAccepted))
            {
                delete pAccepted;
            }
        }
    }
    while (self->bShouldRun);
}
}   // namespace f4m_1409fe8c0

// @f4 0x1409fe9d0
// BSCompanionService<PipboyCompanionService>::CloseConnections   bscompanionservice.inl:288
namespace f4m_1409fe9e0 {
struct ManagedObject1409fe9e0_1409fe9e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Container1409fe9e0_1409fe9e0
{
    uint64_t unk00;
    uint64_t unk08;
    BSSpinLock lock;
    uint64_t unk18_ptr;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

void BSCompanionService_CloseConnections(Container1409fe9e0_1409fe9e0* container)
{
    if (container->unk18_ptr == 0)
        return;

    BSSpinLock* lock = (BSSpinLock*)((char*)container + 0xc);
    BSSpinLock_Lock(lock, 0);

    ManagedObject1409fe9e0_1409fe9e0* object = (ManagedObject1409fe9e0_1409fe9e0*)container->unk18_ptr;
    if (object != nullptr)
        object->unk10();

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1409fe9e0

// @f4 0x1409fead0
// BSTSingletonSDM<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1409feae0 {
struct LazyStatic;
struct LazyResult;

LazyResult* PipboyCompanionService_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a5fe20;   // the static object
extern LazyResult* DAT_145a5fe10;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a5fe10) {
        DAT_145a5fe10 = PipboyCompanionService_ctor(&DAT_145a5fe20);
    }
}
}   // namespace f4m_1409feae0

// @f4 0x1409feb00
// BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer<PipboyCompanionService> > >::InitSDM   bstsingleton.h:101
namespace f4m_1409feb10 {
struct LazyStatic;
struct LazyResult;

LazyResult* PipboyCompanionService_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a5fe20;   // the static object
extern LazyResult* DAT_145a5fe10;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a5fe10) {
        DAT_145a5fe10 = PipboyCompanionService_ctor(&DAT_145a5fe20);
    }
}
}   // namespace f4m_1409feb10

// @f4 0x1409feb30
// BSCompanionService<PipboyCompanionService>::Initialize   bscompanionservice.inl:49
namespace f4m_1409feb40 {
struct Object;

struct Member48_Object
{
	char data[0x60];
};

struct Memberb0_Object
{
	char data[0x70];
};

struct Member120_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
	unsigned char ua8;
	char pada9[0x7];
	Memberb0_Object kb0;
	Member120_Object k120;
	unsigned char u190;
};

extern char DAT_142d130a8[];
extern char DAT_142d130c8[];
extern char DAT_142d130e8[];
void BSCompanionService_ServiceThreadFunc();
void BSCompanionThread_Start(void*, void*, Object*, void*);
void BSCompanionService_ReceiveThreadFunc();
void BSCompanionService_SendThreadFunc();

void BSCompanionService_Initialize(Object* apThis)
{
	apThis->ua8 = 1;
	apThis->u190 = 0;
	BSCompanionThread_Start(&apThis->k48, BSCompanionService_ServiceThreadFunc, apThis, DAT_142d130a8);
	BSCompanionThread_Start(&apThis->kb0, BSCompanionService_ReceiveThreadFunc, apThis, DAT_142d130c8);
	BSCompanionThread_Start(&apThis->k120, BSCompanionService_SendThreadFunc, apThis, DAT_142d130e8);
}
}   // namespace f4m_1409feb40

// @f4 0x1409febc0
// BSCompanionService<PipboyCompanionService>::KillSDM   bscompanionservice.inl:31
namespace f4m_1409febd0 {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* DAT_145a5fe10;  // the singleton

void BSCompanionService_Shutdown(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void BSCompanionService_KillSDM()
{
    BSCompanionService_Shutdown(DAT_145a5fe10);
    if (DAT_145a5fe10) {
        DAT_145a5fe10->~ShutdownSingleton();
        DAT_145a5fe10 = 0;
    }
}
}   // namespace f4m_1409febd0

// @f4 0x1409fec00
// BSTSingletonSDM<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1409fec10 {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* g_145a5fe10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer>
struct PipboyCompanionServiceSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSingleton::KillSDM()
{
    if (g_145a5fe10) {
        g_145a5fe10->~PipboyCompanionService();
        g_145a5fe10 = nullptr;
    }
}
}   // namespace f4m_1409fec10

// @f4 0x1409fec30
// BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer<PipboyCompanionService> > >::KillSDM   bstsingleton.h:128
namespace f4m_1409fec40 {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* g_145a5fe10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>
struct PipboyCompanionServiceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSDMBase::KillSDM()
{
    if (g_145a5fe10) {
        g_145a5fe10->~PipboyCompanionService();
        g_145a5fe10 = nullptr;
    }
}
}   // namespace f4m_1409fec40

// @f4 0x1409fec60
// BSCompanionService<PipboyCompanionService>::OnClientStarted   bscompanionservice.h:74
namespace f4m_1409fec70 {
// Does nothing (an empty override or callback).
void BSCompanionService_OnClientStarted()
{
}
}   // namespace f4m_1409fec70

// @f4 0x1409fec70
// BSCompanionService<PipboyCompanionService>::OnConnected   bscompanionservice.inl:274
namespace f4m_1409fec80 {
void BSCompanionAutodiscover_SetIsBusy(bool enabled);

void BSCompanionService_OnConnected()
{
    BSCompanionAutodiscover_SetIsBusy(true);
}
}   // namespace f4m_1409fec80

// @f4 0x1409fec80
// BSCompanionService<PipboyCompanionService>::OnDisconnected   bscompanionservice.inl:281
namespace f4m_1409fec90 {
void BSCompanionAutodiscover_SetIsBusy(bool enabled);

void BSCompanionService_OnDisconnected()
{
    BSCompanionAutodiscover_SetIsBusy(false);
}
}   // namespace f4m_1409fec90

// @f4 0x1409fedf0
// BSCompanionService<PipboyCompanionService>::ProcessEvent   bscompanionservice.inl:253
namespace f4m_1409fee00 {
class PipboyCompanionService;

void BSCompanionConnection_End(void* object) throw();

// src: RTTI (class name)
template <class T>
class BSCompanionService
{
public:
    virtual ~BSCompanionService() {}
    virtual uint32_t BSCompanionService_ProcessEvent();
    virtual void Unknown10() = 0;
    virtual void Notify() = 0;      // 0x18

    char pad08[0x10];
    void* object;                   // 0x18
    char pad20[0x190 - 0x20];
    bool flag;                      // 0x190
};

template <class T>
uint32_t BSCompanionService<T>::BSCompanionService_ProcessEvent()
{
    BSCompanionConnection_End(object);
    flag = true;
    Notify();
    return 0;
}

template class BSCompanionService<PipboyCompanionService>;
}   // namespace f4m_1409fee00

// @f4 0x1409feeb0
// BSCompanionService<PipboyCompanionService>::ReceiveThreadFunc   bscompanionservice.inl:137
namespace f4m_1409feec0 {
extern void BSCompanionConnection_ReceiveRoutine(void* workItem);
extern DWORD (*imp_WaitForSingleObject)(HANDLE handle, DWORD milliseconds);
extern BOOL (*imp_ReleaseSemaphore)(HANDLE semaphore, LONG releaseCount, LPLONG previousCount);

struct WorkerState_1409feec0
{
    uint8_t unk00[0x18];   
    void* workItem;        
    uint8_t unk20[0x88];   
    uint8_t running;       
    uint8_t unka9[0x67];   
    void* waitHandle;      
    void* semaphore;       
};

int BSCompanionService_ReceiveThreadFunc(WorkerState_1409feec0* state)
{
    while (state->running != 0)
    {
        imp_WaitForSingleObject(state->waitHandle, INFINITE);
        if (state->running == 0)
            break;
        BSCompanionConnection_ReceiveRoutine(state->workItem);
        imp_ReleaseSemaphore(state->semaphore, 1, NULL);
    }
    return 0;
}
}   // namespace f4m_1409feec0

// @f4 0x1409fef20
// BSCompanionService<PipboyCompanionService>::SendThreadFunc   bscompanionservice.inl:170
namespace f4m_1409fef30 {
extern "C" void* imp_WaitForSingleObject;
extern "C" void* imp_ReleaseSemaphore;
extern "C" void BSCompanionConnection_SendRoutine(void* self);

struct Cls_1409fef30 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x88];
    uint8_t unk_a8;
    uint8_t unk_a9[0xd7];
    void* unk180;
    void* unk188;
};

extern "C" uint32_t BSCompanionService_SendThreadFunc(Cls_1409fef30* self)
{
    if (self->unk_a8 != 0) {
        do {
            reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t)>(imp_WaitForSingleObject)(self->unk180, 0xFFFFFFFFU);
            if (self->unk_a8 == 0) {
                break;
            }
            BSCompanionConnection_SendRoutine(self->unk18);
            reinterpret_cast<int(__stdcall*)(void*, int, int)>(imp_ReleaseSemaphore)(self->unk188, 1, 0);
        } while (self->unk_a8 != 0);
    }
    return 0;
}
}   // namespace f4m_1409fef30

// @f4 0x1409fef90
// BSCompanionService<PipboyCompanionService>::ServiceThreadFunc   bscompanionservice.inl:123
namespace f4m_1409fefa0 {
void BSCompanionService_Accept();

int BSCompanionService_ServiceThreadFunc()
{
    BSCompanionService_Accept();
    return 0;
}
}   // namespace f4m_1409fefa0

// @f4 0x1409ff090
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Assign_rv   xstring:948
namespace f4m_1409ff0a0 {
// A small-string-optimised text buffer: 16 inline bytes, a size and a
// capacity.  src: reasoned name
struct TextBuffer {
    union {
        char inlineText[0x10];  // +0x00
        char* heapText;         // +0x00
    };
    size_t size;      // +0x10
    size_t capacity;  // +0x18
};

// Moves the contents of one buffer into another, leaving the source empty.
// src: reasoned name
void MoveText(TextBuffer* destination, TextBuffer* source)
{
    if (source->capacity < 0x10) {
        size_t count = source->size + 1;
        if (count != 0)
            memmove(destination, source, count);
    } else {
        if (destination != NULL)
            destination->heapText = source->heapText;
        source->heapText = NULL;
    }

    destination->size = source->size;
    destination->capacity = source->capacity;
    source->capacity = 0xF;
    source->size = 0;
    source->inlineText[0] = 0;
}
}   // namespace f4m_1409ff0a0

// @f4 0x142a77260
// `dynamic initializer for 'PipboyCompanionService::CommandArgumentsKeySC''   pipboycompanionservice.cpp:55
namespace f4m_142a77270 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandArgumentsKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_CommandArgumentsKeySC();
extern int atexit_f(void (*cleanup)());

void init_CommandArgumentsKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_CommandArgumentsKeySC, "args");
    atexit_f(destroy_CommandArgumentsKeySC);
}
}   // namespace f4m_142a77270

// @f4 0x142a77290
// `dynamic initializer for 'PipboyCompanionService::CommandIdKeySC''   pipboycompanionservice.cpp:53
namespace f4m_142a772a0 {
extern unsigned char PipboyCompanionService_CommandIdKeySC[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_CommandIdKeySC();

void init_CommandIdKeySC()
{
    BSFixedStringCS_ctor(PipboyCompanionService_CommandIdKeySC, "id");
    atexit_f(destroy_CommandIdKeySC);
}
}   // namespace f4m_142a772a0

// @f4 0x142a772c0
// `dynamic initializer for 'PipboyCompanionService::CommandTypeKeySC''   pipboycompanionservice.cpp:54
namespace f4m_142a772d0 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandTypeKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_CommandTypeKeySC();
extern int atexit_f(void (*cleanup)());

void init_CommandTypeKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_CommandTypeKeySC, "type");
    atexit_f(destroy_CommandTypeKeySC);
}
}   // namespace f4m_142a772d0

// @f4 0x142a773b0
// `dynamic initializer for 'PipboyCompanionService::SettingsLangKeySC''   pipboycompanionservice.cpp:58
namespace f4m_142a773c0 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsLangKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_SettingsLangKeySC();
extern int atexit_f(void (*cleanup)());

void init_SettingsLangKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_SettingsLangKeySC, "lang");
    atexit_f(destroy_SettingsLangKeySC);
}
}   // namespace f4m_142a773c0

// @f4 0x142a773e0
// `dynamic initializer for 'PipboyCompanionService::SettingsVersionKeySC''   pipboycompanionservice.cpp:57
namespace f4m_142a773f0 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsVersionKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_SettingsVersionKeySC();
extern int atexit_f(void (*cleanup)());

void init_SettingsVersionKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_SettingsVersionKeySC, "version");
    atexit_f(destroy_SettingsVersionKeySC);
}
}   // namespace f4m_142a773f0

// @f4 0x142a77410
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a77420 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a77420

// @f4 0x142a77430
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a77440 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a77440

// @f4 0x142a77450
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a77460 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a77460

// @f4 0x142a77460
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a77470 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a77470

// @f4 0x142a77480
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a77490 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a77490

// @f4 0x142a774a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a774b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a774b0

// @f4 0x142a774c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a774d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a774d0

// @f4 0x142a774e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a774f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fe04;
extern float DAT_145a5fe08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fe04 = fBS2HkScaleSC_f;
	DAT_145a5fe08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a774f0

// @f4 0x142a77510
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a77520 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fdf4;
extern float DAT_145a5fdf8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fdf4 = fHk2BSScaleSC;
	DAT_145a5fdf8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a77520

// @f4 0x142bc7940
// `dynamic atexit destructor for 'PipboyCompanionService::CommandArgumentsKeySC''
namespace f4m_142bc7950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandArgumentsKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandArgumentsKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandArgumentsKeySC); }
}   // namespace f4m_142bc7950

// @f4 0x142bc7950
// `dynamic atexit destructor for 'PipboyCompanionService::CommandIdKeySC''
namespace f4m_142bc7960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandIdKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandIdKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandIdKeySC); }
}   // namespace f4m_142bc7960

// @f4 0x142bc7960
// `dynamic atexit destructor for 'PipboyCompanionService::CommandTypeKeySC''
namespace f4m_142bc7970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandTypeKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandTypeKeySC); }
}   // namespace f4m_142bc7970

// @f4 0x142bc7970
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7980 {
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
void DestroyNiPtrArray_142bc7980() {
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
}   // namespace f4m_142bc7980

// @f4 0x142bc7a00
// `dynamic atexit destructor for 'PipboyCompanionService::SettingsLangKeySC''
namespace f4m_142bc7a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsLangKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_SettingsLangKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsLangKeySC); }
}   // namespace f4m_142bc7a10

// @f4 0x142bc7a10
// `dynamic atexit destructor for 'PipboyCompanionService::SettingsVersionKeySC''
namespace f4m_142bc7a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsVersionKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_SettingsVersionKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsVersionKeySC); }
}   // namespace f4m_142bc7a20
