#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x141be2490
// NiBoxBV::CreateFromStream   niboxbv.cpp:2042
namespace f4m_141be24a0 {
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const NiPoint3 NiPoint3_UNIT_ALL;

class NiStream;

static inline void CopyPoint3(NiPoint3& dst, const NiPoint3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

union NiBoxExtents {
    float data[3];
    struct {
        uint64_t low;
        uint32_t high;
    } bits;
};

class NiBox {
public:
    NiBox() {
        CopyPoint3(m_kCenter, NiPoint3_ZERO);
        memset(m_akAxis, 0, sizeof(m_akAxis));
        m_afExtent.bits.low = 0;
        m_afExtent.bits.high = 0;
    }

    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    NiBoxExtents m_afExtent;
};

class NiBoundingVolume {
public:
    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    virtual void LoadBinary(NiStream& kStream);
};

class NiBoxBV : public NiBoundingVolume {
public:
    NiBoxBV(const NiPoint3& kExtents = NiPoint3_UNIT_ALL,
            const NiPoint3& kCenter = NiPoint3_ZERO,
            const NiPoint3& kXAxis = NiPoint3_UNIT_X,
            const NiPoint3& kYAxis = NiPoint3_UNIT_Y,
            const NiPoint3& kZAxis = NiPoint3_UNIT_Z) {
        CopyPoint3(m_kBox.m_kCenter, kCenter);
        m_kBox.m_afExtent.data[0] = kExtents.x;
        m_kBox.m_afExtent.data[1] = kExtents.y;
        m_kBox.m_afExtent.data[2] = kExtents.z;
        CopyPoint3(m_kBox.m_akAxis[0], kXAxis);
        CopyPoint3(m_kBox.m_akAxis[1], kYAxis);
        CopyPoint3(m_kBox.m_akAxis[2], kZAxis);
    }

    virtual void LoadBinary(NiStream& kStream);
    static NiBoundingVolume* CreateFromStream(NiStream& kStream);

    NiBox m_kBox;
};

// src: PC_PDB_2019 0x141be24a0
NiBoundingVolume* NiBoxBV::CreateFromStream(NiStream& kStream) {
    NiBoxBV* pkBox = new NiBoxBV;
    pkBox->LoadBinary(kStream);
    return pkBox;
}
}   // namespace f4m_141be24a0

// @f4 0x141be2610
// NiBoxBV::LoadBinary   niboxbv.cpp:2050
namespace f4m_141be2620 {
extern "C" {
    void NiBoundingVolume_LoadBinary(void* param);
    void NiBox_LoadBinary(void* param1, void* param2);
}

void NiBoxBV_LoadBinary(void* param, void* param2) {
    NiBoundingVolume_LoadBinary(param);
    NiBox_LoadBinary((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141be2620

// @f4 0x141be2650
// NiBoxBV::SaveBinary   niboxbv.cpp:2056
namespace f4m_141be2660 {
extern "C" {
    void NiBoundingVolume_SaveBinary(void* param);
    void NiBox_SaveBinary(void* param1, void* param2);
}

void NiBoxBV_SaveBinary(void* param, void* param2) {
    NiBoundingVolume_SaveBinary(param);
    NiBox_SaveBinary((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141be2660

// @f4 0x141be2690
// NiBoxBV::NiBoxBV   niboxbv.cpp:31
namespace f4m_141be26a0 {
// src: PC_PDB_2019 0x141be26a0 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint8_t DAT_142e1bf78[];

uint64_t NiBoxBV_ctor(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint64_t a4, uint64_t a5)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142e1bf78;
    *(float*)(a0 + 0x8) = NiPoint3_ZERO;
    *(float*)(a0 + 0xc) = DAT_145c08da4;
    ((float*)(a0 + 0x10))[0] = DAT_145c08da8;
    *(uint64_t*)(a0 + 0x14) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x1c) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x24) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x2c) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x34) = 0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    *(uint32_t*)(a0 + 0x40) = 0;
    *(uint32_t*)(a0 + 0x8) = *(uint32_t*)(a2);
    *(uint32_t*)(a0 + 0xc) = *(uint32_t*)(a2 + 0x4);
    *(uint32_t*)(a0 + 0x10) = *(uint32_t*)(a2 + 0x8);
    *(uint32_t*)(a0 + 0x38) = *(uint32_t*)(a1);
    *(uint32_t*)(a0 + 0x3c) = *(uint32_t*)(a1 + 0x4);
    *(uint32_t*)(a0 + 0x40) = *(uint32_t*)(a1 + 0x8);
    *(uint32_t*)(a0 + 0x14) = *(uint32_t*)(a3);
    *(uint32_t*)(a0 + 0x18) = *(uint32_t*)(a3 + 0x4);
    *(uint32_t*)(a0 + 0x1c) = *(uint32_t*)(a3 + 0x8);
    *(uint32_t*)(a0 + 0x20) = *(uint32_t*)((uint8_t*)(uint8_t*)a4);
    *(uint32_t*)(a0 + 0x24) = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x4);
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x8);
    *(uint32_t*)(a0 + 0x2c) = *(uint32_t*)((uint8_t*)(uint8_t*)a5);
    *(uint32_t*)(a0 + 0x30) = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x4);
    *(uint32_t*)(a0 + 0x34) = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x8);
    return (uint64_t)a0;
}
}   // namespace f4m_141be26a0

