#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1423c6a40
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::Matrix3D   as3_obj_geom_matrix3d.cpp:116
namespace f4m_1423c6a50 {
// The class's vftable.
extern const void* const DAT_142f0b090[];
// The CRT memset linked into the game.
void memset_f(void* destination, int value, size_t size);

// A 4x4 double matrix (Scaleform Matrix4x4<double>).
struct Matrix1423c6a50 {
    double m[4][4];

    void SetIdentity()
    {
        memset_f(m, 0, sizeof(m));
        m[0][0] = 1.0;
        m[1][1] = 1.0;
        m[2][2] = 1.0;
        m[3][3] = 1.0;
    }
};

struct Object1423c6a50 {
    const void* const* vftable;  // 00
    char pad08[0x38];
    Matrix1423c6a50 matrix;      // 40
    void* extra;                 // C0

    Object1423c6a50* fl_geom_Matrix3D_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_3(Object1423c6a50* object);

// Constructor: identity matrix, no extra data.
Object1423c6a50* Object1423c6a50::fl_geom_Matrix3D_ctor_3()
{
    fl_Object_ctor_3(this);
    vftable = DAT_142f0b090;
    matrix.SetIdentity();
    extra = NULL;
    return this;
}
}   // namespace f4m_1423c6a50

// @f4 0x1423c6bb0
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::PerspectiveProjection   as3_obj_geom_perspectiveprojection.cpp:63
namespace f4m_1423c6bc0 {
uint64_t fl_Object_ctor_3();
double tan_f(double);

extern double DAT_142f0ba98;
extern unsigned char DAT_142f0b5f0[];
extern double DAT_142f0baa8;

uint64_t fl_geom_PerspectiveProjection_ctor_3(uint64_t arg1)
{
    fl_Object_ctor_3();
    const double value2 = DAT_142f0ba98;
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0b5f0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x404b800000000000ULL;
    const double callResult2 = tan_f(value2);
    const double value9 = DAT_142f0baa8;
    *reinterpret_cast<double*>(arg1 + 0x48) = (value9 / callResult2);
    return arg1;
}
}   // namespace f4m_1423c6bc0

// @f4 0x1423c6e40
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:481
namespace f4m_1423c6e50 {
struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object3
{
    void* __restrict m0;
    uint8_t pad8[0x38];
    int64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

extern "C" void* DAT_142f0afb0;
extern "C" void* DAT_142f0ae30;

void AS3_RefCountBaseGC_ReleaseInternal(void*);
void AS3_Class_ctor(void*) throw();
void* AS3_Traits_Alloc(void*);
void fl_Object_ctor_3(void*, void*);

static inline void release_ref(Object4*& ref, void* __restrict newValue)
{
    Object4* old = ref;
    if (newValue != old)
    {
        if (old)
        {
            if (0 != ((uintptr_t)old & 1))
            {
                ref = (Object4*)((uint8_t*)old - 1);
            }
            else
            {
                uint32_t count;
                count = (&old->m20)[0];
                if (0 != (count & 0x3fffff))
                {
                    (&old->m20)[0] = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        ref = (Object4*)newValue;
    }
}

void* fl_geom_Vector3D_ctor(void* __restrict apArg1)
{
    AS3_Class_ctor(apArg1);
    auto t2 = (void**)apArg1;
    (t2)[0] = (void*)&DAT_142f0afb0;
    ((void**)apArg1)[10] = 0;
    ((void**)apArg1)[11] = 0;
    auto t1 = (void**)apArg1;
    (t1)[12] = 0;
    Object3* traits = (Object3*)((Object2*)((void**)apArg1)[5])->mc8;

    void* __restrict inst = AS3_Traits_Alloc(traits);
    void* value;
    if (nullptr != inst)
    {
        fl_Object_ctor_3(inst, traits);
        ((void**)inst)[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[10], value);

    inst = AS3_Traits_Alloc(traits);
    if (inst)
    {
        fl_Object_ctor_3(inst, traits);
        (((void**)inst))[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[11], value);

    inst = AS3_Traits_Alloc(traits);
    if (0 != inst) {
        fl_Object_ctor_3(inst, traits);
        ((void**)inst)[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((((Object3*)inst)))->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    } else {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[12], value);

    ((Object3*)*(void**)&((void**)apArg1)[10])->m40 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[11])->m48 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[12])->m50 = 0x3ff0000000000000ui64;
    return apArg1;
}
}   // namespace f4m_1423c6e50

// @f4 0x1423c74c0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform::GFx::A
namespace f4m_1423c74d0 {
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
void AS3_UnboxArgV1_dtor(Holder* holder)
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
}   // namespace f4m_1423c74d0

// @f4 0x1423c7560
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr
namespace f4m_1423c7570 {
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
void AS3_UnboxArgV1_dtor_2(Holder* holder)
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
}   // namespace f4m_1423c7570

// @f4 0x1423c7600
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,double>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>
namespace f4m_1423c7610 {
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
void AS3_UnboxArgV1_dtor_3(Holder* holder)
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
}   // namespace f4m_1423c7610

// @f4 0x1423c76a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr
namespace f4m_1423c76b0 {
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
void AS3_UnboxArgV1_dtor_4(Holder* holder)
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
}   // namespace f4m_1423c76b0

// @f4 0x1423c7740
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx
namespace f4m_1423c7750 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void GFx_ASStringNode_ReleaseNode(SharedCounter* counter);
void AS3_Value_AssignUnsafe(uint64_t arg1, RefCounted* refObject);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted* refObject);

void AS3_UnboxArgV1_dtor_5(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        GFx_ASStringNode_ReleaseNode(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace f4m_1423c7750

// @f4 0x1423c7ef0
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::~Vector3D
namespace f4m_1423c7f00 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void AS3_Class_dtor(void* self);

struct Cls_1423c7f00 {
    uint8_t unk00[0x50];
    void* unk50;
    void* unk58;
    void* unk60;
};

extern "C" void fl_geom_Vector3D_dtor_2(Cls_1423c7f00* self)
{
    void* p60 = self->unk60;
    if (p60 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p60) & 1) != 0) {
            self->unk60 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p60) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20) = v - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p60);
            }
        }
    }
    void* p58 = self->unk58;
    if (p58 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p58) & 1) != 0) {
            self->unk58 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p58) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20) = v - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p58);
            }
        }
    }
    void* p50 = self->unk50;
    if (p50 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p50) & 1) != 0) {
            self->unk50 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p50) - 1);
            AS3_Class_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20);
        if ((v & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20) = v - 1;
            AS3_RefCountBaseGC_ReleaseInternal(p50);
        }
    }
    AS3_Class_dtor(self);
}
}   // namespace f4m_1423c7f00

// @f4 0x1423c8420
// Scaleform::Render::operator*   render_matrix3x4.h:194
namespace f4m_1423c8430 {
void Render_Matrix3x4_MultiplyMatrix(void* apThis);

void* Scaleform_Render_op_times(void* apThis)
{
	Render_Matrix3x4_MultiplyMatrix(apThis);
	return apThis;
}
}   // namespace f4m_1423c8430

// @f4 0x1423c8480
// Scaleform::operator+   as3_abc_type.h:109
namespace f4m_1423c8490 {
uint64_t Scaleform_String_ctor(uint64_t, uint64_t, uint32_t);
uint64_t Scaleform_String_op_plus(uint64_t, uint64_t, uint64_t);
class DispatchInterface1423c8490_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_op_plus(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(value101 + 0x20);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult311 = Scaleform_String_ctor(reinterpret_cast<uintptr_t>(&outputValue1), value231, value191);
    Scaleform_String_op_plus(arg2, arg1, callResult311);
    const uint64_t value501 = outputValue1;
    const uint32_t atomicValue591 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value501 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue591 != 0)) {
        const uint64_t value651 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value651);
        reinterpret_cast<DispatchInterface1423c8490_4b*>(value651)->Invoke((value501 & 0xfffffffffffffffcULL));
    }
    return arg1;
}
}   // namespace f4m_1423c8490

// @f4 0x1423c8c20
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8c30 {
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
void fl_geom_Vector3D_dtor_2(void* apThis);

void* fl_geom_Vector3D_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_geom_Vector3D_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8c30

// @f4 0x1423c9140
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::AS3Constructor   as3_obj_geom_matrix.cpp:329
namespace f4m_1423c9150 {
// src: PC_PDB_2019 0x1423c9150
namespace Scaleform { namespace GFx { namespace AS3 {
class CheckResult {
public:
    bool ok;
    CheckResult(bool b) throw() : ok(b) {}
    operator bool() const throw() { return ok; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const throw();
    unsigned long long Flags;
    unsigned long long Bonus;
    unsigned long long v0;
    unsigned long long v1;
};
namespace Instances {
namespace fl {
class Object {
public:
    virtual void vslot0();
    char pad[0x38];
};
}
namespace fl_geom {
class Matrix : public fl::Object {
public:
    double a, b, c, d, tx, ty;
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};
void Matrix::AS3Constructor(unsigned int argc, const Value* argv)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
    if (argc > 0 && argv[0].Convert2Number(a)
        && argc > 1 && argv[1].Convert2Number(b)
        && argc > 2 && argv[2].Convert2Number(c)
        && argc > 3 && argv[3].Convert2Number(d)
        && argc > 4 && argv[4].Convert2Number(tx)
        && argc > 5)
        argv[5].Convert2Number(ty);
}
}}}}}
}   // namespace f4m_1423c9150

// @f4 0x1423c9260
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::AS3Constructor   as3_obj_geom_perspectiveprojection.cpp:198
namespace f4m_1423c9270 {
namespace Scaleform { namespace GFx {
namespace NumberUtil { bool IsNaN(double number); }
namespace AS3 {
class CheckResult {
    bool Result;
public:
    operator bool() const { return Result; }
};
class Value {
    uint64_t Storage[4];
public:
    CheckResult Convert2Number(double& number) const;
};
namespace Instances { namespace fl_geom {
class PerspectiveProjection {
protected:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
private:
    char ObjectState[0x38];
    float ProjectionCenterX;
    float ProjectionCenterY;
    double FocalLength;
    double FieldOfView;
};

// src: reasoned from the registered constructor and its numeric conversions
void PerspectiveProjection::AS3Constructor(unsigned argc, const Value* argv)
{
    if (argc > 0) {
        double number;
        if (argv[0].Convert2Number(number)) {
            if (number != 0.0)
                FieldOfView = number;
            if (argc > 1 && argv[1].Convert2Number(number)) {
                if (number != 0.0)
                    FocalLength = number;
                double y;
                double x;
                if (argc > 2 && argv[2].Convert2Number(x) && argv[3].Convert2Number(y)) {
                    const double centerX = x;
                    if (!NumberUtil::IsNaN(centerX) && !NumberUtil::IsNaN(y)) {
                        ProjectionCenterX = static_cast<float>(centerX);
                        ProjectionCenterY = static_cast<float>(y);
                    }
                }
            }
        }
    }
}
}}}}}
}   // namespace f4m_1423c9270

// @f4 0x1423c95c0
// Scaleform::Render::Matrix4x4<double>::Append   render_matrix4x4.h:252
namespace f4m_1423c95d0 {
// 0x80-byte value: sixteen named qwords keep the copy unrolled.
struct Src141 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
    uint64_t c;             // +0x10
    uint64_t d;             // +0x18
    uint64_t e;             // +0x20
    uint64_t f;             // +0x28
    uint64_t g;             // +0x30
    uint64_t h;             // +0x38
    uint64_t i;             // +0x40
    uint64_t j;             // +0x48
    uint64_t k;             // +0x50
    uint64_t l;             // +0x58
    uint64_t m;             // +0x60
    uint64_t n;             // +0x68
    uint64_t o;             // +0x70
    uint64_t p;             // +0x78
};

extern void Render_Matrix4x4_MultiplyMatrix_NonOpt(void*, void*, void*);

void Render_Matrix4x4_Append(Src141* src, void* p2)
{
    Src141 local;
    local.a = src->a;
    local.b = src->b;
    local.c = src->c;
    local.d = src->d;
    local.e = src->e;
    local.f = src->f;
    local.g = src->g;
    local.h = src->h;
    local.i = src->i;
    local.j = src->j;
    local.k = src->k;
    local.l = src->l;
    local.m = src->m;
    local.n = src->n;
    local.o = src->o;
    local.p = src->p;
    Render_Matrix4x4_MultiplyMatrix_NonOpt(src, p2, &local);
}
}   // namespace f4m_1423c95d0

