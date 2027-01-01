#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14192b6e0
// hkpFixedConstraintData::getType   hkpfixedconstraintdata.cpp:102
namespace f4m_14192b6f0 {
struct Obj_14192b6f0
{
    int hkpFixedConstraintData_getType();
};

int Obj_14192b6f0::hkpFixedConstraintData_getType()
{
    return 0x17;
}
}   // namespace f4m_14192b6f0

// @f4 0x14192b6f0
// hkpFixedConstraintData::isValid   hkpfixedconstraintdata.cpp:90
namespace f4m_14192b700 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xb2];
    unsigned char mb2; // +0xb2
    uint8_t padb3[0xf];
    unsigned char mc2; // +0xc2
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpFixedConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if (apArg1->mc2 == 0)
    {
        if (apArg1->mb2 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_14192b700

// @f4 0x14192b720
// hkpFixedConstraintData::getConstraintInfo   hkpfixedconstraintdata.cpp:71
namespace f4m_14192b730 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpFixedConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xc0, apArg2);
}
}   // namespace f4m_14192b730

// @f4 0x14192b760
// hkpFixedConstraintData::setMaximumAngularImpulse   hkpfixedconstraintdata.cpp:43
namespace f4m_14192b770 {
class hkpFixedConstraintData
{
public:
    void hkpFixedConstraintData_setMaximumAngularImpulse(float maxImpulse);

    char m_constraintData[184];
    float m_maxAngularImpulse; // in m_atoms (angular motor/friction atom)
};

// Stores the most angular impulse the fixed constraint may apply.
// (The 2019 symbols put getMaximumAngularImpulse here, but this code is a setter.)
void hkpFixedConstraintData::hkpFixedConstraintData_setMaximumAngularImpulse(float maxImpulse)
{
    m_maxAngularImpulse = maxImpulse;
}
}   // namespace f4m_14192b770

// @f4 0x14192b770
// hkpFixedConstraintData::getMaximumLinearImpulse   hkpfixedconstraintdata.cpp:48
namespace f4m_14192b780 {
struct Object;

struct Object
{
    uint8_t pad0[0xb4];
    float mb4; // +0xb4
};


float hkpFixedConstraintData_getMaximumLinearImpulse(Object* apArg1)
{
    return apArg1->mb4;
}
}   // namespace f4m_14192b780

// @f4 0x14192b780
// hkpFixedConstraintData::getMaximumAngularImpulse   hkpfixedconstraintdata.cpp:53
namespace f4m_14192b790 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    float mb8; // +0xb8
};


float hkpFixedConstraintData_getMaximumAngularImpulse(Object* apArg1)
{
    return apArg1->mb8;
}
}   // namespace f4m_14192b790

// @f4 0x14192b790
// hkpFixedConstraintData::setBodyToNotify   hkpfixedconstraintdata.cpp:58
namespace f4m_14192b7a0 {
// src: PC_PDB_2019 0x14192b7a0
// hkpFixedConstraintData::setBodyToNotify

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned char m_state[0x18];    // 0x08, state of the base constraint data
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        unsigned char m_state[0xA3];        // 0x00
        unsigned char m_bodyToNotify;       // 0xA3
    };

    virtual void reservedSlot();
    virtual void setBodyToNotify(int bodyIdx);

private:
    Atoms m_atoms;                      // 0x20
};

void hkpFixedConstraintData::setBodyToNotify(int bodyIdx)
{
    m_atoms.m_bodyToNotify = 1 << bodyIdx;
}
}   // namespace f4m_14192b7a0

// @f4 0x14192b7b0
// hkpFixedConstraintData::getNotifiedBodyIndex   hkpfixedconstraintdata.cpp:64
namespace f4m_14192b7c0 {
struct Object_14192b7c0
{
    uint8_t unk00[0xc3];   
    uint8_t flags;         
};

uint32_t hkpFixedConstraintData_getNotifiedBodyIndex(Object_14192b7c0* obj)
{
    return obj->flags >> 1;
}
}   // namespace f4m_14192b7c0

// @f4 0x14192b7c0
// hkpFixedConstraintData::setSolvingMethod   hkpfixedconstraintdata.cpp:107
namespace f4m_14192b7d0 {
struct StateObject_14192b7d0
{
    char pad00[0xb2];
    uint8_t unkB2;
    char padB3[0xc2 - 0xb3];
    uint8_t unkC2;
};

void hkpFixedConstraintData_setSolvingMethod(StateObject_14192b7d0* object, int mode)
{
    if (mode != 0)
    {
        if (--mode != 0)
            return;
        object->unkB2 = (uint8_t)mode;
        object->unkC2 = 1;
    }
    else
    {
        object->unkB2 = 1;
        object->unkC2 = 0;
    }
}
}   // namespace f4m_14192b7d0