// @f4 0x141be2760
// NiBoxBV::UpdateWorldData   niboxbv.cpp:59
namespace f4m_141be2770 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

struct __declspec(align(16)) NiMatrix3 {
    struct Row {
        float values[4];
        const float& operator[](int index) const {
            return values[index];
        }
    };
    Row entry[3];
};

inline NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& rotation) {
    return NiPoint3(
        point.x * rotation.entry[0][0] + point.y * rotation.entry[1][0] + point.z * rotation.entry[2][0],
        point.x * rotation.entry[0][1] + point.y * rotation.entry[1][1] + point.z * rotation.entry[2][1],
        point.x * rotation.entry[0][2] + point.y * rotation.entry[1][2] + point.z * rotation.entry[2][2]);
}

struct NiTransform {
    NiMatrix3 rotation;
    NiPoint3 translate;
    float scale;
};

struct NiBox {
    NiPoint3 center;
    NiPoint3 axis[3];
    float extent[3];
};

struct NiBoundingVolume {
    virtual ~NiBoundingVolume();
};

struct NiBoxBV : NiBoundingVolume {
    NiBox box;
};

void NiBoxBV_UpdateWorldData(NiBoxBV& world, const NiBoxBV& model, const NiTransform& transform) {
    NiBox& dest = world.box;
    dest.center = (model.box.center * transform.rotation) * transform.scale + transform.translate;
    dest.axis[0] = model.box.axis[0] * transform.rotation;
    dest.extent[0] = model.box.extent[0] * transform.scale;
    dest.axis[1] = model.box.axis[1] * transform.rotation;
    dest.extent[1] = model.box.extent[1] * transform.scale;
    dest.axis[2] = model.box.axis[2] * transform.rotation;
    dest.extent[2] = model.box.extent[2] * transform.scale;
}
}   // namespace f4m_141be2770

// @f4 0x141be29c0
// NiBoxBV::Copy   niboxbv.cpp:42
namespace f4m_141be29d0 {
struct NiBoundingVolume
{
    void *vtable;
};

struct NiBox
{
    NiPoint3 center;
    NiPoint3 axes[3];
    float extents[3];
};

struct __declspec(align(8)) NiBoxBV : NiBoundingVolume
{
    NiBox box;

    // src: PDB 1.10.155
    void Copy(const NiBoundingVolume *other);
};

void NiBoxBV::Copy(const NiBoundingVolume *other)
{
    box = static_cast<const NiBoxBV *>(other)->box;
}
}   // namespace f4m_141be29d0

// @f4 0x141be2a30
// NiBoxBV::Clone   niboxbv.cpp:2031
namespace f4m_141be2a40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBoxBV_ctor_2(void*, void*);

void NiBoxBV_Clone(void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 72, 0, 0);
    if (result != 0) {
        NiBoxBV_ctor_2(result, object);
    }
}
}   // namespace f4m_141be2a40