// @f4 0x1423c98f0
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::CalculateFOV   as3_obj_geom_perspectiveprojection.cpp:193
namespace f4m_1423c9900 {
// The arc tangent.  src: reasoned name
extern "C" double atan(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x48];
    double m_d48;  // 0x48
};

// Reports the angle in degrees from the ratio.
// src: reasoned name
double fl_geom_PerspectiveProjection_CalculateFOV(Self* self, float a2)
{
    return atan((double)a2 / (self->m_d48 * 2.0)) * 114.59155902616465;
}
}   // namespace f4m_1423c9900

// @f4 0x1423c9ce0
// Scaleform::Render::Matrix4x4<double>::GetInverse   render_matrix4x4.h:1325
namespace f4m_1423c9cf0 {
// src: PC_PDB_2019 0x1423c9cf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12, Element v13, Element v14, Element v15,
                      Element v16)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
                this->M[3][0] = v13;
                this->M[3][1] = v14;
                this->M[3][2] = v15;
                this->M[3][3] = v16;
            }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix4x4 GetInverse() const;
        };

        // The inverse by cofactors: the 2x2 determinants of the lower rows give the first column's cofactors and
        // the determinant; those of other row pairs give the rest. A matrix that cannot be inverted gives the
        // identity with the translation negated.
        template <>
        Matrix4x4<double> Matrix4x4<double>::GetInverse() const
        {
            double a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            double a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            double a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            double a30 = M[3][0], a31 = M[3][1], a32 = M[3][2], a33 = M[3][3];

            double pair0 = a20 * a31 - a21 * a30;
            double pair1 = a20 * a32 - a22 * a30;
            double pair2 = a20 * a33 - a23 * a30;
            double pair3 = a21 * a32 - a22 * a31;
            double pair4 = a21 * a33 - a23 * a31;
            double pair5 = a22 * a33 - a23 * a32;

            double c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            double c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            double c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            double c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            double determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix4x4<double> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            double scale = 1 / determinant;

            double r00 = c00 * scale;
            double r10 = c10 * scale;
            double r20 = c20 * scale;
            double r30 = c30 * scale;

            double r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r31 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            double r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r32 = -(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            double r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r33 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            return Matrix4x4<double>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23, r30, r31, r32, r33);
        }
    }
}
}   // namespace f4m_1423c9cf0

// @f4 0x1423ca810
// Scaleform::Render::Matrix4x4<double>::Invert   render_matrix4x4.h:338
namespace f4m_1423ca820 {
// Reasoned: a 128-byte value (copied as a whole).
struct FUN_1423ca820_Value
{
    uint64_t data[16];
};

struct FUN_1423ca820_Object
{
    FUN_1423ca820_Value Render_Matrix4x4_GetInverse(); // computes the value from the current state
    void                Render_Matrix4x4_Invert();

    FUN_1423ca820_Value value; // 0x00
};

// Replaces the object with the value it computes.
void FUN_1423ca820_Object::Render_Matrix4x4_Invert()
{
    value = Render_Matrix4x4_GetInverse();
}
}   // namespace f4m_1423ca820

// @f4 0x1423caa50
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::MakeInstance   as3_obj_geom_perspectiveprojection.h:192
namespace f4m_1423caa60 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);
double tan_f(double);

extern unsigned char DAT_142f0b5f0[];
extern double DAT_142f0ba98;
extern double DAT_142f0baa8;

uint64_t fl_geom_PerspectiveProjection_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x58) = 0;
        const double value4 = DAT_142f0ba98;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0b5f0);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x437a0000;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x50) = 0x404b800000000000ULL;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x437a0000;
        const double callResult3 = tan_f(value4);
        const double value10 = DAT_142f0baa8;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<double*>(callResult1 + 0x48) = (value10 / callResult3);
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423caa60

// @f4 0x1423cae40
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::MakeObject   as3_obj_geom_perspectiveprojection.cpp:267
namespace f4m_1423cae50 {
extern "C" void* AS3_Traits_Alloc(void* self);
extern "C" void fl_Object_ctor_3(void* self, void* a);
extern "C" double tan_f(double x);
extern "C" void AS3_Value_Pick(void* self, void* a);
extern "C" double DAT_142f0ba98;
extern "C" double DAT_142f0baa8;
extern "C" float DAT_142f0b5f0[];

struct Cls_1423cae50 {
    void* unk00;
    uint8_t unk08[0x38];
    uint32_t unk40;
    uint32_t unk44;
    double unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void fl_geom_PerspectiveProjection_MakeObject(void* self, void* a, void* b)
{
    void* rbx = AS3_Traits_Alloc(b);
    if (rbx != nullptr) {
        fl_Object_ctor_3(rbx, b);
        Cls_1423cae50* obj = static_cast<Cls_1423cae50*>(rbx);
        obj->unk58 = 0;
        double xmm0 = DAT_142f0ba98;
        obj->unk00 = DAT_142f0b5f0;
        obj->unk40 = 0x437a0000U;
        obj->unk50 = 0x404b800000000000ULL;
        obj->unk44 = 0x437a0000U;
        double t = tan_f(xmm0);
        obj->unk48 = DAT_142f0baa8 / t;
    } else {
        rbx = nullptr;
    }
    AS3_Value_Pick(a, rbx);
}
}   // namespace f4m_1423cae50

// @f4 0x1423cb550
// Scaleform::Render::Matrix4x4<double>::Prepend   render_matrix4x4.h:234
namespace f4m_1423cb560 {
struct Object;
struct Localm88;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

struct Localm88
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

void Render_Matrix4x4_MultiplyMatrix_NonOpt(Object*, void*, unsigned __int64);

void Render_Matrix4x4_Prepend(Object* apThis, unsigned __int64 auiArg1)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = apThis->u0;
	kLocalm88.u8 = apThis->u8;
	kLocalm88.u10 = apThis->u10;
	kLocalm88.u18 = apThis->u18;
	kLocalm88.u20 = apThis->u20;
	kLocalm88.u28 = apThis->u28;
	kLocalm88.u30 = apThis->u30;
	kLocalm88.u38 = apThis->u38;
	kLocalm88.u40 = apThis->u40;
	kLocalm88.u48 = apThis->u48;
	kLocalm88.u50 = apThis->u50;
	kLocalm88.u58 = apThis->u58;
	kLocalm88.u60 = apThis->u60;
	kLocalm88.u68 = apThis->u68;
	kLocalm88.u70 = apThis->u70;
	kLocalm88.u78 = apThis->u78;
	Render_Matrix4x4_MultiplyMatrix_NonOpt(apThis, &kLocalm88, auiArg1);
}
}   // namespace f4m_1423cb560

// @f4 0x1423cb880
// Scaleform::Render::Matrix4x4<double>::Rotation   render_matrix4x4.h:923
namespace f4m_1423cb890 {
// src: PC_PDB_2019 0x1423cb890 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point3
        {
        public:
            T x;
            T y;
            T z;
        };

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        template <class T> class Matrix4x4;

        // src: PDB 1.10.155 (base, constructor, Clear, SetIdentity, Rotation)
        template <>
        class Matrix4x4<double> : public Matrix4x4Data<double>
        {
        public:
            Matrix4x4() { SetIdentity(); }

            void Clear() { memset(M, 0, sizeof(M)); }
            void SetIdentity()
            {
                Clear();
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            static Matrix4x4 Rotation(double angle, const Point3<double>& axis);
        };

        Matrix4x4<double> Matrix4x4<double>::Rotation(double angle, const Point3<double>& axis)
        {
            Matrix4x4<double> result;

            // the rotation by angle about the unit axis
            double cosine = cosf((float)angle);
            double sine = sinf((float)angle);
            double versine = 1.0f - cosine;
            double xSq = axis.x * axis.x;
            double ySq = axis.y * axis.y;
            double zSq = axis.z * axis.z;
            double xyV = axis.x * axis.y * versine;
            double xzV = axis.x * axis.z * versine;
            double yzV = axis.y * axis.z * versine;
            double xSin = axis.x * sine;
            double ySin = axis.y * sine;
            double zSin = axis.z * sine;

            result.M[0][0] = xSq * versine + cosine;
            result.M[0][1] = xyV - zSin;
            result.M[0][2] = xzV + ySin;
            result.M[1][0] = xyV + zSin;
            result.M[1][1] = ySq * versine + cosine;
            result.M[1][2] = yzV - xSin;
            result.M[2][0] = xzV - ySin;
            result.M[2][1] = yzV + xSin;
            result.M[2][2] = zSq * versine + cosine;

            return result;
        }
    }
}
}   // namespace f4m_1423cb890

// @f4 0x1423cbd80
// Scaleform::Render::Matrix2x4<double>::SetInverse   render_matrix2x4.h:907
namespace f4m_1423cbd90 {
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4 {
public:
    void SetIdentity() {
        M[0][0] = T(1); M[0][1] = T(0); M[0][2] = T(0); M[0][3] = T(0);
        M[1][0] = T(0); M[1][1] = T(1); M[1][2] = T(0); M[1][3] = T(0);
    }
    void SetInverse(const Matrix2x4<T>& m);
    T M[2][4];
};
}}

// src: PC_PDB_2019 0x1423cbd90
template <>
void Scaleform::Render::Matrix2x4<double>::SetInverse(const Matrix2x4<double>& m) {
    double det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0) {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    } else {
        double invDet = 1.0 / det;
        M[0][0] = m.M[1][1] * invDet;
        M[1][1] = m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
}   // namespace f4m_1423cbd90

// @f4 0x1423cc0f0
// Scaleform::Render::Matrix4x4<double>::Transpose   render_matrix4x4.h:596
namespace f4m_1423cc100 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    Matrix4x4 GetTranspose() const
    {
        Matrix4x4 m;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m.M[j][i] = M[i][j];
            }
        }
        return m;
    }

    // Swaps rows and columns.
    // src: PC_PDB_2019 0x1423cc100
    void Transpose()
    {
        *this = GetTranspose();
    }

    T M[4][4];
};

template void Matrix4x4<double>::Transpose();

}
}
}   // namespace f4m_1423cc100

// @f4 0x1423cc490
// Scaleform::Render::Matrix4x4<double>::View   render_matrix4x4.h:1036
namespace f4m_1423cc4a0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4;

template<typename T>
class Matrix3x4
{
public:
    Matrix3x4() {}

    Matrix3x4(const Matrix4x4<T>& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = m.M[2][0];
        M[2][1] = m.M[2][1];
        M[2][2] = m.M[2][2];
        M[2][3] = m.M[2][3];
    }

    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up);

    T M[3][4];
};

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    // View (camera) matrix: the 3x4 view transform in the top three rows, then (0, 0, 0, 1).
    // src: PC_PDB_2019 0x1423cc4a0
    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up)
    {
        // The top three rows are viewed as a Matrix3x4 constructed in place (from an unset matrix; View overwrites them).
        Matrix4x4<T> m;
        Matrix3x4<T>* m34 = new (this) Matrix3x4<T>(m);
        m34->View(eye, lookAt, up);
        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    T M[4][4];
};

template void Matrix4x4<double>::View(const Point3<double>& eye, const Point3<double>& lookAt, const Point3<double>& up);

}
}
}   // namespace f4m_1423cc4a0

