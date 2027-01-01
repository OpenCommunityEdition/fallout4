#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141beca30
// NiCapsuleBV::CreateFromStream   nicapsulebv.cpp:549
namespace f4m_141beca40 {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// A heap-allocated 64-byte object built from two scalars and two points, then initialised with its owner.
class PointPairObject
{
public:
    virtual void Init(void* owner);
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
PointPairObject* NiCapsuleBV_ctor(void* memory, float scaleA, float scaleB, const NiPoint3& offset, const NiPoint3& direction);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern NiPoint3 NiPoint3_UNIT_X;
extern NiPoint3 NiPoint3_ZERO;

// src: reasoned name (allocates and constructs the object with unit scales, then initialises it with the owner)
PointPairObject* NiCapsuleBV_CreateFromStream(void* owner)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false);
    PointPairObject* object;
    if (memory) {
        NiPoint3 direction = NiPoint3_UNIT_X;
        NiPoint3 offset = NiPoint3_ZERO;
        object = NiCapsuleBV_ctor(memory, 1.0f, 1.0f, offset, direction);
    } else {
        object = nullptr;
    }
    object->Init(owner);
    return object;
}
}   // namespace f4m_141beca40

// @f4 0x141bece70
// NiCapsuleBV::Copy   nicapsulebv.cpp:55
namespace f4m_141bece80 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

void NiCapsuleBV_CalculateCapsule();

void NiCapsuleBV_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u3c = apArg1->u3c;
	NiCapsuleBV_CalculateCapsule();
}
}   // namespace f4m_141bece80

// @f4 0x141becf10
// NiCapsuleBV::operator==   nicapsulebv.cpp:67
namespace f4m_141becf20 {
// Two bounding volumes are the same when the other is also a capsule volume and its capsule equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class CapsuleBV
{
public:
    bool NiCapsule_op_equals(const CapsuleBV& other) const;   // compares the two capsulees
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

// src: RTTI (NiCapsuleBV)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    bool NiCapsuleBV_op_equals(const NiBoundingVolume& volume) const;

    unsigned char unknown008[0x1C];
    CapsuleBV capsule;
};

bool NiCapsuleBV::NiCapsuleBV_op_equals(const NiBoundingVolume& volume) const
{
    return volume.unknownVirtual018() == kCapsuleBV && static_cast<const NiCapsuleBV&>(volume).capsule.NiCapsule_op_equals(capsule);
}
}   // namespace f4m_141becf20

// @f4 0x141bed710
// NiCapsuleBV::CapsuleCapsuleFindIntersect   nicapsulebv.cpp:352
namespace f4m_141bed720 {
class NiBoundingVolume
{
public:
    char pad[8];
};

class NiCapsuleBV
{
public:
    // src: PC_PDB_2019 0x141bed720
    static bool CapsuleCapsuleFindIntersect(float fTime,
                                           const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                           const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                           float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                           NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiIntersectorStorage
{
public:
    char data[0x60];
};

extern "C" {
void NiCapsuleCapsuleIntersector_ctor(void* pThis, const NiBoundingVolume& cap0, const NiBoundingVolume& cap1,
                   float fTime, float tolerance0, float tolerance1, int maxIterations);
void NiIntersector_Find(void* pThis, const NiPoint3& v0, const NiPoint3& v1);
float NiIntersector_GetContactTime(void* pThis);
int NiIntersector_GetIntersectionType(void* pThis);
const NiPoint3* NiIntersector_GetContactPoint(void* pThis);
const NiPoint3* NiIntersector_GetContactNormal(void* pThis);
void NiIntersector_dtor(void* pThis);
}

// src: PC_PDB_2019 0x141bed720
bool NiCapsuleBV::CapsuleCapsuleFindIntersect(float fTime,
                                             const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                             const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                             float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                             NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiIntersectorStorage intersector;
    NiCapsuleCapsuleIntersector_ctor(&intersector, kABV0, kABV1, fTime, 0.001f, 0.0001f, 32);
    NiIntersector_Find(&intersector, kV0, kV1);
    fIntrTime = NiIntersector_GetContactTime(&intersector);
    bool found;
    if (NiIntersector_GetIntersectionType(&intersector) == 3 || NiIntersector_GetIntersectionType(&intersector) == 2)
    {
        const NiPoint3* contactPoint = NiIntersector_GetContactPoint(&intersector);
        kIntrPt = *contactPoint;
        if (bCalcNormals)
        {
            const NiPoint3& normal = *NiIntersector_GetContactNormal(&intersector);
            kNormal0.x = normal.x;
            const float x = kNormal0.x;
            kNormal0.y = normal.y;
            const float z = normal.z;
            const float y = kNormal0.y;
            kNormal0.z = z;
            NiPoint3 negated = { -x, -y, -z };
            kNormal1 = negated;
        }
        found = true;
    }
    else
        found = false;
    NiIntersector_dtor(&intersector);
    return found;
}
}   // namespace f4m_141bed720