// @f4 0x14192b7f0
// hkpFixedConstraintData::getInertiaStabilizationFactor   hkpfixedconstraintdata.cpp:133
namespace f4m_14192b800 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xcc];
    int mcc; // +0xcc
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpFixedConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->mcc;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace f4m_14192b800

// @f4 0x14192b810
// hkpFixedConstraintData::setInertiaStabilizationFactor   hkpfixedconstraintdata.cpp:139
namespace f4m_14192b820 {
// The clamp bound is the shared one-float constant at this address.
extern float DAT_142c48d60;

// A local pointer to a volatile float keeps the parameter's spill/reload visible.
// The volatile qualification lives in this typedef, outside the function body.
typedef float volatile volatile_float;

// Minimal stand-in for hkpFixedConstraintData (Q5 debt): only the field the
// function touches is given a meaningful name.
struct hkpFixedConstraintData
{
    __int64 m_q00;
    __int64 m_q08;
    __int64 m_q10;
    __int64 m_q18;
    __int64 m_q20;
    __int64 m_q28;
    __int64 m_q30;
    __int64 m_q38;
    __int64 m_q40;
    __int64 m_q48;
    __int64 m_q50;
    __int64 m_q58;
    __int64 m_q60;
    __int64 m_q68;
    __int64 m_q70;
    __int64 m_q78;
    __int64 m_q80;
    __int64 m_q88;
    __int64 m_q90;
    __int64 m_q98;
    __int64 m_qa0;
    __int64 m_qa8;
    __int64 m_qb0;
    __int64 m_qb8;
    __int64 m_qc0;
    float m_qc8;
    float m_inertiaStabilizationFactor;
};

// src: PC_PDB_2019 0x14192b820
int* hkpFixedConstraintData_setInertiaStabilizationFactor(hkpFixedConstraintData* object, int* result, float value)
{
    float one = DAT_142c48d60;
    float zero = 0.0f;
    float tmp = value;
    volatile_float* source = &tmp;
    __m128 v = _mm_set_ss(*source);

    *result = 0;
    __m128 larger = _mm_max_ss(v, _mm_load_ss(&zero));
    __m128 clamped = _mm_min_ss(larger, _mm_load_ss(&one));
    _mm_store_ss(&object->m_inertiaStabilizationFactor, clamped);
    return result;
}
}   // namespace f4m_14192b820

// @f4 0x14192b890
// hkpFixedConstraintData::Atoms::Atoms   hkpfixedconstraintdata.h:43
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_14192b8a0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkMatrix3f {
    HK_FORCE_INLINE void setIdentity()
    {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
    }
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct hkRotationf : public hkMatrix3f {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
// An unsigned float packed into one byte.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};

// The largest float value Havok uses as "no limit", and the square root of it.  src: modding community (Havok
// headers)
#define HK_REAL_MAX 3.40282e+38f
#define HK_REAL_HIGH 1.8446726e+19f

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    HK_FORCE_INLINE hkEnum& operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); return *this; }
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_BALL_SOCKET = 5,
        TYPE_2D_ANG = 12,
        TYPE_SETUP_STABILIZATION = 23,
        TYPE_3D_ANG = 24
    };
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION)
    {
        m_enabled = false;
        m_maxLinImpulse = HK_REAL_MAX;
        m_maxAngImpulse = HK_REAL_MAX;
        m_maxAngle = HK_REAL_HIGH;
    }
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkp3dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp3dAngConstraintAtom() : hkpConstraintAtom(TYPE_3D_ANG) {}
    unsigned char m_padding[14];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET)
    {
        m_solvingMethod = METHOD_OLD;
        m_bodiesToNotify = 0;
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = HK_REAL_MAX;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkEnum<SolvingMethod, unsigned char> m_solvingMethod;   // +02
    unsigned char m_bodiesToNotify;                         // +03
    hkUFloat8 m_velocityStabilizationFactor;                // +04
    hkBool m_enableLinearImpulseLimit;                      // +05
    float m_breachImpulse;                                  // +08
    float m_inertiaStabilizationFactor;                     // +0C
};

// A joint that holds two bodies fixed to each other.  src: PC_PDB_2019 (class name)
class hkpFixedConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpBallSocketConstraintAtom m_ballSocket;             // +A0
        hkp3dAngConstraintAtom m_ang;                         // +B0
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192b8a0
hkpFixedConstraintData::Atoms::Atoms()
{
}
}   // namespace f4m_14192b8a0
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192b950
// hkpFixedConstraintData::operator delete   hkpfixedconstraintdata.h:60
namespace f4m_14192b960 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkpFixedConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192b960

// @f4 0x14192b9a0
// hkpFixedConstraintData::`scalar deleting destructor'
namespace f4m_14192b9b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14192b9b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192b9b0
