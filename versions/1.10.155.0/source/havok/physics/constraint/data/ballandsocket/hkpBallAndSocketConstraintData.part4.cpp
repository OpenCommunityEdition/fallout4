#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14192d3c0
// hkpBallAndSocketConstraintData::setInWorldSpace   hkpballandsocketconstraintdata.cpp:22
namespace f4m_14192d3d0 {
struct hkpConstraintAtom
{
	unsigned short m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom
{
	hkVector4f m_translationA;
	hkVector4f m_translationB;
};

class hkpConstraintData
{
public:
	virtual ~hkpConstraintData();
	unsigned char m_padding[24];
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
		unsigned char m_padding[32];
	};

	Atoms m_atoms;

	void setInWorldSpace(hkTransformf const& bodyATransform, hkTransformf const& bodyBTransform, hkVector4f const& pivot);
};

// src: PC_PDB_2019 0x14192d3d0
void hkpBallAndSocketConstraintData::setInWorldSpace(hkTransformf const& bodyATransform, hkTransformf const& bodyBTransform, hkVector4f const& pivot)
{
	m_atoms.m_pivots.m_translationA._setTransformedInversePos(bodyATransform, pivot);
	m_atoms.m_pivots.m_translationB._setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace f4m_14192d3d0

// @f4 0x14192d490
// hkpBallAndSocketConstraintData::isValid   hkpballandsocketconstraintdata.cpp:92
namespace f4m_14192d4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x52];
    unsigned char m52; // +0x52
    uint8_t pad53[0xf];
    unsigned char m62; // +0x62
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpBallAndSocketConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m62 == 0)
    {
        if (apArg1->m52 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_14192d4a0

// @f4 0x14192d550
// hkpBallAndSocketConstraintData::setSolvingMethod   hkpballandsocketconstraintdata.cpp:113
namespace f4m_14192d560 {
// src: PC_PDB_2019 0x14192d560
void hkpBallAndSocketConstraintData_setSolvingMethod(void* self, unsigned int n) {
    switch (n) { case 0: *(unsigned char*)((char*)self + 0x52) = 1; *(unsigned char*)((char*)self + 0x62) = 0; break; case 1: *(unsigned char*)((char*)self + 0x52) = 0; *(unsigned char*)((char*)self + 0x62) = 1; break; }
}
}   // namespace f4m_14192d560

// @f4 0x14192d570
// hkpBallAndSocketConstraintData::getInertiaStabilizationFactor   hkpballandsocketconstraintdata.cpp:142
namespace f4m_14192d580 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x6c];
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpBallAndSocketConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->m6c;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace f4m_14192d580

// @f4 0x14192d590
// hkpBallAndSocketConstraintData::setInertiaStabilizationFactor   hkpballandsocketconstraintdata.cpp:151
namespace f4m_14192d5a0 {
extern float DAT_142c48d60;

struct Out { int value; };
struct Target { char pad[0x6c]; float value; };

inline float clampval14192d5a0(Out* out, float value, float low, float high)
{
    out->value = 0;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&low)), _mm_load_ss(&high)));
}

Out* hkpBallAndSocketConstraintData_setInertiaStabilizationFactor(Target* self, Out* out, float val)
{
    self->value = clampval14192d5a0(out, val, 0.0f, DAT_142c48d60);
    return out;
}
}   // namespace f4m_14192d5a0

// @f4 0x14192d610
// hkpBallAndSocketConstraintData::Atoms::Atoms   hkpballandsocketconstraintdata.h:44
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_14192d620 {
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
struct __declspec(align(16)) hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSLATIONS) {}
    hkVector4f m_translationA;       // +10
    hkVector4f m_translationB;       // +20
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

// A ball socket: two pivots held together, free rotation.  src: PC_PDB_2019 (class name)
class hkpBallAndSocketConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTranslationsConstraintAtom m_pivots;       // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +30
        hkpBallSocketConstraintAtom m_ballSocket;             // +40
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192d620
hkpBallAndSocketConstraintData::Atoms::Atoms()
{
}
}   // namespace f4m_14192d620
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")
