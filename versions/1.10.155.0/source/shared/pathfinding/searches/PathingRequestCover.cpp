#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <atomic>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x140790d50
// PathingRequestCover::PathingRequestCover   pathingrequestcover.cpp:75
namespace f4m_140790d60 {
struct Point3_140790d60
{
    float x;
    float y;
    float z;
};

extern Point3_140790d60 NiPoint3_ZERO;

struct RequestFlags_140790d60
{
    void Set(uint32_t mask) { bits |= mask; }
    void Reset(uint32_t mask) { bits &= ~mask; }

    uint32_t bits;
};

class PathingRequest_FUN_14077b570
{
public:
    PathingRequest_FUN_14077b570();
    virtual ~PathingRequest_FUN_14077b570();

    uint64_t unk08;     // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    float goalRadius;   // C0
    float searchRadius; // C4
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    RequestFlags_140790d60 flags; // D8
};

// src: RTTI (PathingRequestCover)
class PathingRequestCover : public PathingRequest_FUN_14077b570
{
public:
    PathingRequestCover();
    virtual ~PathingRequestCover();

    uint64_t unkE0;         // E0
    uint64_t unkE8;         // E8
    uint64_t unkF0;         // F0
    uint64_t unkF8;         // F8
    uint64_t unk100;        // 100
    uint64_t unk108;        // 108
    uint64_t unk110;        // 110
    uint64_t unk118;        // 118
    uint64_t unk120;        // 120
    uint64_t unk128;        // 128
    uint64_t unk130;        // 130
    uint64_t unk138;        // 138
    uint64_t unk140;        // 140
    uint32_t unk148;        // 148
    float maxDistance;      // 14C
    float minDistance;      // 150
    float maxAngle;         // 154
    uint32_t maxCandidates; // 158
    uint32_t unk15C;        // 15C
    bool unk160;            // 160
    bool unk161;            // 161
    Point3_140790d60 point164; // 164
    Point3_140790d60 point170; // 170
};

PathingRequestCover::PathingRequestCover()
{
    flags.Reset(2);
    flags.Set(1);
    goalRadius = 24.0f;
    searchRadius = 128.0f;
    minDistance = 64.0f;
    maxDistance = 1024.0f;
    maxAngle = 180.0f;
    maxCandidates = 50;
    unk15C = 1;
    unk160 = false;
    unk161 = false;
    point164.x = NiPoint3_ZERO.x;
    point164.y = NiPoint3_ZERO.y;
    point164.z = NiPoint3_ZERO.z;
    point170.x = NiPoint3_ZERO.x;
    point170.y = NiPoint3_ZERO.y;
    point170.z = NiPoint3_ZERO.z;
}
}   // namespace f4m_140790d60

// @f4 0x140790e70
// PathingRequestCover::GetType   pathingrequestcover.cpp:111
namespace f4m_140790e80 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestCover_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestCover", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140790e80

// @f4 0x140790eb0
// PathingRequestCover::GetClassType   pathingrequestcover.cpp:118
namespace f4m_140790ec0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestCover_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestCover", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140790ec0

// @f4 0x140790ef0
// PathingRequestCover::CopyTo   pathingrequestcover.cpp:134
namespace f4m_140790f00 {
// PathingRequestCover_CopyTo: PathingRequestCover, virtual function slot 2. Copies the base pathing request
// into a_other, then the cover-specific settings.

class PathingRequest
{
public:
    virtual void Unk_00();

    void BSPathingRequest_CopyTo(PathingRequest* a_other);

    unsigned char pad008[0x138];
};

class PathingRequestCover : public PathingRequest
{
public:
    void PathingRequestCover_CopyTo(PathingRequestCover* a_other);

