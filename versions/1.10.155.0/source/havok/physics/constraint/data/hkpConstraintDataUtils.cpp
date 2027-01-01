#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1417bf580
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_1417bf590 {
// src: PC_PDB_2019 0x1417bf590
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d hkMath_hkSse_signMask[1];
extern const __m128d hkMath_hkSse_piOver2[1];
extern const __m128d hkMath_hkSse_floatOne[1];
extern const __m128d hkMath_hkSse_floatHalf[1];
extern const __m128d linearLimit_f[1];
extern const __m128d coeff4_f[1];
extern const __m128d coeff3_f[1];
extern const __m128d coeff2_f[1];
extern const __m128d coeff1_f[1];
extern const __m128d coeff0_f[1];
}

namespace hkMath {

__m128 hkMath_quadAsin(const __m128& xx)
{

	__m128 a = _mm_andnot_ps( *(__m128*)hkMath_hkSse_signMask, xx); a = _mm_min_ps(*(__m128*)hkMath_hkSse_floatOne,a);
	__m128 sign = _mm_and_ps(*(__m128*)hkMath_hkSse_signMask, xx);


	__m128 lessLimit = _mm_cmplt_ps(a,*(__m128*)linearLimit_f);


	__m128 zGT = _mm_mul_ps(*(__m128*)hkMath_hkSse_floatHalf, _mm_sub_ps(*(__m128*)hkMath_hkSse_floatOne, a));
	__m128 xGT = _mm_sqrt_ps(zGT);


	__m128 xLE = a;
	__m128 zLE = _mm_mul_ps(xLE,xLE);


	__m128 rangeMask = _mm_cmpgt_ps(a, *(__m128*)hkMath_hkSse_floatHalf);



	__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE),_mm_and_ps(rangeMask, xGT));
	__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE),_mm_and_ps(rangeMask, zGT));


	__m128 zz = _mm_mul_ps(*(__m128*)coeff4_f, z);
	zz = _mm_add_ps(*(__m128*)coeff3_f, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)coeff2_f, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)coeff1_f, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)coeff0_f, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_mul_ps(zz,x);
	zz = _mm_add_ps(zz,x);


	__m128 zzGT = _mm_add_ps(zz,zz);
	zzGT = _mm_sub_ps(*(__m128*)hkMath_hkSse_piOver2,zzGT);


	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz),_mm_and_ps(rangeMask, zzGT));




	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz),_mm_and_ps(lessLimit, a));


	zz = _mm_xor_ps(zz, sign);

	return zz;
}
}  // namespace hkMath
}   // namespace f4m_1417bf590

// @f4 0x1417bf680
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_1417bf690 {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_f;
extern "C" const __m128 coeff4_f;
extern "C" const __m128 coeff3_f;
extern "C" const __m128 coeff2_f;
extern "C" const __m128 coeff1_f;
extern "C" const __m128 coeff0_f;

namespace hkMath {

// src: PC_PDB_2019 0x1417bf690
__m128 quadAcos_1417bf690(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_f);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_f);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_1417bf690

// @f4 0x1417c0590
// hkpConstraintDataUtils::getLargestLinearImpulse   hkpconstraintdatautils.cpp:392
namespace f4m_1417c05a0 {
struct hkpConstraintRuntime;
// src: Havok (hkpSolverResults; each constraint runtime starts with an array of them)
class hkpSolverResults
{
public:
    float m_impulseApplied;
    float m_internalSolverData;
};

// src: Havok (hkpConstraintData::ConstraintType, the values used here)
class hkpConstraintData
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24
    };
};

namespace hkpConstraintDataUtils
{
// src: PC_PDB_2019 0x1417c05a0
hkVector4f getLargestLinearImpulse(hkpConstraintData::ConstraintType constraintType,
    const hkpConstraintRuntime* runtimeIn, const hkQTransform& transformA,
    const hkQTransform& transformB)
{
    hkVector4f impulse;
    impulse.setZero();
    if (!runtimeIn)
        return impulse;

    const hkpSolverResults* results = reinterpret_cast<const hkpSolverResults*>(runtimeIn);
    switch (constraintType)
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
    case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
    {
        impulse.set(results[0].m_impulseApplied, results[1].m_impulseApplied, results[2].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
    {
        // Q14: this case rotates a separate local; the others rotate the result in place (the game has a separate
        // code block for this case only)
        hkVector4f localImpulse;
        localImpulse.set(results[0].m_impulseApplied, results[1].m_impulseApplied, results[2].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), localImpulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
    {
        impulse.set(results[2].m_impulseApplied, results[3].m_impulseApplied, results[4].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
    {
        impulse.set(results[7].m_impulseApplied, results[8].m_impulseApplied, results[9].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        impulse.set(results[15].m_impulseApplied, results[16].m_impulseApplied, results[17].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    }
    return impulse;
}
}
}   // namespace f4m_1417c05a0

// @f4 0x1417c0710
// hkpConstraintDataUtils::getSizeOfRuntime   hkpconstraintdatautils.cpp:362
namespace f4m_1417c0720 {
class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;
};
namespace hkpConstraintDataUtils { int hkpConstraintDataUtils_getSizeOfRuntime(const hkpConstraintData* dataIn); }
// src: PC_PDB_2019 0x1417c0720
int hkpConstraintDataUtils::hkpConstraintDataUtils_getSizeOfRuntime(const hkpConstraintData* dataIn)
{
    switch (dataIn->getType())
    {
    case 0: return 0x18;
    case 9: case 23: case 24: return 0x30;
    case 1: return 0x28;
    case 2: return 0x60;
    case 7: return 0xb0;
    case 18: case 19: return 0x1c;
    case 6: return 0x58;
    case 8: case 14: case 15: return 8;
    case 3: return 0x44;
    default: return 0;
    }
}
}   // namespace f4m_1417c0720

// @f4 0x1417c0810
// hkpConstraintDataUtils::constraintSupportsPivotGetSet   hkpconstraintdatautils.cpp:544
namespace f4m_1417c0820 {
class hkBool
{
public:
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}
	char m_bool;
};

class hkpConstraintData
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int getType() const;  // 20
};

class hkpConstraintDataUtils
{
public:
	static hkBool constraintSupportsPivotGetSet(const hkpConstraintData* data);
};

// src: PC_PDB_2019 0x1417c0820
hkBool hkpConstraintDataUtils::constraintSupportsPivotGetSet(const hkpConstraintData* data)
{
	switch (data->getType()) {
	case 0:
	case 1:
	case 2:
	case 6:
	case 7:
	case 8:
	case 9:
	case 12:
	case 13:
	case 14:
	case 15:
	case 23:
	case 24:
		return true;
	default:
		return false;
	}
}
}   // namespace f4m_1417c0820

// @f4 0x1417c0890
// hkpConstraintDataUtils::getPivotA   hkpconstraintdatautils.cpp:599
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417c08a0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkpConstraintRuntime;
class hkpSolverResults;

class hkpConstraintData : public hkReferencedObject {
public:
    enum ConstraintType {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo&) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setBreachImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBodyToNotify(int);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual float getInertiaStabilizationFactor() const;
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setInertiaStabilizationFactor(float);
    virtual void setSolvingMethod(int);
    virtual int getSolvingMethod() const;
    virtual void getRuntimeInfo(hkBool, RuntimeInfo&) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void removeInstance(hkpConstraintRuntime*, int) const;
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);

protected:
    hkUlong m_userData;
};

class hkpWrappedConstraintData : public hkpConstraintData {
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
};

struct hkpConstraintAtom { hkUint16 m_type; };

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom {
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom {
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; } m_atoms;
};
class hkpStiffSpringConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; } m_atoms;
};
class hkpPulleyConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; } m_atoms;
};
class hkpHingeConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpWheelConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; } m_atoms;
};
class hkpPointToPlaneConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpFixedConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpDeformableFixedConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};

