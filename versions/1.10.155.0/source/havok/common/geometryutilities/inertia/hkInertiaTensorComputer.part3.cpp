#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141765480
// hkInertiaTensorComputer::computeCapsuleVolumeMassProperties   hkinertiatensorcomputer.cpp:528
namespace f4m_141765490 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif

class hkInertiaTensorComputer;
struct hkMassElement;
struct hkMassProperties;
// Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80  (size 0x1)
class hkInertiaTensorComputer
{
public:
    static hkResult computeCapsuleVolumeMassProperties(hkVector4f const & startAxis, hkVector4f const & endAxis, float radius, float mass, hkMassProperties & result);   // the target
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties & result);   // callee 0x1417652b0
    static void shiftInertiaToCom(hkVector4f const & shift, hkSimdFloat32 const & mass, hkMatrix3f & inertia);   // callee 0x141768030
    static hkResult combineMassProperties(hkArray<hkMassElement,hkContainerHeapAllocator> const & elements, hkMassProperties & result);   // callee 0x141767bd0
};
// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h:26-54 (size 0x50)
struct hkMassProperties
{
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
    hkMassProperties() : m_volume(0), m_mass(0) { m_centerOfMass.setZero(); m_inertiaTensor.setZero(); }
};

// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h:58-75 (implicit copy constructor)
struct hkMassElement
{
    hkMassElement() { m_transform.setIdentity(); }
    hkMassProperties m_properties;
    hkTransform m_transform;
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkMassProperties hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 80 ? 1 : -1];
typedef char hkl_off1_m_volume[offsetof(hkl_t1, m_volume) == 0 ? 1 : -1];
typedef char hkl_off1_m_mass[offsetof(hkl_t1, m_mass) == 4 ? 1 : -1];
typedef char hkl_off1_m_centerOfMass[offsetof(hkl_t1, m_centerOfMass) == 16 ? 1 : -1];
typedef char hkl_off1_m_inertiaTensor[offsetof(hkl_t1, m_inertiaTensor) == 32 ? 1 : -1];
// src: PC_PDB_2019 0x141765490
// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp:527-718
hkResult hkInertiaTensorComputer::computeCapsuleVolumeMassProperties(const hkVector4& startAxis, const hkVector4& endAxis, hkReal radius, hkReal mass, hkMassProperties& result)
{
	hkSimdReal m; m.load<1>(&mass);
	if (m.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkSimdReal r; r.load<1>(&radius);
	if (r.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkVector4 axis;
	axis.setSub(endAxis, startAxis);
	const hkSimdReal height = axis.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
	hkTransform capsuleToLocal;
	if (height.isGreaterZero())
	{
		axis.normalize<3>();

		const hkSimdReal axisZExtent = axis.getComponent<2>();
		hkSimdReal absAxisExtent; absAxisExtent.setAbs(axisZExtent);
		if (absAxisExtent < hkSimdReal::fromFloat(1.0f - 1e-5f))
		{
			hkVector4 rotAxis;
			const hkVector4 canonicalZ = hkVector4::getConstant<HK_QUADREAL_0010>();
			rotAxis.setCross(canonicalZ, axis);
			rotAxis.normalize<3>();

			hkSimdReal rotAngle;
			rotAngle.m_real = hkMath::quadAcos(axisZExtent.m_real);
			hkQuaternion q; q.setAxisAngle(rotAxis, rotAngle);
			capsuleToLocal.setRotation(q);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		capsuleToLocal.setIdentity();
	}

	// hkSimdReal_Inv2, _4PiOver3, _Pi, _Inv4, _Inv3 in the SDK text: the kit has no such macros, so their expansions are written out
	const hkSimdReal half = hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
	hkSimdReal zero; zero.setZero();

	{
		hkVector4 toCentre;
		toCentre.setAdd(startAxis, endAxis);
		toCentre.mul(half);
		capsuleToLocal.setTranslation(toCentre);
	}

	const hkSimdReal volumeOfCaps = hkSimdReal::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * r * r * r;
	const hkSimdReal volumeOfCylinder = hkSimdReal::getConstant<HK_QUADREAL_PI>() * r * r * height;
	const hkSimdReal totalVolume = volumeOfCaps + volumeOfCylinder;

	hkSimdReal massOfCapsules = m * volumeOfCaps; massOfCapsules.div<HK_ACC_FULL, HK_DIV_IGNORE>(totalVolume);
	hkSimdReal massOfCylinder = m * volumeOfCylinder; massOfCylinder.div<HK_ACC_FULL, HK_DIV_IGNORE>(totalVolume);

	hkInplaceArray<hkMassElement, 3> elements;

	{
		hkMassElement cylinderElement;
		cylinderElement.m_transform = capsuleToLocal;

		const hkSimdReal quarter = hkSimdReal::getConstant<HK_QUADREAL_INV_4>();
		const hkSimdReal third = hkSimdReal::getConstant<HK_QUADREAL_INV_3>();

		const hkSimdReal f = ((r * r) + (height * height * third)) * quarter;
		hkVector4 diag; diag.set(f, f, r * r * half, quarter);
		// hkMatrix3Util::_setDiagonal(diag, m_inertiaTensor), inline body: src: Havok 2013.2 Source/Common/Base/Math/Matrix/hkMatrix3Util.inl:347-353
		{
			hkVector4 c0; c0.setMul(hkVector4::getConstant<HK_QUADREAL_1000>(), diag);
			hkVector4 c1; c1.setMul(hkVector4::getConstant<HK_QUADREAL_0100>(), diag);
			hkVector4 c2; c2.setMul(hkVector4::getConstant<HK_QUADREAL_0010>(), diag);
			cylinderElement.m_properties.m_inertiaTensor.setCols(c0, c1, c2);
		}

		cylinderElement.m_properties.m_inertiaTensor.mul(massOfCylinder);

		cylinderElement.m_properties.m_centerOfMass.setZero();

		volumeOfCylinder.store<1>(&cylinderElement.m_properties.m_volume);
		massOfCylinder.store<1>(&cylinderElement.m_properties.m_mass);

		elements.pushBack(cylinderElement);
	}

	{
		hkMassElement capElement;
		capElement.m_transform = capsuleToLocal;
		hkVector4 pos; pos.set(zero, zero, (height * half), zero);
		pos._setRotatedDir(capsuleToLocal.getRotation(), pos);
		pos.add(capElement.m_transform.getTranslation());
		capElement.m_transform.setTranslation(pos);

		capElement.m_properties.m_centerOfMass.set(zero, zero, hkSimdReal::fromFloat(3.0f / 8.0f) * r, zero);
		{
			hkMassProperties sphereResult;
			if (HK_FAILURE == computeSphereVolumeMassProperties(radius, massOfCapsules.getReal(), sphereResult))
			{
				return HK_FAILURE;
			}

			capElement.m_properties.m_inertiaTensor = sphereResult.m_inertiaTensor;
			capElement.m_properties.m_inertiaTensor.mul(half);

			shiftInertiaToCom(capElement.m_properties.m_centerOfMass, massOfCapsules * half, capElement.m_properties.m_inertiaTensor);
		}

		(volumeOfCaps * half).store<1>(&capElement.m_properties.m_volume);
		(massOfCapsules * half).store<1>(&capElement.m_properties.m_mass);

		elements.pushBack(capElement);
	}

	{
		hkMassElement capElement;
		capElement.m_transform = capsuleToLocal;
		hkVector4 pos; pos.set(zero, zero, -(height * half), zero);
		pos._setRotatedDir(capsuleToLocal.getRotation(), pos);
		pos.add(capElement.m_transform.getTranslation());
		capElement.m_transform.setTranslation(pos);

		capElement.m_properties.m_centerOfMass.set(zero, zero, hkSimdReal::fromFloat(-3.0f / 8.0f) * r, zero);
		{
			hkMassProperties sphereResult;
			if (HK_FAILURE == computeSphereVolumeMassProperties(radius, massOfCapsules.getReal(), sphereResult))
			{
				return HK_FAILURE;
			}

			capElement.m_properties.m_inertiaTensor = sphereResult.m_inertiaTensor;
			capElement.m_properties.m_inertiaTensor.mul(half);

			shiftInertiaToCom(capElement.m_properties.m_centerOfMass, massOfCapsules * half, capElement.m_properties.m_inertiaTensor);
		}

		(volumeOfCaps * half).store<1>(&capElement.m_properties.m_volume);
		(massOfCapsules * half).store<1>(&capElement.m_properties.m_mass);

		elements.pushBack(capElement);
	}

	return combineMassProperties(elements, result);
}
}   // namespace f4m_141765490

// @f4 0x1417668d0
// hkInertiaTensorComputer::computeCylinderVolumeMassProperties   hkinertiatensorcomputer.cpp:712
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("s_alloc")
namespace f4m_1417668e0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define s_alloc hkContainerHeapAllocator_s_alloc

#undef s_alloc
#undef hkSse_piOver2
#undef hkSse_signMask
#undef hkSse_floatOne
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

// src: PC_PDB_2019 hkMassProperties
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() : m_volume(0), m_mass(0)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};
// src: PC_PDB_2019 hkMassElement
struct hkMassElement
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement()
    {
        m_transform.setIdentity();
    }
};
// src: PC_PDB_2019 hkInertiaTensorComputer
class hkInertiaTensorComputer
{
  public:
    static hkResult combineMassProperties(const hkArray<hkMassElement> &, hkMassProperties &);
    static hkResult computeCylinderVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float,
                                                        hkMassProperties &);
};
static_assert(sizeof(hkMassProperties) == 80, "mass properties size");
static_assert(sizeof(hkMassElement) == 144, "mass element size");
static_assert(offsetof(hkMassElement, m_transform) == 80, "mass element transform");