// @f4 0x141be2a90
// NiBoxBV::operator==   niboxbv.cpp:48
namespace f4m_141be2aa0 {
// Two bounding volumes are the same when the other is also a box volume and its box equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class BoxBV
{
public:
    bool NiBox_op_equals(const BoxBV& other) const;   // compares the two boxes
};

// src: RTTI (NiBoundingVolume)
class NiBoundingVolume
{
public:
    enum
    {
        kBoxBV = 1,
        kCapsuleBV = 2
    };

    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual int unknownVirtual018() const;   // the volume's type
};

// src: RTTI (NiBoxBV)
class NiBoxBV : public NiBoundingVolume
{
public:
    bool NiBoxBV_op_equals(const NiBoundingVolume& volume) const;

    BoxBV box;
};

bool NiBoxBV::NiBoxBV_op_equals(const NiBoundingVolume& volume) const
{
    return volume.unknownVirtual018() == kBoxBV && static_cast<const NiBoxBV&>(volume).box.NiBox_op_equals(box);
}
}   // namespace f4m_141be2aa0

// @f4 0x141be2ae0
// NiBoxBV::operator!=   niboxbv.cpp:53
namespace f4m_141be2af0 {
// Tells whether this box bound differs from another bound: the negation of slot 9's comparison.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiBoundingVolume); virtual slots named by their offsets.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual bool unknown048(const NiBoundingVolume& other) const;
};

// src: RTTI (NiBoxBV)
class NiBoxBV : public NiBoundingVolume
{
public:
    bool NiBoxBV_op_differs(const NiBoundingVolume& other) const;
};

bool NiBoxBV::NiBoxBV_op_differs(const NiBoundingVolume& other) const
{
    return !unknown048(other);
}
}   // namespace f4m_141be2af0

// @f4 0x141bebf80
// NiBoxBV::RefinePoint   niboxbv.cpp:1389
namespace f4m_141bebf90 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        const NiPoint3 result = {x + rhs.x, y + rhs.y, z + rhs.z};
        return result;
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        const NiPoint3 result = {x - rhs.x, y - rhs.y, z - rhs.z};
        return result;
    }

    NiPoint3 operator*(float scale) const
    {
        const NiPoint3 result = {x * scale, y * scale, z * scale};
        return result;
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

class NiBox
{
public:
    NiPoint3 center;
    NiPoint3 axes[3];
    float extents[3];
};

class NiSphere
{
public:
    NiPoint3 center;
    float radius;

    void SetCenter(const NiPoint3& point) { center = point; }
    void SetRadius(float size) { radius = size; }
};

class NiBoundingVolume
{
    const void* vtable;
};

class NiSphereBV : public NiBoundingVolume
{
public:
    NiSphereBV(float radius, const NiPoint3& center);

    NiSphere sphere;
};

class NiBoxBV : public NiBoundingVolume
{
public:
    static bool BoxSphereTestIntersect(float maxTime, const NiBoundingVolume& box,
                                       const NiPoint3& boxVelocity, const NiBoundingVolume& sphere,
                                       const NiPoint3& sphereVelocity);

protected:
    static void RefinePoint(float maxTime, const NiBoxBV* firstBox, const NiPoint3* firstVelocity,
                            const NiBoxBV* secondBox, const NiPoint3* secondVelocity,
                            float& contactTime, NiPoint3& contactPoint);

private:
    NiBox box;
};

inline float SnapToFace(float coordinate, float extent)
{
    const float threshold = 0.99f * extent;
    if (coordinate > threshold)
        coordinate = extent;
    else if (!(coordinate >= -threshold))
        coordinate = -extent;
    return coordinate;
}

// src: PC_PDB_2019 0x141bebf90
void NiBoxBV::RefinePoint(float maxTime, const NiBoxBV* firstBox, const NiPoint3* firstVelocity,
                          const NiBoxBV* secondBox, const NiPoint3* secondVelocity,
                          float& contactTime, NiPoint3& contactPoint)
{
    NiSphereBV probe(1.0f, NiPoint3_ZERO);
    probe.sphere.SetCenter(contactPoint);
    probe.sphere.SetRadius(0.01f);

    // Both tests use the initial contact point, even if the first box moves it.
    if (!BoxSphereTestIntersect(maxTime, *firstBox, *firstVelocity, probe, NiPoint3_ZERO))
    {
        const NiBox& box = firstBox->box;
        const float time = contactTime;
        const NiPoint3 point = contactPoint;
        const NiPoint3 velocity = *firstVelocity;
        const NiPoint3 center = velocity * time + box.center;
        const NiPoint3 offset = point - center;
        NiPoint3 local = {
            box.axes[0].Dot(offset), box.axes[1].Dot(offset), box.axes[2].Dot(offset)
        };

        local.x = SnapToFace(local.x, box.extents[0]);
        local.y = SnapToFace(local.y, box.extents[1]);
        local.z = SnapToFace(local.z, box.extents[2]);

        contactPoint = center;
        NiPoint3 axis = box.axes[0];
        axis *= local.x;
        contactPoint += axis;
        axis = box.axes[1];
        axis *= local.y;
        contactPoint += axis;
        axis = box.axes[2];
        axis *= local.z;
        contactPoint += axis;
    }
    if (!BoxSphereTestIntersect(maxTime, *secondBox, *secondVelocity, probe, NiPoint3_ZERO))
    {
        const NiBox& box = secondBox->box;
        const float time = contactTime;
        const NiPoint3 point = contactPoint;
        const NiPoint3 velocity = *secondVelocity;
        const NiPoint3 center = velocity * time + box.center;
        const NiPoint3 offset = point - center;
        NiPoint3 local = {
            box.axes[0].Dot(offset), box.axes[1].Dot(offset), box.axes[2].Dot(offset)
        };

        local.x = SnapToFace(local.x, box.extents[0]);
        local.y = SnapToFace(local.y, box.extents[1]);
        local.z = SnapToFace(local.z, box.extents[2]);

        contactPoint = center;
        NiPoint3 axis = box.axes[0];
        axis *= local.x;
        contactPoint += axis;
        axis = box.axes[1];
        axis *= local.y;
        contactPoint += axis;
        axis = box.axes[2];
        axis *= local.z;
        contactPoint += axis;
    }
}
}   // namespace f4m_141bebf90

