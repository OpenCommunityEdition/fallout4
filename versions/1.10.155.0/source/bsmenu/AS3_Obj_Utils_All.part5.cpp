#include "f4_common.h"
#include <new>
#include <cstdint>
#include <string.h>

// @f4 0x14229f210
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:1260
namespace f4m_14229f220 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ee2010;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_utils_ByteArray_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ee2010;
    return object;
}
}   // namespace f4m_14229f220

// @f4 0x14229f240
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:1162
namespace f4m_14229f250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
};

extern unsigned char DAT_142ee2070[];
void AS3_Class_ctor(void*);

void* fl_utils_ByteArray_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee2070;
    apArg1->m50 = 3;
    return apArg1;
}
}   // namespace f4m_14229f250

// @f4 0x14229f3c0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::Dictionary   as3_obj_utils_dictionary.cpp:153
namespace f4m_14229f3d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char DAT_142ee2220[];
void fl_Object_ctor_3(void*);

void* fl_utils_Dictionary_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee2220;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_14229f3d0

// @f4 0x14229f3f0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::Endian   as3_obj_utils_endian.cpp:57
namespace f4m_14229f400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee23a0[];
void fl_Object_ctor(void*);

void* fl_utils_Endian_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee23a0;
    return apArg1;
}
}   // namespace f4m_14229f400

// @f4 0x14229f420
// Scaleform::GFx::AS3::Classes::fl_utils::Endian::Endian   as3_obj_utils_endian.cpp:37
namespace f4m_14229f430 {
extern uint8_t DAT_142ee2400[];
extern void AS3_Class_ctor(void);

uint64_t * fl_utils_Endian_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee2400);
  argument1[10] = (uint64_t)"bigEndian";
  argument1[0xb] = (uint64_t)"littleEndian";
  return argument1;
}
}   // namespace f4m_14229f430

// @f4 0x14229f460
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::IDataInput   as3_obj_utils_idatainput.cpp:88
namespace f4m_14229f470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee24d0[];
void fl_Object_ctor(void*);

void* fl_utils_IDataInput_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee24d0;
    return apArg1;
}
}   // namespace f4m_14229f470

// @f4 0x14229f490
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataOutput::IDataOutput   as3_obj_utils_idataoutput.cpp:82
namespace f4m_14229f4a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2530[];
void fl_Object_ctor(void*);

void* fl_utils_IDataOutput_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2530;
    return apArg1;
}
}   // namespace f4m_14229f4a0

// @f4 0x14229f4c0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::IExternalizable   as3_obj_utils_iexternalizable.cpp:55
namespace f4m_14229f4d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2590[];
void fl_Object_ctor(void*);

void* fl_utils_IExternalizable_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2590;
    return apArg1;
}
}   // namespace f4m_14229f4d0

// @f4 0x14229f520
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::Proxy   as3_obj_utils_proxy.cpp:586
namespace f4m_14229f530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2710[];
void fl_Object_ctor(void*);

void* fl_utils_Proxy_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2710;
    return apArg1;
}
}   // namespace f4m_14229f530

// @f4 0x14229f550
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::Proxy   as3_obj_utils_proxy.cpp:564
namespace f4m_14229f560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2690[];
void fl_Object_ctor_2(void*);

void* fl_utils_Proxy_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee2690;
    return apArg1;
}
}   // namespace f4m_14229f560

// @f4 0x14229f580
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::Proxy   as3_obj_utils_proxy.cpp:74
namespace f4m_14229f590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char DAT_142ee25f0[];
void fl_Object_ctor_3(void*);

void* fl_utils_Proxy_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee25f0;
    apArg1->m40 = -1;
    apArg1->m48 = -1;
    apArg1->m50 = -1;
    apArg1->m58 = -1;
    apArg1->m60 = -1;
    return apArg1;
}
}   // namespace f4m_14229f590

// @f4 0x14229f5d0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::Timer   as3_obj_utils_timer.cpp:255
namespace f4m_14229f5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2960[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_utils_Timer_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ee2960;
    return apArg1;
}
}   // namespace f4m_14229f5e0