namespace hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417c08a0
const hkVector4f& getPivotA(const hkpConstraintData* data)
{
    switch (data->getType()) {
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return getPivotA(static_cast<const hkpWrappedConstraintData*>(data)->getWrappedConstraintData());
    default:
        return hkVector4f::getZero();
    case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
        return static_cast<const hkpBallAndSocketConstraintData*>(data)->m_atoms.m_pivots.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
        return static_cast<const hkpStiffSpringConstraintData*>(data)->m_atoms.m_pivots.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return static_cast<const hkpPulleyConstraintData*>(data)->m_atoms.m_translations.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return static_cast<const hkpHingeConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        return static_cast<const hkpLimitedHingeConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return static_cast<const hkpPrismaticConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return static_cast<const hkpRagdollConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return static_cast<const hkpWheelConstraintData*>(data)->m_atoms.m_suspensionBase.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
        return static_cast<const hkpPointToPlaneConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
        return static_cast<const hkpFixedConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
        return static_cast<const hkpDeformableFixedConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    }
}
}
}   // namespace f4m_1417c08a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417c0980
// hkpConstraintDataUtils::getPivotB   hkpconstraintdatautils.cpp:645
namespace f4m_1417c0990 {
class hkClass;
class hkBool;
class hkpSolverResults;
struct hkpConstraintRuntime;

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    const hkVector4f& getTranslation() const { return m_translation; }

    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// Shared zero vector returned when a constraint has no pivot.
extern const hkVector4f DAT_143828470;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    // src: reasoned name
    virtual const hkClass* getClassType() const;

protected:
    virtual void deleteThisReferencedObject() const;

public:
    uint16_t m_memSizeAndFlags; // src: reasoned name
    int16_t m_referenceCount;   // src: reasoned name
};

class hkpConstraintData : public hkReferencedObject
{
public:
    // src: reasoned name
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void setBreachImpulse(float impulse);
    virtual void setMaximumAngularImpulse(float impulse);
    virtual void setBodyToNotify(int bodyIdx);
    virtual float getMaximumLinearImpulse() const;
    virtual void Unk58(); // src: reasoned name
    virtual void Unk60(); // src: reasoned name
    virtual void Unk68(); // src: reasoned name
    virtual uint8_t getNotifiedBodyIndex() const;
    virtual void Unk78(); // src: reasoned name
    virtual void Unk80(); // src: reasoned name
    virtual void Unk88(); // src: reasoned name
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void UnkA8(); // src: reasoned name
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void UnkB8(); // src: reasoned name

    uint64_t m_userData; // src: reasoned name
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    // src: reasoned name
    virtual const hkpConstraintData* getWrappedConstraintData() const;

    hkpConstraintData* m_constraintData; // src: reasoned name
};

struct hkpConstraintAtom
{
    uint16_t m_type; // src: reasoned name
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// Constraints whose pivots are plain translations.
class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_pivots;
    };

    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_pivots;
    };

    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_translations;
    };

    Atoms m_atoms;
};

// Constraints whose pivots are full transforms.
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;
    };

    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    const hkVector4f& getPivotB(const hkpConstraintData* constraintData);
}

// Returns the pivot of the constraint in the space of body B.
// src: PC_PDB_2019 0x1417c0990
const hkVector4f& hkpConstraintDataUtils::getPivotB(const hkpConstraintData* constraintData)
{
    switch (constraintData->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
        return static_cast<const hkpBallAndSocketConstraintData*>(constraintData)->m_atoms.m_pivots.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return static_cast<const hkpHingeConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        return static_cast<const hkpLimitedHingeConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return static_cast<const hkpPrismaticConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return static_cast<const hkpRagdollConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
        return static_cast<const hkpStiffSpringConstraintData*>(constraintData)->m_atoms.m_pivots.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return static_cast<const hkpWheelConstraintData*>(constraintData)->m_atoms.m_suspensionBase.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return getPivotB(static_cast<const hkpWrappedConstraintData*>(constraintData)->getWrappedConstraintData());
    case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
        return static_cast<const hkpPointToPlaneConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return static_cast<const hkpPulleyConstraintData*>(constraintData)->m_atoms.m_translations.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
        return static_cast<const hkpFixedConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
        return static_cast<const hkpDeformableFixedConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    default:
        return DAT_143828470;
    }
}
}   // namespace f4m_1417c0990

// @f4 0x1417c0a70
// hkpConstraintDataUtils::getPivot   hkpconstraintdatautils.cpp:571
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417c0a80 {
// hkpConstraintDataUtils::getPivot  // src: PC_PDB_2019 0x1417c0a80
// Written after the Havok 2014.1.0 SDK headers (Physics/Constraint/Data/hkpConstraintData.h, the constraint data
// classes' headers in Physics/Constraint/Data, Physics/Constraint/Atom/hkpConstraintAtom.h).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (private stand-ins until include/ has them)
struct hkpConstraintAtom
{
    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    uint8_t unknown000[0x2];
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/hkpConstraintData.h (private stand-in until include/ has it)
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(hkReal maxLinearImpulse);
    virtual void setMaximumAngularImpulse(hkReal maxAngularImpulse);
    virtual void setBreachImpulse(hkReal breachImpulse);
    virtual hkReal getMaximumLinearImpulse() const;
    virtual hkReal getMaximumAngularImpulse() const;
    virtual hkReal getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIndex);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const hkReal inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(hkReal& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/Wrapper/hkpWrappedConstraintData.h (private stand-in)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpConstraintData* accessWrappedConstraintData();
};

// src: Havok 2014.1.0 SDK, the headers of these constraint data classes (private stand-ins holding the first atom of
// each class's Atoms, the one this file uses): Physics/Constraint/Data/Hinge/hkpHingeConstraintData.h,
// Physics/Constraint/Data/LimitedHinge/hkpLimitedHingeConstraintData.h,
// Physics/Constraint/Data/Prismatic/hkpPrismaticConstraintData.h, Physics/Constraint/Data/Ragdoll/hkpRagdollConstraintData.h,
// Physics/Constraint/Data/Wheel/hkpWheelConstraintData.h,
// Physics/Constraint/Data/PointToPlane/hkpPointToPlaneConstraintData.h, Physics/Constraint/Data/Pulley/hkpPulleyConstraintData.h,
// Physics/Constraint/Data/BallAndSocket/hkpBallAndSocketConstraintData.h, Physics/Constraint/Data/Fixed/hkpFixedConstraintData.h,
// Physics/Constraint/Data/DeformableFixed/hkpDeformableFixedConstraintData.h,
// Physics/Constraint/Data/StiffSpring/hkpStiffSpringConstraintData.h
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; };
    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    const hkVector4f& getPivot(const hkpConstraintData* data, int pivotIndex);
}