// @f4 0x1423cc750
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::add   as3_obj_geom_vector3d.cpp:167
namespace f4m_1423cc760 {
// src: PC_PDB_2019 0x1423cc760

extern "C" char DAT_142f0ae30[];
extern "C" void fl_Object_ctor_3(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void add(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423cc760
void Vector3D::add(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        fl_Object_ctor_3(mem, traits);
        *((void**)mem) = DAT_142f0ae30;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x + v->x;
    res->y = y + v->y;
    res->z = z + v->z;

    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace f4m_1423cc760

// @f4 0x1423cd4a0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomRightSet   as3_obj_geom_rectangle.cpp:127
namespace f4m_1423cd4b0 {
struct EventPayload;
struct DisplayEvent
{
    EventPayload* payload;
    struct EventReference* reference;
};

struct EventReference
{
    void* vtable;
    void* movie;
    void* owner;
    uint32_t references;
};

struct MovieRoot;

struct MovieState
{
    void* stateSlots[16];
    MovieRoot* root;
};

struct PointerEvent
{
    uint64_t eventState[8];
    double x;
    double y;
};

struct DragHandler
{
    void* vtable;
    void* owner;
    void* callback;
    void* target;
    void* state;
    MovieState* movie;
    void* capture;
    void* dragTarget;
    double dragY;
    double dragX;
    double originX;
    double originY;

    void fl_geom_Rectangle_bottomRightSet(void* sender, const PointerEvent* position);
};

DisplayEvent* VM_Error_ctor(DisplayEvent* event, unsigned eventId, MovieRoot* root);
void AS3_VM_ThrowTypeError(MovieRoot* root, DisplayEvent* event);
void GFx_ASStringNode_ReleaseNode(EventReference* reference);

void DragHandler::fl_geom_Rectangle_bottomRightSet(void* sender, const PointerEvent* position)
{
    if (!position)
    {
        MovieRoot* root = movie->root;
        DisplayEvent event;
        AS3_VM_ThrowTypeError(root, VM_Error_ctor(&event, 0x3f1, root));
        EventReference* reference = event.reference;
        if (--reference->references == 0)
            GFx_ASStringNode_ReleaseNode(reference);
    }
    else
    {
        dragX = position->x - originX;
        dragY = position->y - originY;
    }
}
}   // namespace f4m_1423cd4b0

// @f4 0x1423cd7d0
// Scaleform::GFx::AS3::Instances::fl_geom::Point::clone   as3_obj_geom_point.cpp:82
namespace f4m_1423cd7e0 {
// src: reasoned name
struct Variant_1423c6600;

struct Value_1423cd7e0 {
    int32_t type;        
    uint32_t unk04;      
    uint64_t data;       
    double number;       
    uint64_t unk18;      
};
void AS3_Value_ReleaseWeakRef(Variant_1423c6600*);
void AS3_Value_ReleaseInternal(Variant_1423c6600*);

static inline void ReleaseValue_1423cd7e0(Value_1423cd7e0* value, int bitsCopy)
{
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(reinterpret_cast<Variant_1423c6600*>(value));
        else
            AS3_Value_ReleaseInternal(reinterpret_cast<Variant_1423c6600*>(value));
    }
}

struct Inner_1423cd7e0 {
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
    void* target;      
};

struct Holder_1423cd7e0 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    Inner_1423cd7e0* inner;   
    uint64_t unk30;           
    uint64_t unk38;           
    double x;                 
    double y;                 
};

extern "C" char DAT_142eb3c50;

void AS3_VM_constructBuiltinObject(void* obj, void* output, void* arg, const char* className, uint32_t count, Value_1423cd7e0* values);

void fl_geom_Point_clone(Holder_1423cd7e0* holder, void* arg)
{
    Value_1423cd7e0 values[2];
    values[0].type = 4;
    values[0].data = 0;
    values[0].number = holder->x;
    values[1].type = 4;
    values[1].data = 0;
    values[1].number = holder->y;

    void* result;
    AS3_VM_constructBuiltinObject(holder->inner->target, &result, arg, &DAT_142eb3c50, 2, values);

    Value_1423cd7e0* p = values + 2;
    for (int i = 1; i >= 0; --i) {
        p -= 1;
        ReleaseValue_1423cd7e0(p, p->type);
    }
}
}   // namespace f4m_1423cd7e0

// @f4 0x1423cdae0
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::colorSet   as3_obj_geom_colortransform.cpp:72
namespace f4m_1423cdaf0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property setter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorSet(const Value&, UInt32 value)
{
    redMultiplier = greenMultiplier = blueMultiplier = 0.0;
    redOffset = static_cast<float>((value >> 16) & 0xFF);
    greenOffset = static_cast<float>((value >> 8) & 0xFF);
    blueOffset = static_cast<float>(value & 0xFF);
}

}
}
}
}
}
}   // namespace f4m_1423cdaf0

// @f4 0x1423ceaa0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::containsPoint   as3_obj_geom_rectangle.cpp:237
namespace f4m_1423ceab0 {
// src: PC_PDB_2019 0x1423ceab0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::containsPoint(bool& result, Point* point)
{
    if (!point)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    const double px = point->x;
    const double py = point->y;
    result = x + width > px && px >= x && y + height > py && py >= y;
}

} }

} } }
}   // namespace f4m_1423ceab0

// @f4 0x1423cec50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::createBox   as3_obj_geom_matrix.cpp:146
namespace f4m_1423cec60 {
namespace Scaleform {
namespace Render {

template<class T>
class Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5) {
        M[0][2] = 0.0;
        M[1][2] = 0.0;
        M[0][0] = v0;
        M[1][0] = v1;
        M[0][1] = v2;
        M[1][1] = v3;
        M[0][3] = v4;
        M[1][3] = v5;
    }

    Matrix2x4& AppendRotation(T radians) throw();

    Matrix2x4& AppendScaling(T sx, T sy) {
        M[0][0] *= sx;
        M[0][1] *= sx;
        M[0][3] *= sx;
        M[1][0] *= sy;
        M[1][1] *= sy;
        M[1][3] *= sy;
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) {
        M[0][3] += dx;
        M[1][3] += dy;
        return *this;
    }
};

}

namespace GFx {
namespace AS3 {

struct Matrix_1423cec60 {
    char pad00[0x40];
    double a;  // +0x40
    double b;  // +0x48
    double c;  // +0x50
    double d;  // +0x58
    double tx; // +0x60
    double ty; // +0x68

    void createBox_1423cec60(void* result, double scaleX, double scaleY, double rotation, double tx_, double ty_);
};

void Matrix_1423cec60::createBox_1423cec60(void* result, double scaleX, double scaleY, double rotation, double tx_, double ty_) {
    Render::Matrix2x4<double> m(a, b, c, d, tx, ty);
    m.AppendRotation(rotation);
    m.AppendScaling(scaleX, scaleY);
    m.AppendTranslation(tx_, ty_);
    a = m.M[0][0];
    b = m.M[1][0];
    c = m.M[0][1];
    d = m.M[1][1];
    tx = m.M[0][3];
    ty = m.M[1][3];
}

}
}
}
}   // namespace f4m_1423cec60

// @f4 0x1423ced50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::createGradientBox   as3_obj_geom_matrix.cpp:157
namespace f4m_1423ced60 {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            Matrix2x4& AppendRotation(T radians);

            Matrix2x4& AppendScaling(T sx, T sy)
            {
                M[0][0] *= sx;
                M[0][1] *= sx;
                M[0][2] *= sx;
                M[0][3] *= sx;
                M[1][0] *= sy;
                M[1][1] *= sy;
                M[1][2] *= sy;
                M[1][3] *= sy;
                return *this;
            }

            Matrix2x4& AppendTranslation(T tx, T ty)
            {
                M[0][3] += tx;
                M[1][3] += ty;
                return *this;
            }

            __declspec(align(16)) T M[2][4];
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[7];
                    };
                }

                namespace fl_geom
                {
                    class Matrix : public fl::Object
                    {
                    public:
                        void createGradientBox(const Value& result, double width, double height, double rotation, double tx, double ty);

                        void SetMatrix(const Render::Matrix2x4<double>& m)
                        {
                            a = m.M[0][0];
                            b = m.M[1][0];
                            c = m.M[0][1];
                            d = m.M[1][1];
                            this->tx = m.M[0][3];
                            this->ty = m.M[1][3];
                        }

                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PC_PDB_2019 0x1423ced60
                    void Matrix::createGradientBox(const Value& result, double width, double height, double rotation, double tx, double ty)
                    {
                        float w = (float)width;
                        float h = (float)height;
                        Render::Matrix2x4<double> m;
                        m.AppendRotation((float)rotation);
                        m.AppendScaling(w * 0.0006103515625f, h * 0.0006103515625f);
                        m.AppendTranslation((float)tx + w * 0.5f, (float)ty + h * 0.5f);
                        SetMatrix(m);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ced60

// @f4 0x1423ceec0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::crossProduct   as3_obj_geom_vector3d.cpp:190
namespace f4m_1423ceed0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode() throw();
    uint8_t pad[0x18];
    int RefCount;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() throw() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;

template <unsigned N> class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    void Release() throw()
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
    virtual ~RefCountBaseGC();
    uint8_t pad[0x18];
    mutable uint32_t RefCount;
    uint32_t pad2;
};

class Traits {
public:
    void* Alloc() const throw();
    uint8_t pad[0x80];
    VM* pVM;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class VM {
public:
    enum ErrorID {
        eConvertNullToObjectError = 0x3f1
    };
    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances { namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    Object(InstanceTraits::Traits& t) throw();
    InstanceTraits::Traits* pTraits;
    uint8_t pad3[0x40 - 0x30];
    VM& GetVM() const { return *pTraits->pVM; }
};

} }

template <class T> class Pickable {
public:
    T* pObject;
    Pickable(T* p) throw()
    {
        if (p)
            pObject = p;
        else
            pObject = 0;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

template <class T> class SPtr {
public:
    void Release()
    {
        if ((uintptr_t)pObject & 1)
            pObject = (T*)((char*)pObject - 1);
        else
            pObject->Release();
    }
    void SetPtr(T* p)
    {
        if (p != pObject) {
            if (pObject)
                Release();
            pObject = p;
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_geom {

class Vector3D : public fl::Object {
public:
    virtual ~Vector3D();
    Vector3D(InstanceTraits::Traits& t) throw() : fl::Object(t), x(0), y(0), z(0), w(0) {}
    void crossProduct(SPtr<Vector3D>& result, Vector3D* v) throw();
    double x, y, z, w;
};

extern "C" void AS3_VM_ThrowTypeError(VM& vm, void* error) throw();
extern "C" void fl_Object_ctor_3(void* obj, const InstanceTraits::Traits& t) throw();
extern const void* const DAT_142f0ae30[];

// src: PC_PDB_2019 0x1423ceed0
void Vector3D::crossProduct(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v)
        return (GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM())));

    InstanceTraits::Traits& tr = *pTraits;
    Pickable<Vector3D> r = (Vector3D*)tr.Alloc();
    if (r.pObject) {
        fl_Object_ctor_3(r.pObject, tr);
        *(const void**&)r.pObject = DAT_142f0ae30;
        r->x = 0;
        r->y = 0;
        r->z = 0;
        r->w = 0;
    }

    double tx = (y * v->z - z * v->y);
    double ty = (z * v->x - x * v->z);
    double tz = (x * v->y - y * v->x);

    r->x = tx;
    r->y = ty;
    r->z = tz;

    result.SetPtr(r.pObject);
}

} } } } }
}   // namespace f4m_1423ceed0

