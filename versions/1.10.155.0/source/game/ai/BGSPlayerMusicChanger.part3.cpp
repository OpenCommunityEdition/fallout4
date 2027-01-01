#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140e90020
// BGSPlayerMusicChanger::ProcessEvent   bgsplayermusicchanger.cpp:78
namespace f4m_140e90030 {
struct HandleObject_140e90030
{
    virtual ~HandleObject_140e90030();
    virtual void DeleteThis();
    long references;
    void release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Ref_140e90030
{
    char pad00[0x20];
    HandleObject_140e90030 handle;
};


struct Info_140e90030
{
    char pad00[0x20];
    char data20[8];
    uint8_t flags28;            // 0x28
};

struct Request_140e90030
{
    void* target;               // 0x00
    uint32_t kind;              // 0x08
    char pad0c[4];
    const char* name;           // 0x10
};

extern const char DAT_142c4bb83[];

void BSPointerHandleManagerInterface_GetSmartPointer(void* handle, Ref_140e90030** out);
Info_140e90030* BGSAudio_QDeathMusic();
void BSMusicEvent_ProcessEvent(Request_140e90030* req);

struct Sink_140e90030
{
    virtual void Slot0();
    virtual int BGSPlayerMusicChanger_ProcessEvent(void* event);
    Ref_140e90030* actor;       // 0x08
};

int Sink_140e90030::BGSPlayerMusicChanger_ProcessEvent(void* event)
{
    Ref_140e90030* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(event, &ref);
    Ref_140e90030* a = actor;
    Ref_140e90030* r = ref;
    if (a && a == r)
    {
        Info_140e90030* info = BGSAudio_QDeathMusic();
        if (info && (info->flags28 & 1))
        {
            Request_140e90030 req;
            req.kind = 0;
            req.target = info->data20;
            req.name = DAT_142c4bb83;
            BSMusicEvent_ProcessEvent(&req);
        }
    }
    if (r)
        r->handle.release();
    return 0;
}
}   // namespace f4m_140e90030

// @f4 0x140e900c0
// BGSPlayerMusicChanger::SetPlayer   bgsplayermusicchanger.cpp:35
namespace f4m_140e900d0 {
extern "C" void BSTEventSource_RegisterSink(void* self, void* arg);
extern "C" void BSTEventSource_RegisterSink_2(void* self, void* arg);

extern "C" void BGSPlayerMusicChanger_SetPlayer(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(arg);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = arg;
    BSTEventSource_RegisterSink(p + 0x4C8, self);
    BSTEventSource_RegisterSink_2(p + 0x520, reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_140e900d0

// @f4 0x140e90110
// BGSPlayerMusicChanger::Revert   bgsplayermusicchanger.cpp:105
namespace f4m_140e90120 {
// Description passed with the release request.
extern char DAT_142c4bb83[];

// Arguments of the release callback.
struct ReleaseArgs
{
    void* object;   // +0x00
    int reason;     // +0x08
    void* info;     // +0x10
};

void BSMusicEvent_ProcessEvent(ReleaseArgs* args);

// Object whose owned pointer is cleared by this function.
struct Owner
{
    char reserved[0x18];
    void* owned;    // +0x18
};

void BGSPlayerMusicChanger_Revert(Owner* owner)
{
    void* target = owner->owned;
    if (target) {
        ReleaseArgs args;
        args.object = (char*)target + 0x20;
        args.reason = 2;
        args.info = DAT_142c4bb83;
        BSMusicEvent_ProcessEvent(&args);
        owner->owned = 0;
    }
}
}   // namespace f4m_140e90120

// @f4 0x140e90160
// BGSPlayerMusicChanger::SaveGame   bgsplayermusicchanger.cpp:116
namespace f4m_140e90170 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned __int64, unsigned int);

void BGSPlayerMusicChanger_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID(auiArg1, apThis->u18, 0);
}
}   // namespace f4m_140e90170

// @f4 0x140e90180
// BGSPlayerMusicChanger::LoadGame   bgsplayermusicchanger.cpp:123
namespace f4m_140e90190 {
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, void* out);
extern "C" void* TESForm_GetFormByNumericID(uint32_t handle);
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void BSMusicEvent_ProcessEvent(void* self);
extern "C" uint8_t DAT_142c4bb83;
extern "C" uint8_t DAT_1436d1390;
extern "C" uint8_t DAT_1436cb140;

struct Cls_140e90190 {
    uint8_t unk00[0x18];
    void* unk18;
};

struct Ref_140e90190 {
    uint8_t unk00[0x20];
};

extern "C" void BGSPlayerMusicChanger_LoadGame(Cls_140e90190* self, void* arg)
{
    uint32_t handle = 0;
    BGSLoadGameBuffer_LoadFormID(arg, &handle);
    void* obj = TESForm_GetFormByNumericID(handle);
    void* cast = RTDynamicCast(obj, nullptr, &DAT_1436cb140, &DAT_1436d1390, 0);
    void* rbx = cast;
    void* old = self->unk18;
    if (old != rbx) {
        void* a;
        if (old != nullptr) {
            a = reinterpret_cast<uint8_t*>(old) + 0x20;
        } else {
            a = nullptr;
        }
        uint8_t* rbp = &DAT_142c4bb83;
        uint8_t buf[0x20];
        *reinterpret_cast<void**>(buf) = a;
        *reinterpret_cast<uint32_t*>(buf + 8) = 2;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        BSMusicEvent_ProcessEvent(buf);
        void* b;
        if (rbx != nullptr) {
            b = reinterpret_cast<uint8_t*>(rbx) + 0x20;
        } else {
            b = nullptr;
        }
        *reinterpret_cast<void**>(buf) = b;
        *reinterpret_cast<uint32_t*>(buf + 8) = 0;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        BSMusicEvent_ProcessEvent(buf);
        self->unk18 = rbx;
    }
}
}   // namespace f4m_140e90190

// @f4 0x142aa9230
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa9240 {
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
}   // namespace f4m_142aa9240

// @f4 0x142aa9260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa9270 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa9270

// @f4 0x142aa92a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa92b0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa92b0

// @f4 0x142aa92b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa92c0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa92c0

// @f4 0x142bdfed0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdfee0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry_142bdfee0
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry_142bdfee0 BSPointerHandleManager_HandleEntries[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void destroy_HandleEntries()
{
    HandleEntry_142bdfee0* entry = &BSPointerHandleManager_HandleEntries[0x200000];
    for (int32_t i = 0x1FFFFF; i >= 0; --i)
    {
        --entry;
        BSHandleRefObject* reference = entry->reference;
        if (reference)
        {
            if (((_InterlockedExchangeAdd(&reference->refCount, -1) - 1) & 0x3FF) == 0)
            {
                reference->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_142bdfee0

// @f4 0x142bdff60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdff70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdff70

// @f4 0x142bdff70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdff80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdff80