// Returns the pivot of body index (0 = A, 1 = B) in the constraint's local frames, or zero for constraint types
// without a pivot (the SDK also warns about those in debug builds).
const hkVector4f& hkpConstraintDataUtils::getPivot(const hkpConstraintData* data, int pivotIndex)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:    { const hkpBallAndSocketConstraintData* d = static_cast<const hkpBallAndSocketConstraintData*>(data); return (&d->m_atoms.m_pivots.m_translationA)[pivotIndex]; }
        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:            { const hkpFixedConstraintData* d = static_cast<const hkpFixedConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED: { const hkpDeformableFixedConstraintData* d = static_cast<const hkpDeformableFixedConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:            { const hkpHingeConstraintData* d = static_cast<const hkpHingeConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:     { const hkpLimitedHingeConstraintData* d = static_cast<const hkpLimitedHingeConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:        { const hkpPrismaticConstraintData* d = static_cast<const hkpPrismaticConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:          { const hkpRagdollConstraintData* d = static_cast<const hkpRagdollConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:      { const hkpStiffSpringConstraintData* d = static_cast<const hkpStiffSpringConstraintData*>(data); return (&d->m_atoms.m_pivots.m_translationA)[pivotIndex]; }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:            { const hkpWheelConstraintData* d = static_cast<const hkpWheelConstraintData*>(data); return (&d->m_atoms.m_suspensionBase.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:     { const hkpPointToPlaneConstraintData* d = static_cast<const hkpPointToPlaneConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:           { const hkpPulleyConstraintData* d = static_cast<const hkpPulleyConstraintData*>(data); return (&d->m_atoms.m_translations.m_translationA)[pivotIndex]; }

        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            return getPivot(static_cast<const hkpWrappedConstraintData*>(data)->getWrappedConstraintData(), pivotIndex);
        }

        default:
        {
            return hkVector4f::getZero();
        }
    }
}
}   // namespace f4m_1417c0a80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417c0b90
// hkpConstraintDataUtils::setPivot   hkpconstraintdatautils.cpp:692
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417c0ba0 {
// hkpConstraintDataUtils::setPivot  // src: PC_PDB_2019 0x1417c0ba0
// Written after the Havok 2014.1.0 SDK headers (Physics/Constraint/Data/hkpConstraintData.h, the constraint data
// classes' headers in Physics/Constraint/Data, Physics/Constraint/Atom/hkpConstraintAtom.h).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (private stand-ins until include/ has them)
struct hkpConstraintAtom
{
    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    uint8_t unknown000[0x2];
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/hkpConstraintData.h (private stand-in until include/ has it)
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(hkReal maxLinearImpulse);
    virtual void setMaximumAngularImpulse(hkReal maxAngularImpulse);
    virtual void setBreachImpulse(hkReal breachImpulse);
    virtual hkReal getMaximumLinearImpulse() const;
    virtual hkReal getMaximumAngularImpulse() const;
    virtual hkReal getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIndex);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const hkReal inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(hkReal& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/Wrapper/hkpWrappedConstraintData.h (private stand-in)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpConstraintData* accessWrappedConstraintData();
};

// src: Havok 2014.1.0 SDK, the headers of these constraint data classes (private stand-ins holding the first atom of
// each class's Atoms, the one this file uses): Physics/Constraint/Data/Hinge/hkpHingeConstraintData.h,
// Physics/Constraint/Data/LimitedHinge/hkpLimitedHingeConstraintData.h,
// Physics/Constraint/Data/Prismatic/hkpPrismaticConstraintData.h, Physics/Constraint/Data/Ragdoll/hkpRagdollConstraintData.h,
// Physics/Constraint/Data/Wheel/hkpWheelConstraintData.h,
// Physics/Constraint/Data/PointToPlane/hkpPointToPlaneConstraintData.h, Physics/Constraint/Data/Pulley/hkpPulleyConstraintData.h,
// Physics/Constraint/Data/BallAndSocket/hkpBallAndSocketConstraintData.h, Physics/Constraint/Data/Fixed/hkpFixedConstraintData.h,
// Physics/Constraint/Data/DeformableFixed/hkpDeformableFixedConstraintData.h,
// Physics/Constraint/Data/StiffSpring/hkpStiffSpringConstraintData.h
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; };
    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    void setPivot(hkpConstraintData* data, const hkVector4f& pivot, int index);
}

// Sets the pivot of body index (0 = A, 1 = B) in the constraint's local frames. Constraint types without a pivot are
// left as they are (the SDK warns about them in debug builds).
void hkpConstraintDataUtils::setPivot(hkpConstraintData* data, const hkVector4f& pivot, int index)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:            { hkpHingeConstraintData* d = static_cast<hkpHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:     { hkpLimitedHingeConstraintData* d = static_cast<hkpLimitedHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:        { hkpPrismaticConstraintData* d = static_cast<hkpPrismaticConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:          { hkpRagdollConstraintData* d = static_cast<hkpRagdollConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:            { hkpWheelConstraintData* d = static_cast<hkpWheelConstraintData*>(data); (&d->m_atoms.m_suspensionBase.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:     { hkpPointToPlaneConstraintData* d = static_cast<hkpPointToPlaneConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:           { hkpPulleyConstraintData* d = static_cast<hkpPulleyConstraintData*>(data); (&d->m_atoms.m_translations.m_translationA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:    { hkpBallAndSocketConstraintData* d = static_cast<hkpBallAndSocketConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:            { hkpFixedConstraintData* d = static_cast<hkpFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED: { hkpDeformableFixedConstraintData* d = static_cast<hkpDeformableFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:      { hkpStiffSpringConstraintData* d = static_cast<hkpStiffSpringConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot; break; }

        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            setPivot(static_cast<hkpWrappedConstraintData*>(data)->accessWrappedConstraintData(), pivot, index);
            break;
        }
    }
}
}   // namespace f4m_1417c0ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417c0c90
// hkpConstraintDataUtils::setPivotTransform   hkpconstraintdatautils.cpp:737
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417c0ca0 {
// hkpConstraintDataUtils::setPivotTransform  // src: PC_PDB_2019 0x1417c0ca0
// Written after the Havok 2014.1.0 SDK headers (Physics/Constraint/Data/hkpConstraintData.h, the constraint data
// classes' headers in Physics/Constraint/Data, Physics/Constraint/Atom/hkpConstraintAtom.h).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (private stand-ins until include/ has them)
struct hkpConstraintAtom
{
    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    uint8_t unknown000[0x2];
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/hkpConstraintData.h (private stand-in until include/ has it)
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(hkReal maxLinearImpulse);
    virtual void setMaximumAngularImpulse(hkReal maxAngularImpulse);
    virtual void setBreachImpulse(hkReal breachImpulse);
    virtual hkReal getMaximumLinearImpulse() const;
    virtual hkReal getMaximumAngularImpulse() const;
    virtual hkReal getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIndex);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const hkReal inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(hkReal& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/Wrapper/hkpWrappedConstraintData.h (private stand-in)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpConstraintData* accessWrappedConstraintData();
};

// src: Havok 2014.1.0 SDK, the headers of these constraint data classes (private stand-ins holding the first atom of
// each class's Atoms, the one this file uses): Physics/Constraint/Data/Hinge/hkpHingeConstraintData.h,
// Physics/Constraint/Data/LimitedHinge/hkpLimitedHingeConstraintData.h,
// Physics/Constraint/Data/Prismatic/hkpPrismaticConstraintData.h, Physics/Constraint/Data/Ragdoll/hkpRagdollConstraintData.h,
// Physics/Constraint/Data/Wheel/hkpWheelConstraintData.h,
// Physics/Constraint/Data/PointToPlane/hkpPointToPlaneConstraintData.h, Physics/Constraint/Data/Pulley/hkpPulleyConstraintData.h,
// Physics/Constraint/Data/BallAndSocket/hkpBallAndSocketConstraintData.h, Physics/Constraint/Data/Fixed/hkpFixedConstraintData.h,
// Physics/Constraint/Data/DeformableFixed/hkpDeformableFixedConstraintData.h,
// Physics/Constraint/Data/StiffSpring/hkpStiffSpringConstraintData.h
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; };
    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    void setPivotTransform(hkpConstraintData* data, const hkTransformf& pivot, int index);
}

// Sets the local frame of body index (0 = A, 1 = B) of the constraint; constraint types that only keep pivot points
// take the frame's translation. Constraint types without a pivot are left as they are (the SDK warns about them in
// debug builds).
void hkpConstraintDataUtils::setPivotTransform(hkpConstraintData* data, const hkTransformf& pivot, int index)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:            { hkpHingeConstraintData* d = static_cast<hkpHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:     { hkpLimitedHingeConstraintData* d = static_cast<hkpLimitedHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:        { hkpPrismaticConstraintData* d = static_cast<hkpPrismaticConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollConstraintData* d = static_cast<hkpRagdollConstraintData*>(data);
            (&d->m_atoms.m_transforms.m_transformA)[index] = pivot;
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:     { hkpPointToPlaneConstraintData* d = static_cast<hkpPointToPlaneConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:            { hkpWheelConstraintData* d = static_cast<hkpWheelConstraintData*>(data); (&d->m_atoms.m_suspensionBase.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:            { hkpFixedConstraintData* d = static_cast<hkpFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED: { hkpDeformableFixedConstraintData* d = static_cast<hkpDeformableFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:    { hkpBallAndSocketConstraintData* d = static_cast<hkpBallAndSocketConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot.getTranslation(); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:      { hkpStiffSpringConstraintData* d = static_cast<hkpStiffSpringConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot.getTranslation(); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:           { hkpPulleyConstraintData* d = static_cast<hkpPulleyConstraintData*>(data); (&d->m_atoms.m_translations.m_translationA)[index] = pivot.getTranslation(); break; }

        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            setPivotTransform(static_cast<hkpWrappedConstraintData*>(data)->accessWrappedConstraintData(), pivot, index);
            break;
        }
    }
}
}   // namespace f4m_1417c0ca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417c0db0
// hkpConstraintDataUtils::getPivotTransform   hkpconstraintdatautils.cpp:786
namespace f4m_1417c0dc0 {
struct hkpConstraintAtom
{
    enum SolvingMethod;
    hkUint16 m_type;
};

struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf frameA;
    hkTransformf frameB;
};

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom
{
    hkVector4f pivotA;
    hkVector4f pivotB;
};

struct hkpConstraintRuntime;
class hkpSolverResults;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        kBallAndSocket = 0,
        kHinge = 1,
        kLimitedHinge = 2,
        kPrismatic = 6,
        kRagdoll = 7,
        kStiffSpring = 8,
        kWheel = 9,
        kBreakable = 12,
        kMalleable = 13,
        kPointToPlane = 14,
        kPulley = 15,
        kFixed = 23,
        kDeformableFixed = 24
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo&) const;
    virtual hkBool isValid() const;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult setInertiaStabilizationFactor(float);
    virtual hkResult getInertiaStabilizationFactor(float&) const;
    virtual void getRuntimeInfo(hkBool, RuntimeInfo&) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn&, hkpConstraintQueryOut&);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);

    hkUlong m_userData;
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* GetWrappedConstraintData() const;  // name inferred from SetWrappedConstraintData
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom pivotAtom;
    } m_atoms;
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom pivotAtom;
    } m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom pivotAtom;
    } m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

namespace hkpConstraintDataUtils
{
// src: PC_PDB_2019 0x1417c0dc0
void getPivotTransform(const hkpConstraintData* data, int index, hkTransformf& pivot)
{
    pivot.setIdentity();
    switch (data->getType())
    {
    case hkpConstraintData::kHinge:
    {
        const hkpHingeConstraintData* source = static_cast<const hkpHingeConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kLimitedHinge:
    {
        const hkpLimitedHingeConstraintData* source = static_cast<const hkpLimitedHingeConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kPrismatic:
    {
        const hkpPrismaticConstraintData* source = static_cast<const hkpPrismaticConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kRagdoll:
    {
        const hkpRagdollConstraintData* source = static_cast<const hkpRagdollConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kWheel:
    {
        const hkpWheelConstraintData* source = static_cast<const hkpWheelConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kPointToPlane:
    {
        const hkpPointToPlaneConstraintData* source = static_cast<const hkpPointToPlaneConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kFixed:
    {
        const hkpFixedConstraintData* source = static_cast<const hkpFixedConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kDeformableFixed:
    {
        const hkpDeformableFixedConstraintData* source = static_cast<const hkpDeformableFixedConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kBallAndSocket:
    {
        const hkpBallAndSocketConstraintData* source = static_cast<const hkpBallAndSocketConstraintData*>(data);
        pivot.setTranslation((&source->m_atoms.pivotAtom.pivotA)[index]);
        break;
    }
    case hkpConstraintData::kStiffSpring:
    {
        const hkpStiffSpringConstraintData* source = static_cast<const hkpStiffSpringConstraintData*>(data);
        pivot.setTranslation((&source->m_atoms.pivotAtom.pivotA)[index]);
        break;
    }
    case hkpConstraintData::kPulley:
    {
        const hkpPulleyConstraintData* source = static_cast<const hkpPulleyConstraintData*>(data);
        pivot.setTranslation((&source->m_atoms.pivotAtom.pivotA)[index]);
        break;
    }
    case hkpConstraintData::kBreakable:
    case hkpConstraintData::kMalleable:
        getPivotTransform(static_cast<const hkpWrappedConstraintData*>(data)->GetWrappedConstraintData(), index, pivot);
        break;
    }
}
}
}   // namespace f4m_1417c0dc0

// @f4 0x1417c0f40
// hkpConstraintDataUtils::cloneIfCanHaveMotors   hkpconstraintdatautils.cpp:834
namespace f4m_1417c0f50 {
// src: reasoned layout from the motor clone call.
class hkpConstraintMotor : public hkReferencedObject
{
public:
    virtual hkpConstraintMotor* clone() const;
};

// src: PC_PDB_2019 0x1417c0f50
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7
    };

    virtual int getType() const;
    hkUlong m_userData;
};

// src: reasoned constraint atom layouts.
struct hkpConstraintAtom
{
    hkUint16 m_type;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct __declspec(align(16)) hkpSetupStabilizationAtom : public hkpConstraintAtom
{
    hkBool m_enabled;
    hkReal m_maxLinImpulse;
    hkReal m_maxAngImpulse;
    hkReal m_maxAngle;
};

struct __declspec(align(16)) hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
    hkBool m_isEnabled;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAnglesOffset;
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];  // One motor per angular axis.
};

struct __declspec(align(16)) hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_firstFrictionAxis;
    hkUint8 m_numFrictionAxes;
    hkReal m_maxFrictionTorque;
};

struct __declspec(align(16)) hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_twistAxis;
    hkUint8 m_refAxis;
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_angularLimitsTauFactor;
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_twistAxisInA;
    hkUint8 m_refAxisInB;
    hkUint8 m_angleMeasurementMode;
    hkUint8 m_memOffsetToAngleOffset;
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_angularLimitsTauFactor;
};

struct __declspec(align(16)) hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_solvingMethod;
    hkUint8 m_bodiesToNotify;
    hkUFloat8 m_velocityStabilizationFactor;
    hkBool m_enableLinearImpulseLimit;
    __declspec(align(16)) hkReal m_breachImpulse;
    hkReal m_inertiaStabilizationFactor;
};

struct __declspec(align(16)) hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
    hkBool m_isEnabled;
    hkUint8 m_motorAxis;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetPositionOffset;
    hkReal m_targetPosition;
    hkpConstraintMotor* m_motor;
};

struct __declspec(align(16)) hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_frictionAxis;
    hkReal m_maxFrictionForce;
};

struct __declspec(align(16)) hkpAngConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_firstConstrainedAxis;
    hkUint8 m_numConstrainedAxes;
};

struct __declspec(align(16)) hkpLinConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_axisIndex;
};

struct __declspec(align(16)) hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_axisIndex;
    hkReal m_min;
    hkReal m_max;
};

struct __declspec(align(16)) hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
    hkBool m_isEnabled;
    hkUint8 m_motorAxis;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAngleOffset;
    hkInt16 m_correspondingAngLimitSolverResultOffset;
    hkReal m_targetAngle;
    hkpConstraintMotor* m_motor;
};

struct __declspec(align(16)) hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_limitAxis;
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_angularLimitsTauFactor;
};

struct __declspec(align(16)) hkp2dAngConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_freeRotationAxis;
};

// src: PC_PDB_2019 0x14192fa20
class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit;
        hkpConeLimitConstraintAtom m_planesLimit;
        hkpBallSocketConstraintAtom m_ballSocket;
        Atoms& operator=(const Atoms& other);
    };

    hkpRagdollConstraintData() throw();
    Atoms m_atoms;
};

// src: PC_PDB_2019 0x14192f020
class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction;
        hkpAngConstraintAtom m_ang;
        hkpLinConstraintAtom m_lin0;
        hkpLinConstraintAtom m_lin1;
        hkpLinLimitConstraintAtom m_linLimit;
        Atoms& operator=(const Atoms& other);
    };

    hkpPrismaticConstraintData() throw();
    Atoms m_atoms;
};

// src: PC_PDB_2019 0x14192a700
class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpAngMotorConstraintAtom m_angMotor;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpAngLimitConstraintAtom m_angLimit;
        hkp2dAngConstraintAtom m_2dAng;
        hkpBallSocketConstraintAtom m_ballSocket;
        Atoms& operator=(const Atoms& other);
    };

    hkpLimitedHingeConstraintData() throw();
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
// src: PC_PDB_2019 0x1417c0f50
hkpConstraintData* cloneIfCanHaveMotors(const hkpConstraintData* data)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        const hkpRagdollConstraintData* source = static_cast<const hkpRagdollConstraintData*>(data);
        hkpRagdollConstraintData* result = new hkpRagdollConstraintData;
        result->m_atoms = source->m_atoms;
        result->m_userData = source->m_userData;
        for (int axis = 0; axis < 3; ++axis)
        {
            hkpConstraintMotor*& motor = result->m_atoms.m_ragdollMotors.m_motors[axis];
            if (motor)
                motor = motor->clone();
        }
        return result;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    {
        const hkpPrismaticConstraintData* source = static_cast<const hkpPrismaticConstraintData*>(data);
        hkpPrismaticConstraintData* result = new hkpPrismaticConstraintData;
        result->m_atoms = source->m_atoms;
        result->m_userData = source->m_userData;
        hkpConstraintMotor*& motor = result->m_atoms.m_motor.m_motor;
        if (motor)
            motor = motor->clone();
        return result;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
    {
        const hkpLimitedHingeConstraintData* source = static_cast<const hkpLimitedHingeConstraintData*>(data);
        hkpLimitedHingeConstraintData* result = new hkpLimitedHingeConstraintData;
        result->m_atoms = source->m_atoms;
        result->m_userData = source->m_userData;
        hkpConstraintMotor*& motor = result->m_atoms.m_angMotor.m_motor;
        if (motor)
            motor = motor->clone();
        return result;
    }
    default:
        return 0;
    }
}
}
}   // namespace f4m_1417c0f50

