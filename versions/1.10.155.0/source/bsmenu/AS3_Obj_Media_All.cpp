#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1423b8ce0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423b8cf0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592628;
extern void (*AS3_ThunkFunc1_Method)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method(DAT_146592628 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b8cf0

// @f4 0x1423b8d70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,6,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b8d80 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b8d80(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b8d80

// @f4 0x1423b8de0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,7,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423b8df0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592648;
extern void (*AS3_ThunkFunc1_Method_2)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_2(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_2(DAT_146592648 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b8df0

// @f4 0x1423b8e70
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::MakeClassTraits   as3_obj_media_soundmixer.cpp:88
namespace f4m_1423b8e80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_media_SoundMixerCI;
extern const void* const DAT_142f07920[];
extern const void* const DAT_142f07980[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f07920;
    }
    static Pickable<SoundMixer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundMixer;
}}

namespace Classes { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(ClassTraits::fl_media::SoundMixer& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f07980;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05a90 (TypeInfo "SoundMixer", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundMixer> ClassTraits::fl_media::SoundMixer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundMixer> ctr(new (mh) SoundMixer(vm, AS3_fl_media_SoundMixerCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::SoundMixer> itr(static_cast<InstanceTraits::fl_media::SoundMixer*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_media_SoundMixerCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::SoundMixer> cl(new (mh) Classes::fl_media::SoundMixer(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423b8e80

// @f4 0x1423b8f60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,8,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b8f70 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_2;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b8f70(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_2)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b8f70

// @f4 0x1423b8fd0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,9,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423b8fe0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592668;
extern void (*AS3_ThunkFunc1_Method_3)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_3(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_3(DAT_146592668 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b8fe0

// @f4 0x1423b9060
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::MakeClassTraits   as3_obj_media_soundtransform.cpp:255
namespace f4m_1423b9070 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_media_SoundTransformCI;
extern const void* const DAT_142f070e0[];
extern const void* const DAT_142f07060[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f070e0;
    }
    static Pickable<SoundTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f07060;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f068f0 (TypeInfo "SoundTransform", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundTransform> ClassTraits::fl_media::SoundTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundTransform> ctr(new (mh) SoundTransform(vm, AS3_fl_media_SoundTransformCI));
    Pickable<InstanceTraits::fl_media::SoundTransform> itr(new (mh) InstanceTraits::fl_media::SoundTransform(vm, AS3_fl_media_SoundTransformCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b9070

// @f4 0x1423b9140
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,10,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b9150 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_3;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9150(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_3)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9150

// @f4 0x1423b91b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,11,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423b91c0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592688;
extern void (*AS3_ThunkFunc1_Method_4)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_4(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_4(DAT_146592688 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b91c0

// @f4 0x1423b9240
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423b9250 {
extern int DAT_1465924e8;
extern void (*AS3_ThunkFunc0_Method_4)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_4(static_cast<long long>(DAT_1465924e8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423b9250

// @f4 0x1423b92b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,1,long>::Func   as3_marshalling.h:2626
namespace f4m_1423b92c0 {
extern int DAT_1465924f8;
extern void (*AS3_ThunkFunc0_Method_5)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_2(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_5(static_cast<long long>(DAT_1465924f8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423b92c0

// @f4 0x1423b9320
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> >::Func   as3_marshalling.h:2626
namespace f4m_1423b9330 {
struct RefObject_1423b9330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder_1423b9330
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context_1423b9330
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
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject_1423b9330** out);

extern LookupFn AS3_ThunkFunc0_Method_6;
extern int32_t DAT_146592508;

void AS3_Value_AssignUnsafe(void* target, RefObject_1423b9330* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject_1423b9330* obj);

static inline void ReleaseRef(RefObject_1423b9330* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_3(void* unused, Context_1423b9330* ctx, Holder_1423b9330* holder, void* target)
{
    struct Locals_1423b9330
    {
        Context_1423b9330* ctx;
        void* target;
        RefObject_1423b9330* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_6(holder->unk10 + DAT_146592508, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject_1423b9330* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423b9330

// @f4 0x1423b93d0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::MakeClassTraits   as3_obj_media_soundchannel.cpp:211
namespace f4m_1423b93e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_EventDispatcher_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_media_SoundChannelCI;
extern const void* const DAT_142f07260[];
extern const void* const DAT_142f071e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f07260;
    }
    static Pickable<SoundChannel> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor_2(this, vm, ci);
        vtable = DAT_142f071e0;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundChannel;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05e30 (TypeInfo "SoundChannel", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundChannel> ClassTraits::fl_media::SoundChannel::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundChannel> ctr(new (mh) SoundChannel(vm, AS3_fl_media_SoundChannelCI));
    Pickable<InstanceTraits::fl_media::SoundChannel> itr(new (mh) InstanceTraits::fl_media::SoundChannel(vm, AS3_fl_media_SoundChannelCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b93e0

// @f4 0x1423b94b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423b94c0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423b94c0
{
    virtual ~NativeBaseA_1423b94c0();
};

struct NativeBaseB_1423b94c0
{
    virtual ~NativeBaseB_1423b94c0();
};

struct NativeTarget_1423b94c0 : NativeBaseA_1423b94c0, NativeBaseB_1423b94c0
{
};

extern void (NativeTarget_1423b94c0::*AS3_ThunkFunc0_Method_7)(bool& result);

struct CallState_1423b94c0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423b94c0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423b94c0* target;  // 0x10
};

struct ResultValue_1423b94c0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423b94c0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423b94c0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423b94c0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423b94c0* state;
    ResultSlot_1423b94c0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_4(void* self, CallState_1423b94c0* state, CallArgs_1423b94c0* args, ResultSlot_1423b94c0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_7)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423b94c0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423b94c0(flag);
    }
}
}   // namespace f4m_1423b94c0

// @f4 0x1423b9520
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b9530 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_8;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9530(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_8)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9530

// @f4 0x1423b9590
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,5,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423b95a0 {
extern void (*AS3_ThunkFunc0_Method_9)(void* target, void* slot);
extern int32_t DAT_146592538;

void AS3_Value_AssignUnsafe_2(void* target, void* slot);
void GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void AS3_ThunkFunc0_Func_5(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_9(anchor + DAT_146592538, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423b95a0

// @f4 0x1423b9600
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,6,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423b9610 {
extern int DAT_146592548;
extern void (*AS3_ThunkFunc0_Method_10)(void*, void*);

void AS3_ThunkFunc0_Func_6(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_10(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592548, apD);
}
}   // namespace f4m_1423b9610

// @f4 0x1423b9620
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_media::Sound,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *,Scaleform::GFx::AS3::Instances:   as3_marshalling.h:2653
namespace f4m_1423b9630 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146592558;
extern void (*AS3_ThunkFunc2_Method)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method(data + DAT_146592558, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_1423b9630

// @f4 0x1423b97e0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::MakeClassTraits   as3_obj_media_sound.cpp:370
namespace f4m_1423b97f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_EventDispatcher_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_media_SoundCI;
extern const void* const DAT_142f073e0[];
extern const void* const DAT_142f07360[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f073e0;
    }
    static Pickable<Sound> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor_2(this, vm, ci);
        vtable = DAT_142f07360;
    }
};
}}

namespace Classes { namespace fl_media {
class Sound;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05fb0 (TypeInfo "Sound", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Sound> ClassTraits::fl_media::Sound::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Sound> ctr(new (mh) Sound(vm, AS3_fl_media_SoundCI));
    Pickable<InstanceTraits::fl_media::Sound> itr(new (mh) InstanceTraits::fl_media::Sound(vm, AS3_fl_media_SoundCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b97f0

// @f4 0x1423b98c0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::MakeClassTraits   as3_obj_media_camera.cpp:123
namespace f4m_1423b98d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_events_EventDispatcher_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_media_CameraCI;
extern const void* const DAT_142f06be0[];
extern const void* const DAT_142f06c40[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f06be0;
    }
    static Pickable<Camera> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Camera;
}}

namespace Classes { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(ClassTraits::fl_media::Camera& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f06c40;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06708 (TypeInfo "Camera", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Camera> ClassTraits::fl_media::Camera::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Camera> ctr(new (mh) Camera(vm, AS3_fl_media_CameraCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Camera> itr(static_cast<InstanceTraits::fl_media::Camera*>(itrMemory ? fl_events_EventDispatcher_ctor_2(itrMemory, vm, AS3_fl_media_CameraCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Camera> cl(new (mh) Classes::fl_media::Camera(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423b98d0

// @f4 0x1423b99b0
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::MakeClassTraits   as3_obj_media_id3info.cpp:99
namespace f4m_1423b99c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_media_ID3InfoCI;
extern const void* const DAT_142f06e30[];
extern const void* const DAT_142f06db0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f06e30;
    }
    static Pickable<ID3Info> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f06db0;
    }
};
}}

namespace Classes { namespace fl_media {
class ID3Info;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06600 (TypeInfo "ID3Info", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::ID3Info> ClassTraits::fl_media::ID3Info::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ID3Info> ctr(new (mh) ID3Info(vm, AS3_fl_media_ID3InfoCI));
    Pickable<InstanceTraits::fl_media::ID3Info> itr(new (mh) InstanceTraits::fl_media::ID3Info(vm, AS3_fl_media_ID3InfoCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423b99c0

// @f4 0x1423b9a90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b9aa0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_11;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9aa0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_11)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9aa0

// @f4 0x1423b9b00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,1,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b9b10 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_12;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9b10(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_12)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9b10

// @f4 0x1423b9b70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b9b80 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_13;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9b80(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_13)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9b80

// @f4 0x1423b9be0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::Func   as3_marshalling.h:2626
namespace f4m_1423b9bf0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_14;
extern int32_t DAT_1465925a8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_7(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_14(holder->unk10 + DAT_1465925a8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423b9bf0

// @f4 0x1423b9c90
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::MakeClassTraits   as3_obj_media_soundloadercontext.cpp:89
namespace f4m_1423b9ca0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f07560[];
extern const void* const DAT_142f074e0[];
extern const ObjectDefinition AS3_fl_media_SoundLoaderContextCI;

void fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void fl_Object_ctor_2(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* fl_media_SoundLoaderContext_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::fl_media_SoundLoaderContext_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        fl_Object_ctor(newRoot, context, &AS3_fl_media_SoundLoaderContextCI);
        newRoot->dispatch = DAT_142f07560;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        fl_Object_ctor_2(child, context, &AS3_fl_media_SoundLoaderContextCI);
        child->dispatch = DAT_142f074e0;
    }
    else
        child = nullptr;
    ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace f4m_1423b9ca0

// @f4 0x1423b9e20
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,5,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423b9e30 {
extern int DAT_1465925c8;
extern void (*AS3_ThunkFunc0_Method_15)(void*, void*);

void AS3_ThunkFunc0_Func_8(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_15(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465925c8, apD);
}
}   // namespace f4m_1423b9e30

// @f4 0x1423b9e40
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::MakeClassTraits   as3_obj_media_microphone.cpp:115
namespace f4m_1423b9e50 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_events_EventDispatcher_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_media_MicrophoneCI;
extern const void* const DAT_142f06e90[];
extern const void* const DAT_142f06ef0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f06e90;
    }
    static Pickable<Microphone> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Microphone;
}}

namespace Classes { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(ClassTraits::fl_media::Microphone& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f06ef0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06890 (TypeInfo "Microphone", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Microphone> ClassTraits::fl_media::Microphone::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Microphone> ctr(new (mh) Microphone(vm, AS3_fl_media_MicrophoneCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Microphone> itr(static_cast<InstanceTraits::fl_media::Microphone*>(itrMemory ? fl_events_EventDispatcher_ctor_2(itrMemory, vm, AS3_fl_media_MicrophoneCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Microphone> cl(new (mh) Classes::fl_media::Microphone(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423b9e50

// @f4 0x1423b9f30
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423b9f40 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_16;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b9f40(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_16)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b9f40

// @f4 0x1423b9fa0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423b9fb0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_1465925e8;
extern void (*AS3_ThunkFunc1_Method_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_5(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_5(DAT_1465925e8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b9fb0

// @f4 0x1423ba030
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423ba040 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_17;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423ba040(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_17)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423ba040

// @f4 0x1423ba0a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423ba0b0 {
// Unknown purpose: computes a value, passes it through an optional list of modifiers, then hands it to a
// handler stored as a global pointer to member unless the owner's flag at +0xa8 is set.
class __multiple_inheritance Target;
struct Owner;

struct Holder {
    void* unk00;
    void* unk08;
    Target* target;
};

typedef void (Target::*Handler)(void* arg, double value);

extern Handler AS3_ThunkFunc1_Method_6;

double GFx_NumberUtil_NaN(void* context, Owner* owner, Holder* holder, void* arg);
void AS3_Value_Convert2Number(void* modifiers, uint32_t* count, double* value);

struct Params {
    Owner* owner;
    void* arg;
    double value;
};

void AS3_ThunkFunc1_Func_6(void* context, Owner* owner, Holder* holder, void* arg, uint32_t count, void* modifiers)
{
    Target* target = holder->target;
    Params params;
    params.value = GFx_NumberUtil_NaN(context, owner, holder, arg);
    params.owner = owner;
    params.arg = arg;
    if (count > 0) {
        AS3_Value_Convert2Number(modifiers, &count, &params.value);
    }
    bool disabled = *((bool*)owner + 0xa8);
    if (!disabled) {
        (target->*AS3_ThunkFunc1_Method_6)(params.arg, params.value);
    }
}
}   // namespace f4m_1423ba0b0

// @f4 0x1423ba130
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423ba140 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_18;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423ba140(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_18)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423ba140

// @f4 0x1423ba1a0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>   as3_value.h:712
namespace f4m_1423ba1b0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423ba1b0

// @f4 0x1423ba1c0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::Sound>   as3_value.h:712
namespace f4m_1423ba1d0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423ba1d0

// @f4 0x1423ba1e0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>   as3_value.h:712
namespace f4m_1423ba1f0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423ba1f0

// @f4 0x1423ba200
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>   as3_value.h:712
namespace f4m_1423ba210 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_4(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423ba210

// @f4 0x1423ba220
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>   as3_value.h:712
namespace f4m_1423ba230 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_5(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423ba230

// @f4 0x1423ba250
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1423ba260 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char AS3_fl_media_SoundLoaderContextTI[];

void AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void AS3_Value_ReleaseWeakRef(void* a_value);
void AS3_Value_ReleaseInternal(void* a_value);

void GFx_AS3_Convert(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue value;
    value.type = 0;
    value.objectInterface = 0;
    AS3_Impl_CoerceInternal(a_owner, AS3_fl_media_SoundLoaderContextTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) AS3_Value_ReleaseWeakRef(&value); else AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace f4m_1423ba260

// @f4 0x1423ba2b0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> >   as3_marshalling.h:1201
namespace f4m_1423ba2c0 {
// Releases a reference to an engine object.  src: reasoned name
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* object);

// Stores the object in a pending-reference record.  src: reasoned name
extern "C" void AS3_Value_AssignUnsafe(void* record, void* object);

// A reference-counted object: its count shares a word with flag bits at 0x20.
// src: reasoned name
struct RefObject {
    uint8_t pad00[0x20];
    uint32_t refCount;  // 0x20
};

// The slot holding the referenced object; the low bit may carry a tag.
// src: reasoned name
struct RefSlot {
    void* value;  // 0x00
};

// Bumps the object's count, hands it to the record and then drops the
// temporary reference again.  src: reasoned name
void RefSlot_Reset(void* record, RefSlot* slot)
{
    void* object = slot->value;
    if (object != NULL) {
        RefObject* ref = (RefObject*)object;
        ref->refCount = (ref->refCount + 1) & 0x8fbfffff;
    }

    AS3_Value_AssignUnsafe(record, object);

    if (object != NULL && ((uintptr_t)object & 1) == 0) {
        RefObject* ref = (RefObject*)object;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0) {
            ref->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}
}   // namespace f4m_1423ba2c0

// @f4 0x1423ba3e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>   as3_value.h:675
namespace f4m_1423ba3f0 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba3f0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423ba3f0 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_1423ba3f0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba3f0

// @f4 0x1423ba3f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::Sound>   as3_value.h:675
namespace f4m_1423ba400 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba400 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423ba400 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_1423ba400 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba400

// @f4 0x1423ba400
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>   as3_value.h:675
namespace f4m_1423ba410 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba410 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423ba410 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_1423ba410 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba410

// @f4 0x1423ba410
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>   as3_value.h:675
namespace f4m_1423ba420 {
struct ScriptValue;
struct ScriptObject;
struct ObjectPointer {
    ScriptObject* object;
    explicit ObjectPointer(ScriptObject* source) : object(source) {}
};

extern void AS3_Value_Pick(ScriptValue* value, ScriptObject* object);

void AS3_Value_Pick_5(ScriptValue* value, ObjectPointer object) {
    AS3_Value_Pick(value, object.object);
}
}   // namespace f4m_1423ba420

// @f4 0x1423ba420
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>   as3_value.h:675
namespace f4m_1423ba430 {
// AS3_Value_Pick_6: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba430 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423ba430 a_pred);

void AS3_Value_Pick_6(void* a_first, void* a_last, Less_1423ba430 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba430

// @f4 0x1423ba430
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>   as3_marshalling.h:2617
namespace f4m_1423ba440 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_media_SoundLoaderContextTI;

void GFx_AS3_ReadArg(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_media_SoundLoaderContextTI, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace f4m_1423ba440

// @f4 0x1423ba4a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_media   as3_marshalling.h:999
namespace f4m_1423ba4b0 {
struct Var_1423ba4b0
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void AS3_Impl_CoerceInternal(void* a, void* table, Var_1423ba4b0* out);
void AS3_Value_ReleaseWeakRef(Var_1423ba4b0* v);
void AS3_Value_ReleaseInternal(Var_1423ba4b0* v);
extern char AS3_fl_media_SoundLoaderContextTI;

void* Impl_Coerce_ctor(void* self, void* a, uint64_t* dst)
{
    Var_1423ba4b0 v;
    v.type = 0;
    v.value = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_media_SoundLoaderContextTI, &v);
    *dst = v.result;
    if ((int)(v.type & 0x1f) > 9)
    {
        if (v.IsHeap()) AS3_Value_ReleaseWeakRef(&v); else AS3_Value_ReleaseInternal(&v);
    }
    return self;
}
}   // namespace f4m_1423ba4b0

// @f4 0x1423ba520
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GF   as3_marshalling.h:683
namespace f4m_1423ba530 {
struct FUN_1423ba530_Entry {
    uint8_t base[0x20];
    uint32_t refCount;
};

struct FUN_1423ba530_Handle {
    FUN_1423ba530_Entry* entry;
};

void AS3_Value_AssignUnsafe(void* target, FUN_1423ba530_Entry* entry);
void AS3_RefCountBaseGC_ReleaseInternal(FUN_1423ba530_Entry* entry);

// Passes the handle's entry to the target and then drops the handle: tagged handles are untagged, pooled entries lose a reference.
void* Impl_ConvertUnsafe_ctor(void* result, void* target, FUN_1423ba530_Handle* handle)
{
    AS3_Value_AssignUnsafe(target, handle->entry);
    FUN_1423ba530_Entry* entry = handle->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            handle->entry = (FUN_1423ba530_Entry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            AS3_RefCountBaseGC_ReleaseInternal(entry);
        }
    }
    return result;
}
}   // namespace f4m_1423ba530

// @f4 0x1423ba660
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value,double>::UnboxArgV1<Scaleform::GFx::AS3::Value,double>   as3_marshalling.h:2268
namespace f4m_1423ba670 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Number(double& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.AS3_Value_Convert2Number(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<Value, double>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423ba670

// @f4 0x1423ba7c0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value,double,long>::UnboxArgV2<Scaleform::GFx::AS3::Value,double,long>   as3_marshalling.h:2342
namespace f4m_1423ba7d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Number(double& result) const;
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.AS3_Value_Convert2Number(out);
}

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<Value, double, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<double, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423ba7d0

// @f4 0x1423ba850
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value,double,long,Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::UnboxArgV3<Scaleform::GFx::AS3::Value,double,long,Scaleform::GFx::AS   as3_marshalling.h:2442
namespace f4m_1423ba860 {
// src: reasoned name
struct Result_1423ba860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_1423ba860 {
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
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_1423ba860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_1423ba860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_1423ba860 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_1423ba860* AS3_UnboxArgV2_ctor_2(Result_1423ba860* self, Context_1423ba860* context, void* arg3, uint32_t count, Frame_1423ba860* frame, Source_1423ba860* source);
void AS3_Impl_CoerceInternal(Context_1423ba860* context, const void* name, Variant_1423ba860* out, uint64_t* slot);
void AS3_Value_ReleaseWeakRef(Variant_1423ba860* variant);
void AS3_Value_ReleaseInternal(Variant_1423ba860* variant);
extern char AS3_fl_media_SoundTransformTI;

inline void Variant_1423ba860::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

Result_1423ba860* AS3_UnboxArgV3_ctor(Result_1423ba860* self, Context_1423ba860* context, void* arg3, uint32_t count, Frame_1423ba860* frame, Source_1423ba860* source)
{
    AS3_UnboxArgV2_ctor_2(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_1423ba860 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal(context, &AS3_fl_media_SoundTransformTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1423ba860

// @f4 0x1423ba920
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::Camera   as3_obj_media_camera.cpp:116
namespace f4m_1423ba930 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char DAT_142f06be0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_media_Camera_ctor(ConstructedObject* object)
{
    fl_events_EventDispatcher_ctor(object);
    object->vtable = &DAT_142f06be0;
    return object;
}
}   // namespace f4m_1423ba930

// @f4 0x1423ba950
// Scaleform::GFx::AS3::Classes::fl_media::Camera::Camera   as3_obj_media_camera.cpp:89
namespace f4m_1423ba960 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06c40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Camera_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Camera_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f06c40;
    return this;
}
}   // namespace f4m_1423ba960

// @f4 0x1423ba980
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::ID3Info   as3_obj_media_id3info.cpp:92
namespace f4m_1423ba990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06e30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_ID3Info_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_ID3Info_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f06e30;
    return this;
}
}   // namespace f4m_1423ba990

// @f4 0x1423ba9b0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::ID3Info   as3_obj_media_id3info.cpp:70
namespace f4m_1423ba9c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06db0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_ID3Info_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_ID3Info_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f06db0;
    return this;
}
}   // namespace f4m_1423ba9c0

// @f4 0x1423ba9e0
// Scaleform::GFx::AS3::Instances::fl_media::ID3Info::ID3Info   as3_obj_media_id3info.cpp:44
namespace f4m_1423ba9f0 {
extern "C" void fl_Object_ctor_3(void* self);
extern "C" float DAT_142f06d10;

struct Cls_1423ba9f0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

struct RefCounted_1423ba9f0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_1423ba9f0* fl_media_ID3Info_ctor_3(Cls_1423ba9f0* self)
{
    fl_Object_ctor_3(self);
    self->vtable = &DAT_142f06d10;

    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    void* p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk40 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk48 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk50 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk58 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk60 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk68 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk70 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    return self;
}
}   // namespace f4m_1423ba9f0

// @f4 0x1423baaf0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::Microphone   as3_obj_media_microphone.cpp:108
namespace f4m_1423bab00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06e90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Microphone_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Microphone_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f06e90;
    return this;
}
}   // namespace f4m_1423bab00

// @f4 0x1423bab20
// Scaleform::GFx::AS3::Classes::fl_media::Microphone::Microphone   as3_obj_media_microphone.cpp:84
namespace f4m_1423bab30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06ef0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Microphone_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Microphone_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f06ef0;
    return this;
}
}   // namespace f4m_1423bab30

// @f4 0x1423bab50
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::Sound   as3_obj_media_sound.cpp:363
namespace f4m_1423bab60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f073e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Sound_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Sound_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f073e0;
    return this;
}
}   // namespace f4m_1423bab60

// @f4 0x1423bab80
// Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound::Sound   as3_obj_media_sound.cpp:341
namespace f4m_1423bab90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07360[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Sound_ctor_2();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Sound_ctor_2()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f07360;
    return this;
}
}   // namespace f4m_1423bab90

// @f4 0x1423babb0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::Sound   as3_obj_media_sound.cpp:78
namespace f4m_1423babc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f072c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Sound_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Sound_ctor_3()
{
    fl_events_EventDispatcher_ctor_3(this);
    vftable = DAT_142f072c0;
    return this;
}
}   // namespace f4m_1423babc0

// @f4 0x1423babe0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::SoundChannel   as3_obj_media_soundchannel.cpp:204
namespace f4m_1423babf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07260[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundChannel_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundChannel_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f07260;
    return this;
}
}   // namespace f4m_1423babf0

// @f4 0x1423bac10
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel::SoundChannel   as3_obj_media_soundchannel.cpp:182
namespace f4m_1423bac20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f071e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundChannel_ctor_2();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundChannel_ctor_2()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f071e0;
    return this;
}
}   // namespace f4m_1423bac20

// @f4 0x1423bac40
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::SoundChannel   as3_obj_media_soundchannel.cpp:51
namespace f4m_1423bac50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07140[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundChannel_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundChannel_ctor_3()
{
    fl_events_EventDispatcher_ctor_3(this);
    vftable = DAT_142f07140;
    return this;
}
}   // namespace f4m_1423bac50

// @f4 0x1423bac70
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::SoundLoaderContext   as3_obj_media_soundloadercontext.cpp:82
namespace f4m_1423bac80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundLoaderContext_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundLoaderContext_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f07560;
    return this;
}
}   // namespace f4m_1423bac80

// @f4 0x1423baca0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext::SoundLoaderContext   as3_obj_media_soundloadercontext.cpp:60
namespace f4m_1423bacb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f074e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundLoaderContext_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundLoaderContext_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f074e0;
    return this;
}
}   // namespace f4m_1423bacb0

// @f4 0x1423bacd0
// Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext::SoundLoaderContext   as3_obj_media_soundloadercontext.cpp:39
namespace f4m_1423bace0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned char u48;
};
void fl_Object_ctor_3(Object* apThis);
extern void* DAT_142f07440[];

Object* fl_media_SoundLoaderContext_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f07440;
	apThis->u48 = 0;
	apThis->u40 = 0x408f400000000000;
	return apThis;
}
}   // namespace f4m_1423bace0

// @f4 0x1423bad10
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::SoundMixer   as3_obj_media_soundmixer.cpp:81
namespace f4m_1423bad20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07920[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundMixer_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundMixer_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f07920;
    return this;
}
}   // namespace f4m_1423bad20

// @f4 0x1423bad40
// Scaleform::GFx::AS3::Classes::fl_media::SoundMixer::SoundMixer   as3_obj_media_soundmixer.cpp:53
namespace f4m_1423bad50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07980[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundMixer_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundMixer_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f07980;
    return this;
}
}   // namespace f4m_1423bad50

// @f4 0x1423bad70
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::SoundTransform   as3_obj_media_soundtransform.cpp:248
namespace f4m_1423bad80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f070e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundTransform_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundTransform_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f070e0;
    return this;
}
}   // namespace f4m_1423bad80

// @f4 0x1423bada0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform::SoundTransform   as3_obj_media_soundtransform.cpp:226
namespace f4m_1423badb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07060[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundTransform_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundTransform_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f07060;
    return this;
}
}   // namespace f4m_1423badb0

// @f4 0x1423badd0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::SoundTransform   as3_obj_media_soundtransform.cpp:62
namespace f4m_1423bade0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06fc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundTransform_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundTransform_ctor_3()
{
    fl_Object_ctor_3(this);
    vftable = DAT_142f06fc0;
    return this;
}
}   // namespace f4m_1423bade0

// @f4 0x1423bae30
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>   as3_marshalling.h:2156
namespace f4m_1423bae40 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV0_dtor(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423bae40

// @f4 0x1423baf10
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::~Camera
namespace f4m_1423baf20 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_Camera_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423baf20

// @f4 0x1423baf80
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::~ID3Info
namespace f4m_1423baf90 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_ID3Info_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423baf90

// @f4 0x1423baff0
// Scaleform::GFx::AS3::Instances::fl_media::ID3Info::~ID3Info
namespace f4m_1423bb000 {
struct CountedRep {
    void* field00;
    void* field08;
    void* field10;
    int32_t refCount;
};

struct HolderOfReps {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    CountedRep* rep40;
    CountedRep* rep48;
    CountedRep* rep50;
    CountedRep* rep58;
    CountedRep* rep60;
    CountedRep* rep68;
    CountedRep* rep70;
};

void GFx_ASStringNode_ReleaseNode(CountedRep* rep);
void AS3_Instance_dtor(HolderOfReps* self);

void fl_media_ID3Info_dtor_2(HolderOfReps* self)
{
    {
        CountedRep* rep = self->rep70;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep68;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep60;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep58;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep50;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep48;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep40;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    AS3_Instance_dtor(self);
}
}   // namespace f4m_1423bb000

// @f4 0x1423bb070
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::~Microphone
namespace f4m_1423bb080 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_Microphone_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb080

// @f4 0x1423bb0e0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::~Sound
namespace f4m_1423bb0f0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_Sound_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb0f0

// @f4 0x1423bb160
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::~SoundChannel
namespace f4m_1423bb170 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundChannel_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb170

// @f4 0x1423bb1e0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::~SoundLoaderContext
namespace f4m_1423bb1f0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundLoaderContext_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb1f0

// @f4 0x1423bb260
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::~SoundMixer
namespace f4m_1423bb270 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundMixer_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb270

// @f4 0x1423bb2d0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::~SoundTransform
namespace f4m_1423bb2e0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundTransform_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb2e0

// @f4 0x1423bb350
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::`scalar deleting destructor'
namespace f4m_1423bb360 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_Camera_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb360

// @f4 0x1423bb3c0
// Scaleform::GFx::AS3::Classes::fl_media::Camera::`scalar deleting destructor'
namespace f4m_1423bb3d0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_media_Camera_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb3d0

// @f4 0x1423bb400
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::`scalar deleting destructor'
namespace f4m_1423bb410 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* fl_media_ID3Info_scalar_deleting_destructor(unsigned deleteFlags);
};

void AS3_Traits_dtor(ScriptObject* object);

ScriptObject* ScriptObject::fl_media_ID3Info_scalar_deleting_destructor(unsigned deleteFlags)
{
    retainedObject.Release();
    AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423bb410

// @f4 0x1423bb470
// Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::`scalar deleting destructor'
namespace f4m_1423bb480 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb480(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb480

// @f4 0x1423bb4b0
// Scaleform::GFx::AS3::Instances::fl_media::ID3Info::`scalar deleting destructor'
namespace f4m_1423bb4c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void fl_media_ID3Info_dtor_2(void* apThis);

void* fl_media_ID3Info_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_media_ID3Info_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb4c0

// @f4 0x1423bb4f0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::`scalar deleting destructor'
namespace f4m_1423bb500 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_Microphone_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb500

// @f4 0x1423bb560
// Scaleform::GFx::AS3::Classes::fl_media::Microphone::`scalar deleting destructor'
namespace f4m_1423bb570 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_media_Microphone_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb570

// @f4 0x1423bb5a0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::`scalar deleting destructor'
namespace f4m_1423bb5b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_Sound_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb5b0

// @f4 0x1423bb610
// Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound::`scalar deleting destructor'
namespace f4m_1423bb620 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb620(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb620

// @f4 0x1423bb650
// Scaleform::GFx::AS3::Instances::fl_media::Sound::`scalar deleting destructor'
namespace f4m_1423bb660 {
extern "C" void fl_events_EventDispatcher_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Destroy(unsigned int flag);
};

void *ObjectStub::Destroy(unsigned int flag)
{
    fl_events_EventDispatcher_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1423bb660

// @f4 0x1423bb690
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::`scalar deleting destructor'
namespace f4m_1423bb6a0 {
struct Allocator_1423bb6a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_1423bb6a0* Scaleform_Memory_pGlobalHeap;

struct Resource_1423bb6a0
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void AS3_RefCountBaseGC_ReleaseInternal(Resource_1423bb6a0* resource);

struct Object_1423bb6a0
{
    Object_1423bb6a0* fl_media_SoundChannel_scalar_deleting_destructor(uint32_t flags);

    uint8_t unk00[0xC8];
    // 0xC8: a resource pointer, or a tagged value when the low bit is set
    Resource_1423bb6a0* resource;
};

void AS3_Traits_dtor(Object_1423bb6a0* object); // base destructor

// Deleting destructor: releases the resource, runs the base destructor and frees the object when bit 0 is set.
Object_1423bb6a0* Object_1423bb6a0::fl_media_SoundChannel_scalar_deleting_destructor(uint32_t flags)
{
    Resource_1423bb6a0* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource_1423bb6a0*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(r);
            }
        }
    }
    AS3_Traits_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1423bb6a0

// @f4 0x1423bb700
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel::`scalar deleting destructor'
namespace f4m_1423bb710 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb710(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb710

// @f4 0x1423bb740
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::`scalar deleting destructor'
namespace f4m_1423bb750 {
struct Deletable;

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* Scaleform_Memory_pGlobalHeap;
extern "C" void fl_events_EventDispatcher_dtor(Deletable* self);

// Destroys the object and releases its storage through the allocator when the low flag asks for it.
// src: reasoned name
Deletable* Deletable_ScalarDeletingDtor(Deletable* self, unsigned int flags)
{
    fl_events_EventDispatcher_dtor(self);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace f4m_1423bb750

// @f4 0x1423bb780
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::`scalar deleting destructor'
namespace f4m_1423bb790 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_SoundLoaderContext_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb790

// @f4 0x1423bb7f0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext::`scalar deleting destructor'
namespace f4m_1423bb800 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb800(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb800

// @f4 0x1423bb830
// Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext::`scalar deleting destructor'
namespace f4m_1423bb840 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_media_SoundLoaderContext_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb840

// @f4 0x1423bb870
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::`scalar deleting destructor'
namespace f4m_1423bb880 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_SoundMixer_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb880

// @f4 0x1423bb8e0
// Scaleform::GFx::AS3::Classes::fl_media::SoundMixer::`scalar deleting destructor'
namespace f4m_1423bb8f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_media_SoundMixer_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb8f0

// @f4 0x1423bb920
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::`scalar deleting destructor'
namespace f4m_1423bb930 {
// Deleting destructor of a Scaleform AS3 object holding one garbage-collected reference: releases the reference (a
// tagged pointer with bit 0 set is only untagged), runs the base destructor and returns the object to the global
// heap when asked to.  The classes are stand-ins (the real ones are unknown).

class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Free(void* a_memory);  // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // the global heap

struct RefCountBaseGC
{
	void Release()
	{
		uint32_t count = refCount;
		if (count & 0x3FFFFF) {
			refCount = count - 1;
			AS3_RefCountBaseGC_ReleaseInternal();
		}
	}

	void AS3_RefCountBaseGC_ReleaseInternal() throw();  // release internal

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint32_t refCount;  // 20
};

struct GCReference
{
	~GCReference()
	{
		if (object) {
			if ((uintptr_t)object & 1)
				object = reinterpret_cast<RefCountBaseGC*>((uintptr_t)object - 1);
			else
				object->Release();
		}
	}

	RefCountBaseGC* object;  // 00
};

class __declspec(novtable) AS3ObjectBase
{
public:
	virtual ~AS3ObjectBase() { AS3_Traits_dtor(); }

	void AS3_Traits_dtor() throw();  // base destructor

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
};

template <int SIZE>
class AS3ObjectWithReference : public AS3ObjectBase
{
public:
	AS3ObjectWithReference() {}

	static void operator delete(void* a_memory) { Scaleform_Memory_pGlobalHeap->Free(a_memory); }

	GCReference reference;  // C8
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AS3ObjectWithReference<0xD0>::AS3ObjectWithReference();
}   // namespace f4m_1423bb930

// @f4 0x1423bb990
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform::`scalar deleting destructor'
namespace f4m_1423bb9a0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb9a0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb9a0

// @f4 0x1423bb9d0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::`scalar deleting destructor'
namespace f4m_1423bb9e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_media_SoundTransform_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb9e0

// @f4 0x1423bbac0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::MakeInstance   as3_obj_media_id3info.h:116
namespace f4m_1423bbad0 {
void *AS3_Traits_Alloc(void *key);
void *fl_media_ID3Info_ctor_3(void *parent, void *key);

void **fl_media_ID3Info_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_media_ID3Info_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423bbad0

// @f4 0x1423bbb10
// Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound::MakeInstance   as3_obj_media_sound.h:240
namespace f4m_1423bbb20 {
extern unsigned char DAT_142f072c0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_EventDispatcher_ctor_3(CreatedObject* object, void* source);

ObjectOutput* fl_media_Sound_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        fl_events_EventDispatcher_ctor_3(object, source);
        output->object = object;
        object->unknown000 = DAT_142f072c0;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423bbb20

// @f4 0x1423bbb80
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel::MakeInstance   as3_obj_media_soundchannel.h:176
namespace f4m_1423bbb90 {
extern void* AS3_Traits_Alloc(void*);
extern void fl_events_EventDispatcher_ctor_3(void*, void*);
extern char DAT_142f07140;          // the games vtable

// Created object: manual vtable store at 0.
struct New151 {
    void* vtbl;                 // +0x00
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1423bbb90 {
public:
    void* f00;                  // +0x00 holder slot

    Cls1423bbb90* fl_media_SoundChannel_MakeInstance(void* p2);
};

Cls1423bbb90* Cls1423bbb90::fl_media_SoundChannel_MakeInstance(void* p2)
{
    New151* o = (New151*)AS3_Traits_Alloc(p2);
    if (o) {
        fl_events_EventDispatcher_ctor_3(o, p2);
        f00 = o;
        o->vtbl = &DAT_142f07140;
    } else {
        f00 = 0;
    }
    return this;
}
}   // namespace f4m_1423bbb90

// @f4 0x1423bbbf0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext::MakeInstance   as3_obj_media_soundloadercontext.h:111
namespace f4m_1423bbc00 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);

extern unsigned char DAT_142f07440[];

uint64_t fl_media_SoundLoaderContext_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f07440);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0x408f400000000000ULL;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423bbc00

// @f4 0x1423bbc70
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform::MakeInstance   as3_obj_media_soundtransform.h:209
namespace f4m_1423bbc80 {
extern unsigned char DAT_142f06fc0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(CreatedObject* object, void* source);

ObjectOutput* fl_media_SoundTransform_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        fl_Object_ctor_3(object, source);
        output->object = object;
        object->unknown000 = DAT_142f06fc0;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423bbc80

// @f4 0x1423bbce0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::MakeObject   as3_obj_media_id3info.cpp:77
namespace f4m_1423bbcf0 {
void* AS3_Traits_Alloc(void* object);
void* fl_media_ID3Info_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_media_ID3Info_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_media_ID3Info_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423bbcf0

// @f4 0x1423bbd20
// Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound::MakeObject   as3_obj_media_sound.cpp:348
namespace f4m_1423bbd30 {
extern unsigned char DAT_142f072c0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_EventDispatcher_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_media_Sound_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_EventDispatcher_ctor_3(created, source);
        created->unknown000 = DAT_142f072c0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423bbd30

// @f4 0x1423bbd80
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel::MakeObject   as3_obj_media_soundchannel.cpp:189
namespace f4m_1423bbd90 {
extern unsigned char DAT_142f07140[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_EventDispatcher_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_media_SoundChannel_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_EventDispatcher_ctor_3(created, source);
        created->unknown000 = DAT_142f07140;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423bbd90

// @f4 0x1423bbde0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext::MakeObject   as3_obj_media_soundloadercontext.cpp:67
namespace f4m_1423bbdf0 {
extern "C" void* AS3_Traits_Alloc(void* t);
extern "C" void fl_Object_ctor_3(void* obj, void* t);
extern "C" void AS3_Value_Pick(void* result, void* obj);
extern const unsigned char DAT_142f07440[];

// Allocated GFx AS3 object layout (src: reasoned)
struct GfxAs3Object
{
    void* pStaticData;   // offset 0x00
    unsigned char pad8[0x38];
    void* pVTable;       // offset 0x40
    unsigned char unkFlag; // offset 0x48
};

// src: PDB 1.10.155
void fl_media_SoundLoaderContext_MakeObject(void* this_, void* result, void* t)
{
    GfxAs3Object* v5 = reinterpret_cast<GfxAs3Object*>(AS3_Traits_Alloc(t));
    GfxAs3Object* v6 = v5;
    if (v5 != nullptr) {
        fl_Object_ctor_3(v5, t);
        v6->unkFlag = 0;
        v6->pStaticData = (void*)DAT_142f07440;
        v6->pVTable = reinterpret_cast<void*>(0x408F400000000000ULL);
    } else {
        v6 = nullptr;
    }
    AS3_Value_Pick(result, v6);
}
}   // namespace f4m_1423bbdf0

// @f4 0x1423bbe50
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform::MakeObject   as3_obj_media_soundtransform.cpp:233
namespace f4m_1423bbe60 {
extern unsigned char DAT_142f06fc0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_media_SoundTransform_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, source);
        created->unknown000 = DAT_142f06fc0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423bbe60

// @f4 0x1423bbee0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::bytesLoadedGet   as3_obj_media_sound.cpp:88
namespace f4m_1423bbef0 {
struct Log_1423bbef0
{
    virtual ~Log_1423bbef0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbef0 { unsigned char unknown[0x20]; Log_1423bbef0* log; };
struct Runtime_1423bbef0 { unsigned char unknown[0x80]; Services_1423bbef0* services; };
struct Binding_1423bbef0 { unsigned char unknown[0x28]; Runtime_1423bbef0* runtime; };
extern const char DAT_142f075c0[];

void fl_media_Sound_bytesLoadedGet(const Binding_1423bbef0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f075c0);
}
}   // namespace f4m_1423bbef0

// @f4 0x1423bbf10
// Scaleform::GFx::AS3::Instances::fl_media::Sound::bytesTotalGet   as3_obj_media_sound.cpp:101
namespace f4m_1423bbf20 {
struct Log_1423bbf20
{
    virtual ~Log_1423bbf20();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbf20 { unsigned char unknown[0x20]; Log_1423bbf20* log; };
struct Runtime_1423bbf20 { unsigned char unknown[0x80]; Services_1423bbf20* services; };
struct Binding_1423bbf20 { unsigned char unknown[0x28]; Runtime_1423bbf20* runtime; };
extern const char DAT_142f075f8[];

void fl_media_Sound_bytesTotalGet(const Binding_1423bbf20* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f075f8);
}
}   // namespace f4m_1423bbf20

// @f4 0x1423bbf40
// Scaleform::GFx::AS3::Instances::fl_media::Sound::close   as3_obj_media_sound.cpp:153
namespace f4m_1423bbf50 {
struct Log_1423bbf50
{
    virtual ~Log_1423bbf50();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbf50 { unsigned char unknown[0x20]; Log_1423bbf50* log; };
struct Runtime_1423bbf50 { unsigned char unknown[0x80]; Services_1423bbf50* services; };
struct Binding_1423bbf50 { unsigned char unknown[0x28]; Runtime_1423bbf50* runtime; };
extern const char DAT_142f07700[];

void fl_media_Sound_close(const Binding_1423bbf50* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07700);
}
}   // namespace f4m_1423bbf50

// @f4 0x1423bbfb0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::id3Get   as3_obj_media_sound.cpp:114
namespace f4m_1423bbfc0 {
struct Log_1423bbfc0
{
    virtual ~Log_1423bbfc0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbfc0 { unsigned char unknown[0x20]; Log_1423bbfc0* log; };
struct Runtime_1423bbfc0 { unsigned char unknown[0x80]; Services_1423bbfc0* services; };
struct Binding_1423bbfc0 { unsigned char unknown[0x28]; Runtime_1423bbfc0* runtime; };
extern const char DAT_142f07630[];

void fl_media_Sound_id3Get(const Binding_1423bbfc0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07630);
}
}   // namespace f4m_1423bbfc0

// @f4 0x1423bbfe0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::isBufferingGet   as3_obj_media_sound.cpp:121
namespace f4m_1423bbff0 {
struct Log_1423bbff0
{
    virtual ~Log_1423bbff0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbff0 { unsigned char unknown[0x20]; Log_1423bbff0* log; };
struct Runtime_1423bbff0 { unsigned char unknown[0x80]; Services_1423bbff0* services; };
struct Binding_1423bbff0 { unsigned char unknown[0x28]; Runtime_1423bbff0* runtime; };
extern const char DAT_142f07660[];

void fl_media_Sound_isBufferingGet(const Binding_1423bbff0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07660);
}
}   // namespace f4m_1423bbff0

// @f4 0x1423bc010
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::leftPeakGet   as3_obj_media_soundchannel.cpp:57
namespace f4m_1423bc020 {
struct Log_1423bc020
{
    virtual ~Log_1423bc020();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc020 { unsigned char unknown[0x20]; Log_1423bc020* log; };
struct Runtime_1423bc020 { unsigned char unknown[0x80]; Services_1423bc020* services; };
struct Binding_1423bc020 { unsigned char unknown[0x28]; Runtime_1423bc020* runtime; };
extern const char DAT_142f07790[];

void fl_media_SoundChannel_leftPeakGet(const Binding_1423bc020* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07790);
}
}   // namespace f4m_1423bc020

// @f4 0x1423bc040
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::leftToLeftGet   as3_obj_media_soundtransform.cpp:72
namespace f4m_1423bc050 {
struct Log_1423bc050
{
    virtual ~Log_1423bc050();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc050 { unsigned char unknown[0x20]; Log_1423bc050* log; };
struct Runtime_1423bc050 { unsigned char unknown[0x80]; Services_1423bc050* services; };
struct Binding_1423bc050 { unsigned char unknown[0x28]; Runtime_1423bc050* runtime; };
extern const char DAT_142f07a48[];

void fl_media_SoundTransform_leftToLeftGet(const Binding_1423bc050* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07a48);
}
}   // namespace f4m_1423bc050

// @f4 0x1423bc070
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::leftToLeftSet   as3_obj_media_soundtransform.cpp:79
namespace f4m_1423bc080 {
struct Log_1423bc080
{
    virtual ~Log_1423bc080();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc080 { unsigned char unknown[0x20]; Log_1423bc080* log; };
struct Runtime_1423bc080 { unsigned char unknown[0x80]; Services_1423bc080* services; };
struct Binding_1423bc080 { unsigned char unknown[0x28]; Runtime_1423bc080* runtime; };
extern const char DAT_142f07a88[];

void fl_media_SoundTransform_leftToLeftSet(const Binding_1423bc080* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07a88);
}
}   // namespace f4m_1423bc080

// @f4 0x1423bc0a0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::leftToRightGet   as3_obj_media_soundtransform.cpp:86
namespace f4m_1423bc0b0 {
struct Log_1423bc0b0
{
    virtual ~Log_1423bc0b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc0b0 { unsigned char unknown[0x20]; Log_1423bc0b0* log; };
struct Runtime_1423bc0b0 { unsigned char unknown[0x80]; Services_1423bc0b0* services; };
struct Binding_1423bc0b0 { unsigned char unknown[0x28]; Runtime_1423bc0b0* runtime; };
extern const char DAT_142f07ad0[];

void fl_media_SoundTransform_leftToRightGet(const Binding_1423bc0b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07ad0);
}
}   // namespace f4m_1423bc0b0

// @f4 0x1423bc0d0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::leftToRightSet   as3_obj_media_soundtransform.cpp:93
namespace f4m_1423bc0e0 {
struct Log_1423bc0e0
{
    virtual ~Log_1423bc0e0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc0e0 { unsigned char unknown[0x20]; Log_1423bc0e0* log; };
struct Runtime_1423bc0e0 { unsigned char unknown[0x80]; Services_1423bc0e0* services; };
struct Binding_1423bc0e0 { unsigned char unknown[0x28]; Runtime_1423bc0e0* runtime; };
extern const char DAT_142f07b10[];

void fl_media_SoundTransform_leftToRightSet(const Binding_1423bc0e0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07b10);
}
}   // namespace f4m_1423bc0e0

// @f4 0x1423bc100
// Scaleform::GFx::AS3::Instances::fl_media::Sound::lengthGet   as3_obj_media_sound.cpp:128
namespace f4m_1423bc110 {
struct Log_1423bc110
{
    virtual ~Log_1423bc110();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc110 { unsigned char unknown[0x20]; Log_1423bc110* log; };
struct Runtime_1423bc110 { unsigned char unknown[0x80]; Services_1423bc110* services; };
struct Binding_1423bc110 { unsigned char unknown[0x28]; Runtime_1423bc110* runtime; };
extern const char DAT_142f07698[];

void fl_media_Sound_lengthGet(const Binding_1423bc110* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07698);
}
}   // namespace f4m_1423bc110

// @f4 0x1423bc130
// Scaleform::GFx::AS3::Instances::fl_media::Sound::load   as3_obj_media_sound.cpp:170
namespace f4m_1423bc140 {
struct Log_1423bc140
{
    virtual ~Log_1423bc140();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc140 { unsigned char unknown[0x20]; Log_1423bc140* log; };
struct Runtime_1423bc140 { unsigned char unknown[0x80]; Services_1423bc140* services; };
struct Binding_1423bc140 { unsigned char unknown[0x28]; Runtime_1423bc140* runtime; };
extern const char DAT_142f07730[];

void fl_media_Sound_load(const Binding_1423bc140* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07730);
}
}   // namespace f4m_1423bc140

// @f4 0x1423bc160
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::panGet   as3_obj_media_soundtransform.cpp:100
namespace f4m_1423bc170 {
struct Log_1423bc170
{
    virtual ~Log_1423bc170();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc170 { unsigned char unknown[0x20]; Log_1423bc170* log; };
struct Runtime_1423bc170 { unsigned char unknown[0x80]; Services_1423bc170* services; };
struct Binding_1423bc170 { unsigned char unknown[0x28]; Runtime_1423bc170* runtime; };
extern const char DAT_142f07b50[];

void fl_media_SoundTransform_panGet(const Binding_1423bc170* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07b50);
}
}   // namespace f4m_1423bc170

// @f4 0x1423bc190
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::panSet   as3_obj_media_soundtransform.cpp:111
namespace f4m_1423bc1a0 {
struct Log_1423bc1a0
{
    virtual ~Log_1423bc1a0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc1a0 { unsigned char unknown[0x20]; Log_1423bc1a0* log; };
struct Runtime_1423bc1a0 { unsigned char unknown[0x80]; Services_1423bc1a0* services; };
struct Binding_1423bc1a0 { unsigned char unknown[0x28]; Runtime_1423bc1a0* runtime; };
extern const char DAT_142f07b88[];

void fl_media_SoundTransform_panSet(const Binding_1423bc1a0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07b88);
}
}   // namespace f4m_1423bc1a0

// @f4 0x1423bc1c0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::play   as3_obj_media_sound.cpp:189
namespace f4m_1423bc1d0 {
struct Log_1423bc1d0
{
    virtual ~Log_1423bc1d0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc1d0 { unsigned char unknown[0x20]; Log_1423bc1d0* log; };
struct Runtime_1423bc1d0 { unsigned char unknown[0x80]; Services_1423bc1d0* services; };
struct Binding_1423bc1d0 { unsigned char unknown[0x28]; Runtime_1423bc1d0* runtime; };
extern const char DAT_142f07760[];

void fl_media_Sound_play(const Binding_1423bc1d0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07760);
}
}   // namespace f4m_1423bc1d0

// @f4 0x1423bc1f0
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::positionGet   as3_obj_media_soundchannel.cpp:64
namespace f4m_1423bc200 {
struct Log_1423bc200
{
    virtual ~Log_1423bc200();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc200 { unsigned char unknown[0x20]; Log_1423bc200* log; };
struct Runtime_1423bc200 { unsigned char unknown[0x80]; Services_1423bc200* services; };
struct Binding_1423bc200 { unsigned char unknown[0x28]; Runtime_1423bc200* runtime; };
extern const char DAT_142f077d0[];

void fl_media_SoundChannel_positionGet(const Binding_1423bc200* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f077d0);
}
}   // namespace f4m_1423bc200

// @f4 0x1423bc220
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::rightPeakGet   as3_obj_media_soundchannel.cpp:78
namespace f4m_1423bc230 {
struct Log_1423bc230
{
    virtual ~Log_1423bc230();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc230 { unsigned char unknown[0x20]; Log_1423bc230* log; };
struct Runtime_1423bc230 { unsigned char unknown[0x80]; Services_1423bc230* services; };
struct Binding_1423bc230 { unsigned char unknown[0x28]; Runtime_1423bc230* runtime; };
extern const char DAT_142f07810[];

void fl_media_SoundChannel_rightPeakGet(const Binding_1423bc230* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07810);
}
}   // namespace f4m_1423bc230

// @f4 0x1423bc250
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::rightToLeftGet   as3_obj_media_soundtransform.cpp:123
namespace f4m_1423bc260 {
struct Log_1423bc260
{
    virtual ~Log_1423bc260();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc260 { unsigned char unknown[0x20]; Log_1423bc260* log; };
struct Runtime_1423bc260 { unsigned char unknown[0x80]; Services_1423bc260* services; };
struct Binding_1423bc260 { unsigned char unknown[0x28]; Runtime_1423bc260* runtime; };
extern const char DAT_142f07bc0[];

void fl_media_SoundTransform_rightToLeftGet(const Binding_1423bc260* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07bc0);
}
}   // namespace f4m_1423bc260

// @f4 0x1423bc280
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::rightToLeftSet   as3_obj_media_soundtransform.cpp:130
namespace f4m_1423bc290 {
struct Log_1423bc290
{
    virtual ~Log_1423bc290();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc290 { unsigned char unknown[0x20]; Log_1423bc290* log; };
struct Runtime_1423bc290 { unsigned char unknown[0x80]; Services_1423bc290* services; };
struct Binding_1423bc290 { unsigned char unknown[0x28]; Runtime_1423bc290* runtime; };
extern const char DAT_142f07c00[];

void fl_media_SoundTransform_rightToLeftSet(const Binding_1423bc290* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07c00);
}
}   // namespace f4m_1423bc290

// @f4 0x1423bc2b0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::rightToRightGet   as3_obj_media_soundtransform.cpp:137
namespace f4m_1423bc2c0 {
struct Log_1423bc2c0
{
    virtual ~Log_1423bc2c0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc2c0 { unsigned char unknown[0x20]; Log_1423bc2c0* log; };
struct Runtime_1423bc2c0 { unsigned char unknown[0x80]; Services_1423bc2c0* services; };
struct Binding_1423bc2c0 { unsigned char unknown[0x28]; Runtime_1423bc2c0* runtime; };
extern const char DAT_142f07c40[];

void fl_media_SoundTransform_rightToRightGet(const Binding_1423bc2c0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07c40);
}
}   // namespace f4m_1423bc2c0

// @f4 0x1423bc2e0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::rightToRightSet   as3_obj_media_soundtransform.cpp:144
namespace f4m_1423bc2f0 {
struct Log_1423bc2f0
{
    virtual ~Log_1423bc2f0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc2f0 { unsigned char unknown[0x20]; Log_1423bc2f0* log; };
struct Runtime_1423bc2f0 { unsigned char unknown[0x80]; Services_1423bc2f0* services; };
struct Binding_1423bc2f0 { unsigned char unknown[0x28]; Runtime_1423bc2f0* runtime; };
extern const char DAT_142f07c90[];

void fl_media_SoundTransform_rightToRightSet(const Binding_1423bc2f0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07c90);
}
}   // namespace f4m_1423bc2f0

// @f4 0x1423bc310
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::soundTransformGet   as3_obj_media_soundchannel.cpp:138
namespace f4m_1423bc320 {
extern const char DAT_142f07850[];

// Receives messages at a severity level.
struct MessageSink
{
    virtual ~MessageSink();
    virtual void Post(int level, const char* message);
};

struct SinkOwner
{
    uint8_t pad00[0x20];
    MessageSink* sink;  // 0x20
};

struct SystemContext
{
    uint8_t pad00[0x80];
    SinkOwner* owner;  // 0x80
};

// An empty result handle.
struct ResultHandle
{
    ResultHandle() : object(0) {}

    void* object;
};

struct UnsupportedQuery
{
    uint8_t pad00[0x28];
    SystemContext* context;  // 0x28

    ResultHandle fl_media_SoundChannel_soundTransformGet();
};

// Reports that the query is unsupported and returns an empty handle.
ResultHandle UnsupportedQuery::fl_media_SoundChannel_soundTransformGet()
{
    ResultHandle result;
    context->owner->sink->Post(2, DAT_142f07850);
    return result;
}
}   // namespace f4m_1423bc320

// @f4 0x1423bc350
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::soundTransformGet   as3_obj_media_soundchannel.cpp:85
namespace f4m_1423bc360 {
struct Log_1423bc360
{
    virtual ~Log_1423bc360();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc360 { unsigned char unknown[0x20]; Log_1423bc360* log; };
struct Runtime_1423bc360 { unsigned char unknown[0x80]; Services_1423bc360* services; };
struct Binding_1423bc360 { unsigned char unknown[0x28]; Runtime_1423bc360* runtime; };
extern const char DAT_142f07850[];

void fl_media_SoundChannel_soundTransformGet_2(const Binding_1423bc360* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07850);
}
}   // namespace f4m_1423bc360

// @f4 0x1423bc380
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::soundTransformSet   as3_obj_media_soundchannel.cpp:106
namespace f4m_1423bc390 {
struct Log_1423bc390
{
    virtual ~Log_1423bc390();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc390 { unsigned char unknown[0x20]; Log_1423bc390* log; };
struct Runtime_1423bc390 { unsigned char unknown[0x80]; Services_1423bc390* services; };
struct Binding_1423bc390 { unsigned char unknown[0x28]; Runtime_1423bc390* runtime; };
extern const char DAT_142f078a0[];

void fl_media_SoundChannel_soundTransformSet(const Binding_1423bc390* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f078a0);
}
}   // namespace f4m_1423bc390

// @f4 0x1423bc3b0
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::stop   as3_obj_media_soundchannel.cpp:124
namespace f4m_1423bc3c0 {
struct Log_1423bc3c0
{
    virtual ~Log_1423bc3c0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc3c0 { unsigned char unknown[0x20]; Log_1423bc3c0* log; };
struct Runtime_1423bc3c0 { unsigned char unknown[0x80]; Services_1423bc3c0* services; };
struct Binding_1423bc3c0 { unsigned char unknown[0x28]; Runtime_1423bc3c0* runtime; };
extern const char DAT_142f078e8[];

void fl_media_SoundChannel_stop(const Binding_1423bc3c0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f078e8);
}
}   // namespace f4m_1423bc3c0

// @f4 0x1423bc3e0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::urlGet   as3_obj_media_sound.cpp:142
namespace f4m_1423bc3f0 {
struct Log_1423bc3f0
{
    virtual ~Log_1423bc3f0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc3f0 { unsigned char unknown[0x20]; Log_1423bc3f0* log; };
struct Runtime_1423bc3f0 { unsigned char unknown[0x80]; Services_1423bc3f0* services; };
struct Binding_1423bc3f0 { unsigned char unknown[0x28]; Runtime_1423bc3f0* runtime; };
extern const char DAT_142f076d0[];

void fl_media_Sound_urlGet(const Binding_1423bc3f0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f076d0);
}
}   // namespace f4m_1423bc3f0

// @f4 0x1423bc410
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::volumeGet   as3_obj_media_soundtransform.cpp:151
namespace f4m_1423bc420 {
struct Log_1423bc420
{
    virtual ~Log_1423bc420();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc420 { unsigned char unknown[0x20]; Log_1423bc420* log; };
struct Runtime_1423bc420 { unsigned char unknown[0x80]; Services_1423bc420* services; };
struct Binding_1423bc420 { unsigned char unknown[0x28]; Runtime_1423bc420* runtime; };
extern const char DAT_142f07cd8[];

void fl_media_SoundTransform_volumeGet(const Binding_1423bc420* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07cd8);
}
}   // namespace f4m_1423bc420

// @f4 0x1423bc440
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::volumeSet   as3_obj_media_soundtransform.cpp:162
namespace f4m_1423bc450 {
struct Log_1423bc450
{
    virtual ~Log_1423bc450();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc450 { unsigned char unknown[0x20]; Log_1423bc450* log; };
struct Runtime_1423bc450 { unsigned char unknown[0x80]; Services_1423bc450* services; };
struct Binding_1423bc450 { unsigned char unknown[0x28]; Runtime_1423bc450* runtime; };
extern const char DAT_142f07d18[];

void fl_media_SoundTransform_volumeSet(const Binding_1423bc450* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07d18);
}
}   // namespace f4m_1423bc450

// @f4 0x142b335a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b335b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b335b0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b335b0

// @f4 0x142b335e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,1,long>::Method''   as3_obj_media_sound.cpp:63
namespace f4m_142b335f0 {
struct StaticDispatchReceiver_142b335f0State {};
struct StaticDispatchReceiver_142b335f0Target {};
class StaticDispatchReceiver_142b335f0 : public StaticDispatchReceiver_142b335f0State, public StaticDispatchReceiver_142b335f0Target {
public:
    void fl_media_Sound_bytesTotalGet(void* event);
};

extern void (StaticDispatchReceiver_142b335f0::*AS3_ThunkFunc0_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method() {
    AS3_ThunkFunc0_Method_5 = &StaticDispatchReceiver_142b335f0::fl_media_Sound_bytesTotalGet;
}
}   // namespace f4m_142b335f0

// @f4 0x142b33610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> >::Method''   as3_obj_media_sound.cpp:64
namespace f4m_142b33620 {
struct StaticDispatchReceiver_142b33620State {};
struct StaticDispatchReceiver_142b33620Target {};
class StaticDispatchReceiver_142b33620 : public StaticDispatchReceiver_142b33620State, public StaticDispatchReceiver_142b33620Target {
public:
    void fl_media_Sound_id3Get(void* event);
};

extern void (StaticDispatchReceiver_142b33620::*AS3_ThunkFunc0_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_2() {
    AS3_ThunkFunc0_Method_6 = &StaticDispatchReceiver_142b33620::fl_media_Sound_id3Get;
}
}   // namespace f4m_142b33620

// @f4 0x142b33640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,3,bool>::Method''   as3_obj_media_sound.cpp:65
namespace f4m_142b33650 {
struct StaticDispatchReceiver_142b33650State {};
struct StaticDispatchReceiver_142b33650Target {};
class StaticDispatchReceiver_142b33650 : public StaticDispatchReceiver_142b33650State, public StaticDispatchReceiver_142b33650Target {
public:
    void fl_media_Sound_isBufferingGet(void* event);
};

extern void (StaticDispatchReceiver_142b33650::*AS3_ThunkFunc0_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_3() {
    AS3_ThunkFunc0_Method_7 = &StaticDispatchReceiver_142b33650::fl_media_Sound_isBufferingGet;
}
}   // namespace f4m_142b33650

// @f4 0x142b33670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,4,double>::Method''   as3_obj_media_sound.cpp:66
namespace f4m_142b33680 {
struct StaticDispatchReceiver_142b33680State {};
struct StaticDispatchReceiver_142b33680Target {};
class StaticDispatchReceiver_142b33680 : public StaticDispatchReceiver_142b33680State, public StaticDispatchReceiver_142b33680Target {
public:
    void fl_media_Sound_lengthGet(void* event);
};

extern void (StaticDispatchReceiver_142b33680::*AS3_ThunkFunc0_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_4() {
    AS3_ThunkFunc0_Method_8 = &StaticDispatchReceiver_142b33680::fl_media_Sound_lengthGet;
}
}   // namespace f4m_142b33680

// @f4 0x142b336a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,5,Scaleform::GFx::ASString>::Method''   as3_obj_media_sound.cpp:67
namespace f4m_142b336b0 {
struct StaticDispatchReceiver_142b336b0State {};
struct StaticDispatchReceiver_142b336b0Target {};
class StaticDispatchReceiver_142b336b0 : public StaticDispatchReceiver_142b336b0State, public StaticDispatchReceiver_142b336b0Target {
public:
    void fl_media_Sound_urlGet(void* event);
};

extern void (StaticDispatchReceiver_142b336b0::*AS3_ThunkFunc0_Method_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_5() {
    AS3_ThunkFunc0_Method_9 = &StaticDispatchReceiver_142b336b0::fl_media_Sound_urlGet;
}
}   // namespace f4m_142b336b0

// @f4 0x142b336d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,6,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_media_sound.cpp:68
namespace f4m_142b336e0 {
struct StaticDispatchReceiver_142b336e0State {};
struct StaticDispatchReceiver_142b336e0Target {};
class StaticDispatchReceiver_142b336e0 : public StaticDispatchReceiver_142b336e0State, public StaticDispatchReceiver_142b336e0Target {
public:
    void fl_media_Sound_close(void* event);
};

extern void (StaticDispatchReceiver_142b336e0::*AS3_ThunkFunc0_Method_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_6() {
    AS3_ThunkFunc0_Method_10 = &StaticDispatchReceiver_142b336e0::fl_media_Sound_close;
}
}   // namespace f4m_142b336e0

// @f4 0x142b33700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound,0,unsigned long>::Method''   as3_obj_media_sound.cpp:62
namespace f4m_142b33710 {
struct StaticDispatchReceiver_142b33710State {};
struct StaticDispatchReceiver_142b33710Target {};
class StaticDispatchReceiver_142b33710 : public StaticDispatchReceiver_142b33710State, public StaticDispatchReceiver_142b33710Target {
public:
    void fl_media_Sound_bytesLoadedGet(void* event);
};

extern void (StaticDispatchReceiver_142b33710::*AS3_ThunkFunc0_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_7() {
    AS3_ThunkFunc0_Method_4 = &StaticDispatchReceiver_142b33710::fl_media_Sound_bytesLoadedGet;
}
}   // namespace f4m_142b33710

// @f4 0x142b33730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,1,double>::Method''   as3_obj_media_soundchannel.cpp:39
namespace f4m_142b33740 {
struct StaticDispatchReceiver_142b33740State {};
struct StaticDispatchReceiver_142b33740Target {};
class StaticDispatchReceiver_142b33740 : public StaticDispatchReceiver_142b33740State, public StaticDispatchReceiver_142b33740Target {
public:
    void fl_media_SoundChannel_positionGet(void* event);
};

extern void (StaticDispatchReceiver_142b33740::*AS3_ThunkFunc0_Method_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_8() {
    AS3_ThunkFunc0_Method_12 = &StaticDispatchReceiver_142b33740::fl_media_SoundChannel_positionGet;
}
}   // namespace f4m_142b33740

// @f4 0x142b33760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,2,double>::Method''   as3_obj_media_soundchannel.cpp:40
namespace f4m_142b33770 {
struct StaticDispatchReceiver_142b33770State {};
struct StaticDispatchReceiver_142b33770Target {};
class StaticDispatchReceiver_142b33770 : public StaticDispatchReceiver_142b33770State, public StaticDispatchReceiver_142b33770Target {
public:
    void fl_media_SoundChannel_rightPeakGet(void* event);
};

extern void (StaticDispatchReceiver_142b33770::*AS3_ThunkFunc0_Method_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_9() {
    AS3_ThunkFunc0_Method_13 = &StaticDispatchReceiver_142b33770::fl_media_SoundChannel_rightPeakGet;
}
}   // namespace f4m_142b33770

// @f4 0x142b33790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >   as3_obj_media_soundchannel.cpp:41
namespace f4m_142b337a0 {
struct StaticDispatchReceiver_142b337a0State {};
struct StaticDispatchReceiver_142b337a0Target {};
class StaticDispatchReceiver_142b337a0 : public StaticDispatchReceiver_142b337a0State, public StaticDispatchReceiver_142b337a0Target {
public:
    void fl_media_SoundChannel_soundTransformGet_2(void* event);
};

extern void (StaticDispatchReceiver_142b337a0::*AS3_ThunkFunc0_Method_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_10() {
    AS3_ThunkFunc0_Method_14 = &StaticDispatchReceiver_142b337a0::fl_media_SoundChannel_soundTransformGet_2;
}
}   // namespace f4m_142b337a0

// @f4 0x142b337c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,5,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_media_soundchannel.cpp:43
namespace f4m_142b337d0 {
struct StaticDispatchReceiver_142b337d0State {};
struct StaticDispatchReceiver_142b337d0Target {};
class StaticDispatchReceiver_142b337d0 : public StaticDispatchReceiver_142b337d0State, public StaticDispatchReceiver_142b337d0Target {
public:
    void fl_media_SoundChannel_stop(void* event);
};

extern void (StaticDispatchReceiver_142b337d0::*AS3_ThunkFunc0_Method_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_11() {
    AS3_ThunkFunc0_Method_15 = &StaticDispatchReceiver_142b337d0::fl_media_SoundChannel_stop;
}
}   // namespace f4m_142b337d0

// @f4 0x142b337f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,0,double>::Method''   as3_obj_media_soundchannel.cpp:38
namespace f4m_142b33800 {
struct StaticDispatchReceiver_142b33800State {};
struct StaticDispatchReceiver_142b33800Target {};
class StaticDispatchReceiver_142b33800 : public StaticDispatchReceiver_142b33800State, public StaticDispatchReceiver_142b33800Target {
public:
    void fl_media_SoundChannel_leftPeakGet(void* event);
};

extern void (StaticDispatchReceiver_142b33800::*AS3_ThunkFunc0_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_12() {
    AS3_ThunkFunc0_Method_11 = &StaticDispatchReceiver_142b33800::fl_media_SoundChannel_leftPeakGet;
}
}   // namespace f4m_142b33800

// @f4 0x142b33820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,2,double>::Method''   as3_obj_media_soundtransform.cpp:45
namespace f4m_142b33830 {
struct StaticDispatchReceiver_142b33830State {};
struct StaticDispatchReceiver_142b33830Target {};
class StaticDispatchReceiver_142b33830 : public StaticDispatchReceiver_142b33830State, public StaticDispatchReceiver_142b33830Target {
public:
    void fl_media_SoundTransform_leftToRightGet(void* event);
};

extern void (StaticDispatchReceiver_142b33830::*AS3_ThunkFunc0_Method_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_13() {
    AS3_ThunkFunc0_Method_17 = &StaticDispatchReceiver_142b33830::fl_media_SoundTransform_leftToRightGet;
}
}   // namespace f4m_142b33830

// @f4 0x142b33850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,4,double>::Method''   as3_obj_media_soundtransform.cpp:47
namespace f4m_142b33860 {
struct StaticDispatchReceiver_142b33860State {};
struct StaticDispatchReceiver_142b33860Target {};
class StaticDispatchReceiver_142b33860 : public StaticDispatchReceiver_142b33860State, public StaticDispatchReceiver_142b33860Target {
public:
    void fl_media_SoundTransform_panGet(void* event);
};

extern void (StaticDispatchReceiver_142b33860::*AS3_ThunkFunc0_Method_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_14() {
    AS3_ThunkFunc0_Method_18 = &StaticDispatchReceiver_142b33860::fl_media_SoundTransform_panGet;
}
}   // namespace f4m_142b33860

// @f4 0x142b33880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,6,double>::Method''   as3_obj_media_soundtransform.cpp:49
namespace f4m_142b33890 {
struct StaticDispatchReceiver_142b33890State {};
struct StaticDispatchReceiver_142b33890Target {};
class StaticDispatchReceiver_142b33890 : public StaticDispatchReceiver_142b33890State, public StaticDispatchReceiver_142b33890Target {
public:
    void fl_media_SoundTransform_rightToLeftGet(void* event);
};

extern void (StaticDispatchReceiver_142b33890::*AS3_ThunkFunc0_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_15() {
    AS3_ThunkFunc0_Method = &StaticDispatchReceiver_142b33890::fl_media_SoundTransform_rightToLeftGet;
}
}   // namespace f4m_142b33890

// @f4 0x142b338b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,8,double>::Method''   as3_obj_media_soundtransform.cpp:51
namespace f4m_142b338c0 {
struct StaticDispatchReceiver_142b338c0State {};
struct StaticDispatchReceiver_142b338c0Target {};
class StaticDispatchReceiver_142b338c0 : public StaticDispatchReceiver_142b338c0State, public StaticDispatchReceiver_142b338c0Target {
public:
    void fl_media_SoundTransform_rightToRightGet(void* event);
};

extern void (StaticDispatchReceiver_142b338c0::*AS3_ThunkFunc0_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_16() {
    AS3_ThunkFunc0_Method_2 = &StaticDispatchReceiver_142b338c0::fl_media_SoundTransform_rightToRightGet;
}
}   // namespace f4m_142b338c0

// @f4 0x142b338e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,10,double>::Method''   as3_obj_media_soundtransform.cpp:53
namespace f4m_142b338f0 {
struct StaticDispatchReceiver_142b338f0State {};
struct StaticDispatchReceiver_142b338f0Target {};
class StaticDispatchReceiver_142b338f0 : public StaticDispatchReceiver_142b338f0State, public StaticDispatchReceiver_142b338f0Target {
public:
    void fl_media_SoundTransform_volumeGet(void* event);
};

extern void (StaticDispatchReceiver_142b338f0::*AS3_ThunkFunc0_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_17() {
    AS3_ThunkFunc0_Method_3 = &StaticDispatchReceiver_142b338f0::fl_media_SoundTransform_volumeGet;
}
}   // namespace f4m_142b338f0

// @f4 0x142b33910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,0,double>::Method''   as3_obj_media_soundtransform.cpp:43
namespace f4m_142b33920 {
struct StaticDispatchReceiver_142b33920State {};
struct StaticDispatchReceiver_142b33920Target {};
class StaticDispatchReceiver_142b33920 : public StaticDispatchReceiver_142b33920State, public StaticDispatchReceiver_142b33920Target {
public:
    void fl_media_SoundTransform_leftToLeftGet(void* event);
};

extern void (StaticDispatchReceiver_142b33920::*AS3_ThunkFunc0_Method_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_18() {
    AS3_ThunkFunc0_Method_16 = &StaticDispatchReceiver_142b33920::fl_media_SoundTransform_leftToLeftGet;
}
}   // namespace f4m_142b33920

// @f4 0x142b33940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_media::SoundTran   as3_obj_media_soundchannel.cpp:42
namespace f4m_142b33950 {
struct StaticDispatchReceiver_142b33950State {};
struct StaticDispatchReceiver_142b33950Target {};
class StaticDispatchReceiver_142b33950 : public StaticDispatchReceiver_142b33950State, public StaticDispatchReceiver_142b33950Target {
public:
    void fl_media_SoundChannel_soundTransformSet(void* event);
};

extern void (StaticDispatchReceiver_142b33950::*AS3_ThunkFunc1_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_19() {
    AS3_ThunkFunc1_Method_7 = &StaticDispatchReceiver_142b33950::fl_media_SoundChannel_soundTransformSet;
}
}   // namespace f4m_142b33950

// @f4 0x142b33970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_media_soundtransform.cpp:44
namespace f4m_142b33980 {
struct StaticDispatchReceiver_142b33980State {};
struct StaticDispatchReceiver_142b33980Target {};
class StaticDispatchReceiver_142b33980 : public StaticDispatchReceiver_142b33980State, public StaticDispatchReceiver_142b33980Target {
public:
    void fl_media_SoundTransform_leftToLeftSet(void* event);
};

extern void (StaticDispatchReceiver_142b33980::*AS3_ThunkFunc1_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_20() {
    AS3_ThunkFunc1_Method_5 = &StaticDispatchReceiver_142b33980::fl_media_SoundTransform_leftToLeftSet;
}
}   // namespace f4m_142b33980

// @f4 0x142b339a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_media_soundtransform.cpp:46
namespace f4m_142b339b0 {
struct StaticDispatchReceiver_142b339b0State {};
struct StaticDispatchReceiver_142b339b0Target {};
class StaticDispatchReceiver_142b339b0 : public StaticDispatchReceiver_142b339b0State, public StaticDispatchReceiver_142b339b0Target {
public:
    void fl_media_SoundTransform_leftToRightSet(void* event);
};

extern void (StaticDispatchReceiver_142b339b0::*AS3_ThunkFunc1_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_21() {
    AS3_ThunkFunc1_Method_6 = &StaticDispatchReceiver_142b339b0::fl_media_SoundTransform_leftToRightSet;
}
}   // namespace f4m_142b339b0

// @f4 0x142b339d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_media_soundtransform.cpp:48
namespace f4m_142b339e0 {
struct StaticDispatchReceiver_142b339e0State {};
struct StaticDispatchReceiver_142b339e0Target {};
class StaticDispatchReceiver_142b339e0 : public StaticDispatchReceiver_142b339e0State, public StaticDispatchReceiver_142b339e0Target {
public:
    void fl_media_SoundTransform_panSet(void* event);
};

extern void (StaticDispatchReceiver_142b339e0::*AS3_ThunkFunc1_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_22() {
    AS3_ThunkFunc1_Method = &StaticDispatchReceiver_142b339e0::fl_media_SoundTransform_panSet;
}
}   // namespace f4m_142b339e0

// @f4 0x142b33a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_media_soundtransform.cpp:50
namespace f4m_142b33a10 {
struct StaticDispatchReceiver_142b33a10State {};
struct StaticDispatchReceiver_142b33a10Target {};
class StaticDispatchReceiver_142b33a10 : public StaticDispatchReceiver_142b33a10State, public StaticDispatchReceiver_142b33a10Target {
public:
    void fl_media_SoundTransform_rightToLeftSet(void* event);
};

extern void (StaticDispatchReceiver_142b33a10::*AS3_ThunkFunc1_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_23() {
    AS3_ThunkFunc1_Method_2 = &StaticDispatchReceiver_142b33a10::fl_media_SoundTransform_rightToLeftSet;
}
}   // namespace f4m_142b33a10

// @f4 0x142b33a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,9,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_media_soundtransform.cpp:52
namespace f4m_142b33a40 {
struct StaticDispatchReceiver_142b33a40State {};
struct StaticDispatchReceiver_142b33a40Target {};
class StaticDispatchReceiver_142b33a40 : public StaticDispatchReceiver_142b33a40State, public StaticDispatchReceiver_142b33a40Target {
public:
    void fl_media_SoundTransform_rightToRightSet(void* event);
};

extern void (StaticDispatchReceiver_142b33a40::*AS3_ThunkFunc1_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_24() {
    AS3_ThunkFunc1_Method_3 = &StaticDispatchReceiver_142b33a40::fl_media_SoundTransform_rightToRightSet;
}
}   // namespace f4m_142b33a40

// @f4 0x142b33a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform,11,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_media_soundtransform.cpp:54
namespace f4m_142b33a70 {
struct StaticDispatchReceiver_142b33a70State {};
struct StaticDispatchReceiver_142b33a70Target {};
class StaticDispatchReceiver_142b33a70 : public StaticDispatchReceiver_142b33a70State, public StaticDispatchReceiver_142b33a70Target {
public:
    void fl_media_SoundTransform_volumeSet(void* event);
};

extern void (StaticDispatchReceiver_142b33a70::*AS3_ThunkFunc1_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_25() {
    AS3_ThunkFunc1_Method_4 = &StaticDispatchReceiver_142b33a70::fl_media_SoundTransform_volumeSet;
}
}   // namespace f4m_142b33a70

// @f4 0x142b33a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_media::Sound,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *,Scale   as3_obj_media_sound.cpp:69
namespace f4m_142b33aa0 {
// Entry type of the global handler table.  The two int bases make it a
// multiple-inheritance class, so a pointer-to-member is the 16-byte
// {function, this-adjustment} pair and the global below holds one such pair.
class HandlerBaseA {
public:
    int field00;
};

class HandlerBaseB {
public:
    int field04;
};

class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_media_Sound_load();
};

// Handler-table entry initialized here: the callback and its zero adjustment.
// src: reasoned name (a handler-table entry whose callback is fl_media_Sound_load)
extern void (Handler::*AS3_ThunkFunc2_Method)();

void init_Method_26()
{
    AS3_ThunkFunc2_Method = &Handler::fl_media_Sound_load;
}
}   // namespace f4m_142b33aa0

// @f4 0x142b33ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_media::Sound,8,Scaleform::GFx::AS3::Value,double,long,Scaleform::GFx::AS3::Instances::fl_media::SoundTransf   as3_obj_media_sound.cpp:70
namespace f4m_142b33ad0 {
struct StaticDispatchReceiver_142b33ad0State {};
struct StaticDispatchReceiver_142b33ad0Target {};
class StaticDispatchReceiver_142b33ad0 : public StaticDispatchReceiver_142b33ad0State, public StaticDispatchReceiver_142b33ad0Target {
public:
    void fl_media_Sound_play(void* event);
};

extern void (StaticDispatchReceiver_142b33ad0::*AS3_ThunkFunc3_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_27() {
    AS3_ThunkFunc3_Method = &StaticDispatchReceiver_142b33ad0::fl_media_Sound_play;
}
}   // namespace f4m_142b33ad0