    uint32_t value140;
    uint32_t value144;
    uint32_t value148;
    uint32_t value14C;
    uint32_t value150;
    uint32_t value154;
    uint32_t value158;
    uint8_t pad15C;
    uint8_t flag15D;
    uint8_t flag15E;
    uint8_t flag15F;
    uint8_t flag160;
    uint8_t flag161;
    uint8_t pad162[2];
    uint32_t value164;
    uint32_t value168;
    uint32_t value16C;
};

void PathingRequestCover::PathingRequestCover_CopyTo(PathingRequestCover* a_other)
{
    PathingRequest::BSPathingRequest_CopyTo(a_other);
    a_other->value140 = value140;
    a_other->value144 = value144;
    a_other->value148 = value148;
    a_other->value150 = value150;
    a_other->value14C = value14C;
    a_other->value154 = value154;
    a_other->value158 = value158;
    a_other->flag15D = flag15D;
    a_other->flag15E = flag15E;
    a_other->flag15F = flag15F;
    a_other->flag160 = flag160;
    a_other->flag161 = flag161;
    a_other->value164 = value164;
    a_other->value168 = value168;
    a_other->value16C = value16C;
}
}   // namespace f4m_140790f00

// @f4 0x140790fd0
// PathingCoverLocation::PathingCoverLocation   pathingrequestcover.cpp:37
namespace f4m_140790fe0 {
uint64_t BSPathingLocation_ctor(uint64_t);
uint64_t Pathing_GetPathingCell(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_SetLocationAndCell(uint64_t, uint64_t, uint64_t);
class DispatchInterface140790fe0_72 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cff6b0[];
extern uint64_t DAT_1458cd038;

uint64_t PathingCoverLocation_ctor(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    BSPathingLocation_ctor((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff6b0);
    const uint64_t value3 = DAT_1458cd038;
    outputValue1 = 0;
    Pathing_GetPathingCell(value3, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_SetLocationAndCell(arg1 + 0x8, arg2 + 0xd0, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140790fe0_72*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace f4m_140790fe0

// @f4 0x140791060
// PathingCoverLocation::PathingCoverLocation   pathingrequestcover.cpp:47
namespace f4m_140791070 {
uint64_t BSPathingLocation_ctor(uint64_t);
uint64_t Pathing_GetPathingCell_2(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_SetLocationAndCell(uint64_t, uint64_t, uint64_t);
class DispatchInterface140791070_77 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cff6b0[];
extern uint64_t DAT_1458cd038;

uint64_t PathingCoverLocation_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    BSPathingLocation_ctor((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff6b0);
    const uint64_t value3 = DAT_1458cd038;
    outputValue1 = 0;
    Pathing_GetPathingCell_2(value3, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_SetLocationAndCell(arg1 + 0x8, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140791070_77*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace f4m_140791070

// @f4 0x140791100
// PathingCoverLocation::PathingCoverLocation   pathingrequestcover.cpp:57
namespace f4m_140791110 {
uint64_t BSPathingLocation_ctor(uint64_t);
uint64_t Pathing_GetPathingCell_3(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_SetLocationAndCell(uint64_t, uint64_t, uint64_t);
class DispatchInterface140791110_7a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cff6b0[];
extern uint64_t DAT_1458cd038;

uint64_t PathingCoverLocation_ctor_3(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    BSPathingLocation_ctor((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff6b0);
    const uint64_t value3 = DAT_1458cd038;
    outputValue1 = 0;
    Pathing_GetPathingCell_3(value3, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_SetLocationAndCell(arg1 + 0x8, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140791110_7a*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace f4m_140791110

// @f4 0x1407911a0
// PathingCoverLocation::PathingCoverLocation   pathingrequestcover.cpp:69
namespace f4m_1407911b0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void BSPathingLocation_ctor_2(void* apThis);
extern void* DAT_142cff6b0[];

Object* PathingCoverLocation_ctor_4(Object* apThis)
{
	BSPathingLocation_ctor_2(&apThis->k8);
	apThis->pVtable = DAT_142cff6b0;
	return apThis;
}
}   // namespace f4m_1407911b0

// @f4 0x1407911d0
// PathingCoverLocation::Read   pathingrequestcover.cpp:272
namespace f4m_1407911e0 {
// Slot names reasoned from the game copies of Trait<float>, Trait<unsigned char> and Trait<bool>::Read (0x140024da0, 0x140791dd0, 0x140285a80).
class BSPathingStreamRead {
public:
	virtual bool UnknownVirtual00(); // UnknownVirtualXX: slots this function does not use
	virtual bool ReadFloat(float& aValue);
	virtual bool UnknownVirtual10();
	virtual bool UnknownVirtual18();
	virtual bool UnknownVirtual20();
	virtual bool UnknownVirtual28();
	virtual bool UnknownVirtual30();
	virtual bool UnknownVirtual38();
	virtual bool ReadUChar(unsigned char& aValue);
	virtual bool UnknownVirtual48();
	virtual bool ReadBool(bool& aValue);
};

namespace BSPathingStream {
	template <class T> struct Trait;
	template <> struct Trait<float> { static bool Read(BSPathingStreamRead& aStream, float& aValue) { return aStream.ReadFloat(aValue); } };
	template <> struct Trait<unsigned char> { static bool Read(BSPathingStreamRead& aStream, unsigned char& aValue) { return aStream.ReadUChar(aValue); } };
	template <> struct Trait<bool> { static bool Read(BSPathingStreamRead& aStream, bool& aValue) { return aStream.ReadBool(aValue); } };
}

namespace BSPathingStream {
	template <> struct Trait<NiPoint3> { static bool Read(BSPathingStreamRead& aStream, NiPoint3& aValue) { Trait<float>::Read(aStream, aValue.x); Trait<float>::Read(aStream, aValue.y); Trait<float>::Read(aStream, aValue.z); return true; } };
}
class BSPathingLocation {
public:
	// 0x30 bytes; PathingCoverLocation keeps it at +0x08, after its vtable pointer
	unsigned long long uiUnknown00; // meaning unknown
	unsigned long long uiUnknown08; // meaning unknown
	unsigned long long uiUnknown10; // meaning unknown
	unsigned long long uiUnknown18; // meaning unknown
	unsigned long long uiUnknown20; // meaning unknown
	unsigned long long uiUnknown28; // meaning unknown
	void Read(BSPathingStreamRead& aStream);
};

class PathingCoverLocation : public BSPathingLocation {
public:
	NiPoint3 LeftVertex;
	NiPoint3 RightVertex;
	NiPoint3 EdgeDirection;
	unsigned char cCoverHeight;
	bool bStandCover;
	bool bHigherThanCrouch;
	bool bLeftEdgeOpen;
	bool bRightEdgeOpen;
	unsigned char cEdge;
	unsigned char cState;

	virtual void Read(BSPathingStreamRead& aStream);
};

// src: PC_PDB_2019 0x1407911e0
void PathingCoverLocation::Read(BSPathingStreamRead& aStream)
{
	BSPathingLocation::Read(aStream);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, LeftVertex);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, RightVertex);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, EdgeDirection);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cCoverHeight);
	BSPathingStream::Trait<bool>::Read(aStream, bStandCover);
	BSPathingStream::Trait<bool>::Read(aStream, bHigherThanCrouch);
	BSPathingStream::Trait<bool>::Read(aStream, bLeftEdgeOpen);
	BSPathingStream::Trait<bool>::Read(aStream, bRightEdgeOpen);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cEdge);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cState);
}
}   // namespace f4m_1407911e0

// @f4 0x1407912e0
// PathingCoverLocation::Write   pathingrequestcover.cpp:289
namespace f4m_1407912f0 {
struct Object;
class Arg1;

struct Member8_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
	unsigned char u62;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned int);
	virtual void V9();
	virtual void V10(unsigned int);
};

void BSPathingLocation_Write(void*);

void PathingCoverLocation_Write(Object* apThis, Arg1* apArg1)
{
	BSPathingLocation_Write(&apThis->k8);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V8(apThis->u5c);
	apArg1->V10(apThis->u5d);
	apArg1->V10(apThis->u5e);
	apArg1->V10(apThis->u5f);
	apArg1->V10(apThis->u60);
	apArg1->V8(apThis->u61);
	apArg1->V8(apThis->u62);
}
}   // namespace f4m_1407912f0

// @f4 0x1407913f0
// PathingCoverLocation::SetCoverData   pathingrequestcover.cpp:185
namespace f4m_140791400 {
struct FilterParams_140791400
{
    uint8_t unk00[0x5c];
    uint8_t value;          
    uint8_t atLeastMin;     
    uint8_t aboveMax;       
    uint8_t flag5f;          
    uint8_t flag60;          
    uint8_t flag61;          
    uint8_t flag62;          
};

void PathingCoverLocation_SetCoverData(FilterParams_140791400* params, uint16_t value, uint16_t minValue, uint16_t maxValue,
                   uint8_t flag5f, uint8_t flag60, uint8_t flag61)
{
    params->value = (uint8_t)value;
    params->flag62 = 0;
    params->atLeastMin = value >= minValue;
    params->aboveMax = value > maxValue;
    params->flag5f = flag5f;
    params->flag60 = flag60;
    params->flag61 = flag61;
}
}   // namespace f4m_140791400

// @f4 0x140791430
// PathingCoverLocation::operator=   pathingrequestcover.cpp:158
namespace f4m_140791440 {
// src: FNV PathingLocation assignment reference; target base adjustment+8 and expanded vector/flag offsets.
struct Header {void* field0;};struct PathingBase{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void BSPathingLocation_op_assign(const PathingBase*);};
struct Point{float x,y,z;};
struct PathingValue:Header,PathingBase{Point a,b,c;unsigned char f5c,f5d,f5e,f5f,f60,f61,f62;PathingValue& PathingCoverLocation_op_assign(const PathingValue*);};
PathingValue& PathingValue::PathingCoverLocation_op_assign(const PathingValue* source){PathingBase::BSPathingLocation_op_assign(static_cast<const PathingBase*>(source));a=source->a;b=source->b;c=source->c;f5c=source->f5c;f5d=source->f5d;f5e=source->f5e;f5f=source->f5f;f60=source->f60;f61=source->f61;f62=source->f62;return *this;}
}   // namespace f4m_140791440

// @f4 0x1407914d0
// PathingCoverLocation::IsLeftSideClosest   pathingrequestcover.cpp:264
namespace f4m_1407914e0 {
struct Point3 {
  float x, y, z;
};

static float DistanceSquared(const Point3 &a, const Point3 &p) {
  float dx = a.x - p.x;
  float dy = a.y - p.y;
  float dz = a.z - p.z;
  return dy * dy + dx * dx + dz * dz;
}

struct Pair {
  char pad[0x38];
  Point3 first;
  Point3 second;
  bool PathingCoverLocation_IsLeftSideClosest(const Point3 *point) const;
};

bool Pair::PathingCoverLocation_IsLeftSideClosest(const Point3 *point) const {
  return DistanceSquared(first, *point) < DistanceSquared(second, *point);
}
}   // namespace f4m_1407914e0

// @f4 0x140791560
// PathingCoverLocation::GetKey   pathingrequestcover.cpp:198
namespace f4m_140791570 {
extern "C" bool BSPathingLocation_GetNavMeshAndTriangle(void* self, void** out, void* out2);

struct Cls_140791570 {
    uint8_t unk00[8];
    uint8_t unk08[0x59];
    uint8_t unk61;
};

struct RefCounted_140791570 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t PathingCoverLocation_GetKey(Cls_140791570* self)
{
    uint32_t result = 0;
    void* ptr = nullptr;
    uint16_t word = 0;
    if (BSPathingLocation_GetNavMeshAndTriangle(self->unk08, &ptr, &word)) {
        uint8_t edi = self->unk61;
        uint32_t ebx = word;
        void** vtbl = *reinterpret_cast<void***>(ptr);
        int32_t eax = reinterpret_cast<uint32_t(*)(void*)>(vtbl[1])(ptr);
        result = ((eax << 16) + ebx * 4) + edi;
    }
    void* rcx = ptr;
    if (rcx != nullptr) {
        RefCounted_140791570* rc = reinterpret_cast<RefCounted_140791570*>(rcx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    return result;
}
}   // namespace f4m_140791570

// @f4 0x1407917a0
// <lambda_044198ba21be9ac800774418e1c285e1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407917b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_044198ba_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407917b0

// @f4 0x140791820
// <lambda_e8e31d15b69aedf2ec75153ccd8db926>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140791830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e8e31d15_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140791830

// @f4 0x1407918b0
// <lambda_3a803e764dfda3b25ade9eb068c56bb9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407918c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a803e76_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407918c0

// @f4 0x140791900
// <lambda_3a803e764dfda3b25ade9eb068c56bb9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140791910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a803e76(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140791910

// @f4 0x140791980
// <lambda_18cf8fa45942146342c2cbcd202f7012>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140791990 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_18cf8fa4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140791990

// @f4 0x1407919a0
// <lambda_18cf8fa45942146342c2cbcd202f7012>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407919b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_18cf8fa4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407919b0

// @f4 0x1407919f0
// AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_140791a00 {
extern const unsigned char DAT_142d00800[]; // AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142d00820[]; // AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`vftable'  // src: PDB 1.10.155

void* BSTSingletonImplicit_QInstance();                                  // BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance  // src: PDB 1.10.155
void BSTScatterTableBase_SetAtImpl(void* table, void* key, void** value); // BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155

// AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator  // src: PDB 1.10.155
void* AutoRegisterCreator_ctor(void* thisPtr, unsigned int* arIdentifier)
{
    *reinterpret_cast<const void**>(thisPtr) = DAT_142d00800;

    void* self = thisPtr;
    void* manager = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(reinterpret_cast<char*>(manager) + 8, arIdentifier, &self);

    *reinterpret_cast<const void**>(thisPtr) = DAT_142d00820;
    return thisPtr;
}
}   // namespace f4m_140791a00

// @f4 0x140791a40
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover,BSPat   bstfactory.h:205
namespace f4m_140791a50 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestCover;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140791a50

// @f4 0x140791a90
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140791aa0 {
extern const uint8_t DAT_142d00800;
extern const uint8_t DAT_142d00840;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00800;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d00840;
    return factory;
}
}   // namespace f4m_140791aa0

// @f4 0x140791bb0
// AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140791bc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140791bc0

// @f4 0x140791c00
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140791c10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140791c10

// @f4 0x140791c50
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140791c60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140791c60

// @f4 0x140791ca0
// BSTDerivedCreator<PathingRequestCover,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140791cb0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestCover, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestCover_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140791cb0

// @f4 0x140791cf0
// PathingRequestCover::`scalar deleting destructor'
namespace f4m_140791d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestCover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140791d00

// @f4 0x140791d50
// BSTDerivedCreator<PathingRequestCover,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140791d60 {
class MemoryManager;
class PathingRequestCover;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestCover* PathingRequestCover_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestCover, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestCover* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestCover* BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x180;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return PathingRequestCover_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140791d60

// @f4 0x140791da0
// BSTDerivedCreator<PathingRequestCover,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140791db0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140791db0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140791dc0
// BSPathingStream::Trait<unsigned char>::Read   bspathingstream.h:272
namespace f4m_140791dd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BSPathingStream_Trait_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140791dd0

// @f4 0x140791dd0
// BSPathingActorAttributes::SetBipedShape   bspathingactorattributes.h:143
namespace f4m_140791de0 {
struct Object;

struct Object
{
	float f0;
	float f4;
	char pad08[0x10];
	unsigned int u18;
};



void BSPathingActorAttributes_SetBipedShape(Object* apThis, float afArg1, float afArg2)
{
	apThis->u18 = apThis->u18 & 0xfffffffd;
	apThis->u18 = apThis->u18 | 1;
	apThis->f0 = afArg1;
	apThis->f4 = afArg2;
}
}   // namespace f4m_140791de0

// @f4 0x140791df0
// PathingRequestCover::SetCrouchHeight   pathingrequestcover.h:45
namespace f4m_140791e00 {
void PathingRequestCover_SetCrouchHeight(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x150) = value;
}
}   // namespace f4m_140791e00

// @f4 0x140791e00
// PathingRequestCover::SetDistanceProjectionVector   pathingrequestcover.h:71
namespace f4m_140791e10 {
// src: REASONED copies the observed fields in order.
void CopyDword0To164And4To168And8To16C(uint32_t* dest, const uint32_t* src) {
    dest[89] = src[0];
    dest[90] = src[1];
    dest[91] = src[2];
}
}   // namespace f4m_140791e10

// @f4 0x140791e20
// PathingRequestCover::SetFindBehindTarget   pathingrequestcover.h:67
namespace f4m_140791e30 {
struct Obj {
    char m_pad[0x15e];
    unsigned char m_value;
};

void PathingRequestCover_SetFindBehindTarget(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e30

// @f4 0x140791e30
// PathingRequestCover::SetFindBothSides   pathingrequestcover.h:66
namespace f4m_140791e40 {
struct Obj {
    char m_pad[0x15d];
    unsigned char m_value;
};

void PathingRequestCover_SetFindBothSides(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e40

// @f4 0x140791e40
// PathingRequestCover::SetHideCover   pathingrequestcover.h:70
namespace f4m_140791e50 {
struct Obj {
    char m_pad[0x161];
    unsigned char m_value;
};

void PathingRequestCover_SetHideCover(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e50

// @f4 0x140791e50
// PathingRequestCover::SetMaxCoverDistance   pathingrequestcover.h:47
namespace f4m_140791e60 {
void PathingRequestCover_SetMaxCoverDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x14c) = value;
}
}   // namespace f4m_140791e60

// @f4 0x140791e60
// PathingRequestCover::SetMaxHeightChange   pathingrequestcover.h:48
namespace f4m_140791e70 {
void PathingRequestCover_SetMaxHeightChange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x154) = value;
}
}   // namespace f4m_140791e70

// @f4 0x140791e70
// PathingRequestCover::SetMaxResults   pathingrequestcover.h:49
namespace f4m_140791e80 {
struct Obj {
    char m_pad[0x158];
    int m_value;
};

void PathingRequestCover_SetMaxResults(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140791e80

// @f4 0x140791e80
// PathingRequestCover::SetSortDistanceFromTarget   pathingrequestcover.h:69
namespace f4m_140791e90 {
struct Obj {
    char m_pad[0x160];
    unsigned char m_value;
};

void PathingRequestCover_SetSortDistanceFromTarget(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e90

// @f4 0x140791e90
// PathingRequestCover::SetSortFarthestFirst   pathingrequestcover.h:68
namespace f4m_140791ea0 {
struct Obj {
    char m_pad[0x15f];
    unsigned char m_value;
};

void PathingRequestCover_SetSortFarthestFirst(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791ea0

// @f4 0x140791ea0
// PathingRequestCover::SetThreat   pathingrequestcover.h:43
namespace f4m_140791eb0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To140And4To144And8To148(uint32_t* dest, const uint32_t* src) {
    dest[80] = src[0];
    dest[81] = src[1];
    dest[82] = src[2];
}
}   // namespace f4m_140791eb0

// @f4 0x140791ec0
// BSPathingStream::Trait<unsigned char>::Write   bspathingstream.h:271
namespace f4m_140791ed0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BSPathingStream_Trait_Write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140791ed0

// @f4 0x142a65fd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a65fe0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a65fe0

// @f4 0x142a65fe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a65ff0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a65ff0

// @f4 0x142a65ff0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a66000 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a66000

// @f4 0x142a66000
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestCover''   pathingrequestcover.cpp:31
namespace f4m_142a66010 {
extern int icrc;
extern unsigned char DAT_145a07510[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestCover();

void init_autoRegisterPathingRequestCover()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestCover", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07510, icrc);
    atexit_f(destroy_autoRegisterPathingRequestCover);
}
}   // namespace f4m_142a66010

// @f4 0x142a66050
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a66060 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a66060

// @f4 0x142a66070
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a66080 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a07534;
extern float DAT_145a07538;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a07534 = fBS2HkScaleSC_f;
    DAT_145a07538 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a66080

// @f4 0x142a660a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a660b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a07524;
extern float DAT_145a07528;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a07524 = fHk2BSScaleSC;
    DAT_145a07528 = fHk2BSScaleSC;
}
}   // namespace f4m_142a660b0

// @f4 0x142bbe360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbe370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe370

// @f4 0x142bbe370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbe380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe380

// @f4 0x142bbe380
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestCover''
namespace f4m_142bbe390 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07510;

void destroy_autoRegisterPathingRequestCover()
{
    DAT_145a07510 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe390