// @f4 0x1417c10e0
// hkpConstraintDataUtils::deepClone   hkpconstraintdatautils.cpp:932
namespace f4m_1417c10f0 {
class hkpConstraintData : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual void UnmodeledVirtual05();
    virtual void UnmodeledVirtual06();
    virtual void UnmodeledVirtual07();
    virtual void UnmodeledVirtual08();
    virtual void UnmodeledVirtual09();
    virtual void UnmodeledVirtual10();
    virtual void UnmodeledVirtual11();
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual void UnmodeledVirtual14();
    virtual void UnmodeledVirtual15();
    virtual void UnmodeledVirtual16();
    virtual void UnmodeledVirtual17();
    virtual void UnmodeledVirtual18();
    virtual void UnmodeledVirtual19();
    virtual void UnmodeledVirtual20();
    virtual void UnmodeledVirtual21();
    virtual void UnmodeledVirtual22();
    virtual void UnmodeledVirtual23();
    virtual void UnmodeledVirtual24();
    virtual void UnmodeledVirtual25();
    virtual hkpConstraintData* clone() const;
    hkUlong m_userData;
};
class hkpBallAndSocketConstraintData : public hkpConstraintData {};
class hkpFixedConstraintData : public hkpConstraintData {};
class hkpDeformableFixedConstraintData : public hkpConstraintData {};
class hkpHingeConstraintData : public hkpConstraintData {};
class hkpStiffSpringConstraintData : public hkpConstraintData {};
class hkpWheelConstraintData : public hkpConstraintData {};
class hkpPointToPlaneConstraintData : public hkpConstraintData {};
class hkpPulleyConstraintData : public hkpConstraintData {};
class hkpHingeLimitsData : public hkpConstraintData {};
class hkpRagdollLimitsData : public hkpConstraintData {};
class hkpConstraintMotor : public hkReferencedObject {};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getMotor() const {
        return *reinterpret_cast<hkpConstraintMotor* const*>(reinterpret_cast<const char*>(this)+0xd0);
    }
};
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getMotor() const {
        return *reinterpret_cast<hkpConstraintMotor* const*>(reinterpret_cast<const char*>(this)+0xc0);
    }
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getPlaneMotor() const;
};
class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void UnmodeledVirtual04();
    virtual void UnmodeledVirtual05();
    virtual void UnmodeledVirtual06();
    virtual void UnmodeledVirtual07();
    virtual void UnmodeledVirtual08();
    virtual void UnmodeledVirtual09();
    virtual void UnmodeledVirtual10();
    virtual void UnmodeledVirtual11();
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual hkpParametricCurve* clone() const;
};
class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    hkpParametricCurve* getPath() const {
        return *reinterpret_cast<hkpParametricCurve* const*>(reinterpret_cast<const char*>(this)+0x40);
    }
    void setPath(hkpParametricCurve* curve);
};
extern hkpBallAndSocketConstraintData* hkpConstraintDataUtils_copyAtoms_f(const hkpBallAndSocketConstraintData* data);
extern hkpFixedConstraintData* hkpConstraintDataUtils_copyAtoms_2(const hkpFixedConstraintData* data);
extern hkpDeformableFixedConstraintData* hkpConstraintDataUtils_copyAtoms_3(const hkpDeformableFixedConstraintData* data);
extern hkpHingeConstraintData* hkpConstraintDataUtils_copyAtoms_4(const hkpHingeConstraintData* data);
extern hkpStiffSpringConstraintData* hkpConstraintDataUtils_copyAtoms_5(const hkpStiffSpringConstraintData* data);
extern hkpWheelConstraintData* hkpConstraintDataUtils_copyAtoms_6(const hkpWheelConstraintData* data);
extern hkpPointToPlaneConstraintData* hkpConstraintDataUtils_copyAtoms_7(const hkpPointToPlaneConstraintData* data);
extern hkpPulleyConstraintData* hkpConstraintDataUtils_copyAtoms_8(const hkpPulleyConstraintData* data);
template<class T> T* hkpConstraintDataUtils_copyAtoms(const T* data);
extern hkpRagdollLimitsData* hkpConstraintDataUtils_copyAtoms_9(const hkpRagdollLimitsData* data);
extern hkpLimitedHingeConstraintData* hkpConstraintDataUtils_copyAtoms_10(const hkpLimitedHingeConstraintData*);
extern hkpPointToPathConstraintData* hkpConstraintDataUtils_copyAtoms_11(const hkpPointToPathConstraintData*);
extern hkpPrismaticConstraintData* hkpConstraintDataUtils_copyAtoms_12(const hkpPrismaticConstraintData*);
extern hkpRagdollConstraintData* hkpConstraintDataUtils_copyAtoms_13(const hkpRagdollConstraintData*);
extern hkpConstraintMotor* hkpRagdollConstraintData_getConeMotor(const hkpRagdollConstraintData*);
extern hkpConstraintMotor* hkpRagdollConstraintData_getPlaneMotor(const hkpRagdollConstraintData*);
namespace hkpConstraintDataUtils {
    hkpConstraintData* deepClone(const hkpConstraintData* data);
}
// src: PC_PDB_2019 0x1417c10f0
hkpConstraintData* hkpConstraintDataUtils::deepClone(const hkpConstraintData* data) {
    switch (data->getType()) {
    case 0: return hkpConstraintDataUtils_copyAtoms_f(static_cast<const hkpBallAndSocketConstraintData*>(data));
    case 23: return hkpConstraintDataUtils_copyAtoms_2(static_cast<const hkpFixedConstraintData*>(data));
    case 24: return hkpConstraintDataUtils_copyAtoms_3(static_cast<const hkpDeformableFixedConstraintData*>(data));
    case 1: return hkpConstraintDataUtils_copyAtoms_4(static_cast<const hkpHingeConstraintData*>(data));
    case 8: return hkpConstraintDataUtils_copyAtoms_5(static_cast<const hkpStiffSpringConstraintData*>(data));
    case 9: return hkpConstraintDataUtils_copyAtoms_6(static_cast<const hkpWheelConstraintData*>(data));
    case 14: return hkpConstraintDataUtils_copyAtoms_7(static_cast<const hkpPointToPlaneConstraintData*>(data));
    case 15: return hkpConstraintDataUtils_copyAtoms_8(static_cast<const hkpPulleyConstraintData*>(data));
    case 18: return hkpConstraintDataUtils_copyAtoms(static_cast<const hkpHingeLimitsData*>(data));
    case 19: return hkpConstraintDataUtils_copyAtoms_9(static_cast<const hkpRagdollLimitsData*>(data));
    case 2: {
        hkpLimitedHingeConstraintData* result=hkpConstraintDataUtils_copyAtoms_10(static_cast<const hkpLimitedHingeConstraintData*>(data));
        if (result->getMotor()) result->getMotor()->addReference();
        return result;
    }
    case 3: {
        const hkpPointToPathConstraintData* original=static_cast<const hkpPointToPathConstraintData*>(data);
        hkpPointToPathConstraintData* result=hkpConstraintDataUtils_copyAtoms_11(original);
        hkpParametricCurve* path=original->getPath();
        hkpParametricCurve* temporary=path->clone();
        result->setPath(path);
        temporary->removeReference();
        return result;
    }
    case 6: {
        hkpPrismaticConstraintData* result=hkpConstraintDataUtils_copyAtoms_12(static_cast<const hkpPrismaticConstraintData*>(data));
        if (result->getMotor()) result->getMotor()->addReference();
        return result;
    }
    case 7: {
        hkpRagdollConstraintData* result=hkpConstraintDataUtils_copyAtoms_13(static_cast<const hkpRagdollConstraintData*>(data));
        if (result->getPlaneMotor()) result->getPlaneMotor()->addReference();
        if (hkpRagdollConstraintData_getConeMotor(result)) hkpRagdollConstraintData_getConeMotor(result)->addReference();
        if (hkpRagdollConstraintData_getPlaneMotor(result)) hkpRagdollConstraintData_getPlaneMotor(result)->addReference();
        return result;
    }
    case 12:
    case 13:
        return data->clone();
    default:
        return 0;
    }
}

}   // namespace f4m_1417c10f0