// @f4 0x1423cf080
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::decompose   as3_obj_geom_matrix3d.cpp:291
namespace f4m_1423cf090 {
struct RefObj {
    char pad[0x18];
    int refCount;
};

struct Status {
    int code;
    RefObj* obj;
};

struct Source {
    char pad[0x28];
    void* ptr;
};

struct Holder {
    char pad[0x80];
    void* obj;
};

Status* VM_Error_ctor(Status* out, int code, void* obj);
void AS3_VM_ThrowError(void* a, Status* b);
void GFx_ASStringNode_ReleaseNode(RefObj* obj);

void fl_geom_Matrix3D_decompose(Source* src) {
    Status st;
    void* o = ((Holder*)src->ptr)->obj;
    AS3_VM_ThrowError(o, VM_Error_ctor(&st, 1001, o));
    RefObj* obj = st.obj;
    if (--obj->refCount == 0)
        GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace f4m_1423cf090

// @f4 0x1423cf0d0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::decrementBy   as3_obj_geom_vector3d.cpp:223
namespace f4m_1423cf0e0 {
struct Vec3_1423cf0e0 {
    double x;
    double y;
    double z;
};

struct Obj_1423cf0e0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    Vec3_1423cf0e0 position;
};

struct Ref_1423cf0e0 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Holder_1423cf0e0 {
    uint8_t unk00[8];
    Ref_1423cf0e0* ref;
};

void* VM_Error_ctor(void* out, int type, void* arg);
void AS3_VM_ThrowTypeError(void* arg, void* result);
void GFx_ASStringNode_ReleaseNode(Ref_1423cf0e0* ref);

void fl_geom_Vector3D_decrementBy(Obj_1423cf0e0* obj, void* unused, Obj_1423cf0e0* other)
{
    if (other == 0)
    {
        void* inner = *(void**)((uint8_t*)obj->unk28 + 0x80);
        Holder_1423cf0e0 holder;
        void* result = VM_Error_ctor(&holder, 0x3f1, inner);
        AS3_VM_ThrowTypeError(inner, result);
        Ref_1423cf0e0* ref = holder.ref;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        obj->position.x -= other->position.x;
        obj->position.y -= other->position.y;
        obj->position.z -= other->position.z;
    }
}
}   // namespace f4m_1423cf0e0

// @f4 0x1423cf2d0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::deltaTransformVector   as3_obj_geom_matrix3d.cpp:298
namespace f4m_1423cf2e0 {
extern const void* const DAT_142f0ae30[];

namespace Scaleform
{
namespace Render
{
// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Point3
{
public:
    Point3() {}
    template <class V> explicit Point3(const V& o) : x(o.x), y(o.y), z(o.z) {}
    Point3(T x, T y, T z) : x(x), y(y), z(z) {}
    T x, y, z;
};

// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Matrix4x4
{
public:

    Matrix4x4(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void SetTranslation(const Point3<T>& p) { M[0][3] = p.x; M[1][3] = p.y; M[2][3] = p.z; }
    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T& Tz() { return M[2][3]; }

    Point3<T> Transform(const Point3<T>& point) const
    {
        const T x = M[0][0] * point.x + M[0][1] * point.y + M[0][2] * point.z + M[0][3];
        const T y = M[1][0] * point.x + M[1][1] * point.y + M[1][2] * point.z + M[1][3];
        const T z = M[2][0] * point.x + M[2][1] * point.y + M[2][2] * point.z + M[2][3];
        return Point3<T>(x, y, z);
    }

    T M[4][4];
};
}

namespace GFx
{
class DisplayObject;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3
{
// src: PC_PDB_2019 0x1420d8800
class VM
{
public:
    enum ErrorID
    {
        NullPointerError = 1009
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID id;
        ASString message;
    };

    void ThrowUninitializedError(const Error& error) throw();
};

// src: PC_PDB_2019 0x142080150
class Traits
{
public:
    void* Alloc() const;

    const void* vftable;
    void* pMemoryHeap;
    void* pAllocator;
    void* pCollector;
    unsigned refCount;
    unsigned flags;
    void* pParent;
    void* pConstructor;
    void* pNamespace;
    void* pTypeInfo;
    void* pBindings;
    void* pSlots;
    void* pSlotNames;
    void* pVTable;
    void* pInterfaces;
    void* pDomain;
    void* pScope;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 0x1420c6790
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (refCount & 0x3fffff)
        {
            --refCount;
            ReleaseInternal();
        }
    }

protected:
    const void* vftable;
    void* pNext;
    void* pPrev;
    void* pCollector;
    mutable unsigned refCount;

private:
    void ReleaseInternal() const;
};

// src: PC_PDB_2019 0x1423cf2e0
template <class T>
class SPtr
{
public:
    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
                if (tagged & 1)
                    pObject = reinterpret_cast<T*>(tagged - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019 0x142166f40
class Object : public RefCountBaseGC<328>
{
protected:
    explicit Object(InstanceTraits::Traits& traits) throw();

public:
    InstanceTraits::Traits* pTraits;
    void* pPrototype;
    void* pDynamicSlots;
};
}

namespace fl_geom
{
// src: PC_PDB_2019 0x1423cf2e0
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) throw()
        : Object(traits)
    {
        vftable = DAT_142f0ae30;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

    double x;
    double y;
    double z;
    double w;
};

// src: PC_PDB_2019 0x1423cf2e0
class Matrix3D : public fl::Object
{
public:
    void deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v);

private:
    Render::Matrix4x4<double> mat4;
    DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x1423cf2e0
void Matrix3D::deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v)
{
    if (!v)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::NullPointerError, vm));
        return;
    }

    Render::Point3<double> vp; vp.x = v->x; vp.y = v->y; vp.z = v->z;
    Render::Matrix4x4<double> mat4NoTrans = mat4;
    mat4NoTrans.Tx() = mat4NoTrans.Ty() = mat4NoTrans.Tz() = 0.0;
    const Render::Point3<double> point = mat4NoTrans.Transform(vp);

    InstanceTraits::Traits& traits = *v->pTraits;
    Vector3D* transformed = new (traits.Alloc()) Vector3D(traits);
    transformed->x = point.x;
    transformed->y = point.y;
    transformed->z = point.z;
    result.Pick(transformed);
}
}
}
}
}
}
}   // namespace f4m_1423cf2e0

// @f4 0x1423cf5f0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::dotProduct   as3_obj_geom_vector3d.cpp:238
namespace f4m_1423cf600 {
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::dotProduct  // src: PDB 1.10.155

struct ASStringNode_1423cf600
{
	char pad[0x18];
	int RefCount;
};

struct ErrorMessage_1423cf600
{
	ASStringNode_1423cf600* pNode;
};

struct VMError_1423cf600
{
	int ID;
	char pad[4];
	ErrorMessage_1423cf600 Message;
};

struct Traits_1423cf600
{
	char pad[0x80];
	void* pVM;
};

extern "C" {
VMError_1423cf600* VM_Error_ctor(VMError_1423cf600* error, int id, void* pVM);
void AS3_VM_ThrowTypeError(void* pVM, VMError_1423cf600* error);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1423cf600* pNode);
}

struct Vector3D_1423cf600
{
	char pad[0x28];
	Traits_1423cf600* pTraits;
	char pad2[0x10];
	double x;
	double y;
	double z;

	void dotProduct(double* result, Vector3D_1423cf600* a);
};

void Vector3D_1423cf600::dotProduct(double* result, Vector3D_1423cf600* a)
{
	if (!a)
	{
		void* pVM = pTraits->pVM;
		VMError_1423cf600 error;
		VMError_1423cf600* errorPtr = VM_Error_ctor(&error, 0x3f1, pVM);
		AS3_VM_ThrowTypeError(pVM, errorPtr);
		ASStringNode_1423cf600* pNode = error.Message.pNode;
		if (--pNode->RefCount == 0)
			GFx_ASStringNode_ReleaseNode(pNode);
		return;
	}
	*result = a->y * y + a->x * x + a->z * z;
}
}   // namespace f4m_1423cf600

// @f4 0x1423cf680
// Scaleform::GFx::AS3::Instances::fl_geom::Point::equals   as3_obj_geom_point.cpp:89
namespace f4m_1423cf690 {
struct FUN_1423cf690_Shared {
    char unknown0[0x18];
    int32_t count;
};

struct FUN_1423cf690_Message {
    void* unknown0;
    FUN_1423cf690_Shared* data;
};

struct FUN_1423cf690_Machine;

struct FUN_1423cf690_Context {
    char unknown0[0x80];
    FUN_1423cf690_Machine* machine;
};

struct FUN_1423cf690_Value {
    char unknown0[0x28];
    FUN_1423cf690_Context* context;
    char unknown30[0x10];
    double first;
    double second;

    void fl_geom_Point_equals(bool* result, FUN_1423cf690_Value* other);
};

void* VM_Error_ctor(FUN_1423cf690_Message* message, uint32_t code, FUN_1423cf690_Machine* machine);
void AS3_VM_ThrowTypeError(FUN_1423cf690_Machine* machine, void* error);
void GFx_ASStringNode_ReleaseNode(FUN_1423cf690_Shared* data);

// Compares the two values into the result flag; a missing other value raises the script error 0x3f1 instead.
void FUN_1423cf690_Value::fl_geom_Point_equals(bool* result, FUN_1423cf690_Value* other)
{
    if (!other) {
        FUN_1423cf690_Machine* machine = context->machine;
        FUN_1423cf690_Message message;
        AS3_VM_ThrowTypeError(machine, VM_Error_ctor(&message, 0x3f1, machine));
        FUN_1423cf690_Shared* data = message.data;
        if (--data->count == 0) {
            GFx_ASStringNode_ReleaseNode(data);
        }
        return;
    }
    *result = first == other->first && second == other->second;
}
}   // namespace f4m_1423cf690

// @f4 0x1423cf710
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::equals   as3_obj_geom_rectangle.cpp:280
namespace f4m_1423cf720 {
// src: PC_PDB_2019 0x1423cf720
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::equals(bool& result, Rectangle* toCompare)
{
    if (!toCompare)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    result = x == toCompare->x && y == toCompare->y && width == toCompare->width && height == toCompare->height;
}

} }

} } }
}   // namespace f4m_1423cf720

// @f4 0x1423cffd0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::inflatePoint   as3_obj_geom_rectangle.cpp:299
namespace f4m_1423cffe0 {
// src: reasoned name for the two incoming coordinate adjustments.
struct CoordinateUpdate {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double horizontal;
    double vertical;
};

struct UpdateReceiver;

// src: reasoned name for the object that provides the message receiver.
struct UpdateContext {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    UpdateReceiver* receiver;
};

// src: reasoned name for the state holding the coordinates and offsets.
struct CoordinateState {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    UpdateContext* context;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double verticalOffset;
    double horizontalOffset;
    double horizontalRemaining;
    double verticalRemaining;
};

// src: reasoned name for the reference-counted message data.
struct UpdateReference {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    int32_t refCount;
};

// src: reasoned name for the message passed to the receiver.
struct UpdateMessage {
    void* payload;
    UpdateReference* reference;
};

UpdateMessage* VM_Error_ctor(UpdateMessage* message, int32_t id, UpdateReceiver* receiver);
void AS3_VM_ThrowTypeError(UpdateReceiver* receiver, const UpdateMessage* message);
void GFx_ASStringNode_ReleaseNode(UpdateReference* reference);

// src: reasoned name based on the paired coordinate adjustments.
void ApplyCoordinateUpdate(CoordinateState* state, void*, const CoordinateUpdate* update)
{
    if (!update)
    {
        UpdateReceiver* receiver = state->context->receiver;
        UpdateMessage message;
        AS3_VM_ThrowTypeError(receiver, VM_Error_ctor(&message, 1009, receiver));
        UpdateReference* reference = message.reference;
        if (--reference->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(reference);
        }
    }
    else
    {
        const double horizontal = update->horizontal;
        const double vertical = update->vertical;
        state->horizontalRemaining -= horizontal;
        state->horizontalOffset += horizontal * 2.0;
        state->verticalRemaining -= vertical;
        state->verticalOffset += vertical * 2.0;
    }
}
}   // namespace f4m_1423cffe0