// @f4 0x14229f600
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer::Timer   as3_obj_utils_timer.cpp:233
namespace f4m_14229f610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee28e0[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_utils_Timer_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee28e0;
    return apArg1;
}
}   // namespace f4m_14229f610

// @f4 0x14229f630
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::Timer   as3_obj_utils_timer.cpp:59
namespace f4m_14229f640 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142ee2840[];
void fl_events_EventDispatcher_ctor_3(void*);

void* fl_utils_Timer_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee2840;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_14229f640

// @f4 0x14229f900
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::~ByteArray
namespace f4m_14229f910 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229f910 : public Traits {
    virtual ~TraitsSub_14229f910();
};

TraitsSub_14229f910::~TraitsSub_14229f910() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229f910

// @f4 0x14229fa20
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::~Dictionary   as3_obj_utils_dictionary.cpp:161
namespace f4m_14229fa30 {
extern "C" void* DAT_142ee2220;
extern "C" void AS3_Instance_dtor(void*);

namespace Scaleform
{
    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF {};
        struct NodeAltHashF {};
    };

    template <class T, int SID>
    struct AllocatorLH {};

    template <class T, class HashF>
    class HashsetCachedNodeEntry {};

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                struct HashFunctor {};
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    class Dictionary
                    {
                    public:
                        void* vptr;
                        unsigned char m_pad0[64 - sizeof(void*)];
                        bool WeakKeys;
                        HashSetBase<
                            HashNode<Value, Value, Value::HashFunctor>,
                            HashNode<Value, Value, Value::HashFunctor>::NodeHashF,
                            HashNode<Value, Value, Value::HashFunctor>::NodeAltHashF,
                            AllocatorLH<Value, 2>,
                            HashsetCachedNodeEntry<
                                HashNode<Value, Value, Value::HashFunctor>,
                                HashNode<Value, Value, Value::HashFunctor>::NodeHashF
                            >
                        > ValueH;
                    };
                }
            }
        }
    }
}

extern "C" void fl_utils_Dictionary_dtor(Scaleform::GFx::AS3::Instances::fl_utils::Dictionary* self)
{
    self->vptr = &DAT_142ee2220;
    self->ValueH.~HashSetBase();
    AS3_Instance_dtor(self);
}
}   // namespace f4m_14229fa30

// @f4 0x14229fa50
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::~Endian
namespace f4m_14229fa60 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fa60 : public Traits {
    virtual ~TraitsSub_14229fa60();
};

TraitsSub_14229fa60::~TraitsSub_14229fa60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fa60

// @f4 0x14229fac0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::~IDataInput
namespace f4m_14229fad0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fad0 : public Traits {
    virtual ~TraitsSub_14229fad0();
};

TraitsSub_14229fad0::~TraitsSub_14229fad0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fad0

// @f4 0x14229fb20
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataOutput::~IDataOutput
namespace f4m_14229fb30 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fb30 : public Traits {
    virtual ~TraitsSub_14229fb30();
};

TraitsSub_14229fb30::~TraitsSub_14229fb30() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fb30

// @f4 0x14229fb80
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::~IExternalizable
namespace f4m_14229fb90 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fb90 : public Traits {
    virtual ~TraitsSub_14229fb90();
};

TraitsSub_14229fb90::~TraitsSub_14229fb90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fb90

// @f4 0x14229fbe0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::~Proxy
namespace f4m_14229fbf0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fbf0 : public Traits {
    virtual ~TraitsSub_14229fbf0();
};

TraitsSub_14229fbf0::~TraitsSub_14229fbf0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fbf0

// @f4 0x14229fc60
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::~Timer
namespace f4m_14229fc70 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fc70 : public Traits {
    virtual ~TraitsSub_14229fc70();
};

TraitsSub_14229fc70::~TraitsSub_14229fc70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fc70

// @f4 0x14229fcd0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::~Timer
namespace f4m_14229fce0 {
struct Object_14229fce0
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
    void* unk68;
};