// @f4 0x1417c1310
// hkpConstraintDataUtils_copyAtoms<hkpBallAndSocketConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1320 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpBallAndSocketConstraintData_ctor(void* memory);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsBlock_1417c1320 {
    char unk00[0x58];
    void** allocatorVtable;     
};

struct Allocator_1417c1320 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct SourceObject_1417c1320 {
    char unk00[0x20];
    char data[0x50];            
};

struct ResultObject_1417c1320 {
    char unk00[0x20];
    char data[0x50];            
};

ResultObject_1417c1320* hkpConstraintDataUtils_copyAtoms_f(SourceObject_1417c1320* source)
{
    TlsBlock_1417c1320* tls = (TlsBlock_1417c1320*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator_1417c1320* allocator = (Allocator_1417c1320*)tls->allocatorVtable;
    void* memory = allocator->unk08(0x70);

    ResultObject_1417c1320* result;
    if (memory != 0)
        result = (ResultObject_1417c1320*)hkpBallAndSocketConstraintData_ctor(memory);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x50);
    return result;
}
}   // namespace f4m_1417c1320

// @f4 0x1417c1380
// hkpConstraintDataUtils_copyAtoms<hkpFixedConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1390 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpFixedConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsAllocator_1417c1390 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsContext_1417c1390 {
    char unk00[0x58];
    TlsAllocator_1417c1390* allocator;  
};

struct Source_1417c1390 {
    char unk00[0x20];
    char data[0xc0];                    
};

struct Result_1417c1390 {
    char unk00[0x20];
    char data[0xc0];                    
};

