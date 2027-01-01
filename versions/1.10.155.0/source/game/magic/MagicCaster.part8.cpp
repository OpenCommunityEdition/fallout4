#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c6a010
// bhkPickData::SetStartDirectionLen   bhkworld.h:770
namespace f4m_140c6a020 {
extern float fBS2HkScaleSC_f; // fBS2HkScaleSC

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir;
		invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		int mask = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
		invDir.setInt24W(mask);
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		setDirection(direction, fraction);
		m_origin = origin;
	}
};

class hknpRayCastQuery
{
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	hkcdRay m_ray;
};

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen);
};

// src: PC_PDB_2019 0x140c6a020
void bhkPickData::SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen)
{
	hkVector4f dir;
	dir.m_quad.m128_f32[0] = arDir.x;
	dir.m_quad.m128_f32[1] = arDir.y;
	dir.m_quad.m128_f32[2] = arDir.z;
	dir.m_quad.m128_f32[3] = 0.0f;

	hkVector4f start;
	start.m_quad.m128_f32[0] = arStart.x * fBS2HkScaleSC_f;
	start.m_quad.m128_f32[1] = arStart.y * fBS2HkScaleSC_f;
	start.m_quad.m128_f32[2] = arStart.z * fBS2HkScaleSC_f;
	start.m_quad.m128_f32[3] = 0.0f;

	hkSimdFloat32 len;
	len.m_real = _mm_set1_ps(afLen * fBS2HkScaleSC_f);
	npCastQuery.m_ray.setOriginDirection(start, dir, len);
}
}   // namespace f4m_140c6a020

// @f4 0x140c6a120
// MagicItem::UsesFixedCastDuration   magicitem.h:223
namespace f4m_140c6a130 {
class MagicItem
{
public:
    // Slot 109.
    float GetFixedCastDuration() const { return (*reinterpret_cast<float (***)(const MagicItem*)>(const_cast<MagicItem*>(this)))[109](this); }
    bool UsesFixedCastDuration(float* apfCastDurationOut) const;
};

// src: PC_PDB_2019 0x140c6a130
bool MagicItem::UsesFixedCastDuration(float* apfCastDurationOut) const
{
    const float fcd = GetFixedCastDuration();
    if (apfCastDurationOut) {
        *apfCastDurationOut = fcd;
    }
    return fcd > 0.0f;
}
}   // namespace f4m_140c6a130