// @f4 0x141bec4d0
// NiBoxBV::NiBoxBV   niboxbv.inl:23
namespace f4m_141bec4e0 {
// src: PC_PDB_2019 0x141bec4e0

extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct BoxData
{
    NiPoint3 m_kCenter;     // 0x00
    float m_afAxes[8];      // 0x0c
    unsigned int m_uiUnk2c;      // 0x2c
    unsigned char m_abUnk30[8];  // 0x30
    unsigned int m_uiUnk38;      // 0x38
};

class NiBoxBV
{
public:
    NiBoxBV(const NiBoxBV& arOther);

    virtual void Unused();

private:
    BoxData m_kData;
};

NiBoxBV::NiBoxBV(const NiBoxBV& arOther)
{
    m_kData.m_kCenter.x = NiPoint3_ZERO;
    m_kData.m_kCenter.y = DAT_145c08da4;
    m_kData.m_kCenter.z = DAT_145c08da8;
    for (int i = 0; i < 8; ++i)
        m_kData.m_afAxes[i] = 0.0f;
    m_kData.m_uiUnk2c = 0;
    *(unsigned __int64*)&m_kData.m_abUnk30[0] = 0;
    m_kData.m_uiUnk38 = 0;

    m_kData = arOther.m_kData;
}
}   // namespace f4m_141bec4e0

// @f4 0x141bec580
// NiSegment::NiSegment   nisegment.h:29
namespace f4m_141bec590 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* NiSegment_ctor(Object* apThis)
{
	apThis->f0 = NiPoint3_ZERO;
	apThis->f4 = DAT_145c08da4;
	apThis->f8 = DAT_145c08da8;
	apThis->fc = NiPoint3_ZERO;
	float v0 = DAT_145c08da4;
	apThis->f10 = v0;
	apThis->f14 = DAT_145c08da8;
	return apThis;
}
}   // namespace f4m_141bec590

// @f4 0x141bec5e0
// NiBoundingVolume::~NiBoundingVolume   niboundingvolume.h:75
namespace f4m_141bec5f0 {
// The destructor of NiBoundingVolume: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

NiBoundingVolume::~NiBoundingVolume()
{
}
}   // namespace f4m_141bec5f0

// @f4 0x141bec5f0
// NiBoxBV::~NiBoxBV
namespace f4m_141bec600 {
extern void* DAT_142e1bf18[];

void NiBoxBV_dtor(void** apObject)
{
	*apObject = DAT_142e1bf18;
}
}   // namespace f4m_141bec600