Result_1417c1390* hkpConstraintDataUtils_copyAtoms_2(Source_1417c1390* source)
{
    TlsContext_1417c1390* context = (TlsContext_1417c1390*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* raw = context->allocator->unk08(0xe0);

    Result_1417c1390* result;
    if (raw != 0)
        result = (Result_1417c1390*)hkpFixedConstraintData_ctor(raw);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0xc0);
    return result;
}
}   // namespace f4m_1417c1390

// @f4 0x1417c13f0
// hkpConstraintDataUtils_copyAtoms<hkpDeformableFixedConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1400 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpDeformableFixedConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct Allocator_1417c1400 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock_1417c1400 {
    char unk00[0x58];
    Allocator_1417c1400* allocator;
};

struct Source_1417c1400 {
    char unk00[0x20];
    char data[0x150];
};

struct Result_1417c1400 {
    char unk00[0x20];
    char data[0x150];
};

Result_1417c1400* hkpConstraintDataUtils_copyAtoms_3(Source_1417c1400* source)
{
    TlsBlock_1417c1400* tls = (TlsBlock_1417c1400*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocated = tls->allocator->unk08(0x170);

    Result_1417c1400* result;
    if (allocated != 0)
        result = (Result_1417c1400*)hkpDeformableFixedConstraintData_ctor(allocated);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x150);
    return result;
}
}   // namespace f4m_1417c1400

// @f4 0x1417c1460
// hkpConstraintDataUtils_copyAtoms<hkpHingeConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1470 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpHingeConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsAllocator_1417c1470 {
    virtual void* unk00();
    virtual void* Allocate(size_t size);
};

struct TlsContext_1417c1470 {
    char unk00[0x58];
    TlsAllocator_1417c1470* allocator;  
};

struct Source_1417c1470 {
    char unk00[0x20];
    char data[0xc0];                    
};

struct Result_1417c1470 {
    char unk00[0x20];
    char data[0xc0];                    
};

Result_1417c1470* hkpConstraintDataUtils_copyAtoms_4(Source_1417c1470* source)
{
    TlsContext_1417c1470* context = (TlsContext_1417c1470*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* raw = context->allocator->Allocate(0xe0);

    Result_1417c1470* result;
    if (raw != 0)
        result = (Result_1417c1470*)hkpHingeConstraintData_ctor(raw);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0xc0);
    return result;
}
}   // namespace f4m_1417c1470

// @f4 0x1417c14d0
// hkpConstraintDataUtils_copyAtoms<hkpStiffSpringConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c14e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpStiffSpringConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct Allocator_1417c14e0 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock_1417c14e0 {
    char unk00[0x58];
    Allocator_1417c14e0* allocator;   
};

struct Source_1417c14e0 {
    char unk00[0x20];
    char data[0x4c];                  
};

struct Result_1417c14e0 {
    char unk00[0x20];
    char data[0x4c];                  
};

Result_1417c14e0* hkpConstraintDataUtils_copyAtoms_5(Source_1417c14e0* source)
{
    TlsBlock_1417c14e0* tls = (TlsBlock_1417c14e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = tls->allocator->unk08(0x70);

    Result_1417c14e0* result;
    if (mem != 0)
        result = (Result_1417c14e0*)hkpStiffSpringConstraintData_ctor(mem);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x4c);
    return result;
}
}   // namespace f4m_1417c14e0

// @f4 0x1417c1540
// hkpConstraintDataUtils_copyAtoms<hkpWheelConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1550 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpWheelConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct Allocator_1417c1550 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData_1417c1550 {
    char unk00[0x58];
    Allocator_1417c1550* allocator;
};

struct Source_1417c1550 {
    char unk00[0x20];
    char data[0x150];
};

struct Result_1417c1550 {
    char unk00[0x20];
    char data[0x150];
};

Result_1417c1550* hkpConstraintDataUtils_copyAtoms_6(Source_1417c1550* source)
{
    TlsData_1417c1550* tls = (TlsData_1417c1550*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocated = tls->allocator->unk08(0x190);

    Result_1417c1550* result;
    if (allocated != 0)
        result = (Result_1417c1550*)hkpWheelConstraintData_ctor(allocated);
    else
        result = 0;

    hkString_memCpy(result->data, source->data, 0x150);
    return result;
}
}   // namespace f4m_1417c1550

// @f4 0x1417c15b0
// hkpConstraintDataUtils_copyAtoms<hkpPointToPlaneConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c15c0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void* hkpPointToPlaneConstraintData_ctor(void* ptr);
void hkString_memCpy(void*,const void*,size_t);

struct TlsSlotContainer_1417c15c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* slot58;
};

struct Allocator_1417c15c0 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

void* hkpConstraintDataUtils_copyAtoms_7(void* source)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    TlsSlotContainer_1417c15c0* container = (TlsSlotContainer_1417c15c0*)tls;
    Allocator_1417c15c0* allocator = (Allocator_1417c15c0*)container->slot58;
    void* block = allocator->unk08(0xc0);
    void* result = block ? hkpPointToPlaneConstraintData_ctor(block) : 0;
    hkString_memCpy((char*)result + 0x20, (const void*)((char*)source + 0x20), 0xa0);
    return result;
}
}   // namespace f4m_1417c15c0

// @f4 0x1417c1620
// hkpConstraintDataUtils_copyAtoms<hkpPulleyConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1630 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpPulleyConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsSlot_1417c1630 {
    char unk00[0x58];
    void* allocator;           
};

struct Allocator_1417c1630 {
    void** vtbl;               
};

struct Node_1417c1630 {
    char unk00[0x20];
    char payload[0x70];        
};

Node_1417c1630* hkpConstraintDataUtils_copyAtoms_8(char* source)
{
    TlsSlot_1417c1630* tls = static_cast<TlsSlot_1417c1630*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    Allocator_1417c1630* allocator = static_cast<Allocator_1417c1630*>(tls->allocator);

    void* memory = reinterpret_cast<void* (*)(void*, size_t)>(allocator->vtbl[1])(allocator, 0x90);

    Node_1417c1630* node;
    if (memory != 0)
        node = static_cast<Node_1417c1630*>(hkpPulleyConstraintData_ctor(memory));
    else
        node = 0;

    hkString_memCpy(node->payload, source + 0x20, 0x70);
    return node;
}
}   // namespace f4m_1417c1630

// @f4 0x1417c1700
// hkpConstraintDataUtils_copyAtoms<hkpRagdollLimitsData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1710 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpRagdollLimitsData_ctor(void* object);
void hkString_memCpy(void*,const void*,size_t);

struct AllocatorVtbl_1417c1710 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsSlot_1417c1710 {
    char unk00[0x58];
    AllocatorVtbl_1417c1710* vtbl;       
};

struct SourceObject_1417c1710 {
    char unk00[0x20];
    char payload[0xd0];        
};

struct ResultObject_1417c1710 {
    char unk00[0x20];
    char payload[0xd0];        
};

ResultObject_1417c1710* hkpConstraintDataUtils_copyAtoms_9(SourceObject_1417c1710* source)
{
    TlsSlot_1417c1710* tls = (TlsSlot_1417c1710*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    AllocatorVtbl_1417c1710* vtbl = tls->vtbl;
    void* mem = ((AllocatorVtbl_1417c1710*)vtbl)->unk08(0xf0);

    ResultObject_1417c1710* result;
    while (mem != 0) {
        result = (ResultObject_1417c1710*)hkpRagdollLimitsData_ctor(mem);
        break;
    }
    if (mem == 0)
        result = 0;

    hkString_memCpy(result->payload, (const void*)source->payload, 0xd0);
    return result;
}
}   // namespace f4m_1417c1710

// @f4 0x1417c1770
// hkpConstraintDataUtils_copyAtoms<hkpLimitedHingeConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1780 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpLimitedHingeConstraintData_ctor(void* object);
void hkString_memCpy(void* dest, const void* src, size_t size);

struct TlsBlock_1417c1780 {
    char unk00[0x58];
    void** unk58;
};

struct Allocator_1417c1780 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct Result_1417c1780 {
    char unk00[0x20];
    char data[0x108];
};

Result_1417c1780* hkpConstraintDataUtils_copyAtoms_10(void* source)
{
    TlsBlock_1417c1780* tls = (TlsBlock_1417c1780*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator_1417c1780* allocator = (Allocator_1417c1780*)tls->unk58;
    void* raw = allocator->unk08(0x130);

    Result_1417c1780* result;
    if (raw != 0)
        result = (Result_1417c1780*)hkpLimitedHingeConstraintData_ctor(raw);
    else
        result = 0;

    hkString_memCpy(result->data, (char*)source + 0x20, 0x108);
    return result;
}
}   // namespace f4m_1417c1780