// @f4 0x1423d0070
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::interpolate   as3_obj_geom_matrix3d.cpp:335
namespace f4m_1423d0080 {
// An engine object with a plain reference count.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    int32_t refCount;  // +0x18
};

// The 16-byte lookup entry the helper fills in: a request id and the object it
// resolved to.  src: reasoned name
struct LookupEntry {
    uint32_t id;         // +0x00
    uint32_t pad04;      // +0x04
    RefObject* object;   // +0x08
};

// The record lookup source, reached from the host object.  src: reasoned name
struct LookupTable {
    char pad00[0x80];
    void* owner;  // +0x80
};

// The object this function is a member of.  src: reasoned name
struct LookupHost {
    char pad00[0x28];
    LookupTable* table;  // +0x28
};

extern "C" LookupEntry* VM_Error_ctor(LookupEntry* entry, uint32_t id, void* owner);
extern "C" void AS3_VM_ThrowError(void* owner, LookupEntry* entry);
extern "C" void GFx_ASStringNode_ReleaseNode(RefObject* object);

// Resolves the table's entry 1001, stores it and releases the temporary
// reference.  src: reasoned name
void fl_geom_Matrix3D_interpolate(LookupHost* self)
{
    void* owner = self->table->owner;
    LookupEntry entry;
    LookupEntry* resolved = VM_Error_ctor(&entry, 0x3e9, owner);
    AS3_VM_ThrowError(owner, resolved);

    RefObject* object = entry.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace f4m_1423d0080

// @f4 0x1423d01a0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::interpolateTo   as3_obj_geom_matrix3d.cpp:342
namespace f4m_1423d01b0 {
struct Movie;
struct ValueStorage
{
    void* dispatch;
    void* context;
    void* value;
    uint32_t references;
};
struct MovieValue
{
    uintptr_t value;
    ValueStorage* storage;
};
struct MenuState
{
    uint8_t stateFields[0x80];
    Movie* movie;
};
struct MenuAction
{
    uint8_t actionFields[0x28];
    MenuState* state;
};

MovieValue* VM_Error_ctor(MovieValue*, uint32_t, Movie*);
void AS3_VM_ThrowError(Movie*, MovieValue*);
void GFx_ASStringNode_ReleaseNode(ValueStorage*);

void fl_geom_Matrix3D_interpolateTo(MenuAction* action)
{
    Movie* movie = action->state->movie;
    MovieValue value;
    AS3_VM_ThrowError(movie, VM_Error_ctor(&value, 1001, movie));
    ValueStorage* storage = value.storage;
    if (!--storage->references)
        GFx_ASStringNode_ReleaseNode(storage);
}
}   // namespace f4m_1423d01b0

// @f4 0x1423d1410
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::nearEquals   as3_obj_geom_vector3d.cpp:275
namespace f4m_1423d1420 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 0x3f1
    };

    class Error {
    public:
        int ID;
        int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm) throw();
    };

    void ThrowUninitializedError(const Error& e) throw();
};

static inline double Abs_1423d1420(double v) {
    if (v < 0.0) {
        v = -v;
    }
    return v;
}

class Vector3D {
public:
    char pad00[0x28];
    char* pTraits; // +0x28
    char pad30[0x10];
    double x;      // +0x40
    double y;      // +0x48
    double z;      // +0x50
    double w;      // +0x58

    void nearEquals_1423d1420(bool& result, Vector3D* toCompare, double tolerance, bool allFour);
};

void Vector3D::nearEquals_1423d1420(bool& result, Vector3D* toCompare, double tolerance, bool allFour) {
    if (!toCompare) {
        VM* vm = *reinterpret_cast<VM**>(pTraits + 0x80);
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }
    result = (Abs_1423d1420(x - toCompare->x) < tolerance) &&
             (Abs_1423d1420(y - toCompare->y) < tolerance) &&
             (Abs_1423d1420(z - toCompare->z) < tolerance);
    if (allFour) {
        result = result && (Abs_1423d1420(w - toCompare->w) < tolerance);
    }
}

}
}
}
}   // namespace f4m_1423d1420

// @f4 0x1423d16c0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::offsetPoint   as3_obj_geom_rectangle.cpp:406
namespace f4m_1423d16d0 {
struct ScriptVM;

struct ScriptTraits
{
    void* dispatch;
    uint32_t references;
    uint32_t attributes;
    void* collector;
    void* objectType;
    void* baseType;
    void* parentType;
    void* namespaceName;
    void* typeName;
    void* slots;
    void* methods;
    void* interfaces;
    void* constructor;
    void* prototype;
    void* classInfo;
    void* instanceInfo;
    void* applicationDomain;
    ScriptVM* vm;
};

struct ScriptObject
{
    void* methods;
    uint32_t references;
    uint32_t flags;
    void* collector;
    void* propertyTable;
    void* prototype;
    ScriptTraits* traits;
    void* dynamicSlots;
    void* nativeData;
};

struct ScriptPoint : ScriptObject
{
    double x;
    double y;
};

struct StringNode
{
    const char* text;
    void* manager;
    StringNode* lowerCase;
    uint32_t references;
};

struct ScriptError
{
    int32_t code;
    StringNode* message;
};

void GFx_ASStringNode_ReleaseNode(StringNode* message);
ScriptError* VM_Error_ctor(ScriptError* error, int32_t code, ScriptVM* vm);
void AS3_VM_ThrowTypeError(ScriptVM* vm, const ScriptError* error);

struct ScriptPosition : ScriptObject
{
    double width;
    double height;
    double x;
    double y;

    void fl_geom_Rectangle_offsetPoint(void*, const ScriptPoint* point);
};

void ScriptPosition::fl_geom_Rectangle_offsetPoint(void*, const ScriptPoint* point)
{
    if (!point)
    {
        ScriptVM* vm = traits->vm;
        ScriptError error;
        AS3_VM_ThrowTypeError(vm, VM_Error_ctor(&error, 1009, vm));
        StringNode* message = error.message;
        if (--message->references == 0)
            GFx_ASStringNode_ReleaseNode(message);
    }
    else
    {
        x = point->x + x;
        y = point->y + y;
    }
}
}   // namespace f4m_1423d16d0

// @f4 0x1423d2490
// Scaleform::GFx::AS3::Classes::fl_geom::Point::polar   as3_obj_geom_point.cpp:244
namespace f4m_1423d24a0 {
struct Value_1423d24a0;
void AS3_Value_ReleaseWeakRef(Value_1423d24a0* v) throw();
void AS3_Value_ReleaseInternal(Value_1423d24a0* v) throw();

struct Value_1423d24a0
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) AS3_Value_ReleaseWeakRef(this); else AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Dummy_1423d24a0
{
    void* p;
};

struct Holder_1423d24a0
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Owner_1423d24a0
{
    char pad0[0x28];
    Holder_1423d24a0* movie;    // 0x28
};

void AS3_VM_constructBuiltinObject(void* holder, Dummy_1423d24a0* result, void* out, const char* name, uint32_t count, Value_1423d24a0* args) throw();

void fl_geom_Point_polar(Owner_1423d24a0* self, void* out, double scale, double angle)
{
    Value_1423d24a0 args[2];
    args[0].Init();
    double x = cos(angle) * scale;
    args[0].number = x;
    args[1].Init();
    args[1].number = sin(angle) * scale;
    Dummy_1423d24a0 result;
    AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value_1423d24a0* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace f4m_1423d24a0

// @f4 0x1423d3230
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::projectionCenterGet   as3_obj_geom_perspectiveprojection.cpp:76
namespace f4m_1423d3240 {
extern "C" void AS3_Value_ReleaseInternal(void* object);
extern "C" void AS3_Value_ReleaseWeakRef(void* object);
extern "C" void AS3_SPtr_SetPtr(void* destination, void* source);

// A reference-counted value passed to and returned from the query.
struct LocalValue {
    union {
        uint64_t typeAndFlags;
        uint32_t type;
    };
    void* value;
    union {
        void* pointer;
        double number;
    } extra;
    void* extension;
};

struct DispatchObject {
    void** vtable;
};

struct Bridge {
    char reserved[0x390];
    DispatchObject* manager;
};

struct Subsystem {
    char reserved[0x80];
    Bridge* bridge;
};

struct SourceObject {
    char reserved[0x28];
    Subsystem* subsystem;
    char gap[0x10];
    float first;
    float second;
};

typedef void (*QueryFn)(void*, LocalValue*, uint32_t, LocalValue*, bool);

void fl_geom_PerspectiveProjection_projectionCenterGet(SourceObject* self, void* destination) {
    LocalValue inputs[2];
    LocalValue result;
    inputs[0].type = 4;
    inputs[0].value = nullptr;
    inputs[0].extra.number = (double)self->first;
    inputs[1].type = 4;
    inputs[1].value = nullptr;
    inputs[1].extra.number = (double)self->second;
    result.type = 0;
    result.value = nullptr;

    DispatchObject* manager = self->subsystem->bridge->manager;
    ((QueryFn)manager->vtable[12])(manager, &result, 2, inputs, true);
    AS3_SPtr_SetPtr(destination, result.extra.pointer);

    uint32_t kind = result.type;
    if ((int)(kind & 0x1f) > 9) {
        uint8_t selected = (uint8_t)(kind >> 9);
        if (selected & 1)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }

    LocalValue* item = inputs + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        uint32_t k = item->type;
        if ((int)(k & 0x1f) > 9) {
            uint8_t selected = (uint8_t)(k >> 9);
            if (selected & 1)
                AS3_Value_ReleaseWeakRef(item);
            else
                AS3_Value_ReleaseInternal(item);
        }
    }
}
}   // namespace f4m_1423d3240

// @f4 0x1423d3330
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::projectionCenterSet   as3_obj_geom_perspectiveprojection.cpp:85
namespace f4m_1423d3340 {
namespace Scaleform {
namespace Render {
template<class T> class Point {
public:
    T x, y;
    Point(T x, T y) : x(x), y(y) {}
    Point(const Point& p) : x(p.x), y(p.y) {}
};
}
namespace GFx {
class DisplayObjectBase {
private:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42();
public:
    virtual void SetProjectionCenter(Render::Point<float> center);
};
class DisplayObject : public DisplayObjectBase {};
namespace AS3 {
class Value;
namespace Instances {
namespace fl { class Object { unsigned char objectState[64]; }; }
namespace fl_geom {
class Point : public fl::Object { public: double x, y; };
class PerspectiveProjection : public fl::Object {
    Render::Point<float> projectionCenter;
    double focalLength, fieldOfView;
    DisplayObject* pDispObj;
public:
    void projectionCenterSet(const Value& result, Point* value);
};

// src: PC_PDB_2019 0x1423d3340
void PerspectiveProjection::projectionCenterSet(const Value&, Point* value)
{
    projectionCenter.x = static_cast<float>(value->x);
    projectionCenter.y = static_cast<float>(value->y);
    if (pDispObj) {
        Render::Point<float> twips = projectionCenter;
        twips.x *= 20.0f;
        twips.y *= 20.0f;
        pDispObj->SetProjectionCenter(twips);
    }
}
} } } } }
}   // namespace f4m_1423d3340

// @f4 0x1423d3a50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::recompose   as3_obj_geom_matrix3d.cpp:448
namespace f4m_1423d3a60 {
struct Shared_1423d3a60
{
    char pad00[0x18];
    int refCount;               // 0x18
};

struct Result_1423d3a60
{
    void* first;                // 0x00
    Shared_1423d3a60* shared;   // 0x08
};

struct Target_1423d3a60
{
    char pad00[0x80];
    void* handle;               // 0x80
};

struct Owner_1423d3a60
{
    void fl_geom_Matrix3D_recompose();