// @f4 0x141bec600
// NiBoxCapsuleIntersector::~NiBoxCapsuleIntersector
namespace f4m_141bec610 {
void NiIntersector_dtor();

void NiBoxCapsuleIntersector_dtor(void)
{
    NiIntersector_dtor();
    return;
}
}   // namespace f4m_141bec610

// @f4 0x141bec610
// NiBoxSphereIntersector::~NiBoxSphereIntersector
namespace f4m_141bec620 {
void NiIntersector_dtor();

void NiBoxSphereIntersector_dtor(void)
{
    NiIntersector_dtor();
    return;
}
}   // namespace f4m_141bec620

// @f4 0x141bec620
// NiSphereBV::~NiSphereBV
namespace f4m_141bec630 {
extern void* DAT_142e1bf18[];

void NiSphereBV_dtor(void** apObject)
{
	*apObject = DAT_142e1bf18;
}
}   // namespace f4m_141bec630

// @f4 0x141bec630
// NiBox::operator=
namespace f4m_141bec640 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};



Object* NiBox_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	return apThis;
}
}   // namespace f4m_141bec640

// @f4 0x141bec690
// NiBoundingVolume::`scalar deleting destructor'
namespace f4m_141bec6a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiBoundingVolume_scalar_deleting_destructor(unsigned int flags);
};

void* NiBoundingVolume::NiBoundingVolume_scalar_deleting_destructor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bec6a0

// @f4 0x141bec6e0
// NiBoxBV::`scalar deleting destructor'
namespace f4m_141bec6f0 {
extern const unsigned char DAT_142e1bf18[];  // NiBoundingVolume vftable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// NiBoxBV::`scalar deleting destructor'  // src: PDB 1.10.155
void *NiBoxBV_ScalarDeletingDestructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142e1bf18;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_141bec6f0

// @f4 0x141bec730
// NiBoxBV::Create   niboxbv.inl:28
namespace f4m_141bec740 {
class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const NiPoint3 NiPoint3_UNIT_ALL;

class NiBox {
public:
    NiBox() : center(NiPoint3_ZERO), axes()
    {
        const uint64_t zero = 0;
        memcpy(extents.components, &zero, sizeof(zero));
        extents.components[2] = 0.0f;
    }

    NiPoint3 center;
    struct { float vectors[3][3]; } axes;
    struct { float components[3]; } extents;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual NiBoundingVolume* Create() const = 0;
};

class NiBoxBV : public NiBoundingVolume {
public:
    __forceinline NiBoxBV() throw()
    {
        box.center = NiPoint3_ZERO;
        box.extents.components[0] = NiPoint3_UNIT_ALL.x;
        box.extents.components[1] = NiPoint3_UNIT_ALL.y;
        box.extents.components[2] = NiPoint3_UNIT_ALL.z;
        CopyAxis(box.axes.vectors[0], NiPoint3_UNIT_X);
        CopyAxis(box.axes.vectors[1], NiPoint3_UNIT_Y);
        CopyAxis(box.axes.vectors[2], NiPoint3_UNIT_Z);
    }

    virtual ~NiBoxBV();
    virtual NiBoundingVolume* Create() const;

private:
    static void CopyAxis(float (&axis)[3], const NiPoint3& source)
    {
        axis[0] = source.x;
        axis[1] = source.y;
        axis[2] = source.z;
    }

    NiBox box;
};

// src: PC_PDB_2019 0x141bec740
NiBoundingVolume* NiBoxBV::Create() const
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(NiBoxBV), 0, false);
    return storage ? new (storage) NiBoxBV : 0;
}
}   // namespace f4m_141bec740

// @f4 0x141beca00
// NiBoundingVolume::Type   niboundingvolume.inl:19
namespace f4m_141beca10 {
int NiBoundingVolume_Type()
{
    return -1;
}
}   // namespace f4m_141beca10

// @f4 0x141beca10
// NiBoxBV::Type   niboxbv.inl:17
namespace f4m_141beca20 {
class NiBoxBV;

unsigned int NiBoxBV_Type(const NiBoxBV*)
{
    return 1u;
}
}   // namespace f4m_141beca20

// @f4 0x141beca20
// NiBoundingVolume::WhichObjectIntersect   niboundingvolume.inl:24
namespace f4m_141beca30 {
class NiBoundingVolume;

int NiBoundingVolume_WhichObjectIntersect(const NiBoundingVolume*)
{
    return 0;
}
}   // namespace f4m_141beca30