// @f4 0x1417c17e0
// hkpConstraintDataUtils_copyAtoms<hkpPointToPathConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c17f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
Object4* hkpPointToPathConstraintData_ctor(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object4* hkpConstraintDataUtils_copyAtoms_11(Object3* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0xd0);
    Object4* value5;
    if (result2 != 0)
    {
        Object4* result3 = (Object4*)hkpPointToPathConstraintData_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    hkString_memCpy(&value5->m20, &apArg1->m20, 0x20);
    return value5;
}
}   // namespace f4m_1417c17f0

// @f4 0x1417c1850
// hkpConstraintDataUtils_copyAtoms<hkpPrismaticConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c1860 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object_1417c1860 {
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    uint8_t data[0xf8];                 
};

struct AllocProvider_1417c1860 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct ThreadData_1417c1860 {
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
    void* unk38;                        
    void* unk40;                        
    void* unk48;                        
    void* unk50;                        
    AllocProvider_1417c1860* provider;  
};

Object_1417c1860* hkpPrismaticConstraintData_ctor(void* allocation);
void hkString_memCpy(void*,const void*,size_t);

Object_1417c1860* hkpConstraintDataUtils_copyAtoms_12(Object_1417c1860* arg)
{
    ThreadData_1417c1860* threadData = (ThreadData_1417c1860*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocation = threadData->provider->unk08(0x120);

    Object_1417c1860* result;
    if (allocation != 0)
        result = (Object_1417c1860*)hkpPrismaticConstraintData_ctor(allocation);
    else
        result = 0;

    hkString_memCpy(&result->data, (const void*)&arg->data, 0xf8);
    return result;
}
}   // namespace f4m_1417c1860

// @f4 0x1417c18c0
// hkpConstraintDataUtils_copyAtoms<hkpRagdollConstraintData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c18d0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkpRagdollConstraintData_ctor(void* object);
void hkString_memCpy(void*,const void*,size_t);

struct Allocator_1417c18d0 {
    virtual void unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock_1417c18d0 {
    char unk00[0x58];
    Allocator_1417c18d0* allocator;   
};

void* hkpConstraintDataUtils_copyAtoms_13(void* source)
{
    TlsBlock_1417c18d0* tls = (TlsBlock_1417c18d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* raw = tls->allocator->unk08(0x1a0);

    void* result;
    if (raw != 0)
        result = hkpRagdollConstraintData_ctor(raw);
    else
        result = 0;

    hkString_memCpy((char*)result + 0x20, (const void*)((char*)source + 0x20), 0x180);
    return result;
}
}   // namespace f4m_1417c18d0

// @f4 0x1417c1920
// hkpBallAndSocketConstraintData::operator new   hkpballandsocketconstraintdata.h:60
namespace f4m_1417c1930 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpBallAndSocketConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1930

// @f4 0x1417c1950
// hkpDeformableFixedConstraintData::operator new   hkpdeformablefixedconstraintdata.h:59
namespace f4m_1417c1960 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpDeformableFixedConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1960

// @f4 0x1417c1980
// hkpFixedConstraintData::operator new   hkpfixedconstraintdata.h:60
namespace f4m_1417c1990 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpFixedConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1990

// @f4 0x1417c19b0
// hkpHingeConstraintData::operator new   hkphingeconstraintdata.h:69
namespace f4m_1417c19c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpHingeConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c19c0

// @f4 0x1417c19e0
// hkpHingeLimitsData::operator new   hkphingelimitsdata.h:72
namespace f4m_1417c19f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpHingeLimitsData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c19f0

// @f4 0x1417c1a10
// hkpLimitedHingeConstraintData::operator new   hkplimitedhingeconstraintdata.h:87
namespace f4m_1417c1a20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpLimitedHingeConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1a20

// @f4 0x1417c1a40
// hkpPointToPathConstraintData::operator new   hkppointtopathconstraintdata.h:57
namespace f4m_1417c1a50 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpPointToPathConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1a50

// @f4 0x1417c1a70
// hkpPointToPlaneConstraintData::operator new   hkppointtoplaneconstraintdata.h:57
namespace f4m_1417c1a80 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpPointToPlaneConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1a80

// @f4 0x1417c1aa0
// hkpPrismaticConstraintData::operator new   hkpprismaticconstraintdata.h:81
namespace f4m_1417c1ab0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpPrismaticConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1ab0

// @f4 0x1417c1ad0
// hkpPulleyConstraintData::operator new   hkppulleyconstraintdata.h:54
namespace f4m_1417c1ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpPulleyConstraintData {
public:
    static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x1417c1ae0
void* hkpPulleyConstraintData::operator new(size_t nbytes) {
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->m_heap->blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1417c1ae0

// @f4 0x1417c1b00
// hkpRagdollConstraintData::operator new   hkpragdollconstraintdata.h:115
namespace f4m_1417c1b10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpRagdollConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1b10

// @f4 0x1417c1b30
// hkpRagdollLimitsData::operator new   hkpragdolllimitsdata.h:73
namespace f4m_1417c1b40 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpRagdollLimitsData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1b40

// @f4 0x1417c1b60
// hkpStiffSpringConstraintData::operator new   hkpstiffspringconstraintdata.h:60
namespace f4m_1417c1b70 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpStiffSpringConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1b70

// @f4 0x1417c1b90
// hkpWheelConstraintData::operator new   hkpwheelconstraintdata.h:81
namespace f4m_1417c1ba0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkpWheelConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1ba0

// @f4 0x1417c1bc0
// hkpLimitedHingeConstraintData::Atoms::operator=
namespace f4m_1417c1bd0 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    int mdc; // +0xdc
    int me0; // +0xe0
    int me4; // +0xe4
    void* me8; // +0xe8
    void* mf0; // +0xf0
    int mf8; // +0xf8
    int mfc; // +0xfc
    int m100; // +0x100
    int m104; // +0x104
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    int mdc; // +0xdc
    int me0; // +0xe0
    int me4; // +0xe4
    void* me8; // +0xe8
    void* mf0; // +0xf0
    int mf8; // +0xf8
    int mfc; // +0xfc
    int m100; // +0x100
    int m104; // +0x104
};



Object2* hkpLimitedHingeConstraintData_Atoms_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    apArg1->m80 = apArg2->m80;
    apArg1->m90 = apArg2->m90;
    apArg1->m94 = apArg2->m94;
    apArg1->m98 = apArg2->m98;
    apArg1->m9c = apArg2->m9c;
    apArg1->ma0 = apArg2->ma0;
    apArg1->ma8 = apArg2->ma8;
    apArg1->mb0 = apArg2->mb0;
    apArg1->mb8 = apArg2->mb8;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->mcc = apArg2->mcc;
    apArg1->md0 = apArg2->md0;
    apArg1->md4 = apArg2->md4;
    apArg1->md8 = apArg2->md8;
    apArg1->mdc = apArg2->mdc;
    apArg1->me0 = apArg2->me0;
    apArg1->me4 = apArg2->me4;
    apArg1->me8 = apArg2->me8;
    apArg1->mf0 = apArg2->mf0;
    apArg1->mf8 = apArg2->mf8;
    apArg1->mfc = apArg2->mfc;
    apArg1->m100 = apArg2->m100;
    apArg1->m104 = apArg2->m104;
    return apArg1;
}
}   // namespace f4m_1417c1bd0

// @f4 0x1417c1d40
// hkpPrismaticConstraintData::Atoms::operator=
namespace f4m_1417c1d50 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    int me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
    int mf4; // +0xf4
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    int me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
    int mf4; // +0xf4
};



Object2* hkpPrismaticConstraintData_Atoms_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    apArg1->m80 = apArg2->m80;
    apArg1->m90 = apArg2->m90;
    apArg1->m98 = apArg2->m98;
    apArg1->ma0 = apArg2->ma0;
    apArg1->ma8 = apArg2->ma8;
    apArg1->mac = apArg2->mac;
    apArg1->mb0 = apArg2->mb0;
    apArg1->mb4 = apArg2->mb4;
    apArg1->mb8 = apArg2->mb8;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->md0 = apArg2->md0;
    apArg1->md8 = apArg2->md8;
    apArg1->me0 = apArg2->me0;
    apArg1->me8 = apArg2->me8;
    apArg1->mec = apArg2->mec;
    apArg1->mf0 = apArg2->mf0;
    apArg1->mf4 = apArg2->mf4;
    return apArg1;
}
}   // namespace f4m_1417c1d50