void Scaleform_RefCountImpl_Release(void* ptr);
void fl_events_EventDispatcher_dtor(Object_14229fce0* self);

void fl_utils_Timer_dtor(Object_14229fce0* self)
{
    if (self->unk68)
        Scaleform_RefCountImpl_Release(self->unk68);
    fl_events_EventDispatcher_dtor(self);
}
}   // namespace f4m_14229fce0

// @f4 0x14229ffd0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::`scalar deleting destructor'
namespace f4m_14229ffe0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14229ffe0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14229ffe0

// @f4 0x1422a01c0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::`scalar deleting destructor'
namespace f4m_1422a01d0 {
extern void* DAT_142ee2220;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(void* object);
void AS3_Instance_dtor(void* object);

struct Object_1422a01d0
{
    void* vtable;              
    char unk08[0x40];
    void* unk48;               
};

Object_1422a01d0* fl_utils_Dictionary_scalar_deleting_destructor_2(Object_1422a01d0* self, int flags)
{
    self->vtable = &DAT_142ee2220;
    Scaleform_HashSetBase_dtor(&self->unk48);
    AS3_Instance_dtor(self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        typedef void (*FreeFn)(void*, void*);
        ((FreeFn)vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_1422a01d0

// @f4 0x1422a0210
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::`scalar deleting destructor'
namespace f4m_1422a0220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void AS3_Traits_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_utils_Endian_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0220

// @f4 0x1422a0280
// Scaleform::GFx::AS3::Classes::fl_utils::Endian::`scalar deleting destructor'
namespace f4m_1422a0290 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_utils_Endian_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0290

// @f4 0x1422a02c0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::`scalar deleting destructor'
namespace f4m_1422a02d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a02d0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a02d0

// @f4 0x1422a03a0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::`scalar deleting destructor'
namespace f4m_1422a03b0 {
// Scaleform types (not in shared headers yet)

struct Scaleform__Memory__Heap {
    void *vtable;
};
extern "C" Scaleform__Memory__Heap *Scaleform_Memory_pGlobalHeap;

struct Scaleform__GFx__AS3__RefCountBaseGC {
    char pad0[0x20];
    unsigned int RefCount;  // offset 0x20
};

struct Scaleform__GFx__AS3__Traits {
    char pad0[0xC8];
    void *pObject;  // offset 0xC8
};

void AS3_Traits_dtor(Scaleform__GFx__AS3__Traits *thisptr);  // Traits::~Traits
void AS3_RefCountBaseGC_ReleaseInternal(Scaleform__GFx__AS3__RefCountBaseGC *thisptr);  // ReleaseInternal

struct Scaleform__GFx__AS3__ClassTraits__fl_utils__IExternalizable : Scaleform__GFx__AS3__Traits {
};

void *fl_utils_IExternalizable_scalar_deleting_destructor(Scaleform__GFx__AS3__ClassTraits__fl_utils__IExternalizable *thisptr, int flags) {
    void *pObject = thisptr->pObject;
    if (pObject != nullptr) {
        if (((unsigned char)pObject & 1) != 0) {
            thisptr->pObject = (void *)((char *)pObject - 1);
        } else {
            unsigned int refCount = ((Scaleform__GFx__AS3__RefCountBaseGC *)pObject)->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                ((Scaleform__GFx__AS3__RefCountBaseGC *)pObject)->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal((Scaleform__GFx__AS3__RefCountBaseGC *)pObject);
            }
        }
    }
    AS3_Traits_dtor(thisptr);
    if ((flags & 1) != 0) {
        void **vftable = *(void ***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void *, void *))vftable[0x60 / 8])(Scaleform_Memory_pGlobalHeap, thisptr);
    }
    return thisptr;
}
}   // namespace f4m_1422a03b0

// @f4 0x1422a0410
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::`scalar deleting destructor'
namespace f4m_1422a0420 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a0420(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a0420

// @f4 0x1422a0480
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::`scalar deleting destructor'
namespace f4m_1422a0490 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_utils_Proxy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0490

// @f4 0x1422a04c0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::`scalar deleting destructor'
namespace f4m_1422a04d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void*, int);

