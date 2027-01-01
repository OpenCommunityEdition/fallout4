#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmemory>
#include <xutility>
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425db2b0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,   memory.h:734
namespace f4m_1425db2c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db2c0

// @f4 0x1425db2e0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >   memory.h:734
namespace f4m_1425db2f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db2f0

// @f4 0x1425db310
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425db320 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db320

// @f4 0x1425db340
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425db350 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db350

// @f4 0x1425db370
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>   memory.h:522
namespace f4m_1425db380 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db380

// @f4 0x1425db3a0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >   memory.h:522
namespace f4m_1425db3b0 {
// Object with a virtual destructor, allocated through the library's allocator hooks.
class HookedObject
{
public:
    virtual ~HookedObject();
};

// The library's free hook.
extern void (*DAT_1465a34c0)(void* memory);

// Destroys the object and returns its memory through the free hook.
void impl_Memory_Deleter_4(HookedObject* object)
{
    if (object)
    {
        object->~HookedObject();
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db3b0

// @f4 0x1425db3f0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSP   memory.h:571
namespace f4m_1425db400 {
typedef void* (*BNetAllocFn)(size_t);
extern BNetAllocFn impl_Memory_s_allocator;   // bnet allocation hook

namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {
class HttpResponseInfo;
namespace CMS { class Message; }
namespace _impl {
template <class T>
class StdAllocator {
};
template <class T, int N, int G, class A>
class FixedVector {
};
}
template <class T>
class UniquePtr {
};

class BaseCallback {
public:
    virtual ~BaseCallback();
};

template <class T, class S>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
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
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
};

template <class CB, class L>
class CallbackBind : public CB {
public:
    CallbackBind(const CallbackBind& other) : CB(other), m_listener(other.m_listener), m_fct(other.m_fct) {}
    virtual ~CallbackBind();
    L* m_listener;    // 458
    void* m_fct;      // 460
};

namespace _impl {
class Memory {
public:
    template <class T, class A>
    static T* New(A arg1);
};
}
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> MessageCallback;
typedef bnet::CallbackBind<MessageCallback, BSPlatform::BSCoreServicesManager> MessageCallbackBind;

// src: PC_PDB_2019 0x1425db400
template <>
MessageCallbackBind* bnet::_impl::Memory::New<MessageCallbackBind, const MessageCallbackBind&>(const MessageCallbackBind& arg1) {
    return new (impl_Memory_s_allocator(sizeof(MessageCallbackBind))) MessageCallbackBind(arg1);
}
}   // namespace f4m_1425db400

// @f4 0x1425db470
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSP   memory.h:571
namespace f4m_1425db480 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143049518[];
    extern void* DAT_143049550[];
}

struct _1425db480_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425db480_MovePair(_1425db480_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425db480_Sub1 {
    uint64_t m00;
    _1425db480_Sub1() : m00((uint64_t)-1) {}
};

struct _1425db480_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425db480_Sub2() : m00(0), m08(0) {}
};

struct _1425db480_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425db480_MovePair mp;
    uint64_t p28;
    _1425db480_Sub1 s1;
    uint8_t pad38[8];
    _1425db480_Sub2 s2;
    uint8_t pad50[0x200];
    _1425db480_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1425db480_Base(_1425db480_Base& o)
        : vtbl(DAT_143049518), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425db480_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425db480_CallbackWrapper : public _1425db480_Base {
    _1425db480_Tail tail;

    _1425db480_CallbackWrapper(_1425db480_CallbackWrapper& o)
        : _1425db480_Base(o)
    {
        vtbl = DAT_143049550;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425db480_CallbackWrapper* MoveClone();
};

_1425db480_CallbackWrapper* _1425db480_CallbackWrapper::MoveClone() {
    return new _1425db480_CallbackWrapper(*this);
}
}   // namespace f4m_1425db480