    char pad00[0x28];
    Target_1423d3a60* target;   // 0x28
};

Result_1423d3a60* VM_Error_ctor(Result_1423d3a60* out, uint32_t id, void* handle) throw();
void AS3_VM_ThrowError(void* handle, Result_1423d3a60* result) throw();
void GFx_ASStringNode_ReleaseNode(Shared_1423d3a60* shared) throw();

void Owner_1423d3a60::fl_geom_Matrix3D_recompose()
{
    void* h = target->handle;
    Result_1423d3a60 result;
    AS3_VM_ThrowError(h, VM_Error_ctor(&result, 0x3e9, h));
    Shared_1423d3a60* shared = result.shared;
    if (--shared->refCount == 0)
        GFx_ASStringNode_ReleaseNode(shared);
}
}   // namespace f4m_1423d3a60

// @f4 0x1423d3c50
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeGet   as3_obj_geom_rectangle.cpp:167
namespace f4m_1423d3c60 {
struct Value_1423d3c60;
void AS3_Value_ReleaseWeakRef(Value_1423d3c60* v) throw();
void AS3_Value_ReleaseInternal(Value_1423d3c60* v) throw();

struct Value_1423d3c60
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) AS3_Value_ReleaseWeakRef(this); else AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Dummy_1423d3c60
{
    void* p;
};

struct Holder_1423d3c60
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Rectangle_1423d3c60
{
    char pad0[0x28];
    Holder_1423d3c60* movie;    // 0x28
    char pad30[0x10];
    double height;              // 0x40
    double width;               // 0x48

    void fl_geom_Rectangle_sizeGet(void* result);
};

void AS3_VM_constructBuiltinObject(void* holder, Dummy_1423d3c60* result, void* out, const char* name, uint32_t count, Value_1423d3c60* args) throw();

