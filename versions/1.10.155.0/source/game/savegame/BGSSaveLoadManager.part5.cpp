#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <Windows.h>
#include <stdarg.h>
#include "havok_base.h"
#include "NiObject.h"

// @f4 0x140cec3a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cec3b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cec3b0

// @f4 0x140cec3f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cec400 {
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
}   // namespace f4m_140cec400

// @f4 0x140cf4cf0
// <lambda_8a94cc1355f19fec1fc8dc0b3dd54df7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cf4d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8a94cc13(ManagedObject* const& object)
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
}   // namespace f4m_140cf4d00

// @f4 0x140cf76f0
// BGSSaveLoadThread::BGSSaveLoadThread   bgssaveloadmanager.h:73
namespace f4m_140cf7700 {
inline void* operator new(size_t, void* p) throw() { return p; }

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);

namespace SaveLoad
{
    class RequestQueue
    {
    public:
        RequestQueue() throw();
        char data[0x100];
    };
}

class Base_FUN_141b15980
{
public:
    Base_FUN_141b15980() throw();
    virtual ~Base_FUN_141b15980() throw();
    char pad[0x50 - 8];
};

class BGSSaveLoadThread;

template <class T, int N>
class BSTCommonStaticMessageQueue
{
public:
    BSTCommonStaticMessageQueue() throw() {}
    virtual ~BSTCommonStaticMessageQueue() throw() {}
    char data[0x80 - 8];
};

class BGSSaveLoadThread : public Base_FUN_141b15980
{
public:
    struct AsyncRequest { char data[8]; };

    BGSSaveLoadThread() throw();
    virtual ~BGSSaveLoadThread() throw() {}

    bool active;                    // 0x50
    bool busy;                      // 0x51
    char pad52[6];
    void* event;                    // 0x58
    char pad60[0x80 - 0x60];
    BSTCommonStaticMessageQueue<AsyncRequest, 8> queue;   // 0x80
    char requests[0x600];    // 0x100

    SaveLoad::RequestQueue* requestPtr; // 0x700
};

BGSSaveLoadThread::BGSSaveLoadThread() throw()
    : active(true), busy(false), event(CreateEventA(0, 0, 0, 0)), queue()
{
    SaveLoad::RequestQueue* p = (SaveLoad::RequestQueue*)requests;
    if (p)
    {
        new (p) SaveLoad::RequestQueue();
        requestPtr = p;
    }
    else
        requestPtr = 0;
}
}   // namespace f4m_140cf7700

// @f4 0x140cf8260
// BGSSaveLoadThread::~BGSSaveLoadThread
namespace f4m_140cf8270 {
void BSThread_dtor(char*);
extern char DAT_142d37cb8[];
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadThread_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x700)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x80)) = DAT_142d37cb8;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x58));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSThread_dtor(arg0);
}
}   // namespace f4m_140cf8270

// @f4 0x140cf8cb0
// BGSSaveLoadThread::`scalar deleting destructor'
namespace f4m_140cf8cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x20];
    void* m80; // +0x80
    uint8_t pad88[0x678];
    void* m700; // +0x700
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d37cb8[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BGSSaveLoadThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m700 = 0;
    apArg1->m80 = DAT_142d37cb8;
    CloseHandle(apArg1->m58);
    BSThread_dtor(apArg1);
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
}   // namespace f4m_140cf8cc0

// @f4 0x140cfa3f0
// BGSSaveLoadFileEntry::GetLocation   bgssaveloadfile.h:79
namespace f4m_140cfa400 {
extern "C" void BGSSaveLoadFileEntry_LoadData(void* self);

struct FUN_140cfa400_Struct {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" void* BGSSaveLoadFileEntry_GetLocation(FUN_140cfa400_Struct* self)
{
    if (self->unk18 == nullptr) {
        BGSSaveLoadFileEntry_LoadData(self);
    }
    return self->unk18;
}
}   // namespace f4m_140cfa400

// @f4 0x140cfa5a0
// BGSSaveLoadFileEntry::GetPlayerLevelProgress   bgssaveloadfile.h:78
namespace f4m_140cfa5b0 {
void BGSSaveLoadFileEntry_LoadData(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_GetPlayerLevelProgress(char* arg0, char* arg1, char* arg2)
{
    BGSSaveLoadFileEntry_LoadData(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x3C));
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x40));
    *reinterpret_cast<uint32_t*>(arg2) = value3;
}
}   // namespace f4m_140cfa5b0

// @f4 0x140cfa5e0
// BGSSaveLoadFileEntry::GetPlayerTitle   bgssaveloadfile.h:76
namespace f4m_140cfa5f0 {
// src: reasoned name
struct Object {
    char unknown000[0x10];
    void* result;

    void* BGSSaveLoadFileEntry_GetPlayerTitle();
};

void BGSSaveLoadFileEntry_LoadData(Object* object);

// Updates the object, then returns its result.
void* Object::BGSSaveLoadFileEntry_GetPlayerTitle()
{
    BGSSaveLoadFileEntry_LoadData(this);
    return result;
}
}   // namespace f4m_140cfa5f0

// @f4 0x140cfa610
// BGSSaveLoadFileEntry::GetSaveGameNumber   bgssaveloadfile.h:74
namespace f4m_140cfa620 {
struct LazyIndex {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    int index;
};

void BGSSaveLoadFileEntry_LoadData(LazyIndex* self);

// BGSSaveLoadFileEntry_GetSaveGameNumber: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int BGSSaveLoadFileEntry_GetSaveGameNumber(LazyIndex* self)
{
    if (self->index == -1)
        BGSSaveLoadFileEntry_LoadData(self);
    return self->index;
}
}   // namespace f4m_140cfa620

// @f4 0x140cfb350
// BGSSaveLoadThread::QBusy   bgssaveloadmanager.h:77
namespace f4m_140cfb360 {
struct UnkObject {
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
    uint8_t unk50;
    uint8_t unk51;
};

unsigned int BGSSaveLoadThread_QBusy(UnkObject* self) {
    return self->unk51;
}
}   // namespace f4m_140cfb360

// @f4 0x142a9cee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9cef0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9cef0

// @f4 0x142bd8420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8430
