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

// @f4 0x141becb10
// NiCapsuleBV::LoadBinary   nicapsulebv.cpp:557
namespace f4m_141becb20 {
uint64_t NiBoundingVolume_LoadBinary();
uint64_t NiPoint3_LoadBinary(uint64_t, uint64_t);
class DispatchInterface141becb20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141becb20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiCapsuleBV_CalculateCapsule(uint64_t);

uint64_t NiCapsuleBV_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiBoundingVolume_LoadBinary();
    NiPoint3_LoadBinary(arg1 + 0x8, arg2);
    NiPoint3_LoadBinary(arg1 + 0x14, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141becb20_49*>(value4)->Invoke(arg1 + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141becb20_67*>(value8)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult5);
    return NiCapsuleBV_CalculateCapsule(arg1);
}
}   // namespace f4m_141becb20

// @f4 0x141becba0
// NiCapsuleBV::SaveBinary   nicapsulebv.cpp:568
namespace f4m_141becbb0 {
// The binary stream a save writes through.  src: reasoned name
struct SaveStream;

struct SaveStreamVtbl {
    void* pUnk00[6];  // 0x00
    size_t (*Write)(SaveStream* apStream, const void* apData, uint32_t aSize);  // 0x30
};

struct SaveStream {
    SaveStreamVtbl* vtbl;  // 0x00
    size_t position;       // 0x08
};

// The writer handed to a save.  src: reasoned name
struct SaveWriter {
    unsigned char unknown00[0x3a0];
    SaveStream* stream;  // +0x3a0
};

// A capsule bounding volume and its base class.  src: RTTI (NiCapsuleBV)
struct NiCapsuleBV {
    unsigned char unknown00[0x08];
    float vector1[3];    // +0x08
    float vector2[3];    // +0x14
    uint32_t value20;    // +0x20
    unsigned char pad24[0x18];
    uint32_t value3c;    // +0x3c
};

extern "C" void NiBoundingVolume_SaveBinary(NiCapsuleBV* apSelf, SaveWriter* apWriter);
extern "C" void NiPoint3_SaveBinary(float* apVector, SaveWriter* apWriter);

inline void SaveWriter_Write(SaveWriter* apWriter, const void* apData, uint32_t aSize)
{
    SaveStream* stream = apWriter->stream;
    stream->position += stream->vtbl->Write(stream, apData, aSize);
}

// Saves the capsule: the base record, the two capsule vectors and two scalars.
// src: reasoned name
void NiCapsuleBV_Save(NiCapsuleBV* self, SaveWriter* apWriter)
{
    NiBoundingVolume_SaveBinary(self, apWriter);
    NiPoint3_SaveBinary(self->vector1, apWriter);
    NiPoint3_SaveBinary(self->vector2, apWriter);
    SaveWriter_Write(apWriter, &self->value20, 4);
    SaveWriter_Write(apWriter, &self->value3c, 4);
}
}   // namespace f4m_141becbb0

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

// @f4 0x141beceb0
// NiCapsuleBV::Clone   nicapsulebv.cpp:538
namespace f4m_141becec0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCapsuleBV_ctor_2(void*, void*);

void NiCapsuleBV_Clone(void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 64, 0, 0);
    if (result != 0) {
        NiCapsuleBV_ctor_2(result, object);
    }
}
}   // namespace f4m_141becec0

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

// @f4 0x141becf60
// NiCapsuleBV::operator!=   nicapsulebv.cpp:73
namespace f4m_141becf70 {
class Object_141becf70 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9. Name unknown.
bool NiCapsuleBV_op_differs(Object_141becf70* object)
{
    return !object->Slot09();
}
}   // namespace f4m_141becf70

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