void Rectangle_1423d3c60::fl_geom_Rectangle_sizeGet(void* out)
{
    Value_1423d3c60 args[2];
    args[0].Init();
    args[0].number = width;
    args[1].Init();
    args[1].number = height;
    Dummy_1423d3c60 result;
    AS3_VM_constructBuiltinObject(movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value_1423d3c60* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace f4m_1423d3c60

// @f4 0x1423d3d10
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeSet   as3_obj_geom_rectangle.cpp:174
namespace f4m_1423d3d20 {
namespace Scaleform { namespace GFx {

// A reference-counted string node.  src: PC_PDB_2019
class ASStringNode
{
public:
    void ReleaseNode();
    char m_pad000[0x18];
    int m_iRefCount;   // 0x18
};

namespace AS3 {

// A script value.  src: PC_PDB_2019
class Value
{
public:
    uint32_t Flags;                  // 0x00
    uint32_t m_pad004;               // 0x04
    GFx::ASStringNode* m_pStringNode; // 0x08
    char m_pad010[0x10];             // 0x10
};

class VM
{
public:
    // src: reasoned
    enum ErrorID
    {
        kUninitializedProperty = 0x3f1
    };

    class Error
    {
    public:
        Error(ErrorID eID, VM& arVM) throw();
        ~Error() throw()
        {
            GFx::ASStringNode* pNode = m_pMessage;
            if (--pNode->m_iRefCount == 0)
                pNode->ReleaseNode();
        }

        ErrorID eID;                    // 0x00
        uint32_t m_pad004;              // 0x04
        GFx::ASStringNode* m_pMessage;  // 0x08
    };

    void ThrowUninitializedError(Error const& arError) throw();
};

namespace Instances {

// Per-instance script traits.  src: reasoned
struct Traits
{
    char m_pad000[0x80];
    VM* m_pVM;   // 0x80
};

class Object
{
public:
    char m_pad000[0x28];
    Traits* m_pTraits;   // 0x28
    char m_pad030[0x10];

    VM& GetVM() const { return *m_pTraits->m_pVM; }
};

namespace fl_geom {

class Point : public Object
{
public:
    double x;   // 0x40
    double y;   // 0x48
};

class Rectangle : public Object
{
public:
    double height;   // 0x40
    double width;    // 0x48
    double x;        // 0x50
    double y;        // 0x58

    void sizeSet(Value const& result, Point* value);
};

}}}}}

// src: PC_PDB_2019 0x1423d3d20
void Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeSet(
    Scaleform::GFx::AS3::Value const& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* value)
{
    if (value == NULL)
    {
        Scaleform::GFx::AS3::VM& vm = GetVM();
        vm.ThrowUninitializedError(
            Scaleform::GFx::AS3::VM::Error(
                Scaleform::GFx::AS3::VM::kUninitializedProperty, vm));
        return;
    }

    width = value->x;
    height = value->y;
}
}   // namespace f4m_1423d3d20

// @f4 0x1423d3ea0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::subtract   as3_obj_geom_vector3d.cpp:324
namespace f4m_1423d3eb0 {
// src: PC_PDB_2019 0x1423d3eb0

extern "C" char DAT_142f0ae30[];
extern "C" void fl_Object_ctor_3(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void subtract(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423d3eb0
void Vector3D::subtract(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        fl_Object_ctor_3(mem, traits);
        *((void**)mem) = DAT_142f0ae30;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x - v->x;
    res->y = y - v->y;
    res->z = z - v->z;

    // original reads result.pObject only after the coordinate subtractions,
    // at the start of the if block (keep the load inside the block)
    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace f4m_1423d3eb0

// @f4 0x1423d4280
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::toString   as3_obj_geom_colortransform.cpp:110
namespace f4m_1423d4290 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void GFx_ASStringNode_ReleaseNode(Node*);
void AS3_Value_ReleaseInternal(Number*);
void AS3_Value_ReleaseWeakRef(Number*);
Node* GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* GFx_ASString_op_plus(Text* result, const Text& suffix) const;
    Text() {}
    void GFx_ASString_Append(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct ColorTransform {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double alphaMultiplier, alphaOffset, blueMultiplier, blueOffset, greenMultiplier, greenOffset, redMultiplier, redOffset; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void fl_geom_ColorTransform_toString(Text& result);
};

void ColorTransform::fl_geom_ColorTransform_toString(Text& result)
{
    Text close = Literal(")");
    Number alphaOffsetValue(Size().alphaOffset);
    Formatter* alphaOffsetFormatter = Format();
    Text alphaOffsetLabel = Literal("alphaOffset=");
    Text alphaOffsetSeparator = Literal(", ");
    Number blueOffsetValue(Size().blueOffset);
    Formatter* blueOffsetFormatter = Format();
    Text blueOffsetLabel = Literal("blueOffset=");
    Text blueOffsetSeparator = Literal(", ");
    Number greenOffsetValue(Size().greenOffset);
    Formatter* greenOffsetFormatter = Format();
    Text greenOffsetLabel = Literal("greenOffset=");
    Text greenOffsetSeparator = Literal(", ");
    Number redOffsetValue(Size().redOffset);
    Formatter* redOffsetFormatter = Format();
    Text redOffsetLabel = Literal("redOffset=");
    Text redOffsetSeparator = Literal(", ");
    Number alphaMultiplierValue(Size().alphaMultiplier);
    Formatter* alphaMultiplierFormatter = Format();
    Text alphaMultiplierLabel = Literal("alphaMultiplier=");
    Text alphaMultiplierSeparator = Literal(", ");
    Number blueMultiplierValue(Size().blueMultiplier);
    Formatter* blueMultiplierFormatter = Format();
    Text blueMultiplierLabel = Literal("blueMultiplier=");
    Text blueMultiplierSeparator = Literal(", ");
    Number greenMultiplierValue(Size().greenMultiplier);
    Formatter* greenMultiplierFormatter = Format();
    Text greenMultiplierLabel = Literal("greenMultiplier=");
    Text greenMultiplierSeparator = Literal(", ");
    Number redMultiplierValue(Size().redMultiplier);
    Formatter* redMultiplierFormatter = Format();
    Text redMultiplierLabel = Literal("(redMultiplier=");
    Text alphaOffsetText;
    Text blueOffsetText;
    Text greenOffsetText;
    Text redOffsetText;
    Text alphaMultiplierText;
    Text blueMultiplierText;
    Text greenMultiplierText;
    Text redMultiplierText;
    Text redMultiplierField;
    Text greenMultiplierStart;
    Text greenMultiplierPrefix;
    Text greenMultiplierField;
    Text blueMultiplierStart;
    Text blueMultiplierPrefix;
    Text blueMultiplierField;
    Text alphaMultiplierStart;
    Text alphaMultiplierPrefix;
    Text alphaMultiplierField;
    Text redOffsetStart;
    Text redOffsetPrefix;
    Text redOffsetField;
    Text greenOffsetStart;
    Text greenOffsetPrefix;
    Text greenOffsetField;
    Text blueOffsetStart;
    Text blueOffsetPrefix;
    Text blueOffsetField;
    Text alphaOffsetStart;
    Text alphaOffsetPrefix;
    Text alphaOffsetField;
    Text complete;
    result.GFx_ASString_Append(*redMultiplierLabel.GFx_ASString_op_plus(&redMultiplierField, *redMultiplierFormatter->AS3_VM_AsString(&redMultiplierText, redMultiplierValue))
        ->GFx_ASString_op_plus(&greenMultiplierStart, greenMultiplierSeparator)
        ->GFx_ASString_op_plus(&greenMultiplierPrefix, greenMultiplierLabel)
        ->GFx_ASString_op_plus(&greenMultiplierField, *greenMultiplierFormatter->AS3_VM_AsString(&greenMultiplierText, greenMultiplierValue))
        ->GFx_ASString_op_plus(&blueMultiplierStart, blueMultiplierSeparator)
        ->GFx_ASString_op_plus(&blueMultiplierPrefix, blueMultiplierLabel)
        ->GFx_ASString_op_plus(&blueMultiplierField, *blueMultiplierFormatter->AS3_VM_AsString(&blueMultiplierText, blueMultiplierValue))
        ->GFx_ASString_op_plus(&alphaMultiplierStart, alphaMultiplierSeparator)
        ->GFx_ASString_op_plus(&alphaMultiplierPrefix, alphaMultiplierLabel)
        ->GFx_ASString_op_plus(&alphaMultiplierField, *alphaMultiplierFormatter->AS3_VM_AsString(&alphaMultiplierText, alphaMultiplierValue))
        ->GFx_ASString_op_plus(&redOffsetStart, redOffsetSeparator)
        ->GFx_ASString_op_plus(&redOffsetPrefix, redOffsetLabel)
        ->GFx_ASString_op_plus(&redOffsetField, *redOffsetFormatter->AS3_VM_AsString(&redOffsetText, redOffsetValue))
        ->GFx_ASString_op_plus(&greenOffsetStart, greenOffsetSeparator)
        ->GFx_ASString_op_plus(&greenOffsetPrefix, greenOffsetLabel)
        ->GFx_ASString_op_plus(&greenOffsetField, *greenOffsetFormatter->AS3_VM_AsString(&greenOffsetText, greenOffsetValue))
        ->GFx_ASString_op_plus(&blueOffsetStart, blueOffsetSeparator)
        ->GFx_ASString_op_plus(&blueOffsetPrefix, blueOffsetLabel)
        ->GFx_ASString_op_plus(&blueOffsetField, *blueOffsetFormatter->AS3_VM_AsString(&blueOffsetText, blueOffsetValue))
        ->GFx_ASString_op_plus(&alphaOffsetStart, alphaOffsetSeparator)
        ->GFx_ASString_op_plus(&alphaOffsetPrefix, alphaOffsetLabel)
        ->GFx_ASString_op_plus(&alphaOffsetField, *alphaOffsetFormatter->AS3_VM_AsString(&alphaOffsetText, alphaOffsetValue))
        ->GFx_ASString_op_plus(&complete, close));
    complete.Release();
    alphaOffsetField.Release();
    alphaOffsetPrefix.Release();
    alphaOffsetStart.Release();
    blueOffsetField.Release();
    blueOffsetPrefix.Release();
    blueOffsetStart.Release();
    greenOffsetField.Release();
    greenOffsetPrefix.Release();
    greenOffsetStart.Release();
    redOffsetField.Release();
    redOffsetPrefix.Release();
    redOffsetStart.Release();
    alphaMultiplierField.Release();
    alphaMultiplierPrefix.Release();
    alphaMultiplierStart.Release();
    blueMultiplierField.Release();
    blueMultiplierPrefix.Release();
    blueMultiplierStart.Release();
    greenMultiplierField.Release();
    greenMultiplierPrefix.Release();
    greenMultiplierStart.Release();
    redMultiplierField.Release();
    redMultiplierLabel.Release();
    redMultiplierText.Release();
    redMultiplierValue.Release();
    greenMultiplierSeparator.Release();
    greenMultiplierLabel.Release();
    greenMultiplierText.Release();
    greenMultiplierValue.Release();
    blueMultiplierSeparator.Release();
    blueMultiplierLabel.Release();
    blueMultiplierText.Release();
    blueMultiplierValue.Release();
    alphaMultiplierSeparator.Release();
    alphaMultiplierLabel.Release();
    alphaMultiplierText.Release();
    alphaMultiplierValue.Release();
    redOffsetSeparator.Release();
    redOffsetLabel.Release();
    redOffsetText.Release();
    redOffsetValue.Release();
    greenOffsetSeparator.Release();
    greenOffsetLabel.Release();
    greenOffsetText.Release();
    greenOffsetValue.Release();
    blueOffsetSeparator.Release();
    blueOffsetLabel.Release();
    blueOffsetText.Release();
    blueOffsetValue.Release();
    alphaOffsetSeparator.Release();
    alphaOffsetLabel.Release();
    alphaOffsetText.Release();
    alphaOffsetValue.Release();
    close.Release();
}
}   // namespace f4m_1423d4290

// @f4 0x1423d4d10
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::toString   as3_obj_geom_matrix.cpp:226
namespace f4m_1423d4d20 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void GFx_ASStringNode_ReleaseNode(Node*);
void AS3_Value_ReleaseInternal(Number*);
void AS3_Value_ReleaseWeakRef(Number*);
Node* GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* GFx_ASString_op_plus(Text* result, const Text& suffix) const;
    Text() {}
    void GFx_ASString_Append(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Matrix {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double a, b, c, d, tx, ty; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void fl_geom_Matrix_toString(Text& result);
};

void Matrix::fl_geom_Matrix_toString(Text& result)
{
    Text close = Literal(")");
    Number tyValue(Size().ty);
    Formatter* tyFormatter = Format();
    Text tyLabel = Literal("ty=");
    Text tySeparator = Literal(", ");
    Number txValue(Size().tx);
    Formatter* txFormatter = Format();
    Text txLabel = Literal("tx=");
    Text txSeparator = Literal(", ");
    Number dValue(Size().d);
    Formatter* dFormatter = Format();
    Text dLabel = Literal("d=");
    Text dSeparator = Literal(", ");
    Number cValue(Size().c);
    Formatter* cFormatter = Format();
    Text cLabel = Literal("c=");
    Text cSeparator = Literal(", ");
    Number bValue(Size().b);
    Formatter* bFormatter = Format();
    Text bLabel = Literal("b=");
    Text bSeparator = Literal(", ");
    Number aValue(Size().a);
    Formatter* aFormatter = Format();
    Text aLabel = Literal("(a=");
    Text tyText;
    Text txText;
    Text dText;
    Text cText;
    Text bText;
    Text aText;
    Text aField;
    Text bStart;
    Text bPrefix;
    Text bField;
    Text cStart;
    Text cPrefix;
    Text cField;
    Text dStart;
    Text dPrefix;
    Text dField;
    Text txStart;
    Text txPrefix;
    Text txField;
    Text tyStart;
    Text tyPrefix;
    Text tyField;
    Text complete;
    result.GFx_ASString_Append(*aLabel.GFx_ASString_op_plus(&aField, *aFormatter->AS3_VM_AsString(&aText, aValue))
        ->GFx_ASString_op_plus(&bStart, bSeparator)
        ->GFx_ASString_op_plus(&bPrefix, bLabel)
        ->GFx_ASString_op_plus(&bField, *bFormatter->AS3_VM_AsString(&bText, bValue))
        ->GFx_ASString_op_plus(&cStart, cSeparator)
        ->GFx_ASString_op_plus(&cPrefix, cLabel)
        ->GFx_ASString_op_plus(&cField, *cFormatter->AS3_VM_AsString(&cText, cValue))
        ->GFx_ASString_op_plus(&dStart, dSeparator)
        ->GFx_ASString_op_plus(&dPrefix, dLabel)
        ->GFx_ASString_op_plus(&dField, *dFormatter->AS3_VM_AsString(&dText, dValue))
        ->GFx_ASString_op_plus(&txStart, txSeparator)
        ->GFx_ASString_op_plus(&txPrefix, txLabel)
        ->GFx_ASString_op_plus(&txField, *txFormatter->AS3_VM_AsString(&txText, txValue))
        ->GFx_ASString_op_plus(&tyStart, tySeparator)
        ->GFx_ASString_op_plus(&tyPrefix, tyLabel)
        ->GFx_ASString_op_plus(&tyField, *tyFormatter->AS3_VM_AsString(&tyText, tyValue))
        ->GFx_ASString_op_plus(&complete, close));
    complete.Release();
    tyField.Release();
    tyPrefix.Release();
    tyStart.Release();
    txField.Release();
    txPrefix.Release();
    txStart.Release();
    dField.Release();
    dPrefix.Release();
    dStart.Release();
    cField.Release();
    cPrefix.Release();
    cStart.Release();
    bField.Release();
    bPrefix.Release();
    bStart.Release();
    aField.Release();
    aLabel.Release();
    aText.Release();
    aValue.Release();
    bSeparator.Release();
    bLabel.Release();
    bText.Release();
    bValue.Release();
    cSeparator.Release();
    cLabel.Release();
    cText.Release();
    cValue.Release();
    dSeparator.Release();
    dLabel.Release();
    dText.Release();
    dValue.Release();
    txSeparator.Release();
    txLabel.Release();
    txText.Release();
    txValue.Release();
    tySeparator.Release();
    tyLabel.Release();
    tyText.Release();
    tyValue.Release();
    close.Release();
}
}   // namespace f4m_1423d4d20

// @f4 0x1423d5750
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::toString   as3_obj_geom_rectangle.cpp:428
namespace f4m_1423d5760 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void GFx_ASStringNode_ReleaseNode(Node*);
void AS3_Value_ReleaseInternal(Number*);
void AS3_Value_ReleaseWeakRef(Number*);
Node* GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* GFx_ASString_op_plus(Text* result, const Text& suffix) const;
    Text() {}
    void GFx_ASString_Append(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Rectangle {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Dimensions { double height, width, x, y; };
    Dimensions& Size() {
        return *reinterpret_cast<Dimensions*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void fl_geom_Rectangle_toString(Text& result);
};

void Rectangle::fl_geom_Rectangle_toString(Text& result)
{
    Text close = Literal(")");
    Number heightValue(Size().height);
    Formatter* heightFormatter = Format();
    Text heightLabel = Literal("h=");
    Text heightSeparator = Literal(", ");
    Number widthValue(Size().width);
    Formatter* widthFormatter = Format();
    Text widthLabel = Literal("w=");
    Text widthSeparator = Literal(", ");
    Number yValue(Size().y);
    Formatter* yFormatter = Format();
    Text yLabel = Literal("y=");
    Text ySeparator = Literal(", ");
    Number xValue(Size().x);
    Formatter* xFormatter = Format();
    Text xLabel = Literal("(x=");
    Text heightText;
    Text* heightResult = heightFormatter->AS3_VM_AsString(&heightText, heightValue);
    Text widthText;
    Text* widthResult = widthFormatter->AS3_VM_AsString(&widthText, widthValue);
    Text yText;
    Text* yResult = yFormatter->AS3_VM_AsString(&yText, yValue);
    Text xText;
    Text* xResult = xFormatter->AS3_VM_AsString(&xText, xValue);
    Text xField;
    Text* joined = xLabel.GFx_ASString_op_plus(&xField, *xResult);
    Text afterX;
    joined = joined->GFx_ASString_op_plus(&afterX, ySeparator);
    Text yPrefix;
    joined = joined->GFx_ASString_op_plus(&yPrefix, yLabel);
    Text yField;
    joined = joined->GFx_ASString_op_plus(&yField, *yResult);
    Text afterY;
    joined = joined->GFx_ASString_op_plus(&afterY, widthSeparator);
    Text widthPrefix;
    joined = joined->GFx_ASString_op_plus(&widthPrefix, widthLabel);
    Text widthField;
    joined = joined->GFx_ASString_op_plus(&widthField, *widthResult);
    Text afterWidth;
    joined = joined->GFx_ASString_op_plus(&afterWidth, heightSeparator);
    Text heightPrefix;
    joined = joined->GFx_ASString_op_plus(&heightPrefix, heightLabel);
    Text heightField;
    joined = joined->GFx_ASString_op_plus(&heightField, *heightResult);
    Text complete;
    joined = joined->GFx_ASString_op_plus(&complete, close);
    result.GFx_ASString_Append(*joined);
    complete.Release();
    heightField.Release();
    heightPrefix.Release();
    afterWidth.Release();
    widthField.Release();
    widthPrefix.Release();
    afterY.Release();
    yField.Release();
    yPrefix.Release();
    afterX.Release();
    xField.Release();
    xLabel.Release();
    xText.Release();
    xValue.Release();
    ySeparator.Release();
    yLabel.Release();
    yText.Release();
    yValue.Release();
    widthSeparator.Release();
    widthLabel.Release();
    widthText.Release();
    widthValue.Release();
    heightSeparator.Release();
    heightLabel.Release();
    heightText.Release();
    heightValue.Release();
    close.Release();
}
}   // namespace f4m_1423d5760

// @f4 0x1423d60a0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topLeftSet   as3_obj_geom_rectangle.cpp:207
namespace f4m_1423d60b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    double m40;
    double m48;
    double m50;
    double m58;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    uint8_t pad0[0x40];
    double m40;
    double m48;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowTypeError(void*, void*);
void GFx_ASStringNode_ReleaseNode(Object3*);

void fl_geom_Rectangle_topLeftSet(Object* apArg1, void* apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        void* vm = apArg1->m28->m80;
        AS3_VM_ThrowTypeError(vm, VM_Error_ctor(&tmp, 0x3f1, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    apArg1->m48 = apArg1->m50 - apArg3->m40 + apArg1->m48;
    apArg1->m40 = apArg1->m58 - apArg3->m48 + apArg1->m40;
    apArg1->m50 = apArg3->m40;
    apArg1->m58 = apArg3->m48;
}
}   // namespace f4m_1423d60b0

// @f4 0x1423d6170
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::transformPoint   as3_obj_geom_matrix.cpp:248
namespace f4m_1423d6180 {
class VM;

// Script value: kind in the low 5 bits of flags, weak-reference bit 9.
class Value {
public:
    uint32_t flags;
    void* bonus;
    double number;
    void* unk18;

    Value(double v) : flags(4), bonus(0), number(v) {}
    void Release()
    {
        if (GetKind() > 9) {
            if (IsWeakRef())
                AS3_Value_ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void AS3_Value_ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();
};

// Shared string node released when its count drops to zero.
struct ASStringNode {
    const char* data;
    void* manager;
    void* next;
    int32_t refCount;
    void GFx_ASStringNode_ReleaseNode();
};

struct ASString {
    ASStringNode* node;
    void Release()
    {
        ASStringNode* current = node;
        if (--current->refCount == 0)
            current->GFx_ASStringNode_ReleaseNode();
    }
};

class VMError {
public:
    int32_t id;
    ASString message;
};
VMError* VM_Error_ctor(VMError* error, int32_t id, VM* vm);

class CheckResult {
public:
    bool result;
    CheckResult(bool r) : result(r) {}
};

class PointInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* traits;
    void* unk30;
    void* unk38;
    double x;
    double y;
};

class VM {
public:
    void AS3_VM_ThrowTypeError(const VMError& error);
    CheckResult AS3_VM_constructBuiltinObject(void* result, const char* className, uint32_t argc, Value* argv);
};

class Traits;

class MatrixInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* traits;
    void* unk30;
    void* unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    VM& GetVM() const { return **reinterpret_cast<VM**>(reinterpret_cast<uint8_t*>(traits) + 0x80); }
    void fl_geom_Matrix_transformPoint(void* result, PointInstance* point);
};

void MatrixInstance::fl_geom_Matrix_transformPoint(void* result, PointInstance* point)
{
    if (point == 0) {
        VM& vm = GetVM();
        VMError error;
        vm.AS3_VM_ThrowTypeError(*VM_Error_ctor(&error, 0x3f1, &vm));
        error.message.Release();
        return;
    }
    double x = point->x;
    double y = point->y;
    Value argv[2] = { Value(a * x + c * y + tx), Value(b * x + d * y + ty) };
    GetVM().AS3_VM_constructBuiltinObject(result, "flash.geom.Point", 2, argv);
    Value* item = argv + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        item->Release();
    }
}
}   // namespace f4m_1423d6180

// @f4 0x1423d62d0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::transformVector   as3_obj_geom_matrix3d.cpp:455
namespace f4m_1423d62e0 {
struct VM_1423d62e0;
struct Object_1423d62e0;

// Reference-counted string node.
struct StringNode_1423d62e0
{
    const char* pData;
    void* pManager;
    StringNode_1423d62e0* pNextAlloc;
    int32_t RefCount;   // 18

    void Release();
};

// Error raised by the script machine: an id and its message.
struct Error_1423d62e0
{
    int32_t ID;
    StringNode_1423d62e0* Message;
};

void* AS3_Traits_Alloc(void*);
Error_1423d62e0* VM_Error_ctor(Error_1423d62e0* self, int32_t id, VM_1423d62e0* vm);
void AS3_VM_ThrowTypeError(VM_1423d62e0* vm, const Error_1423d62e0& e);
void GFx_ASStringNode_ReleaseNode(StringNode_1423d62e0* node);
void fl_Object_ctor_3(void* self, Object_1423d62e0* traits);
void AS3_RefCountBaseGC_ReleaseInternal(void* self);

extern const char DAT_142f0ae30;

inline void StringNode_1423d62e0::Release()
{
    if (--RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(this);
    }
}

struct TraitsHeader_1423d62e0
{
    char pad00[0x80];
    VM_1423d62e0* pVM;   // 80
};

// Script object carrying a 3-D vector.
struct Vector3D_1423d62e0
{
    const void* vtbl;
    char pad08[0x18];
    uint32_t RefCount;   // 20
    char pad24[4];
    Object_1423d62e0* pTraits;   // 28
    char pad30[0x10];
    double x;   // 40
    double y;   // 48
    double z;   // 50
    double w;   // 58

    Vector3D_1423d62e0(Object_1423d62e0* t) throw()
    {
        fl_Object_ctor_3(this, t);
        vtbl = &DAT_142f0ae30;
        x = 0;
        y = 0;
        z = 0;
        w = 0;
    }

    void Release()
    {
        if ((RefCount & 0x3FFFFF) == 0) {
            return;
        }
        --RefCount;
        AS3_RefCountBaseGC_ReleaseInternal(this);
    }
};

// Script-side strong pointer; a set low bit marks a pointer that holds no reference.
struct Object2_1423d62e0
{
    Vector3D_1423d62e0* pObject;

    void Set(Vector3D_1423d62e0* p)
    {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                    pObject = reinterpret_cast<Vector3D_1423d62e0*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }
};

struct Matrix3D_1423d62e0
{
    const void* vtbl;
    char pad08[0x20];
    TraitsHeader_1423d62e0* pTraits;   // 28
    char pad30[0x10];
    double mat4[4][4];   // 40
    void* pDispObj;   // c0
};

// Transforms v by the matrix (rotation, scale and translation) into a new vector object.
void fl_geom_Matrix3D_transformVector(Matrix3D_1423d62e0* self, Object2_1423d62e0& result, Vector3D_1423d62e0* v)
{
    if (!v) {
        VM_1423d62e0* vm = self->pTraits->pVM;
        Error_1423d62e0 err;
        AS3_VM_ThrowTypeError(vm, *VM_Error_ctor(&err, 1009, vm));
        err.Message->Release();
        return;
    }
    const double (*m)[4] = self->mat4;
    const double x = v->x;
    const double y = v->y;
    const double z = v->z;
    double nx = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    double ny = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    double nz = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
    Object_1423d62e0* tr = v->pTraits;
    Vector3D_1423d62e0* res = ::new (AS3_Traits_Alloc(tr)) Vector3D_1423d62e0(tr);
    res->x = nx;
    res->y = ny;
    res->z = nz;
    result.Set(res);
}
}   // namespace f4m_1423d62e0

// @f4 0x1423d6480
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::transformVectors   as3_obj_geom_matrix3d.cpp:475
namespace f4m_1423d6490 {
struct Value;
struct VM;
struct Traits;
struct VectorBase;
struct Vector_double;
struct ArrayData;
struct RangeError;
struct StringNode;

struct CheckResult {
    bool Result;
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

extern "C" {
RangeError* VM_Error_ctor(RangeError*, int, VM*);
void AS3_Value_ReleaseInternal(Value*);
void AS3_Value_ReleaseWeakRef(Value*);
void AS3_VM_ThrowRangeError(VM*, const RangeError*);
void GFx_ASStringNode_ReleaseNode(StringNode*);
void Scaleform_ArrayDataDH_Resize(ArrayData*, size_t);
void fl_vec_Vector_double_lengthGet(Vector_double*, int*);
}

// Value, Matrix3D, Vector_double and member names: src: PDB 1.10.155
struct Value {
    enum Kind { Number = 4, LastPrimitive = 9, KindMask = 31 };
    unsigned int Flags;
    void* Bonus;
    union Payload {
        double number;
        struct {
            double number;
            void* auxiliary;
        } pair;
    } data;

    Value() : Flags(0), Bonus(0) {}
    explicit Value(double number) : Flags(Number), Bonus(0)
    {
        data.number = number;
    }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    __forceinline ~Value()
    {
        Release();
    }

    __forceinline void AssignNumber(double number)
    {
        Payload source;
        source.number = number;
        unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
            flags = Flags;
        }
        flags &= ~(KindMask ^ Number);
        data = source;
        Flags = flags | Number;
    }

    CheckResult AS3_Value_Convert2Number(double& number) const;
};

struct VM {
    char prefix[0x1f8];
    const Traits* TraitsNumber;
};

struct InstanceTraits {
    char prefix[0x80];
    VM* pVM;
};

struct Instance {
    char prefix[0x28];
    const InstanceTraits* pTraits;
    char suffix[0x10];
};

struct StringNode {
    char prefix[0x18];
    unsigned int RefCount;
};

struct RangeError {
    int ID;
    StringNode* Message;

    __forceinline ~RangeError()
    {
        StringNode* node = Message;
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    }
};

struct ArrayData {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* Heap;

    __forceinline void Resize(size_t size)
    {
        const size_t oldSize = Size;
        Scaleform_ArrayDataDH_Resize(this, size);
        for (size_t index = oldSize; index < size; ++index)
            Data[index] = 0.0;
    }

};

struct VectorBase {
    void* vtable;
    bool Fixed;
    VM* VMRef;
    ArrayData ValueA;

    CheckResult AS3_ArrayBase_CheckCoerce(const Traits*, const Value&, Value&) const;
    CheckResult AS3_ArrayBase_CheckFixed() const;

    __forceinline void GetValue(unsigned int index, Value& value) const
    {
        if (index < static_cast<unsigned int>(ValueA.Size))
            value.AssignNumber(ValueA.Data[index]);
    }

    __forceinline bool Resize(size_t size)
    {
        if (!AS3_ArrayBase_CheckFixed())
            return false;
        ValueA.Resize(size);
        return true;
    }

    __forceinline bool SetValue(unsigned int index, const Traits* traits, const Value& value)
    {
        const int invalidIndex = 1125;
        if (Fixed && index >= static_cast<unsigned int>(ValueA.Size)) {
            RangeError error;
            VM* vm = VMRef;
            AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&error, invalidIndex, vm));
            return false;
        }
        const unsigned int size = static_cast<unsigned int>(ValueA.Size);
        if (index > size) {
            RangeError error;
            VM* vm = VMRef;
            AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&error, invalidIndex, vm));
            return false;
        }
        if (index == size && !Resize(index + 1))
            return false;
        Value coerced;
        if (!AS3_ArrayBase_CheckCoerce(traits, value, coerced))
            return false;
        ValueA.Data[index] = coerced.data.number;
        return true;
    }
};

struct Vector_double : Instance {
    VectorBase V;
};

struct Point3 {
    double x;
    double y;
    double z;
};

struct Matrix3D : Instance {
    struct {
        double M[4][4];
    } mat4;

    __forceinline Point3 TransformPoint(const Point3& point) const
    {
        const double (&m)[4][4] = mat4.M;
        Point3 result;
        result.x = point.x * m[0][0];
        result.x += point.y * m[0][1];
        result.x += point.z * m[0][2];
        result.x += m[0][3];
        result.y = point.x * m[1][0];
        result.y += point.y * m[1][1];
        result.y += point.z * m[1][2];
        result.y += m[1][3];
        result.z = point.x * m[2][0];
        result.z += point.y * m[2][1];
        result.z += point.z * m[2][2];
        result.z += m[2][3];
        return result;
    }
};

// Matrix3D::transformVectors // src: PDB 1.10.155
extern "C" void fl_geom_Matrix3D_transformVectors(const Matrix3D* matrix, const Value*, Vector_double* vin,
                             Vector_double* vout)
{
    Value xValue, yValue, zValue;
    int length;
    fl_vec_Vector_double_lengthGet(vin, &length);
    const Traits* numberTraits = vout->pTraits->pVM->TraitsNumber;
    for (unsigned int index = 0; static_cast<int>(index) < length; index += 3) {
        double x, z, y;
        vin->V.GetValue(index, xValue);
        if (!xValue.AS3_Value_Convert2Number(x))
            x = 0.0;
        const unsigned int yIndex = index + 1;
        vin->V.GetValue(yIndex, yValue);
        if (!yValue.AS3_Value_Convert2Number(y))
            y = 0.0;
        const unsigned int zIndex = index + 2;
        vin->V.GetValue(zIndex, zValue);
        if (!zValue.AS3_Value_Convert2Number(z))
            z = 0.0;

        const Point3 point = {x, y, z};
        const Point3 out = matrix->TransformPoint(point);
        {
            const Value output(out.x);
            vout->V.SetValue(index, numberTraits, output);
        }
        {
            const Value output(out.y);
            vout->V.SetValue(yIndex, numberTraits, output);
        }
        {
            const Value output(out.z);
            vout->V.SetValue(zIndex, numberTraits, output);
        }
    }
}
}   // namespace f4m_1423d6490

// @f4 0x1423d6d50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::translate   as3_obj_geom_matrix.cpp:263
namespace f4m_1423d6d60 {
struct Point_1423d6d60 { double x, y; void move(double dx, double dy) { x += dx; y += dy; } };
struct Entry_1423d6d60 { unsigned char unknown[0x60]; Point_1423d6d60 position; };
void fl_geom_Matrix_translate(Entry_1423d6d60* self, void*, double dx, double dy)
{
    Point_1423d6d60 p = {self->position.x, self->position.y};
    p.x += dx; p.y += dy;
    self->position.x = p.x; self->position.y = p.y;
}
}   // namespace f4m_1423d6d60

// @f4 0x142b33af0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b33b00 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b33b00()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b33b00
