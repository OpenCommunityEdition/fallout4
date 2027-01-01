#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141bee4b0
// NiHalfSpaceBV::CreateFromStream   nihalfspacebv.cpp:890
namespace f4m_141bee4c0 {
class Result2;

class Result2
{

public:
	virtual void V0(unsigned __int64);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char NiPoint3_ZERO[];
extern char NiPoint3_UNIT_Y[];
void MemoryManager_UpdateInitState(void*, void*);
Result2* NiHalfSpaceBV_ctor(unsigned __int64, void*, void*);

Result2* NiHalfSpaceBV_CreateFromStream(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x28, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = NiHalfSpaceBV_ctor(r1, NiPoint3_ZERO, NiPoint3_UNIT_Y);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	v0->V0(auiArg0);
	return v0;
}
}   // namespace f4m_141bee4c0

// @f4 0x141bee650
// NiHalfSpaceBV::UpdateWorldData   nihalfspacebv.cpp:60
namespace f4m_141bee660 {
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;} float Dot(const Point& p)const{return x*p.x+y*p.y+z*p.z;}};
struct Matrix{float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23;Point operator*(const Point& p)const{return Point(p.x*m00+p.y*m10+p.z*m20,p.x*m01+p.y*m11+p.z*m21,p.x*m02+p.y*m12+p.z*m22);}};
struct Transform{Matrix rotation;Point translation;float scale;};
struct Plane{void* vtable;Point normal;float constant;void NiHalfSpaceBV_UpdateWorldData(const Plane&,const Transform&);};
void Plane::NiHalfSpaceBV_UpdateWorldData(const Plane& model,const Transform& world){Point n=world.rotation*model.normal;float c=world.translation.Dot(n)+world.scale*model.constant;normal=n;constant=c;}
}   // namespace f4m_141bee660

// @f4 0x141bee720
// NiHalfSpaceBV::Copy   nihalfspacebv.cpp:41
namespace f4m_141bee730 {
// Whether another half-space bounding volume has the same plane as this one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The plane as the NIF format names its type (src: nif.xml (NifTools), NiPlane).
struct NiPlane
{
    float normal[3];
    float constant;
};

// src: RTTI (NiHalfSpaceBV; base NiBoundingVolume); the field as the NIF format names it (src: nif.xml (NifTools),
// HalfSpaceBV: Plane).
class NiHalfSpaceBV
{
public:
    virtual ~NiHalfSpaceBV();
    bool NiHalfSpaceBV_Copy(const NiHalfSpaceBV& other) const;
    bool NiHalfSpaceBV_SetPlane(const NiPlane& plane) const;   // whether a plane is this one's

    NiPlane plane;   // 008
};

bool NiHalfSpaceBV::NiHalfSpaceBV_Copy(const NiHalfSpaceBV& other) const
{
    return NiHalfSpaceBV_SetPlane(other.plane);
}
}   // namespace f4m_141bee730

// @f4 0x141beec40
// NiHalfSpaceBV::HalfSpaceHalfSpaceTestIntersect   nihalfspacebv.cpp:205
namespace f4m_141beec50 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float operator*(const NiPoint3& kPt) const { return x * kPt.x + y * kPt.y + z * kPt.z; }
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    const NiPoint3& GetNormal() const { return m_kNormal; }
    float GetConstant() const { return m_fConstant; }
};

// Bounding volume bounded by a single plane (RTTI NiHalfSpaceBV).
struct NiHalfSpaceBV
{
    const void* const* vtable;
    NiPlane m_kPlane;

    const NiPlane& GetPlane() const { return m_kPlane; }
};

// Tests two moving half spaces for contact within the time step: they always meet unless their
// normals are opposite, and opposite half spaces meet when the gap closes in time.
bool NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect(float fTime, const NiHalfSpaceBV& kBV0, const NiPoint3& kV0, const NiHalfSpaceBV& kBV1,
    const NiPoint3& kV1)
{
    const NiPlane& kP0 = kBV0.GetPlane();
    const NiPlane& kP1 = kBV1.GetPlane();
    if (kP0.GetNormal() * kP1.GetNormal() > -0.999999f)
        return true;

    float fC1 = kP1.GetConstant();
    float fC0 = kP0.GetConstant();
    if (!(fC0 > -fC1))
        return true;

    NiPoint3 kV;
    kV.z = kV1.z - kV0.z;
    kV.y = kV1.y - kV0.y;
    kV.x = kV1.x - kV0.x;
    float fDot = kP0.GetNormal() * kV;
    if (!(fDot > 0.0f))
        return false;
    return fDot * fTime - fC1 >= fC0;
}
}   // namespace f4m_141beec50