// @f4 0x1417c1e70
// hkpRagdollConstraintData::Atoms::operator=
namespace f4m_1417c1e80 {
// The game's name for this row is hkpRagdollConstraintData::Atoms::operator= (src: PDB 1.10.155).
uint16_t * hkpRagdollConstraintData_Atoms_op_assign(uint16_t *argument1,uint16_t *argument2)
{
  *argument1 = *argument2;
  *(__m128 *)(argument1 + 8) = *(__m128 *)(argument2 + 8);
  *(__m128 *)(argument1 + 0x10) = *(__m128 *)(argument2 + 0x10);
  *(__m128 *)(argument1 + 0x18) = *(__m128 *)(argument2 + 0x18);
  *(__m128 *)(argument1 + 0x20) = *(__m128 *)(argument2 + 0x20);
  *(__m128 *)(argument1 + 0x28) = *(__m128 *)(argument2 + 0x28);
  *(__m128 *)(argument1 + 0x30) = *(__m128 *)(argument2 + 0x30);
  *(__m128 *)(argument1 + 0x38) = *(__m128 *)(argument2 + 0x38);
  *(__m128 *)(argument1 + 0x40) = *(__m128 *)(argument2 + 0x40);
  *(uint32_t *)(argument1 + 0x48) = *(uint32_t *)(argument2 + 0x48);
  *(uint32_t *)(argument1 + 0x4a) = *(uint32_t *)(argument2 + 0x4a);
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);
  *(uint32_t *)(argument1 + 0x4e) = *(uint32_t *)(argument2 + 0x4e);
  argument1[0x50] = argument2[0x50];
  *(uint8_t *)(argument1 + 0x51) = *(uint8_t *)(argument2 + 0x51);
  argument1[0x52] = argument2[0x52];
  argument1[0x53] = argument2[0x53];
  *(__m128 *)(argument1 + 0x58) = *(__m128 *)(argument2 + 0x58);
  *(__m128 *)(argument1 + 0x60) = *(__m128 *)(argument2 + 0x60);
  *(__m128 *)(argument1 + 0x68) = *(__m128 *)(argument2 + 0x68);
  *(uint64_t *)(argument1 + 0x70) = *(uint64_t *)(argument2 + 0x70);
  *(uint64_t *)(argument1 + 0x74) = *(uint64_t *)(argument2 + 0x74);
  *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)(argument1 + 0x82) = *(uint32_t *)(argument2 + 0x82);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(argument1 + 0x86) = *(uint32_t *)(argument2 + 0x86);
  *(uint32_t *)(argument1 + 0x88) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)(argument1 + 0x8a) = *(uint32_t *)(argument2 + 0x8a);
  *(uint32_t *)(argument1 + 0x8c) = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(argument1 + 0x8e) = *(uint32_t *)(argument2 + 0x8e);
  *(uint32_t *)(argument1 + 0x90) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)(argument1 + 0x92) = *(uint32_t *)(argument2 + 0x92);
  *(uint32_t *)(argument1 + 0x94) = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(argument1 + 0x96) = *(uint32_t *)(argument2 + 0x96);
  *(uint32_t *)(argument1 + 0x98) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)(argument1 + 0x9a) = *(uint32_t *)(argument2 + 0x9a);
  *(uint32_t *)(argument1 + 0x9c) = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(argument1 + 0x9e) = *(uint32_t *)(argument2 + 0x9e);
  *(uint32_t *)(argument1 + 0xa0) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)(argument1 + 0xa2) = *(uint32_t *)(argument2 + 0xa2);
  *(uint32_t *)(argument1 + 0xa4) = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(argument1 + 0xa6) = *(uint32_t *)(argument2 + 0xa6);
  *(uint32_t *)(argument1 + 0xa8) = *(uint32_t *)(argument2 + 0xa8);
  *(uint32_t *)(argument1 + 0xaa) = *(uint32_t *)(argument2 + 0xaa);
  *(uint32_t *)(argument1 + 0xac) = *(uint32_t *)(argument2 + 0xac);
  *(uint32_t *)(argument1 + 0xae) = *(uint32_t *)(argument2 + 0xae);
  *(uint32_t *)(argument1 + 0xb0) = *(uint32_t *)(argument2 + 0xb0);
  *(uint32_t *)(argument1 + 0xb2) = *(uint32_t *)(argument2 + 0xb2);
  *(uint32_t *)(argument1 + 0xb4) = *(uint32_t *)(argument2 + 0xb4);
  *(uint32_t *)(argument1 + 0xb6) = *(uint32_t *)(argument2 + 0xb6);
  *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument2 + 0xb8);
  *(uint32_t *)(argument1 + 0xba) = *(uint32_t *)(argument2 + 0xba);
  *(uint32_t *)(argument1 + 0xbc) = *(uint32_t *)(argument2 + 0xbc);
  *(uint32_t *)(argument1 + 0xbe) = *(uint32_t *)(argument2 + 0xbe);
  return argument1;
}
}   // namespace f4m_1417c1e80

// @f4 0x1417c2100
// hkpRagdollMotorConstraintAtom::operator=
namespace f4m_1417c2110 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintAtom
{
    uint16_t unknown000;
};

struct hkMatrix3f
{
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

struct hkpConstraintMotor;

struct hkpRagdollMotorConstraintAtom : hkpConstraintAtom
{
    uint8_t m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    uint8_t unknown008[8];
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];
};

hkpRagdollMotorConstraintAtom& hkpRagdollMotorConstraintAtom_op_assign(hkpRagdollMotorConstraintAtom* object, const hkpRagdollMotorConstraintAtom& source)
{
    object->unknown000 = source.unknown000;
    object->m_isEnabled = source.m_isEnabled;
    object->m_initializedOffset = source.m_initializedOffset;
    object->m_previousTargetAnglesOffset = source.m_previousTargetAnglesOffset;
    object->m_target_bRca = source.m_target_bRca;
    object->m_motors[0] = source.m_motors[0];
    object->m_motors[1] = source.m_motors[1];
    object->m_motors[2] = source.m_motors[2];
    return *object;
}
}   // namespace f4m_1417c2110

// @f4 0x1417c2160
// hkpSetLocalTransformsConstraintAtom::operator=
namespace f4m_1417c2170 {
class hkVector4f {
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkRotationf {
public:
    hkVector4f m_col0, m_col1, m_col2;
};
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
struct hkpConstraintAtom {
    uint16_t m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkpSetLocalTransformsConstraintAtom& operator=(const hkpSetLocalTransformsConstraintAtom& __that);
    hkTransformf m_transformA;   // 10
    hkTransformf m_transformB;   // 50
};

// src: PC_PDB_2019 0x1417c2170 (implicit copy assignment written out)
hkpSetLocalTransformsConstraintAtom& hkpSetLocalTransformsConstraintAtom::operator=(const hkpSetLocalTransformsConstraintAtom& __that) {
    hkpConstraintAtom::operator=(__that);
    m_transformA = __that.m_transformA;
    m_transformB = __that.m_transformB;
    return *this;
}
}   // namespace f4m_1417c2170

// @f4 0x1417c21b0
// hkVector4UtilImpl<float>::aCos   hkssevector4util.inl:94
#pragma push_macro("TARGET_UTIL")
#pragma push_macro("hkVector4UtilImpl")
namespace f4m_1417c21c0 {
#define hkVector4UtilImpl hkVector4UtilImpl_hdr
#undef hkVector4UtilImpl

extern const __m128 hkMath_hkSse_floatOne;  // one
extern const __m128 hkMath_hkSse_floatHalf;  // half
extern const __m128 hkMath_hkSse_signMask;  // sign mask
extern const __m128 linearLimit_f;  // linear limit
extern const __m128 coeff4_f;  // coeff4
extern const __m128 coeff3_f;  // coeff3
extern const __m128 coeff2_f;  // coeff2
extern const __m128 coeff1_f;  // coeff1
extern const __m128 coeff0_f;  // coeff0
extern const __m128 hkMath_hkSse_piOver2;  // pi over two

__forceinline static __m128 quadAsin(const __m128& xx)
{
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);
    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_f);
    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(coeff4_f, z);
    zz = _mm_add_ps(coeff3_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_xor_ps(zz, sign);
}

__forceinline static __m128 quadAcos(const __m128& x)
{
    return _mm_sub_ps(hkMath_hkSse_piOver2, quadAsin(x));
}

#define TARGET_UTIL hkVector4UtilImpl
template <typename FT> struct TARGET_UTIL
{
    static void __cdecl aCos(const hkVector4f& r, hkVector4f& sc);
};

// src: PC_PDB_2019 0x1417c21c0
template <>
void __cdecl TARGET_UTIL<hkFloat32>::aCos(const hkVector4f& r, hkVector4f& sc)
{
    sc.m_quad = quadAcos(r.m_quad);
}
}   // namespace f4m_1417c21c0
#pragma pop_macro("TARGET_UTIL")
#pragma pop_macro("hkVector4UtilImpl")
