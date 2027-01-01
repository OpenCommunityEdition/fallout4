#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141c39690
// NiBSplineTransformInterpolator::NiBSplineTransformInterpolator   nibsplinetransforminterpolator.cpp:30
namespace f4m_141c396a0 {
class NiPoint3
{
public:
	NiPoint3& operator=(const NiPoint3& pt)
	{
		x = pt.x;
		y = pt.y;
		z = pt.z;
		return *this;
	}

	float x, y, z;
};

class NiQuaternion
{
public:
	float m_fW, m_fX, m_fY, m_fZ;
};

extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE; // NiQuatTransform::INVALID_ROTATE
extern const float NiQuatTransform_INVALID_SCALE;        // NiQuatTransform::INVALID_SCALE

class NiQuatTransform
{
public:
	NiQuatTransform()
	{
		m_kTranslate = NiQuatTransform_INVALID_TRANSLATE;
		m_kRotate = NiQuatTransform_INVALID_ROTATE;
		m_fScale = NiQuatTransform_INVALID_SCALE;
	}

	NiPoint3 m_kTranslate;
	NiQuaternion m_kRotate;
	float m_fScale;
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator
{
public:
	virtual ~NiBSplineInterpolator();

protected:
	NiBSplineInterpolator(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData);

	char pad08[0x30 - 0x8];
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
	NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle,
		unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData);
	virtual ~NiBSplineTransformInterpolator();

protected:
	NiQuatTransform m_kTransformValue;
	unsigned int m_kTransCPHandle;
	unsigned int m_kRotCPHandle;
	unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c396a0 (Gamebryo NiBSplineTransformInterpolator.cpp)
NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle,
	unsigned int kRotCPHandle, unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData)
	: NiBSplineInterpolator(pkData, pkBasisData), m_kTransCPHandle(kTransCPHandle), m_kRotCPHandle(kRotCPHandle),
	  m_kScaleCPHandle(kScaleCPHandle)
{
}
}   // namespace f4m_141c396a0

// @f4 0x141c39a30
// NiBSplineTransformInterpolator::SetPoseRotate   nibsplinetransforminterpolator.cpp:176
namespace f4m_141c39a40 {
struct Color_141c39a40 {
    float r;
    float g;
    float b;
    float a;

    Color_141c39a40& operator=(const Color_141c39a40& other)
    {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};

struct Interpolator_141c39a40 {
    char unk00[0x20];
    void* data;              // 20
    char unk28[0x14];
    Color_141c39a40 value;   // 3c
    char unk4c[8];
    unsigned int cache;      // 54
};

// src: reasoned; stores the pose colour and invalidates the cache when there is key data. Name unknown.
void NiBSplineTransformInterpolator_SetPoseRotate(Interpolator_141c39a40* interpolator, const Color_141c39a40* value)
{
    interpolator->value = *value;
    if (interpolator->data) {
        interpolator->cache = 0xffff;
    }
}
}   // namespace f4m_141c39a40

// @f4 0x142af1730
// `dynamic initializer for 'NiBSplineTransformInterpolator::ms_RTTI''   nibsplinetransforminterpolator.cpp:20
namespace f4m_142af1740 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineTransformInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineTransformInterpolator type by name.  src: STRING "NiBSplineTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineTransformInterpolator_ms_RTTI, "NiBSplineTransformInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1740