void* fl_utils_Proxy_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a04d0

// @f4 0x1422a0500
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::`scalar deleting destructor'
namespace f4m_1422a0510 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a0510(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a0510

// @f4 0x1422a0570
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer::`scalar deleting destructor'
namespace f4m_1422a0580 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_utils_Timer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0580

// @f4 0x1422a05b0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::`scalar deleting destructor'
namespace f4m_1422a05c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void*, int);
void fl_events_EventDispatcher_dtor(void*);

void* fl_utils_Timer_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68, apArg2);
    }
    fl_events_EventDispatcher_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a05c0

// @f4 0x1422a0600
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::AS3Constructor   as3_obj_utils_dictionary.cpp:382
namespace f4m_1422a0610 {
extern uint64_t AS3_Value_Convert2Boolean(uint64_t);

void fl_utils_Dictionary_AS3Constructor(int64_t argument1,int argument2,uint64_t argument3)
{
  char value1;

  if ((argument2 != 0) && (value1 = (char)AS3_Value_Convert2Boolean((uint64_t)(argument3)), value1 != '\0')) {
    *(uint8_t *)(argument1 + 0x40) = 1;
  }
  return;
}
}   // namespace f4m_1422a0610

// @f4 0x1422a1010
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EOFError   as3_obj_utils_bytearray.cpp:837
namespace f4m_1422a1020 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			namespace Instances
			{
				namespace fl_utils
				{
					class ByteArray
					{
					public:
						CheckResult EOFError();

					protected:
						void ThrowEOFError();

					public:
						uint8_t unk00[0x44];
						uint32_t Position;  // 44
						uint8_t unk48[0x10];
						size_t Length;      // 58
					};

					// src: PC_PDB_2019 0x1422a1020
					CheckResult ByteArray::EOFError()
					{
						if (Position >= Length) {
							ThrowEOFError();
							return true;
						}
						return false;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422a1020

// @f4 0x1422a45a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Set   as3_obj_utils_bytearray.cpp:975
namespace f4m_1422a45b0 {
struct ByteArray_1422a45b0 {
    uint8_t unk00[0x48];   
    uint32_t capacity;     
    uint32_t pad4c;        
    uint8_t* data;         
};

void fl_utils_ByteArray_Resize(ByteArray_1422a45b0* array, uint32_t newCount);

void fl_utils_ByteArray_Set(ByteArray_1422a45b0* array, uint32_t index, uint8_t value)
{
    if (index >= array->capacity)
        fl_utils_ByteArray_Resize(array, index + 1);

    array->data[index] = value;
}
}   // namespace f4m_1422a45b0

// @f4 0x1422a45e0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Set   as3_obj_utils_bytearray.cpp:983
namespace f4m_1422a45f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x44];
    int m44; // +0x44
};

void fl_utils_ByteArray_Write(Object*);

void fl_utils_ByteArray_Set_2(Object* apArg1)
{
    apArg1->m44 = 0;
    fl_utils_ByteArray_Write(apArg1);
    apArg1->m44 = 0;
}
}   // namespace f4m_1422a45f0