// @f4 0x141beed50
// NiHalfSpaceBV::HalfSpaceTriTestIntersect   nihalfspacebv.cpp:244
namespace f4m_141beed60 {
struct NiPoint3 {
    float x, y, z;
    float operator*(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 operator-(const NiPoint3& p) const
    {
        NiPoint3 r = *this;
        r.x -= p.x;
        r.y -= p.y;
        r.z -= p.z;
        return r;
    }
};

struct NiPlane {
    NiPoint3 normal;
    float constant;
    float Distance(const NiPoint3& p) const { return normal * p - constant; }
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiHalfSpaceBV : public NiBoundingVolume {
public:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;

    static bool HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                          const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2,
                                          const NiPoint3& kV1);
};

// src: PC_PDB_2019 0x141beed60
bool NiHalfSpaceBV::HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiPoint3& kVert0, const NiPoint3& kVert1,
                                              const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& hs = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiPlane& pl = hs.m_kPlane;
    float d0 = pl.Distance(kVert0);
    if (d0 >= 0.0f)
        return true;
    float d1 = pl.Distance(kVert1);
    if (d1 >= 0.0f)
        return true;
    float d2 = pl.Distance(kVert2);
    if (d2 >= 0.0f)
        return true;
    float rel = pl.normal * (kV1 - kV0);
    if (!(rel > 0.0f))
        return false;
    float t = -(rel * fTime);
    return d0 >= t || d1 >= t || d2 >= t;
}
}   // namespace f4m_141beed60

// @f4 0x141beeec0
// NiHalfSpaceBV::HalfSpaceSphereFindIntersect   nihalfspacebv.cpp:291
namespace f4m_141beeed0 {
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

struct CollisionSphere : CollisionVolume
{
    CollisionVector center;
    float radius;
};

// src: reasoned from the half-space and moving sphere contact equations
bool FindHalfSpaceSphereContact(float duration, const CollisionHalfSpace& halfSpace,
                   const CollisionVector& planeVelocity, const CollisionSphere& sphere,
                   const CollisionVector& sphereVelocity, float& contactTime,
                   CollisionVector& contact, bool calcNormals,
                   CollisionVector& planeNormal, CollisionVector& sphereNormal)
{
    const CollisionPlane& plane = halfSpace.plane;
    float distance = plane.Distance(sphere.center);
    if (distance >= -sphere.radius) {
        contactTime = 0.0f;
        contact = plane.normal;
        contact *= -distance;
        contact += sphere.center;
        if (calcNormals) {
            sphereNormal = plane.normal;
            planeNormal = sphereNormal;
            planeNormal *= -1.0f;
        }
        return true;
    }

    CollisionVector relative;
    relative = sphereVelocity;
    relative -= planeVelocity;
    float speed = plane.normal.Dot(relative);
    if (!(speed > 0.0f && distance + speed * duration >= -sphere.radius))
        return false;
    contactTime = -((sphere.radius + distance) / speed);
    if (calcNormals) {
        sphereNormal = plane.normal;
        planeNormal = sphereNormal;
        planeNormal *= -1.0f;
    }
    CollisionVector offset;
    offset = sphereNormal;
    offset *= sphere.radius;
    contact = sphereVelocity;
    contact *= contactTime;
    contact += offset;
    contact += sphere.center;
    return true;
}
}   // namespace f4m_141beeed0

// @f4 0x141bf0540
// NiHalfSpaceBV::NiHalfSpaceBV   nihalfspacebv.inl:25
namespace f4m_141bf0550 {
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x141bf0550
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        z = other.z;
        x = other.x;
        y = other.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x141baac60
class NiPlane
{
public:
    NiPlane() throw();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: RTTI
class __declspec(novtable) NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

// src: PC_PDB_2019 0x141bf0550
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal);
    virtual ~NiHalfSpaceBV();

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// src: PC_PDB_2019 0x141bf0550
NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal)
    : m_kCenter(kPoint)
{
    NiPlane kPlane;
    __m128 vectorX = _mm_load_ss(&kNormal.x);
    __m128 vectorY = _mm_load_ss(&kNormal.y);
    __m128 vectorZ = _mm_load_ss(&kNormal.z);
    const float dot = _mm_cvtss_f32(vectorX) * kPoint.x + _mm_cvtss_f32(vectorY) * kPoint.y +
                      _mm_cvtss_f32(vectorZ) * kPoint.z;
    const __m128 squareXY = _mm_add_ss(_mm_mul_ss(vectorY, vectorY), _mm_mul_ss(vectorX, vectorX));
    const __m128 square = _mm_add_ss(squareXY, _mm_mul_ss(vectorZ, vectorZ));
    __m128 length = _mm_sqrt_ps(square);
    if (_mm_cvtss_f32(length) > DAT_142c4b190) {
        const __m128 inverseLength = _mm_div_ss(_mm_load_ss(&DAT_142c48d60), length);
        vectorX = _mm_mul_ss(vectorX, inverseLength);
        vectorY = _mm_mul_ss(vectorY, inverseLength);
        vectorZ = _mm_mul_ss(vectorZ, inverseLength);
    } else {
        length = _mm_setzero_ps();
        vectorX = length;
        vectorY = length;
        vectorZ = length;
    }
    kPlane.m_kNormal.x = _mm_cvtss_f32(vectorX);
    kPlane.m_kNormal.y = _mm_cvtss_f32(vectorY);
    kPlane.m_kNormal.z = _mm_cvtss_f32(vectorZ);
    kPlane.m_fConstant = dot / _mm_cvtss_f32(length);
    m_kPlane = kPlane;
}
}   // namespace f4m_141bf0550