// @f4 0x141bedf90
// NiCapsuleBV::NiCapsuleBV   nicapsulebv.inl:23
namespace f4m_141bedfa0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Pt_141bedfa0
{
    Pt_141bedfa0() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class NiCapsuleBV
{
public:
    NiCapsuleBV(const NiCapsuleBV& other);
    virtual ~NiCapsuleBV();
    void NiCapsuleBV_CalculateCapsule();

    uint32_t f08, f0c, f10, f14, f18, f1c, f20;
    Pt_141bedfa0 a;
    Pt_141bedfa0 b;
    uint32_t f3c;
};


NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV& other)
{
    f3c = 0;
    f08 = other.f08;
    f0c = other.f0c;
    f10 = other.f10;
    f14 = other.f14;
    f18 = other.f18;
    f1c = other.f1c;
    f20 = other.f20;
    f3c = other.f3c;
    this->NiCapsuleBV_CalculateCapsule();
}
}   // namespace f4m_141bedfa0

// @f4 0x141bee280
// NiCapsuleBV::`scalar deleting destructor'
namespace f4m_141bee290 {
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

	void* NiCapsuleBV_scalar_deleting_destructor(unsigned int flags);
};

void* NiBoundingVolume::NiCapsuleBV_scalar_deleting_destructor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bee290

// @f4 0x141bee2d0
// NiCapsuleBV::CalculateCapsule   nicapsulebv.inl:97
namespace f4m_141bee2e0 {
struct NiPoint3_141bee2e0 {
    float x;
    float y;
    float z;

    NiPoint3_141bee2e0& operator+=(const NiPoint3_141bee2e0& arPt)
    {
        x += arPt.x;
        y += arPt.y;
        z += arPt.z;
        return *this;
    }

    NiPoint3_141bee2e0& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        z *= afScalar;
        return *this;
    }
};

struct NiSegment {
    NiPoint3_141bee2e0 m_kOrigin;
    NiPoint3_141bee2e0 m_kDirection;
};

struct NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    NiPoint3_141bee2e0 m_kCenter;
    NiPoint3_141bee2e0 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;

protected:
    void CalculateCapsule();
};

// src: PC_PDB_2019 0x141bee2e0
void NiCapsuleBV::CalculateCapsule()
{
    NiPoint3_141bee2e0* pOrigin = &m_kCapsule.m_kSegment.m_kOrigin;
    *pOrigin = m_kAxis;
    *pOrigin *= (m_kCapsule.m_fRadius - m_fExtent);
    *pOrigin += m_kCenter;

    NiPoint3_141bee2e0* pDir = &m_kCapsule.m_kSegment.m_kDirection;
    *pDir = m_kAxis;
    *pDir *= (m_fExtent - m_kCapsule.m_fRadius) * 2.0f;
}
}   // namespace f4m_141bee2e0

// @f4 0x141bee380
// NiCapsuleBV::Create   nicapsulebv.inl:28
namespace f4m_141bee390 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: Gamebryo (NiPoint3, copied float by float)
struct CapsulePoint3 {
    float x;
    float y;
    float z;

    CapsulePoint3(const CapsulePoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}
};

class NiCapsuleBV;
class NiCapsuleBVView;
extern CapsulePoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern CapsulePoint3 NiPoint3_UNIT_X;   // the default axis
extern float DAT_142c48d60;           // 1.0
NiCapsuleBV* NiCapsuleBV_ctor(void* memory, float radius, float extent, CapsulePoint3 center, CapsulePoint3 axis);  // the constructor; returns it

// src: RTTI (slot 6 of NiCapsuleBV's vtable) and Gamebryo (Create): a new unit capsule on the engine heap (radius
// and extent 1, centered at the origin on the default axis).
NiCapsuleBV* Create(NiCapsuleBVView* volume)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return NiCapsuleBV_ctor(memory, DAT_142c48d60, DAT_142c48d60, NiPoint3_ZERO, NiPoint3_UNIT_X);
    }
    return 0;
}
}   // namespace f4m_141bee390

// @f4 0x141bee4a0
// NiCapsuleBV::Type   nicapsulebv.inl:17
namespace f4m_141bee4b0 {
class NiCapsuleBV;

unsigned int NiCapsuleBV_Type(const NiCapsuleBV*)
{
    return 2u;
}
}   // namespace f4m_141bee4b0