// @f4 0x1422a46f0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::SetProperty   as3_obj_utils_dictionary.cpp:287
namespace f4m_1422a4700 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, int);
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* fl_utils_Dictionary_SetProperty(Object* apArg1, Object3* apArg2, Object2* apArg3, void* apArg4)
{
    apArg1->vf14(&apArg3->m10, apArg4, 0);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422a4700

// @f4 0x1422a50d0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::currentCountGet   as3_obj_utils_timer.cpp:65
namespace f4m_1422a50e0 {
struct Data_1422a50e0 { unsigned char unknown[0x50]; unsigned value; };
struct Binding_1422a50e0 { unsigned char unknown[0x5c]; unsigned fallback; unsigned char gap[8]; Data_1422a50e0* data; };

void fl_utils_Timer_currentCountGet(const Binding_1422a50e0* self, unsigned* result)
{
    *result = self->data ? self->data->value : self->fallback;
}
}   // namespace f4m_1422a50e0

// @f4 0x1422a50f0
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::defaultObjectEncodingGet   as3_obj_utils_bytearray.cpp:1179
namespace f4m_1422a5100 {
struct Record_1422a5100
{
    unsigned char unknown[0x50];
    unsigned value;
};

void fl_utils_ByteArray_defaultObjectEncodingGet(const Record_1422a5100* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a5100

// @f4 0x1422a5190
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::delayGet   as3_obj_utils_timer.cpp:75
namespace f4m_1422a51a0 {
struct Record_1422a51a0
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void fl_utils_Timer_delayGet(const Record_1422a51a0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a51a0

// @f4 0x1422a51a0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::delaySet   as3_obj_utils_timer.cpp:82
namespace f4m_1422a51b0 {
struct Record_1422a51b0
{
    unsigned char unknown[0x60];
    double value;
};

void fl_utils_Timer_delaySet(Record_1422a51b0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422a51b0

// @f4 0x1422a5600
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::lengthGet   as3_obj_utils_bytearray.cpp:234
namespace f4m_1422a5610 {
struct Record_1422a5610
{
    unsigned char unknown[0x48];
    unsigned value;
};

void fl_utils_ByteArray_lengthGet(const Record_1422a5610* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a5610

// @f4 0x1422a5610
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::lengthSet   as3_obj_utils_bytearray.cpp:241
namespace f4m_1422a5620 {
void fl_utils_ByteArray_Resize(void*, int, int);

void fl_utils_ByteArray_lengthSet(void* apArg1, void* apArg2, int apArg3)
{
    fl_utils_ByteArray_Resize(apArg1, apArg3, apArg3);
}
}   // namespace f4m_1422a5620

// @f4 0x1422a56a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::positionGet   as3_obj_utils_bytearray.cpp:266
namespace f4m_1422a56b0 {
struct Record_1422a56b0
{
    unsigned char unknown[0x44];
    unsigned value;
};

void fl_utils_ByteArray_positionGet(const Record_1422a56b0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a56b0

// @f4 0x1422a56b0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::positionSet   as3_obj_utils_bytearray.cpp:272
namespace f4m_1422a56c0 {
struct Record_1422a56c0
{
    unsigned char unknown[0x44];
    unsigned value;
};

void fl_utils_ByteArray_positionSet(Record_1422a56c0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1422a56c0

// @f4 0x1422a5f90
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUTFBytes   as3_obj_utils_bytearray.cpp:495
namespace f4m_1422a5fa0 {
void fl_utils_ByteArray_ReadUTFBytes(void*, void*, void*, int);

void fl_utils_ByteArray_readUTFBytes(void* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    fl_utils_ByteArray_ReadUTFBytes(apArg1, &tmp, apArg2, apArg3);
}
}   // namespace f4m_1422a5fa0

// @f4 0x1422a60a0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::repeatCountGet   as3_obj_utils_timer.cpp:89
namespace f4m_1422a60b0 {
struct Record_1422a60b0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void fl_utils_Timer_repeatCountGet(const Record_1422a60b0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a60b0

// @f4 0x1422a60b0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::repeatCountSet   as3_obj_utils_timer.cpp:96
namespace f4m_1422a60c0 {
struct Record_1422a60c0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void fl_utils_Timer_repeatCountSet(Record_1422a60c0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1422a60c0

// @f4 0x1422a6130
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::runningGet   as3_obj_utils_timer.cpp:103
namespace f4m_1422a6140 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void fl_utils_Timer_runningGet(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m68 != 0)
    {
        if (apArg1->m68->vf3(apArg2) != 0)
        {
            apArg2->m0 = 1;
            return;
        }
    }
    apArg2->m0 = 0;
}
}   // namespace f4m_1422a6140

// @f4 0x1422a66b0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeBoolean   as3_obj_utils_bytearray.cpp:580
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace f4m_1422a66c0 {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void fl_utils_ByteArray_writeBoolean(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, bool value)
{
    self->WriteValue(value);
}
}   // namespace f4m_1422a66c0
#pragma pop_macro("F4_BYTE_ARRAY_DECL")
