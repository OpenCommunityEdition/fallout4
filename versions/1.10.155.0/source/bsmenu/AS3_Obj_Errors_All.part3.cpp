#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1422d0240
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::EOFError   as3_obj_errors_eoferror.cpp:37
namespace f4m_1422d0250 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Error_ctor(ConstructedObject* object);

extern const char DAT_142ee6800;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_errors_EOFError_ctor(ConstructedObject* object)
{
    fl_Error_ctor(object);
    object->vtable = &DAT_142ee6800;
    return object;
}
}   // namespace f4m_1422d0250

// @f4 0x1422d0270
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::IOError   as3_obj_errors_ioerror.cpp:37
namespace f4m_1422d0280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee67a0[];
void fl_Error_ctor(void*);

void* fl_errors_IOError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee67a0;
    return apArg1;
}
}   // namespace f4m_1422d0280

// @f4 0x1422d02a0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::IllegalOperationError   as3_obj_errors_illegaloperationerror.cpp:37
namespace f4m_1422d02b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee66e0[];
void fl_Error_ctor(void*);

void* fl_errors_IllegalOperationError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee66e0;
    return apArg1;
}
}   // namespace f4m_1422d02b0

// @f4 0x1422d02d0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::InvalidSWFError   as3_obj_errors_invalidswferror.cpp:37
namespace f4m_1422d02e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6740[];
void fl_Error_ctor(void*);

void* fl_errors_InvalidSWFError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee6740;
    return apArg1;
}
}   // namespace f4m_1422d02e0

// @f4 0x1422d0300
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::MemoryError   as3_obj_errors_memoryerror.cpp:37
namespace f4m_1422d0310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6860[];
void fl_Error_ctor(void*);

void* fl_errors_MemoryError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee6860;
    return apArg1;
}
}   // namespace f4m_1422d0310

// @f4 0x1422d0330
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::ScriptTimeoutError   as3_obj_errors_scripttimeouterror.cpp:37
namespace f4m_1422d0340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee68c0[];
void fl_Error_ctor(void*);

void* fl_errors_ScriptTimeoutError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee68c0;
    return apArg1;
}
}   // namespace f4m_1422d0340

// @f4 0x1422d0360
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::StackOverflowError   as3_obj_errors_stackoverflowerror.cpp:37
namespace f4m_1422d0370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6920[];
void fl_Error_ctor(void*);

void* fl_errors_StackOverflowError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee6920;
    return apArg1;
}
}   // namespace f4m_1422d0370

// @f4 0x1422d0390
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::~EOFError
namespace f4m_1422d03a0 {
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

struct __declspec(novtable) TraitsSub_1422d03a0 : public Traits {
    virtual ~TraitsSub_1422d03a0();
};

TraitsSub_1422d03a0::~TraitsSub_1422d03a0() {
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
}   // namespace f4m_1422d03a0

// @f4 0x1422d03f0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::~IOError
namespace f4m_1422d0400 {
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

struct __declspec(novtable) TraitsSub_1422d0400 : public Traits {
    virtual ~TraitsSub_1422d0400();
};

TraitsSub_1422d0400::~TraitsSub_1422d0400() {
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
}   // namespace f4m_1422d0400

// @f4 0x1422d0450
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::~IllegalOperationError
namespace f4m_1422d0460 {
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

struct __declspec(novtable) TraitsSub_1422d0460 : public Traits {
    virtual ~TraitsSub_1422d0460();
};

TraitsSub_1422d0460::~TraitsSub_1422d0460() {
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
}   // namespace f4m_1422d0460

// @f4 0x1422d04b0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::~InvalidSWFError
namespace f4m_1422d04c0 {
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

struct __declspec(novtable) TraitsSub_1422d04c0 : public Traits {
    virtual ~TraitsSub_1422d04c0();
};

TraitsSub_1422d04c0::~TraitsSub_1422d04c0() {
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
}   // namespace f4m_1422d04c0

// @f4 0x1422d0510
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::~MemoryError
namespace f4m_1422d0520 {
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

struct __declspec(novtable) TraitsSub_1422d0520 : public Traits {
    virtual ~TraitsSub_1422d0520();
};

TraitsSub_1422d0520::~TraitsSub_1422d0520() {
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
}   // namespace f4m_1422d0520

// @f4 0x1422d0570
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::~ScriptTimeoutError
namespace f4m_1422d0580 {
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

struct __declspec(novtable) TraitsSub_1422d0580 : public Traits {
    virtual ~TraitsSub_1422d0580();
};

TraitsSub_1422d0580::~TraitsSub_1422d0580() {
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
}   // namespace f4m_1422d0580

// @f4 0x1422d05d0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::~StackOverflowError
namespace f4m_1422d05e0 {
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

struct __declspec(novtable) TraitsSub_1422d05e0 : public Traits {
    virtual ~TraitsSub_1422d05e0();
};

TraitsSub_1422d05e0::~TraitsSub_1422d05e0() {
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
}   // namespace f4m_1422d05e0

// @f4 0x1422d0630
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::`scalar deleting destructor'
namespace f4m_1422d0640 {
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

Traits* target_1422d0640(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0640

// @f4 0x1422d06a0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::`scalar deleting destructor'
namespace f4m_1422d06b0 {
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

Traits* target_1422d06b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d06b0

// @f4 0x1422d0710
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::`scalar deleting destructor'
namespace f4m_1422d0720 {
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

Traits* target_1422d0720(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0720

// @f4 0x1422d0780
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::`scalar deleting destructor'
namespace f4m_1422d0790 {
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

Traits* target_1422d0790(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0790

// @f4 0x1422d07f0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::`scalar deleting destructor'
namespace f4m_1422d0800 {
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

Traits* target_1422d0800(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0800

// @f4 0x1422d0860
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::`scalar deleting destructor'
namespace f4m_1422d0870 {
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

Traits* target_1422d0870(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0870

// @f4 0x1422d08d0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::`scalar deleting destructor'
namespace f4m_1422d08e0 {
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

Traits* target_1422d08e0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d08e0