// src: PC_PDB_2019 0x1417668e0
hkResult hkInertiaTensorComputer::computeCylinderVolumeMassProperties(const hkVector4f &startAxis,
                                                                      const hkVector4f &endAxis, float radius,
                                                                      float mass, hkMassProperties &result)
{
    const hkSimdFloat32 totalMass(mass);
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 cylinderRadius(radius);
    if (!cylinderRadius.isGreaterZero())
        return HK_FAILURE;
    hkVector4f axis;
    axis.setSub(endAxis, startAxis);
    hkSimdFloat32 height = axis.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    if (!height.isGreaterZero())
        return HK_FAILURE;
    axis.normalize<3>();
    hkTransformf capsuleToLocal;
    hkSimdFloat32 z = axis.getComponent<2>();
    hkSimdFloat32 absZ;
    absZ.setAbs(z);
    if (absZ.isLess(hkSimdFloat32::fromFloat(0.99999f)))
    {
        hkVector4f rotAxis;
        rotAxis.setCross(hkVector4f::getConstant<HK_QUADREAL_0010>(), axis);
        rotAxis.normalize<3>();
        hkSimdFloat32 rotAngle = hkVector4Util::aCos(z);
        hkQuaternionf q;
        q.setAxisAngle(rotAxis, rotAngle);
        capsuleToLocal.getRotation().set(q);
    }
    else
    {
        capsuleToLocal.getRotation().setIdentity();
    }
    capsuleToLocal.getTranslation().setAdd(startAxis, endAxis);
    capsuleToLocal.getTranslation().mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    const hkSimdFloat32 volume =
        cylinderRadius * hkSimdFloat32::getConstant<HK_QUADREAL_PI>() * cylinderRadius * height;
    hkSimdFloat32 massOfCylinder = totalMass;
    hkInplaceArray<hkMassElement, 1> elements;
    elements.setSize(1);
    hkMassElement &element = elements[0];
    hkMassProperties &cylinder = element.m_properties;
    element.m_transform = capsuleToLocal;
    const hkSimdFloat32 quarter = hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
    cylinderRadius.mul(cylinderRadius);
    height.mul(height);
    height.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
    height.add(cylinderRadius);
    height.mul(quarter);
    cylinderRadius.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f moments;
    moments.set(height, height, cylinderRadius, quarter);
    cylinder.m_inertiaTensor.setIdentity();
    cylinder.m_inertiaTensor.getColumn<1>().mul(moments);
    cylinder.m_inertiaTensor.getColumn<2>().mul(moments);
    cylinder.m_inertiaTensor.getColumn<0>().mul(moments);
    cylinder.m_inertiaTensor.mul(massOfCylinder);
    cylinder.m_volume = volume.getReal();
    cylinder.m_mass = massOfCylinder.getReal();
    cylinder.m_centerOfMass.setZero();
    return combineMassProperties(elements, result);
}
}   // namespace f4m_1417668e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("s_alloc")
