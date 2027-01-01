#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <atomic>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPathingLocation.h"
#include <float.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <math.h>
#include "TESForm.h"
#include <new>
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410081c0
// CombatCoverData::SaveGame   combatcoverutilities.cpp:188
namespace f4m_1410081d0 {
struct SaveStream {
    const void* dispatch;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t required);

    void WriteByte(uint8_t value)
    {
        const uint32_t required = used + 1;
        if (required > capacity)
            BGSSaveGameBuffer_ExpandBuffer(required);
        data[used] = value;
        used = required;
    }
};

struct RecordHeader {
    uint32_t id;
    uint8_t type;
    uint8_t flags;
    uint16_t version;
};

void BGSSaveGameBuffer_SaveDataEndian(SaveStream*, const void*, uint32_t, uint32_t, uint32_t);
void CombatFlagsT_SaveGame(const uint16_t*, SaveStream*);

void CombatCoverData_SaveGame(const RecordHeader* record, SaveStream* stream)
{
    BGSSaveGameBuffer_SaveDataEndian(stream, &record->id, sizeof(record->id), sizeof(record->id), 0);
    stream->WriteByte(record->type);
    stream->WriteByte(record->flags);
    return CombatFlagsT_SaveGame(&record->version, stream);
}
}   // namespace f4m_1410081d0

// @f4 0x141008270
// CombatCoverData::LoadGame   combatcoverutilities.cpp:198
namespace f4m_141008280 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatFlagsT_LoadGame(uint64_t, uint64_t);

uint64_t CombatCoverData_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x4, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x5, 1, 1);
    return CombatFlagsT_LoadGame(arg1 + 0x6, arg2);
}
}   // namespace f4m_141008280

// @f4 0x1410082e0
// CombatNavmeshCoverEdge::CombatNavmeshCoverEdge   combatcoverutilities.cpp:213
namespace f4m_1410082f0 {
// src: PC_PDB_2019 0x1410082f0

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshIndex() const;
};

bool BSNavmesh_GetEdgeVertices(BSNavmesh* apNavmesh, uint16_t ausTriangle, int32_t aiEdge, NiPoint3* apFirst, NiPoint3* apSecond);
uint16_t BSNavmesh_GetCoverIndexForEdge(const BSNavmesh* apNavmesh, uint16_t ausTriangle, int32_t aiEdge);

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int32_t iEdgeIndex;
};

class CombatNavmeshCoverEdge
{
public:
    CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& arEdge);

    NiPoint3 VertexArray[2];
    BSFastNavmeshEdgeHandle hEdge;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndex;
};

CombatNavmeshCoverEdge::CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& arEdge) : hEdge(arEdge)
{
    BSNavmesh_GetEdgeVertices(hEdge.pNavmesh, hEdge.usTriangle, hEdge.iEdgeIndex, &VertexArray[1], &VertexArray[0]);
    uint16_t coverIndex = BSNavmesh_GetCoverIndexForEdge(hEdge.pNavmesh, hEdge.usTriangle, hEdge.iEdgeIndex);
    usCoverEdgeIndex = coverIndex;
    uiCoverKey = (hEdge.pNavmesh->GetNavmeshIndex() << 16) | coverIndex;
}
}   // namespace f4m_1410082f0

// @f4 0x141008360
// CombatNavmeshCoverEdge::CombatNavmeshCoverEdge   combatcoverutilities.cpp:226
namespace f4m_141008370 {
struct BSNavmesh;  // src: PDB 1.10.155

extern "C" void BSNavmesh_GetEdgeForCoverEdge(BSNavmesh*, unsigned short, unsigned short*, int*);

// src: PDB 1.10.155
struct BSNavmeshTriHandle {
    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
    unsigned char pad[6];       // 0x0a
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;             // 0x10

    BSFastNavmeshEdgeHandle(BSNavmesh* p, int index, unsigned short tri)
        : iEdgeIndex(index) {
        pNavMesh = p;
        usTriangle = tri;
    }
};

// src: PDB 1.10.155
struct BSNavmesh {
    virtual ~BSNavmesh() {}
    virtual int QNavmeshID() = 0;
};

// src: PDB 1.10.155
struct CombatNavmeshCoverEdge {
    NiPoint3 VertexArray[2];           // 0x00
    BSFastNavmeshEdgeHandle hEdge;     // 0x18
    unsigned int uiCoverKey;           // 0x30
    unsigned short usCoverEdgeIndex;   // 0x34

    CombatNavmeshCoverEdge(BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex,
                           const NiPoint3* arLeftVertex, const NiPoint3* arRightVertex);
};

CombatNavmeshCoverEdge::CombatNavmeshCoverEdge(BSNavmesh* apNavmesh,
                                               unsigned short ausCoverEdgeIndex,
                                               const NiPoint3* arLeftVertex,
                                               const NiPoint3* arRightVertex)
    : hEdge(apNavmesh, -1, 0xffff) {
    usCoverEdgeIndex = (unsigned short)ausCoverEdgeIndex;
    VertexArray[0] = *arLeftVertex;
    VertexArray[1] = *arRightVertex;
    BSNavmesh_GetEdgeForCoverEdge(apNavmesh, (unsigned short)ausCoverEdgeIndex, &hEdge.usTriangle, &hEdge.iEdgeIndex);
    int coverEdgeIndex = usCoverEdgeIndex;
    uiCoverKey = coverEdgeIndex | (hEdge.pNavMesh->QNavmeshID() << 16);
}
}   // namespace f4m_141008370

// @f4 0x141008400
// CombatNavmeshCoverEdge::CheckThreatDirection   combatcoverutilities.cpp:237
namespace f4m_141008410 {
// src: PC_PDB_2019 0x141008410

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float GetZAngleFromVector() const;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    NiPoint3 Cross(const NiPoint3& rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y,
                        z * rhs.x - x * rhs.z,
                        x * rhs.y - y * rhs.x);
    }
};

struct BSFastNavmeshEdgeHandle {
    void* pTri;
    unsigned short usTriIndex;
    int iEdgeIndex;
};

class CombatNavmeshCoverEdge {
public:
    NiPoint3 VertexArray[2];
    BSFastNavmeshEdgeHandle hEdge;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndex;

    bool CheckThreatDirection(const NiPoint3& arThreatLocation) const;
};

extern const NiPoint3 NiPoint3_UNIT_Z;
extern "C" const float DAT_142c4b1a0, DAT_143720348, DEG_1_f;
extern "C" float GetAngleDelta_f(float afAngleFrom, float afAngleTo);

// src: PC_PDB_2019 0x141008410
bool CombatNavmeshCoverEdge::CheckThreatDirection(const NiPoint3& arThreatLocation) const
{
    const NiPoint3 edgeVector = VertexArray[1] - VertexArray[0];
    const NiPoint3 edgeNormal = edgeVector.Cross(-NiPoint3_UNIT_Z);
    const NiPoint3 threatVec = arThreatLocation - (VertexArray[0] + VertexArray[1]) * DAT_142c4b1a0;

    const float fDelta = GetAngleDelta_f(threatVec.GetZAngleFromVector(),
                                       edgeNormal.GetZAngleFromVector());
    const float fAbsDelta = fDelta < 0.0f ? -fDelta : fDelta;
    return fAbsDelta <= DEG_1_f * DAT_143720348;
}
}   // namespace f4m_141008410

// @f4 0x1410085a0
// CombatCoverEdge::CombatCoverEdge   combatcoverutilities.cpp:265
namespace f4m_1410085b0 {
// src: PC_PDB_2019 0x1410085b0

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float UnitizeGetLength();
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 Cross(const NiPoint3& rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y,
                        z * rhs.x - x * rhs.z,
                        x * rhs.y - y * rhs.x);
    }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
};

struct BSFastNavmeshEdgeHandle {
    void* pTri;
    unsigned short usTriIndex;
    int iEdgeIndex;
};

class NavmeshTri {
public:
    virtual unsigned int GetNavMesh() const;
    virtual unsigned int GetNavMeshIndex() const;
};

struct BSNavmeshEdgeHandle {
    void* pNavmesh;
    unsigned short usTriIndex;
    unsigned char pad0a[6];
    int iEdgeIndex;
    unsigned char pad14[4];
};

extern "C" void BSNavmeshEdgeHandle_ctor(BSNavmeshEdgeHandle* apThis, const BSFastNavmeshEdgeHandle& arEdge);

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
    unsigned char pad54[4];

    CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge,
                    unsigned short ausCoverEdgeStartIndex,
                    unsigned short ausCoverEdgeEndIndex,
                    const NiPoint3& arLeftVertex,
                    const NiPoint3& arRightVertex);
};

extern const NiPoint3 NiPoint3_UNIT_Z;

// src: PC_PDB_2019 0x1410085b0
CombatCoverEdge::CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge,
                                 unsigned short ausCoverEdgeStartIndex,
                                 unsigned short ausCoverEdgeEndIndex,
                                 const NiPoint3& arLeftVertex,
                                 const NiPoint3& arRightVertex)
{
    BSNavmeshEdgeHandle_ctor(&hEdge, arEdge);

    uiCoverKey = (static_cast<NavmeshTri*>(arEdge.pTri)->GetNavMeshIndex() << 16)
        | ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[0] = ausCoverEdgeStartIndex;
    usCoverEdgeIndexArray[1] = ausCoverEdgeEndIndex;

    VertexArray[0] = arLeftVertex;
    VertexArray[1] = arRightVertex;

    EdgeVector = VertexArray[1] - VertexArray[0];

    fLength = EdgeVector.UnitizeGetLength();

    Normal = EdgeVector.Cross(NiPoint3_UNIT_Z);
}
}   // namespace f4m_1410085b0

// @f4 0x1410086e0
// CombatCoverEdge::GetOffset   combatcoverutilities.cpp:282
namespace f4m_1410086f0 {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

// An object holding an origin point (+0x18) and a direction (+0x3C).
struct OriginDirection {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 origin;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    NiPoint3 direction;

    float CombatCoverEdge_GetOffset(const NiPoint3& point) const;
};

// Projects the offset of the point from the origin onto the direction.
float OriginDirection::CombatCoverEdge_GetOffset(const NiPoint3& point) const
{
    return (point - origin).Dot(direction);
}
}   // namespace f4m_1410086f0

// @f4 0x141008720
// CombatCoverEdge::GetHeadingDelta   combatcoverutilities.cpp:402
namespace f4m_141008730 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

float GetAngleDelta(float afAngle1, float afAngle2);

class BSNavmeshEdgeHandle {
public:
    uint64_t unk00[3];
};

class CombatCoverEdge {
public:
    float GetHeadingDelta(const NiPoint3& arCoverEdgeLocation, const NiPoint3& arLocation) const;

    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndexArray[2];
};

// src: PC_PDB_2019 0x141008730
float CombatCoverEdge::GetHeadingDelta(const NiPoint3& arCoverEdgeLocation, const NiPoint3& arLocation) const
{
    float unclampedAngle;
    float normalAngle;
    {
        NiPoint3 direction = arLocation - arCoverEdgeLocation;
        normalAngle = (-Normal).GetZAngleFromVector();
        unclampedAngle = direction.GetUnclampedZAngleFromVector();
    }
    return GetAngleDelta(unclampedAngle, normalAngle);
}
}   // namespace f4m_141008730

// @f4 0x1410087c0
// CombatCoverEdge::GetNavMesh   combatcoverutilities.cpp:413
namespace f4m_1410087d0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned char BSNavmeshInfo_GetNavMesh(unsigned __int64);

unsigned char CombatCoverEdge_GetNavMesh(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned char r0 = BSNavmeshInfo_GetNavMesh(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1410087d0

// @f4 0x1410087f0
// CombatCoverEdge::IsDynamic   combatcoverutilities.cpp:291
namespace f4m_141008800 {
// src: reasoned
struct TargetObject {
    volatile long refCount;

    // src: reasoned
    virtual ~TargetObject() throw() {}

    // src: reasoned
    long DecRef() throw() {
        return _InterlockedExchangeAdd(&refCount, -1) - 1;
    }
};

// src: reasoned
template <typename T>
struct SmartPtr {
    T* ptr;

    // src: reasoned
    SmartPtr() throw() : ptr(0) {}

    // src: reasoned
    ~SmartPtr() throw() {
        T* old = ptr;
        if (old && old->DecRef() == 0) {
            delete old;
        }
    }
};

// src: reasoned
extern bool BSNavmeshInfo_GetNavMesh(void* handle, SmartPtr<TargetObject>* outTarget) throw();
// src: reasoned
extern bool BSNavmesh_IsCoverEdgeDynamic(TargetObject* target, uint16_t slotIndex) throw();

// src: reasoned
struct HandleOwner {
    void* weakHandle;
    uint64_t unk08[9];
    uint16_t slotIndex;

    // src: reasoned
    bool TryCheckSlot();
};

// HandleOwner::TryCheckSlot  // src: reasoned
bool HandleOwner::TryCheckSlot() {
    SmartPtr<TargetObject> target;
    bool result = false;
    if (weakHandle) {
        if (BSNavmeshInfo_GetNavMesh(weakHandle, &target)) {
            result = BSNavmesh_IsCoverEdgeDynamic(target.ptr, slotIndex);
        }
    }
    return result;
}
}   // namespace f4m_141008800

// @f4 0x141008ba0
// CombatCoverEdge::CheckLocationBlocked   combatcoverutilities.cpp:390
namespace f4m_141008bb0 {
// src: PC_PDB_2019 0x141008bb0 (CombatCoverEdge::CheckLocationBlocked, bool (const NiPoint3&) const): projects the location
// onto the cover edge and reports it blocked when the cover there reaches at least the location's height.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

	NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
	float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

	float x;
	float y;
	float z;
};

// src: PC_PDB_2019 (CombatCoverEdge, reduced)
class CombatCoverEdge
{
public:
	unsigned char GetCoverHeight(float afOffset) const;
	bool CheckLocationBlocked(const NiPoint3& arLocation) const;

	char hEdge[0x18];             // 00 BSNavmeshEdgeHandle
	NiPoint3 VertexArray[2];      // 18
	NiPoint3 Normal;              // 30
	NiPoint3 EdgeVector;          // 3c
	float fLength;                // 48
	unsigned int uiCoverKey;      // 4c
};

bool CombatCoverEdge::CheckLocationBlocked(const NiPoint3& arLocation) const
{
	float fOffset = (arLocation - VertexArray[0]).Dot(EdgeVector);
	unsigned char ucHeight = GetCoverHeight(fOffset);
	if (ucHeight && VertexArray[0].z + EdgeVector.z * fOffset + ucHeight >= arLocation.z)
		return true;
	return false;
}
}   // namespace f4m_141008bb0

// @f4 0x141008c40
// CombatCoverEdge::SaveGame   combatcoverutilities.cpp:420
namespace f4m_141008c50 {
struct BSNavmeshEdgeHandle  // src: PDB 1.10.155
{
    void* pNavMeshInfo;
    unsigned short usTriangle;
    unsigned short padA;
    int padC;
    int iEdgeIndex;
};

struct NavMeshInfo  // src: PDB 1.10.155
{
    unsigned int NavMeshID;
};

struct CombatCoverEdge  // src: PDB 1.10.155
{
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

struct BGSSaveGameBuffer  // src: PDB 1.10.155
{
    __int64 unknown0;
    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

extern "C"
{
    void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, void* data, unsigned int byteCount, unsigned int itemSize, int mode);
    void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newPosition);
    void PathingStreamSaveGame_ctor(void* stream, BGSSaveGameBuffer* buffer);
    void PathingStreamSaveGame_dtor(void* stream);
}

struct PathingStreamSaveGame  // src: PDB 1.10.155
{
    virtual void unknown0() = 0;
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
    virtual void unknown3() = 0;
    virtual void unknown4() = 0;
    virtual void DoWrite_6(int value) = 0;
    virtual void DoWrite_7(unsigned short value) = 0;
    virtual void unknown5() = 0;
    virtual void unknown6() = 0;
    virtual void unknown7() = 0;
    virtual void unknown8() = 0;
    virtual void DoWriteNumericID(unsigned int id) = 0;
};

// CombatCoverEdge::SaveGame  // src: PDB 1.10.155
void CombatCoverEdge_SaveGame(CombatCoverEdge* edge, BGSSaveGameBuffer* buffer)
{
    unsigned char streamStorage[0x10];

    PathingStreamSaveGame_ctor(streamStorage, buffer);

    unsigned int navMeshID = 0;
    NavMeshInfo* navMesh = (NavMeshInfo*)edge->hEdge.pNavMeshInfo;
    if (navMesh != nullptr)
        navMeshID = navMesh->NavMeshID;
    ((PathingStreamSaveGame*)streamStorage)->DoWriteNumericID(navMeshID);
    ((PathingStreamSaveGame*)streamStorage)->DoWrite_7(edge->hEdge.usTriangle);
    ((PathingStreamSaveGame*)streamStorage)->DoWrite_6(edge->hEdge.iEdgeIndex);

    {
        unsigned int coverKey = edge->uiCoverKey;
        unsigned int newPosition = buffer->iBufferPosition + 4;
        if (newPosition > buffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        *(unsigned int*)(buffer->pBuffer + buffer->iBufferPosition) = coverKey;
        buffer->iBufferPosition = newPosition;
        BGSSaveGameBuffer_SaveDataEndian(buffer, edge->VertexArray, 0x18, 4, 0);
    }

    {
        float x = edge->Normal.x;
        float y = edge->Normal.y;
        float z = edge->Normal.z;
        unsigned int newPosition = buffer->iBufferPosition + 12;
        if (newPosition > buffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        float* destination = (float*)(buffer->pBuffer + buffer->iBufferPosition);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        buffer->iBufferPosition = newPosition;
    }

    {
        float x = edge->EdgeVector.x;
        float y = edge->EdgeVector.y;
        float z = edge->EdgeVector.z;
        unsigned int newPosition = buffer->iBufferPosition + 12;
        if (newPosition > buffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        float* destination = (float*)(buffer->pBuffer + buffer->iBufferPosition);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        buffer->iBufferPosition = newPosition;
    }

    {
        float length = edge->fLength;
        unsigned int newPosition = buffer->iBufferPosition + 4;
        if (newPosition > buffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        *(float*)(buffer->pBuffer + buffer->iBufferPosition) = length;
        buffer->iBufferPosition = newPosition;
        BGSSaveGameBuffer_SaveDataEndian(buffer, edge->usCoverEdgeIndexArray, 4, 2, 0);
    }

    PathingStreamSaveGame_dtor(streamStorage);
}
}   // namespace f4m_141008c50

// @f4 0x141008de0
// CombatCoverEdge::LoadGame   combatcoverutilities.cpp:435
namespace f4m_141008df0 {
class BGSLoadGameBuffer{public:void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Stream{struct VT{void* f00;void* f08;void* f10;void* f18;void* f20;void(*readIndex)(Stream*,unsigned*);void(*readHandle)(Stream*,unsigned long long*);void* f38;void* f40;void* f48;void* f50;void* f58;void(*readID)(Stream*,unsigned*);};VT* vt;BGSLoadGameBuffer* buffer;void PathingStreamLoadGame_ctor(BGSLoadGameBuffer*);void PathingStreamLoadGame_dtor();};
struct Map{virtual void Unknown0();virtual void Unknown1();virtual void* Lookup(unsigned);};extern Map* DAT_145a05f90;
struct Point{float x,y,z;};class CombatCoverEdge{public:void* mesh;unsigned long long handle;unsigned index;unsigned unk14;Point VertexArray[2],Normal,EdgeVector;float fLength;unsigned uiCoverKey;unsigned short usCoverEdgeIndexArray[2];void LoadGame(BGSLoadGameBuffer*);};
// src: PC_PDB_2019 0x141008df0
void CombatCoverEdge::LoadGame(BGSLoadGameBuffer* b){Stream stream;stream.PathingStreamLoadGame_ctor(b);unsigned id=0;stream.vt->readID(&stream,&id);if(id)mesh=DAT_145a05f90->Lookup(id);else mesh=0;stream.vt->readHandle(&stream,&handle);stream.vt->readIndex(&stream,&index);b->BGSLoadGameBuffer_LoadDataEndian(&uiCoverKey,4,4);b->BGSLoadGameBuffer_LoadDataEndian(VertexArray,24,4);b->BGSLoadGameBuffer_LoadDataEndian(&Normal,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&EdgeVector,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&fLength,4,4);b->BGSLoadGameBuffer_LoadDataEndian(usCoverEdgeIndexArray,4,2);stream.PathingStreamLoadGame_dtor();}
}   // namespace f4m_141008df0

// @f4 0x141008f30
// CombatCoverEdgeSegment::SaveGame   combatcoverutilities.cpp:471
namespace f4m_141008f40 {
extern "C" void CombatCoverData_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, void* ptr, uint32_t a, uint32_t b, uint32_t c);

struct Cls_141008f40 {
    uint8_t unk00[8];
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" void CombatCoverEdgeSegment_SaveGame(Cls_141008f40* self, void* arg)
{
    CombatCoverData_SaveGame(self);
    BGSSaveGameBuffer_SaveDataEndian(arg, &self->field08, 8, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(arg, &self->field10, 8, 4, 0);
}
}   // namespace f4m_141008f40

// @f4 0x141008fa0
// CombatCoverEdgeSegment::LoadGame   combatcoverutilities.cpp:481
namespace f4m_141008fb0 {
struct SaveGameBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read/write raw data
};

struct PackedID
{
	void CombatFlagsT_LoadGame(SaveGameBuffer* a_buffer);  // serialize

	uint16_t value;  // 00
};

struct Point2
{
	float x;  // 00
	float y;  // 04
};

// src: reasoned - serializes the record's fields in order.
struct SavedRecord
{
	void CombatCoverEdgeSegment_LoadGame(SaveGameBuffer* a_buffer);

	uint32_t id;      // 00
	uint8_t  typeA;   // 04
	uint8_t  typeB;   // 05
	PackedID packed;  // 06
	Point2   first;   // 08
	Point2   second;  // 10
};

void SavedRecord::CombatCoverEdgeSegment_LoadGame(SaveGameBuffer* a_buffer)
{
	a_buffer->BGSLoadGameBuffer_LoadDataEndian(&id, 4, 4);
	a_buffer->BGSLoadGameBuffer_LoadDataEndian(&typeA, 1, 1);
	a_buffer->BGSLoadGameBuffer_LoadDataEndian(&typeB, 1, 1);
	packed.CombatFlagsT_LoadGame(a_buffer);
	a_buffer->BGSLoadGameBuffer_LoadDataEndian(&first, 8, 4);
	a_buffer->BGSLoadGameBuffer_LoadDataEndian(&second, 8, 4);
}
}   // namespace f4m_141008fb0

// @f4 0x141009080
// CombatCoverSearchData::CombatCoverSearchData   combatcoverutilities.cpp:521
namespace f4m_141009090 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Array built from its two out-of-line base constructors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    PointerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// Object with three cleared pointers, an array at +0x58 and a cleared pointer after it.
struct ArrayHolder {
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
    PointerArray unk58;  // +0x58
    void* unk70;         // +0x70

    ArrayHolder();
};

ArrayHolder::ArrayHolder() : unk00(0), unk08(0), unk10(0), unk70(0) {
}
}   // namespace f4m_141009090

// @f4 0x141009ab0
// CombatCoverSearchData::GetCoverHeight   combatcoverutilities.cpp:760
namespace f4m_141009ac0 {
extern "C" uint8_t BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT;

struct Cls_141009ac0 {
    uint8_t unk00[0x29];
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(Cls_141009ac0* self, int index)
{
    uint8_t r8b = 0xff;
    switch (index - 1) {
    case 0:
        r8b = (self->unk2f < self->unk2e) ? BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT : 0xff;
        break;
    case 1:
        r8b = self->unk29;
        break;
    case 2:
        r8b = (self->unk29 >= self->unk2a) ? self->unk2a : 0xff;
        break;
    case 3:
        r8b = self->unk2a;
        break;
    case 4:
        r8b = self->unk2c;
        break;
    case 5:
        r8b = self->unk2d;
        break;
    default:
        break;
    }
    return r8b;
}
}   // namespace f4m_141009ac0

// @f4 0x141009b60
// CombatCoverSearchData::GetCoverType   combatcoverutilities.cpp:624
namespace f4m_141009b70 {
extern const float DAT_142c49180;   // distance scale for the near band
extern const uint8_t BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT; // the special level

struct Thresholds141009b70 {
    char pad00[0x18];
    float distance;     // 18
    char pad1c[0xc];
    uint8_t low;        // 28
    uint8_t mid;        // 29
    uint8_t midStart;   // 2A
    uint8_t farStart;   // 2B
    uint8_t high;       // 2C
    uint8_t top;        // 2D

    uint32_t CombatCoverSearchData_GetCoverType(uint8_t level, float range) const;
};

// Classify (level, range) into bands 0-6 using the thresholds.
uint32_t Thresholds141009b70::CombatCoverSearchData_GetCoverType(uint8_t level, float range) const
{
    uint32_t band = 0;
    if (range >= distance * DAT_142c49180)
    {
        if (level == BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT)
        {
            band = 1;
        }
        else if (level >= top)
        {
            band = 6;
        }
        else if (level >= high)
        {
            band = 5;
        }
        else if (level >= midStart && level <= mid)
        {
            band = 3;
        }
        else if (level >= midStart)
        {
            band = 4;
        }
        else if (level <= mid && level >= low)
        {
            band = 2;
        }
    }
    else if (range >= distance)
    {
        if (level >= top)
        {
            band = 6;
        }
        else if (level >= farStart)
        {
            band = 5;
        }
    }
    return band;
}
}   // namespace f4m_141009b70

// @f4 0x141009bf0
// CombatCoverSearchData::GetActorStance   combatcoverutilities.cpp:654
namespace f4m_141009c00 {
extern uint32_t uioffset_f;
extern uint32_t DAT_145ad750c;

enum ACTOR_STANCE {
    kStance_0 = 0,
    kStance_1 = 1,
    kStance_2 = 2,
    kStance_3 = 3,
    kStance_4 = 4,
    kStance_5 = 5
};

enum COVER_TYPE {
    kCover_3 = 3,
    kCover_4 = 4,
    kCover_5 = 5,
    kCover_6 = 6
};

class CombatCoverEdgeSegment {
public:
    COVER_TYPE coverType;
    uint8_t unk04;
    uint8_t height;
    uint16_t pad06;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverSearchData;
COVER_TYPE CombatCoverSearchData_GetCoverType(const CombatCoverSearchData* self, uint8_t height, float width);

class CombatCoverSearchData {
public:
    uint32_t hActor;
    uint8_t flags[4];

    bool TestFlag(uint32_t bit) const {
        return (flags[bit >> 3] & (1u << (bit & 7))) != 0;
    }

    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset) const;
};

// src: PC_PDB_2019 0x141009c00
ACTOR_STANCE CombatCoverSearchData::GetActorStance(const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset) const {
    ACTOR_STANCE result = kStance_1;
    COVER_TYPE coverType = arCoverEdgeSegment.coverType;
    if (coverType == kCover_5) {
        if (CombatCoverSearchData_GetCoverType(this, arCoverEdgeSegment.height, arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0]) == kCover_4) {
            float offsetCopy = afCoverOffset;
            if ((DAT_145ad750c & 1) == 0) {
                DAT_145ad750c |= 1;
                uioffset_f = 0;
            }
            if ((reinterpret_cast<const uint8_t*>(&offsetCopy)[uioffset_f] & 2) == 0) {
                coverType = kCover_4;
            }
        }
    }

    switch (coverType) {
        case kCover_3:
            result = TestFlag(16) ? kStance_2 : kStance_1;
            break;
        case kCover_4:
            result = TestFlag(16) ? kStance_3 : kStance_1;
            break;
        case kCover_5:
            result = TestFlag(16) ? kStance_4 : kStance_1;
            break;
        case kCover_6:
            result = TestFlag(16) ? kStance_5 : kStance_0;
            break;
        default:
            break;
    }

    return result;
}
}   // namespace f4m_141009c00

// @f4 0x141009f30
// CombatCoverSearchData::CheckUseEdges   combatcoverutilities.cpp:735
namespace f4m_141009f40 {
// Reasoned: whether flags 1 or 4 (at 0x04) are set and the level is at least 5.
struct FUN_141009f40_Object
{
    bool CombatCoverSearchData_CheckUseEdges(const int32_t* level) const;

    uint32_t unk00;
    uint8_t  flags; // 0x04
};

bool FUN_141009f40_Object::CombatCoverSearchData_CheckUseEdges(const int32_t* level) const
{
    if ((flags & 5) && *level >= 5)
        return true;
    return false;
}
}   // namespace f4m_141009f40

// @f4 0x141009f50
// CombatCoverSearchData::CheckUseEdgeMiddle   combatcoverutilities.cpp:743
namespace f4m_141009f60 {
struct FUN_141009f60_Item
{
    bool IsB() const { return ((uint32_t)(int32_t)flags6 >> 2) & 1; }
    int32_t level;  // 0x00
    uint16_t unk04;
    int16_t flags6; // 0x06
};

// Reasoned: whether the item is allowed: not flagged (bit 2 at 0x06), and below level 5 unless the option (bit 1 at 0x04) is set.
struct FUN_141009f60_Object
{
    bool CombatCoverSearchData_CheckUseEdgeMiddle(const FUN_141009f60_Item* item) const;
    bool IsA() const { return a ? true : false; }

    uint32_t unk00;
    uint32_t unkLow : 1;
    uint32_t a      : 1;
    uint32_t unkHigh : 30;
};

bool FUN_141009f60_Object::CombatCoverSearchData_CheckUseEdgeMiddle(const FUN_141009f60_Item* item) const
{
    return (IsA() || item->level < 5) && !item->IsB();
}
}   // namespace f4m_141009f60

// @f4 0x141009f80
// CombatCoverSearchData::CheckUseCoverType   combatcoverutilities.cpp:751
namespace f4m_141009f90 {
class Obj_141009f90
{
public:
    uint8_t CombatCoverSearchData_GetCoverHeight();
    bool CombatCoverSearchData_CheckUseCoverType(int level);
    bool IsHigh() const { return (flags >> 11) & 1; }
    int Ge(int level, int n) const { return level >= n; }
    uint32_t pad;
    uint32_t flags;
};
bool Obj_141009f90::CombatCoverSearchData_CheckUseCoverType(int level)
{
    if (CombatCoverSearchData_GetCoverHeight() < 0xff)
    {
        if (IsHigh() ? level >= 6 : ((flags & 5) || level >= 3))
            return true;
    }
    return false;
}
}   // namespace f4m_141009f90

// @f4 0x14100a050
// CombatCoverSearchData::CheckSecondaryThreatDistance   combatcoverutilities.cpp:801
namespace f4m_14100a060 {
// addr: 0x14100a060
// src: PC_PDB_2019 0x14100a060
// src: public symbol name, PC_PDB_2019 0x14100a060

class NiPoint3_14100a060 {
public:
    float x, y, z;
    NiPoint3_14100a060() {}
    NiPoint3_14100a060(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14100a060 operator-(const NiPoint3_14100a060& o) const { return NiPoint3_14100a060(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};
template <class T> struct BSTArrayLike_14100a060 { T* data; uint32_t capacity; uint32_t pad; uint32_t size; uint32_t pad2; };
class CombatCoverSearchData_14100a060 {
public:
    bool CheckSecondaryThreatDistance(const NiPoint3_14100a060& arLocation, float afDistance) const;
    uint64_t unk00[11];
    BSTArrayLike_14100a060<NiPoint3_14100a060> SecondaryThreatLocations;   // 58
    uint64_t unk70;
};
bool CombatCoverSearchData_14100a060::CheckSecondaryThreatDistance(const NiPoint3_14100a060& arLocation, float afDistance) const {
    bool bResult = true;
    for (uint32_t i = 0; i < SecondaryThreatLocations.size; ++i) {
        if (!((arLocation - SecondaryThreatLocations.data[i]).SqrLength() >= afDistance * afDistance)) {
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_14100a060

// @f4 0x14100a300
// CombatCoverSearchData::SaveGame   combatcoverutilities.cpp:850
namespace f4m_14100a310 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatCoverSearchData)
class CombatCoverSearchData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    ActorHandle hActor;                             // 00
    CombatFlagsT<int> Flags;                        // 04
    CombatRange OptimalRange;                       // 08
    CombatRange MaximumRange;                       // 10
    float fActorRadius;                             // 18
    float fActorHighAttackOffset;                   // 1c
    float fActorLowAttackOffset;                    // 20
    float fActorSpeed;                              // 24
    uint8_t ucActorMinCoverHeight;                  // 28
    uint8_t ucActorVeryLowCoverHeight;              // 29
    uint8_t ucActorLowCoverHeight;                  // 2a
    uint8_t ucActorLowNarrowCoverHeight;            // 2b
    uint8_t ucActorMidCoverHeight;                  // 2c
    uint8_t ucActorHighCoverHeight;                 // 2d
    uint8_t ucActorStandCoverHeight;                // 2e
    uint8_t ucActorCrouchCoverHeight;               // 2f
    NiPoint3 ActorLocation;                         // 30
    NiPoint3 ThreatLocation;                        // 3c
    NiPoint3 ThreatAimLocation;                     // 48
    BSTArray<NiPoint3> SecondaryThreatArray;        // 58
    NiPointer<CombatAimController> spAimController; // 70
};

// src: PC_PDB_2019 0x14100a310
void CombatCoverSearchData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    SaveActor(apSaveGameBuffer, hActor);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fActorRadius);
    apSaveGameBuffer->Write(fActorSpeed);
    apSaveGameBuffer->Write(fActorHighAttackOffset);
    apSaveGameBuffer->Write(fActorLowAttackOffset);
    apSaveGameBuffer->Write(ucActorMinCoverHeight);
    apSaveGameBuffer->Write(ucActorVeryLowCoverHeight);
    apSaveGameBuffer->Write(ucActorStandCoverHeight);
    apSaveGameBuffer->Write(ucActorCrouchCoverHeight);
    apSaveGameBuffer->Write(ucActorLowCoverHeight);
    apSaveGameBuffer->Write(ucActorLowNarrowCoverHeight);
    apSaveGameBuffer->Write(ucActorMidCoverHeight);
    apSaveGameBuffer->Write(ucActorHighCoverHeight);
    OptimalRange.SaveGame(apSaveGameBuffer);
    MaximumRange.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(ActorLocation);
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->Write(ThreatAimLocation);
    const BSTArray<NiPoint3>* threats = &SecondaryThreatArray;
    const uint32_t count = threats ? SecondaryThreatArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->Write((*threats)[i]);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController.m_pObject);
}
}   // namespace f4m_14100a310

// @f4 0x14100a6c0
// CombatCoverSearchData::LoadGame   combatcoverutilities.cpp:877
namespace f4m_14100a6d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    unsigned char m20; // +0x20
    uint8_t pad21[0x3];
    unsigned char m24; // +0x24
    uint8_t pad25[0x3];
    unsigned char m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
    unsigned char m2b; // +0x2b
    unsigned char m2c; // +0x2c
    unsigned char m2d; // +0x2d
    unsigned char m2e; // +0x2e
    unsigned char m2f; // +0x2f
    unsigned char m30; // +0x30
    uint8_t pad31[0xb];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0xf];
    void* m58; // +0x58
    uint8_t pad60[0x10];
    Object3* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual Object2* vf1();
    int m8; // +0x8
};


void* BGSLoadGameBuffer_LoadFormID(void*, void*);
void* BSTArray_SetSize(void*, int);
void* CombatRange_LoadGame(void*, void*);
void* CombatFlagsT_LoadGame_2(void*, void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
Object2* CombatObjectT_Load(void*);

Object2* CombatCoverSearchData_LoadGame(Object* apArg1, void* apArg2)
{
    BGSLoadGameBuffer_LoadFormID(apArg2, apArg1);
    CombatFlagsT_LoadGame_2(&apArg1->m4, apArg2);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m18, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m24, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m1c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m20, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m28, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m29, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m2e, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m2f, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m2a, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m2b, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m2c, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m2d, 1, 1);
    CombatRange_LoadGame(&apArg1->m8, apArg2);
    CombatRange_LoadGame(&apArg1->m10, apArg2);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m30, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m3c, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m48, 4 + 8, 4);
    int result20 = BGSLoadGameBuffer_LoadVariableSizedValue(apArg2);
    BSTArray_SetSize(&apArg1->m58, result20);
    unsigned __int64 value25 = result20;
    if (result20 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result20;
        do
        {
            BGSLoadGameBuffer_LoadDataEndian(apArg2, (uint8_t*)apArg1->m58 + cur, 4 + 8, 4);
            cur = cur + 0xc;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value25 = cur2;
    }
    Object2* result23 = (Object2*)CombatObjectT_Load(apArg2);
    if ((void*)apArg1->m70 != (void*)result23)
    {
        Object3* value28 = apArg1->m70;
        if (result23 != 0)
        {
            void* value27 = apArg1->m70;
            _InterlockedIncrement((long*)&result23->m8);
            value28 = (Object3*)value27;
        }
        apArg1->m70 = (Object3*)result23;
        if (value28 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value28->m8);
            if (count0 == 0)
            {
                return value28->vf1();
            }
        }
    }
    return result23;
}
}   // namespace f4m_14100a6d0

// @f4 0x14100a8f0
// CombatCoverSearch::CombatCoverSearch   combatcoverutilities.cpp:907
namespace f4m_14100a900 {
// src: PC_PDB_2019 0x14100a900

extern long NiRefObject_ms_uiObjects;              // live-object counter of the reference-counted base
extern const uint8_t DAT_1436d13e4;     // empty scatter table, 32-bit keys
extern const uint8_t DAT_1436cfe80;     // empty scatter table, 64-bit keys

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Reference-counted base of every engine object: vtable, then the count.
class NiRefObject
{
public:
    NiRefObject() throw()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile uint32_t refCount;
};

class CombatObject : public NiRefObject
{
};

// BSTArray<T, BSTArrayHeapAllocator>: allocator, then the element count.
template <class T>
class CoverArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    CoverArray() throw()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
    }
};

// BSTSet<T, BSTScatterTableDefaultHashPolicy>: a scatter table that starts out empty.
#pragma pack(push, 4)
class CoverSet
{
public:
    CoverSet(const void* emptyTable) throw()
        : unk0c(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint64_t unk0c;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};
#pragma pack(pop)

// BSSpinLock, spelled out: the owning thread and the (volatile) lock count.
struct CoverLock
{
    CoverLock() throw()
    {
        owningThread = 0;
        lockCount = 0;
    }

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct CombatCoverEdge
{
    uint32_t unk00;
};

struct CombatCoverEdgeSegment
{
    uint32_t unk00;
};

struct CombatCoverEdgeLocation
{
    uint32_t unk00;
};

// The search's working data: three pointers, the edge list it walks, and a zeroed key.
class CombatCoverSearchData
{
public:
    CombatCoverSearchData() throw()
        : first(0), next(0), last(0), edges(), unk70(0)
    {
    }

    void* first;                 // 0x00
    void* next;                  // 0x08
    void* last;                  // 0x10
    uint8_t unk18[0x40];         // 0x18
    CoverArray<CombatCoverEdge> edges;   // 0x58
    uint64_t unk70;              // 0x70
};

enum COVER_RESULT
{
    kCoverResult_None = 0
};

class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch();

    CombatCoverSearchData SearchData;                 // 0x10
    CoverArray<CombatCoverEdge> CoverEdgeArray;        // 0x88
    CoverArray<CombatCoverEdgeSegment> CoverEdgeSegmentArray;   // 0xa0
    CoverArray<CombatCoverEdgeLocation> CoverEdgeLocationArray; // 0xb8
    CoverSet CoverKeySet;                              // 0xd0
    CoverSet CoverLocationKeySet;                      // 0x100
    void* pCoverSearchResult;                          // 0x130
    const void* pRequest;                              // 0x138
    void* spSearchArea;                                // 0x140
    COVER_RESULT eResult;                              // 0x148
    float CoverLocation[3];                            // 0x14c
    float CurrentLocation[3];                          // 0x158
    float fCurrentDistance;                            // 0x164
    float fCurrentCoverOffset;                         // 0x168
    CoverLock ResultLock;                              // 0x16c
};

CombatCoverSearch::CombatCoverSearch()
    : SearchData()
    , CoverEdgeArray()
    , CoverEdgeSegmentArray()
    , CoverEdgeLocationArray()
    , CoverKeySet(&DAT_1436d13e4)
    , CoverLocationKeySet(&DAT_1436cfe80)
    , spSearchArea(0)
    , ResultLock()
{
}
}   // namespace f4m_14100a900

// @f4 0x14100ac30
// CombatCoverSearch::~CombatCoverSearch   combatcoverutilities.cpp:922
namespace f4m_14100ac40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
    uint8_t pad7c[0x4];
    Object3* m80; // +0x80
    void* m88; // +0x88
    uint8_t pad90[0x8];
    int m98; // +0x98
    uint8_t pad9c[0x4];
    void* ma0; // +0xa0
    uint8_t pada8[0x8];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    int mc8; // +0xc8
    uint8_t padcc[0xc];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x2f];
    unsigned char m108; // +0x108
    uint8_t pad109[0x37];
    Object2* m140; // +0x140
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d5a3f8[];
void* BSTScatterTableBase_dtor(void*);
void* BSTScatterTableBase_dtor_2(void*);
void CombatObjectBase_dtor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatCoverSearch_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d5a3f8;
    if (apArg1->m140 != 0)
    {
        Object2* value = apArg1->m140;
        long count0 = _InterlockedDecrement((long*)&apArg1->m140->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    BSTScatterTableBase_dtor(&apArg1->m108);
    BSTScatterTableBase_dtor_2(&apArg1->md8);
    if (apArg1->mb8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->mb8);
        apArg1->mc8 = 0;
    }
    BSTArrayBase_dtor(&apArg1->mc8);
    BSTArrayHeapAllocator_dtor(&apArg1->mb8);
    if (apArg1->ma0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ma0);
        apArg1->mb0 = 0;
    }
    BSTArrayBase_dtor(&apArg1->mb0);
    BSTArrayHeapAllocator_dtor(&apArg1->ma0);
    if (apArg1->m88 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m88);
        apArg1->m98 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m98);
    BSTArrayHeapAllocator_dtor(&apArg1->m88);
    if (apArg1->m80 != 0)
    {
        Object3* value14 = apArg1->m80;
        if (_InterlockedDecrement((long*)&apArg1->m80->m8) == 0)
        {
            value14->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m68);
        apArg1->m78 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m78);
    BSTArrayHeapAllocator_dtor(&apArg1->m68);
    CombatObjectBase_dtor(apArg1);
}
}   // namespace f4m_14100ac40

// @f4 0x14100ad80
// CombatCoverSearch::StartedSearch   combatcoverutilities.cpp:973
namespace f4m_14100ad90 {
class DispatchInterface14100ad90_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void CombatCoverSearch_StartedSearch(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x130);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value1 + 0x18) = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface14100ad90_26*>(value2)->Invoke();
    return;
}
}   // namespace f4m_14100ad90

// @f4 0x14100adc0
// CombatCoverSearch::FinishedSearch   combatcoverutilities.cpp:981
namespace f4m_14100add0 {
// Does nothing (an empty override or callback).
void CombatCoverSearch_FinishedSearch()
{
}
}   // namespace f4m_14100add0

// @f4 0x14100add0
// CombatCoverSearch::FinishedPath   combatcoverutilities.cpp:998
namespace f4m_14100ade0 {
class RefCounted_14100ade0 {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

class CombatCoverSearch {
public:
    void FinishedPath();

    uint8_t unk000[0x80];
    RefCounted_14100ade0* held;     // +0x80
    uint8_t unk088[0x130 - 0x88];
    uint64_t unk130;                // +0x130
    uint64_t unk138;                // +0x138
    uint8_t unk140[0x16c - 0x140];
    BSSpinLock lock;                // +0x16c
};

// src: PC_PDB_2019 0x14100ade0
// Clears the current result under the search's lock, then drops the path held at +0x80 and clears +0x138.
void CombatCoverSearch::FinishedPath()
{
    {
        BSAutoLock<BSSpinLock> guard(lock);
        unk130 = 0;
    }
    RefCounted_14100ade0* old = this->held;
    if (old) {
        this->held = 0;
        const long count = _InterlockedDecrement(&old->refCount);
        if (count == 0) {
            old->DeleteThis();
        }
    }
    unk138 = 0;
}
}   // namespace f4m_14100ade0

// @f4 0x14100af50
// CombatCoverSearch::ClearDebugData   combatcoverutilities.cpp:934
namespace f4m_14100af60 {
// Does nothing (an empty override or callback).
void CombatCoverSearch_ClearDebugData()
{
}
}   // namespace f4m_14100af60

// @f4 0x14100b050
// CombatCoverSearch::CalculateCoverRank   combatcoverutilities.cpp:959
namespace f4m_14100b060 {
class Actor;
class CombatAimController;

enum COVER_TYPE {
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6
};

class CombatCoverEdge {
public:
    unsigned int GetDirection(float afOffset, const NiPoint3& arLocation) const; // src: PC_PDB_2019 0x14101e670

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 LeftPoint;
    NiPoint3 RightPoint;
    NiPoint3 Normal;
    NiPoint3 Direction;
    float fLength;
    unsigned int uiKey;
    unsigned short usTriangle;
    unsigned short usEdge;
    uint32_t unk54;
};

class CombatCoverEdgeSegment {
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    short sFlags;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverEdgeLocation {
public:
    unsigned short usCoverEdgeIndex;
    unsigned short usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

class CombatCoverSearch : public NiRefObject {
public:
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation& arCoverEdgeLocation) const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int iSearchFlags;
    float fOptimalMinRange;
    float fOptimalMaxRange;
    float fMaximumMinRange;
    float fMaximumMaxRange;
    float fActorRadius;
    float fActorHighAttackOffset;
    float fActorLowAttackOffset;
    float fActorSpeed;
    unsigned char ucActorMinCoverHeight;
    unsigned char ucActorVeryLowCoverHeight;
    unsigned char ucActorLowCoverHeight;
    unsigned char ucActorLowNarrowCoverHeight;
    unsigned char ucActorMidCoverHeight;
    unsigned char ucActorHighCoverHeight;
    unsigned char ucActorStandCoverHeight;
    unsigned char ucActorCrouchCoverHeight;
    NiPoint3 ActorLocation;
    NiPoint3 ThreatLocation;
    NiPoint3 ThreatAimLocation;
    uint32_t unk64;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
    CombatAimController* spAimController;
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;
};

extern const unsigned int uiCoverRankTypeArrayC_f[]; // uiCoverRankTypeArrayC
extern unsigned int uioffset_2;         // CombatCoverUtilities::GetCoverOffsetDirection uioffset
extern unsigned int DAT_145ad7504;         // CombatCoverUtilities::GetCoverOffsetDirection $S28 guard
extern unsigned int uioffset_f;         // CombatCoverUtilities::GetCoverOffsetEdge uioffset
extern unsigned int DAT_145ad750c;         // CombatCoverUtilities::GetCoverOffsetEdge $S29 guard

// Q14: explicit guard check against DAT_145ad750c/uioffset_f because the shared map does not bind GetCoverOffsetEdge's local static.
static inline bool GetCoverOffsetEdge(float afCoverOffset)
{
    if ((DAT_145ad750c & 1) == 0) {
        DAT_145ad750c |= 1;
        uioffset_f = 0;
    }
    return (reinterpret_cast<const unsigned char*>(&afCoverOffset)[uioffset_f] & 2) != 0;
}

// Q14: explicit guard check against DAT_145ad7504/uioffset_2 because the shared map does not bind GetCoverOffsetDirection's local static.
static inline unsigned int GetCoverOffsetDirectionByteIndex()
{
    if ((DAT_145ad7504 & 1) == 0) {
        DAT_145ad7504 |= 1;
        uioffset_2 = 0;
    }
    return uioffset_2;
}

// Q14: split index lookup from byte read so GetCoverOffsetDirection's uioffset loads before GetDirection and the byte test runs after.
static inline bool MatchesCoverOffsetDirection(const CombatCoverEdge& arCoverEdge, float afCoverOffset, const NiPoint3& arThreatLocation)
{
    unsigned int uiOffset = GetCoverOffsetDirectionByteIndex();
    return arCoverEdge.GetDirection(afCoverOffset, arThreatLocation) == (reinterpret_cast<const unsigned char*>(&afCoverOffset)[uiOffset] & 1u);
}

// src: PC_PDB_2019 0x14100b060
unsigned int CombatCoverSearch::CalculateCoverRank(const CombatCoverEdgeLocation& arCoverEdgeLocation) const
{
    const CombatCoverEdge& rCoverEdge = static_cast<const CombatCoverEdge*>(CoverEdgeArray.data)[arCoverEdgeLocation.usCoverEdgeIndex];
    const CombatCoverEdgeSegment& rCoverEdgeSegment = static_cast<const CombatCoverEdgeSegment*>(CoverEdgeSegmentArray.data)[arCoverEdgeLocation.usCoverEdgeSegmentIndex];
    unsigned int uiRank = uiCoverRankTypeArrayC_f[rCoverEdgeSegment.eCoverType];
    if (rCoverEdgeSegment.eCoverType >= COVER_MID) {
        float fCoverOffset = arCoverEdgeLocation.fCoverOffset;
        if (GetCoverOffsetEdge(fCoverOffset)) {
            uiRank += ((rCoverEdgeSegment.sFlags & 3) != 3 ||
                       MatchesCoverOffsetDirection(rCoverEdge, fCoverOffset, ThreatLocation)) ? 3u : 0u;
        }
    }
    return uiRank;
}
}   // namespace f4m_14100b060

// @f4 0x14100b160
// CombatCoverSearch::ClearSearchResult   combatcoverutilities.cpp:927
namespace f4m_14100b170 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_14100b170
{
    explicit BSAutoLock_14100b170(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_14100b170() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_14100b170
{
    char pad00[0x130];
    void* current;              // 0x130
    char pad138[0x16c - 0x138];
    BSSpinLock lock;            // 0x16c

    void CombatCoverSearch_ClearSearchResult();
};

void Owner_14100b170::CombatCoverSearch_ClearSearchResult()
{
    BSAutoLock_14100b170 guard(&lock);
    current = 0;
}
}   // namespace f4m_14100b170

// @f4 0x14100b1c0
// CombatCoverSearch::SetRequest   combatcoverutilities.cpp:1007
namespace f4m_14100b1d0 {
// CombatCoverSearch_SetRequest: qword setter at far offset 0x138.
// src: reasoned â€” store via byte arithmetic (Q4).
void CombatCoverSearch_SetRequest(void* self, long long v) { *(long long*)((char*)self + 0x138) = v; }
}   // namespace f4m_14100b1d0

// @f4 0x14100b1d0
// CombatCoverSearch::SetSearchArea   combatcoverutilities.cpp:1019
namespace f4m_14100b1e0 {
// An intrusive-refcounted object: vtable pointer at +0x00, refcount at +0x08.
struct RefObj {
    void** vtable;
    volatile long refCount;
};

// Owner whose smart-pointer field lives at +0x140.
struct RefObjOwner {
    unsigned char padding[0x140];
    RefObj* ptr;
};

// CombatCoverSearch_SetSearchArea: replace the owner's referenced object, retaining the new one
// and releasing the old one (disposing it through vtable slot 1 at zero refs).
void CombatCoverSearch_SetSearchArea(RefObjOwner* self, RefObj* newPtr)
{
    RefObj* oldPtr = self->ptr;
    if (oldPtr == newPtr)
        return;

    if (newPtr)
        _InterlockedIncrement(&newPtr->refCount);

    self->ptr = newPtr;

    if (oldPtr)
    {
        if (_InterlockedDecrement(&oldPtr->refCount) == 0)
            ((void (**)(RefObj*))oldPtr->vtable)[1](oldPtr);
    }
}
}   // namespace f4m_14100b1e0

// @f4 0x14100b210
// CombatCoverSearch::CheckSearchArea   combatcoverutilities.cpp:1027
namespace f4m_14100b220 {
struct Tag {};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x138];
    Object4* m138;
    Object3* m140;
    char CombatCoverSearch_CheckSearchArea(Object2* apArg2, Tag);
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct Object3
{
    int8_t pad0[16];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0xc0];
    float mc0;
    uint8_t padc4[0x94];
    void* m158;
};

struct StackObj20
{
    unsigned short m0;
    uint8_t m2;
    unsigned char m3;
    float m4;
    float m8;
    float mc;
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
extern "C" unsigned char CombatPathingSearchArea_CheckLocation(void*, Object2*, float) throw();
extern "C" int BSTArray_ForEach(void*, void*);

char Object::CombatCoverSearch_CheckSearchArea(Object2* apArg2, Tag)
{
    Object3* searchArea = this->m140;
    if (searchArea != 0)
    {
        StackObj20 tmp;
        void* tmp2;
        float value2 = apArg2->m0;
        float value3 = apArg2->m4;
        tmp.m0 = 0;
        float value4 = apArg2->m8;
        tmp.m4 = value2;
        tmp.m8 = value3;
        tmp.m2 = CombatMathUtilities_ShapeT_uiShapeType;
        tmp2 = &tmp;
        tmp.mc = value4;
        tmp.m3 = 0;
        return BSTArray_ForEach(((uint8_t*)searchArea) + 0x10, &tmp2) == 1;
    }
    Object4* request = this->m138;
    if (request != 0)
    {
        void* area = request->m158;
        if (area != 0)
        {
            if (CombatPathingSearchArea_CheckLocation(area, apArg2, request->mc0) == 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_14100b220

// @f4 0x14100b2c0
// CombatCoverSearch::SaveGame   combatcoverutilities.cpp:1047
namespace f4m_14100b2d0 {
extern "C" void CombatObjectT_SaveGame(void* self);
extern "C" void CombatCoverSearchData_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, void* src, uint32_t a, uint32_t b, uint32_t c);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_14100b2d0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x120];
    void* unk130;
    uint8_t unk138[8];
    void* unk140;
    uint8_t unk148[4];
    float unk14c;
    float unk150;
    float unk154;
};

struct Dst_14100b2d0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatCoverSearch_SaveGame(Cls_14100b2d0* self, Dst_14100b2d0* dst)
{
    CombatObjectT_SaveGame(self);
    CombatCoverSearchData_SaveGame(&self->unk10, dst);
    CombatObjectT_Save(dst, self->unk130);
    CombatObjectT_Save(dst, self->unk140);
    BGSSaveGameBuffer_SaveDataEndian(dst, &self->unk148, 4, 4, 0);

    float f0 = self->unk14c;
    float f1 = self->unk150;
    float f2 = self->unk154;

    uint32_t idx = dst->size + 0xc;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    uint8_t* p = dst->data + dst->size;
    *reinterpret_cast<float*>(p) = f0;
    *reinterpret_cast<float*>(p + 4) = f1;
    *reinterpret_cast<float*>(p + 8) = f2;
    dst->size = idx;

    CombatObjectT_Save(dst, nullptr);
}
}   // namespace f4m_14100b2d0

// @f4 0x14100b3a0
// CombatCoverSearch::LoadGame   combatcoverutilities.cpp:1067
namespace f4m_14100b3b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x11f];
    void* m130; // +0x130
    void* m138; // +0x138
    Object3* m140; // +0x140
    unsigned char m148; // +0x148
    uint8_t pad149[0x3];
    unsigned char m14c; // +0x14c
    uint8_t pad14d[0xb];
    float m158; // +0x158
    float m15c; // +0x15c
    float m160; // +0x160
    int m164; // +0x164
    unsigned int m168; // +0x168
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* CombatCoverSearchData_LoadGame(void*, void*);
Object2* CombatObjectT_Load(void*);
void* CombatObjectT_LoadGame(void*, void*);

void CombatCoverSearch_LoadGame(Object* apArg1, void* apArg2)
{
    CombatObjectT_LoadGame(apArg1, apArg2);
    CombatCoverSearchData_LoadGame(&apArg1->m10, apArg2);
    Object2* result3 = (Object2*)CombatObjectT_Load(apArg2);
    apArg1->m130 = result3;
    Object2* result4 = (Object2*)CombatObjectT_Load(apArg2);
    if ((void*)apArg1->m140 != (void*)result4)
    {
        Object3* value6 = apArg1->m140;
        if (result4 != 0)
        {
            void* value5 = apArg1->m140;
            _InterlockedIncrement((long*)&result4->m8);
            value6 = (Object3*)value5;
        }
        apArg1->m140 = (Object3*)result4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1();
            }
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m148, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m14c, 4 + 8, 4);
    apArg1->m158 = NiPoint3_ZERO;
    apArg1->m15c = DAT_145c08da4;
    (&apArg1->m160)[0] = DAT_145c08da8;
    apArg1->m164 = 0;
    apArg1->m168 = 0xff7fffff;
    apArg1->m138 = 0;
    Object2* result8 = (Object2*)CombatObjectT_Load(apArg2);
    if (result8 != 0)
    {
        _InterlockedIncrement((long*)&result8->m8);
        if (_InterlockedDecrement((long*)&result8->m8) == 0)
        {
            result8->vf1();
        }
    }
}
}   // namespace f4m_14100b3b0

// @f4 0x14100b4c0
// CombatCoverSearch::GetObjectType   combatcoverutilities.cpp:150
namespace f4m_14100b4d0 {
extern uint32_t DAT_145ad74c4;
extern const char DAT_142d5a420[];
extern uint32_t DAT_145ad74c0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoverSearch_GetObjectType()
{
    if ((DAT_145ad74c4 & 1) == 0) {
        DAT_145ad74c4 |= 1;
        DAT_145ad74c0 = CombatObjectBase_GenerateClassType(DAT_142d5a420);
    }
    return DAT_145ad74c0;
}
}   // namespace f4m_14100b4d0

// @f4 0x14100b500
// CombatCoverSearchResult::CombatCoverSearchResult   combatcoverutilities.cpp:1096
namespace f4m_14100b510 {
extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};

class CombatCoverSearchResult;

class CombatCoverSearch : public NiRefObject {
public:
    uint8_t pad[0x120];
    CombatCoverSearchResult* result;
    virtual ~CombatCoverSearch();
};
struct SearchRef {
    CombatCoverSearch* p;
    SearchRef(CombatCoverSearch* s) : p(s) { if (s) _InterlockedIncrement(&s->refCount); }
    CombatCoverSearch* operator->() const { return p; }
};
struct Sel { void* p; Sel() : p(0) {} };
class CombatCoverSearchResult : public NiRefObject {
public:
    SearchRef search;
    Sel selected;
    CombatCoverSearchResult(CombatCoverSearch* s);
    virtual ~CombatCoverSearchResult();
};
CombatCoverSearchResult::CombatCoverSearchResult(CombatCoverSearch* s) : search(s) { search->result = this; }
}   // namespace f4m_14100b510

// @f4 0x14100b5f0
// CombatCoverSearchResult::GetResult   combatcoverutilities.cpp:1110
namespace f4m_14100b600 {
typedef volatile long InterlockedLong;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    InterlockedLong m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* oldObject = m_pObject;
        if (oldObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        T* object = other.m_pObject;
        if (oldObject != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatCoverLocation : public NiRefObject
{
};

class CombatCoverSearch : public NiRefObject
{
public:
    uint8_t pad10[0x15c];
    BSSpinLock ResultLock;
};

class CombatObject : public NiRefObject
{
};

class CombatCoverSearchResult : public CombatObject
{
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation);

    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// src: PC_PDB_2019 0x14100b600
bool CombatCoverSearchResult::GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation)
{
    arspCoverLocation = nullptr;
    if (spCoverLocation.m_pObject != nullptr) {
        BSSpinLock* p_ResultLock = &spCoverSearch.m_pObject->ResultLock;
        p_ResultLock->Lock();
        arspCoverLocation = spCoverLocation;
        spCoverLocation = nullptr;
        if (p_ResultLock != nullptr)
            p_ResultLock->Unlock();
    }
    return arspCoverLocation.m_pObject != nullptr;
}
}   // namespace f4m_14100b600

// @f4 0x14100b6d0
// CombatCoverSearchResult::SaveGame   combatcoverutilities.cpp:1126
namespace f4m_14100b6e0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatCoverSearchResult_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u10);
	CombatObjectT_Save(auiArg1, apThis->u18);
}
}   // namespace f4m_14100b6e0

// @f4 0x14100b710
// CombatCoverSearchResult::LoadGame   combatcoverutilities.cpp:1134
namespace f4m_14100b720 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObject {
};

// The result of a cover search.  src: PC_PDB_2019 CombatCoverSearchResult
class CombatCoverSearchResult : public CombatObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// Reads the cover search and the cover location from a save game.  src: PC_PDB_2019 0x14100b720
void CombatCoverSearchResult::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_14100b720

// @f4 0x14100b7a0
// CombatCoverSearchResult::GetObjectType   combatcoverutilities.cpp:151
namespace f4m_14100b7b0 {
extern uint32_t DAT_145ad74cc;
extern const char DAT_142d5a468[];
extern uint32_t DAT_145ad74c8;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoverSearchResult_GetObjectType()
{
    if ((DAT_145ad74cc & 1) == 0) {
        DAT_145ad74cc |= 1;
        DAT_145ad74c8 = CombatObjectBase_GenerateClassType(DAT_142d5a468);
    }
    return DAT_145ad74c8;
}
}   // namespace f4m_14100b7b0

// @f4 0x14100bb40
// CombatCoverLocation::~CombatCoverLocation   combatcoverutilities.cpp:1175
namespace f4m_14100bb50 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0xa4];
	unsigned int uac;
};

extern unsigned __int64 DAT_145ad73f0;
extern void* DAT_142d5a488[];
void CombatCoverMap_UnreserveCover(unsigned __int64, Object*);
void CombatObjectBase_dtor(Object*);

void CombatCoverLocation_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d5a488;
	if (((unsigned char)(apThis->uac >> 0xc) & 1))
	{
	CombatCoverMap_UnreserveCover(DAT_145ad73f0, apThis);
	apThis->uac = apThis->uac & 0xffffefff;
	}
	CombatObjectBase_dtor(apThis);
}
}   // namespace f4m_14100bb50

// @f4 0x14100bd90
// CombatCoverLocation::CheckValid   combatcoverutilities.cpp:1219
namespace f4m_14100bda0 {
bool CombatCoverUtilities_CheckCoverEdge(void* object);

struct FlaggedObject_14100bda0
{
    uint8_t unk00[0xac];
    uint32_t flags;      
};

struct FlaggedObjectWithSub_14100bda0
{
    uint8_t unk00[0x10];
    uint8_t sub[0x9c];   
    uint32_t flags;      
};

bool CombatCoverLocation_CheckValid(FlaggedObjectWithSub_14100bda0* object)
{
    uint32_t flags = object->flags;

    if ((uint8_t)(flags >> 12) & 1)
    {
        if (!((uint8_t)(flags >> 15) & 1))
        {
            if ((uint8_t)(flags >> 9) & 1)
            {
                if (!CombatCoverUtilities_CheckCoverEdge(&object->sub))
                    return false;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14100bda0

// @f4 0x14100bde0
// CombatCoverLocation::ReserveCoverLocation   combatcoverutilities.cpp:1227
namespace f4m_14100bdf0 {
struct CachedObject
{
    uint8_t objectState[0x5c];
    uint32_t objectId;
    uint8_t lookupState[0x4c];
    uint32_t flags;

    bool CombatCoverLocation_ReserveCoverLocation();
};

struct ObjectRegistry;
extern ObjectRegistry* DAT_145ad73f0;
bool CombatCoverMap_ReserveCover(ObjectRegistry* registry, CachedObject* object);

bool CachedObject::CombatCoverLocation_ReserveCoverLocation()
{
    const uint32_t registeredFlag = 0x1000;
    if ((static_cast<uint8_t>(flags >> 12) & 1) == 0)
    {
        bool registered = CombatCoverMap_ReserveCover(DAT_145ad73f0, this);
        if (registered)
            flags |= registeredFlag;
        else
            flags &= ~registeredFlag;
        return registered;
    }
    return true;
}
}   // namespace f4m_14100bdf0

// @f4 0x14100be40
// CombatCoverLocation::UnreserveCoverLocation   combatcoverutilities.cpp:1240
namespace f4m_14100be50 {
extern "C" void* DAT_145ad73f0;
extern "C" void CombatCoverMap_UnreserveCover(void* self, void* obj);

extern "C" void CombatCoverLocation_UnreserveCoverLocation(void* self)
{
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xAC);
    uint32_t bit = (flags >> 0xC) & 1;
    if (static_cast<uint8_t>(bit) != 0) {
        CombatCoverMap_UnreserveCover(DAT_145ad73f0, self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xAC) &= 0xFFFFEFFF;
    }
}
}   // namespace f4m_14100be50

// @f4 0x14100be80
// CombatCoverLocation::SaveGame   combatcoverutilities.cpp:1263
namespace f4m_14100be90 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (CombatCoverEdge)
class CombatCoverEdge
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x58];
};

// src: PC_PDB_2019 (CombatCoverData)
class CombatCoverData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (NiPoint2)
struct NiPoint2
{
    float x, y;
};

// src: PC_PDB_2019 (CombatCoverEdgeSegment)
class CombatCoverEdgeSegment
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        Data.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->SaveDataEndian(&Start, sizeof(Start), sizeof(float), 0);
        apSaveGameBuffer->SaveDataEndian(&End, sizeof(End), sizeof(float), 0);
    }

    CombatCoverData Data;       // 00
    NiPoint2 Start;             // 08
    NiPoint2 End;               // 10
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

enum ACTOR_STANCE
{
};

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    CombatCoverEdge CoverEdge;                  // 10
    CombatCoverEdgeSegment CoverEdgeSegment;    // 68
    NiPoint3 CoverLocation;                     // 80
    NiPoint3 AttackLocation;                    // 8c
    NiPoint3 ThreatLocation;                    // 98
    ActorHandle hActor;                         // a4
    ACTOR_STANCE eActorStance;                  // a8
    CombatFlagsT<int> Flags;                    // ac
    float fCoverOffset;                         // b0
    float fAttackOffset;                        // b4
    uint8_t ucMinHeight;                        // b8
    uint8_t ucMaxHeight;                        // b9
};

// src: PC_PDB_2019 0x14100be90
void CombatCoverLocation::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    CoverEdge.SaveGame(apSaveGameBuffer);
    CoverEdgeSegment.SaveGame(apSaveGameBuffer);
    SaveActor(apSaveGameBuffer, hActor);
    apSaveGameBuffer->Write(CoverLocation);
    apSaveGameBuffer->Write(AttackLocation);
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->SaveDataEndian(&eActorStance, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fCoverOffset);
    apSaveGameBuffer->Write(fAttackOffset);
    apSaveGameBuffer->Write(ucMinHeight);
    apSaveGameBuffer->Write(ucMaxHeight);
}
}   // namespace f4m_14100be90

// @f4 0x14100c120
// CombatCoverLocation::LoadGame   combatcoverutilities.cpp:1283
namespace f4m_14100c130 {
// src: checked FO4 field-buffer reference; complete target component calls, field order and bit12 recomputation independently reconstructed.
struct Buffer{void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};struct Point{float x,y,z;};
struct Member58{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void CombatCoverEdge_LoadGame(Buffer*);};struct Member18{void* first;void* second;void* third;void CombatCoverEdgeSegment_LoadGame(Buffer*);};
struct Flags{union{unsigned value;struct{unsigned low:12;unsigned enabled:1;unsigned high:19;}bits;};bool Enabled()const{return (unsigned char)(value>>12)&1;}void CombatFlagsT_LoadGame_2(Buffer*);};
struct Owner{void* field0;void* field8;Member58 member10;Member18 member68;Point field80,field8c,field98;unsigned fielda4,fielda8;Flags flags;unsigned fieldb0,fieldb4;unsigned char fieldb8,fieldb9;void CombatObjectT_LoadGame(Buffer*);void CombatCoverLocation_LoadGame(Buffer*);};struct Manager{bool CombatCoverMap_ReserveCover(Owner*);};extern Manager* DAT_145ad73f0;
void Owner::CombatCoverLocation_LoadGame(Buffer* b){CombatObjectT_LoadGame(b);member10.CombatCoverEdge_LoadGame(b);member68.CombatCoverEdgeSegment_LoadGame(b);b->BGSLoadGameBuffer_LoadFormID(&fielda4);
b->BGSLoadGameBuffer_LoadDataEndian(&field80,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field8c,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field98,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&fielda8,4,4);flags.CombatFlagsT_LoadGame_2(b);b->BGSLoadGameBuffer_LoadDataEndian(&fieldb0,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&fieldb4,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&fieldb8,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&fieldb9,1,1);if(flags.Enabled()){flags.bits.enabled=0;if(!flags.Enabled()){if(DAT_145ad73f0->CombatCoverMap_ReserveCover(this))flags.value|=0x1000;else flags.value&=~0x1000;}}}
}   // namespace f4m_14100c130

// @f4 0x14100c2a0
// CombatCoverLocation::GetObjectType   combatcoverutilities.cpp:152
namespace f4m_14100c2b0 {
extern uint32_t DAT_145ad74d4;
extern const char DAT_142d5a4b0[];
extern uint32_t DAT_145ad74d0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoverLocation_GetObjectType()
{
    if ((DAT_145ad74d4 & 1) == 0) {
        DAT_145ad74d4 |= 1;
        DAT_145ad74d0 = CombatObjectBase_GenerateClassType(DAT_142d5a4b0);
    }
    return DAT_145ad74d0;
}
}   // namespace f4m_14100c2b0

// @f4 0x14100c360
// CombatCoverUtilities::CheckCoverEdges   combatcoverutilities.cpp:1328
namespace f4m_14100c370 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSIntrusiveRefCounted
{
    long refCount;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;

    bool GetEdgeVertices(uint16_t triangleIndex, int edgeIndex, NiPoint3* first, NiPoint3* second);
    uint16_t GetCoverIndexForEdge(uint16_t triangleIndex, int edgeIndex) const;

    const BSNavmeshTriangle& GetTriangle(uint16_t index) const
    {
        return static_cast<const BSNavmeshTriangle*>(triangles.data)[index];
    }

private:
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

struct BSFastNavmeshTriangleHandle
{
    BSNavmesh* navmesh;
    uint16_t triangleIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriangleHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* navmesh, uint16_t triangleIndex, int edgeIndex) : edgeIndex(edgeIndex)
    {
        this->navmesh = navmesh;
        this->triangleIndex = triangleIndex;
    }

    int edgeIndex;
};

class CombatNavmeshCoverEdge
{
public:
    explicit CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& handle)
        : edge(handle.navmesh, handle.triangleIndex, handle.edgeIndex)
    {
        edge.navmesh->GetEdgeVertices(edge.triangleIndex, edge.edgeIndex, &end, &start);
        const uint16_t index = edge.navmesh->GetCoverIndexForEdge(edge.triangleIndex, edge.edgeIndex);
        coverIndex = index;
        coverKey = (edge.navmesh->GetNavmeshID() << 16) | index;
    }

private:
    NiPoint3 start;
    NiPoint3 end;
    BSFastNavmeshEdgeHandle edge;
    uint32_t coverKey;
    uint16_t coverIndex;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriangleHandle
{
public:
    NiPoint3 position;
};

class CombatCoverSearch
{
public:
    unsigned char precedingMembers[0x158];
    NiPoint3 nodePosition;
};

extern const uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK[3];

class CombatCoverUtilities
{
public:
    static bool CheckCoverEdges(const CombatNavmeshSearchNode& node, CombatCoverSearch* search);

protected:
    static bool CheckCoverEdge(const CombatNavmeshCoverEdge& edge, CombatCoverSearch* search);
};

// src: PC_PDB_2019 0x14100c370
bool CombatCoverUtilities::CheckCoverEdges(const CombatNavmeshSearchNode& node, CombatCoverSearch* search)
{
    search->nodePosition = node.position;
    bool foundCover = false;
    const BSNavmeshTriangle& triangle = node.navmesh->GetTriangle(node.triangleIndex);
    for (unsigned int edgeIndex = 0; edgeIndex < 3; ++edgeIndex) {
        if ((NAVMESH_COVER_EDGE_HAS_COVER_MASK[edgeIndex] & triangle.edgeFlags) > 0) {
            const BSFastNavmeshEdgeHandle handle(node.navmesh, node.triangleIndex, edgeIndex);
            const CombatNavmeshCoverEdge edge(handle);
            if (CheckCoverEdge(edge, search)) {
                foundCover = true;
            }
        }
    }
    return foundCover;
}
}   // namespace f4m_14100c370

// @f4 0x14100c480
// CombatCoverUtilities::CheckCoverLocation   combatcoverutilities.cpp:1449
namespace f4m_14100c490 {
typedef void (code_t)(void*);

struct CombatNavmeshSearchNode
{
    uint8_t pad0[0x20];
    int32_t value_20;
    uint16_t index_24;
};

struct CombatCoverEdgeLocation
{
    uint16_t edgeIndex;
    uint16_t segmentIndex;
    float value;
};

struct CombatCoverEdge
{
    uint8_t pad[0x58];
};

struct CombatCoverEdgeSegment
{
    uint8_t pad[0x18];
};

struct CombatCoverSearch
{
    uint8_t pad0[0x88];
    uint64_t edgeArrayData;
    uint8_t pad90[0x10];
    uint64_t segmentArrayData;
    uint8_t pada8[0x10];
    uint64_t locationArrayData;
    uint8_t padc0[0xa4];
    uint32_t currentDistance;
};

int64_t* CombatCoverUtilities_CheckCoverLocation(CombatCoverEdge* edge, CombatCoverEdgeSegment* segment, float value, CombatCoverSearch* search);
void CombatCoverSearch_SetCoverLocation(CombatCoverSearch* search, void* pLocationPtr);

bool CombatCoverUtilities_CheckCoverLocation_2(CombatNavmeshSearchNode& arNode, CombatCoverSearch* apCoverSearch)
{
    uint32_t uiDistance = *(uint32_t*)&arNode.value_20;
    CombatCoverEdgeLocation* pLocations = (CombatCoverEdgeLocation*)apCoverSearch->locationArrayData;
    CombatCoverEdgeSegment* pSegments = (CombatCoverEdgeSegment*)(&apCoverSearch->segmentArrayData)[0];
    apCoverSearch->currentDistance = uiDistance;
    uint16_t usIndex = arNode.index_24;
    CombatCoverEdgeLocation* pLoc = pLocations + usIndex;
    uint16_t usSegmentIndex = pLoc->segmentIndex;
    float fValue = pLoc->value;
    CombatCoverEdgeSegment* pSegment = pSegments + usSegmentIndex;
    uint16_t usEdgeIndex = (&pLoc->edgeIndex)[0];
    CombatCoverEdge* pEdge = (CombatCoverEdge*)apCoverSearch->edgeArrayData + usEdgeIndex;
    int64_t* pResult = CombatCoverUtilities_CheckCoverLocation(pEdge, pSegment, fValue, apCoverSearch);
    if (pResult)
    {
        int64_t* spLocation = pResult;
        _InterlockedIncrement((long*)((uint8_t*)pResult + 8));
        CombatCoverSearch_SetCoverLocation(apCoverSearch, &spLocation);
        if (_InterlockedDecrement((long*)((uint8_t*)pResult + 8)) == 0)
        {
            (*(code_t**)(*(int64_t*)pResult + 8))(pResult);
        }
    }
    return pResult != 0;
}
}   // namespace f4m_14100c490

// @f4 0x14100cb10
// CombatCoverUtilities::CheckCoverAngle   combatcoverutilities.cpp:2206
namespace f4m_14100cb20 {
extern const float DEG_1_f; // const float DEG_1
extern const float DEG_180_f; // const float DEG_180
extern const float DAT_143720468; // 30.0f
extern const float DAT_143720480; // 60.0f
extern const float DAT_143720498; // 65.0f

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    float GetUnclampedZAngleFromVector() const; // 0x141b8f7d0
};

float GetAngleDelta(float afFrom, float afTo); // 0x1406c7d90

class CombatCoverEdge {
public:
    unsigned char hEdge[24];
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverUtilities {
public:
    // src: PC_PDB_2019 0x14100cb20
    static bool CheckCoverAngle(CombatCoverEdge const& arCoverEdge, NiPoint3 const& arAttackLocation,
                                NiPoint3 const& arThreatLocation, bool abUseEdge, unsigned int auiDirection,
                                float afAngleOffset);
};

bool CombatCoverUtilities::CheckCoverAngle(CombatCoverEdge const& arCoverEdge, NiPoint3 const& arAttackLocation,
                                           NiPoint3 const& arThreatLocation, bool abUseEdge, unsigned int auiDirection,
                                           float afAngleOffset)
{
    NiPoint3 threatVec;
    threatVec.x = arThreatLocation.x - arAttackLocation.x;
    threatVec.y = arThreatLocation.y - arAttackLocation.y;
    threatVec.z = arThreatLocation.z - arAttackLocation.z;

    const float fThreatAngle = threatVec.GetUnclampedZAngleFromVector();
    const float fEdgeAngle = arCoverEdge.Normal.GetUnclampedZAngleFromVector();
    float fDelta = GetAngleDelta(fThreatAngle, fEdgeAngle - DEG_180_f);

    bool bResult;
    if (abUseEdge) {
        if (auiDirection != 0) {
            fDelta = -fDelta;
        }
        const float fMinAngle = DEG_1_f * DAT_143720468;
        const float fMaxAngle = DEG_1_f * DAT_143720480;
        bResult = (fDelta >= afAngleOffset - fMinAngle) && !(fMaxAngle - afAngleOffset < fDelta);
    } else {
        const float fAngle = DAT_143720498 * DEG_1_f;
        bResult = (fDelta >= afAngleOffset - fAngle) && !(fAngle - afAngleOffset < fDelta);
    }
    return bResult;
}
}   // namespace f4m_14100cb20

// @f4 0x14100d3a0
// CombatCoverUtilities::CalculateReservationWidth   combatcoverutilities.cpp:2377
namespace f4m_14100d3b0 {
extern const float DAT_1437201b0;
extern const float DAT_142c49180;

float CombatCoverUtilities_CalculateReservationWidth(float value)
{
    return (DAT_142c49180 * DAT_1437201b0) + value;
}
}   // namespace f4m_14100d3b0

// @f4 0x14100d760
// CombatCoverUtilities::GetCoverHeight   combatcoverutilities.cpp:2410
namespace f4m_14100d770 {
// CombatCoverUtilities_GetCoverHeight: 480 bytes.
// Real name (PC_PDB_2019): CombatCoverUtilities::GetCoverHeight
// Declaration: static void CombatCoverUtilities::GetCoverHeight(CombatCoverEdge const& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight)
// Decorated: ?GetCoverHeight@CombatCoverUtilities@@SAXAEBVCombatCoverEdge@@MMAEAE1@Z
// Locals: spnavmesh
// Original source file: Game/AI/Combat/CombatCoverUtilities.cpp
// Tag it: // src: PC_PDB_2019 0x14100d770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14100d770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14100d770 (name, declaration, CombatCoverEdge layout)

extern float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;      // 1/65535

class BSNavmeshCoverEdge
{
public:
    unsigned short usEdge;      // 0x0
    unsigned short usHeight;    // 0x2 (fraction of 65535)
    unsigned int uiFlags;       // 0x4

    float GetHeight() const { return usHeight * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long iRefCount;    // 0x8

    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const throw();
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
        {
            delete pOld;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const throw();
};

class BSNavmeshEdgeHandle
{
public:
    BSNavmeshInfo* pNavmeshInfo;    // 0x0
    char _pad8[0x10];
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;          // 0x0
    NiPoint3 VertexArray[2];            // 0x18
    NiPoint3 Normal;                    // 0x30
    NiPoint3 EdgeVector;                // 0x3c
    float fLength;                      // 0x48
    unsigned int uiCoverKey;            // 0x4c
    unsigned short usCoverEdgeIndexArray[2]; // 0x50
};

class CombatCoverUtilities
{
public:
    static void GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight);
};

extern unsigned int DAT_1438a55e8;      // cover-edge flags mask
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;     // cover-edge height mask

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

void CombatCoverUtilities::GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight)
{
    arucMinHeight = 0;
    arucMaxHeight = 0;
    float fScale = 1.0f / arCoverEdge.fLength;
    float fStart = fScale * afStartOffset;
    if (!(fStart > 0.0f))
    {
        fStart = 0.0f;
    }
    float fEnd = fScale * afEndOffset;
    if (fEnd >= 1.0f)
    {
        fEnd = 1.0f;
    }
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
    {
        unsigned short usStart = arCoverEdge.usCoverEdgeIndexArray[0];
        while ((spnavmesh->QCoverEdge(usStart).uiFlags & DAT_1438a55e8) && !(spnavmesh->QCoverEdge(usStart).GetHeight() >= fStart))
        {
            ++usStart;
        }
        unsigned short usEnd = usStart;
        while ((spnavmesh->QCoverEdge(usEnd).uiFlags & DAT_1438a55e8) && !(spnavmesh->QCoverEdge(usEnd).GetHeight() >= fEnd))
        {
            ++usEnd;
        }
        arucMinHeight = 0xFF;
        for (unsigned short i = usStart; i <= usEnd; ++i)
        {
            unsigned char ucHeight = *(const unsigned char*)&spnavmesh->QCoverEdge(i).uiFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
            arucMinHeight = Min(arucMinHeight, ucHeight);
            arucMaxHeight = Max(arucMaxHeight, ucHeight);
        }
    }
}
}   // namespace f4m_14100d770

// @f4 0x14100da60
// CombatCoverUtilities::SetCoverOffsetData   combatcoverutilities.cpp:2548
namespace f4m_14100da70 {
extern "C" uint32_t DAT_145ad74fc;
extern "C" uint32_t uioffset_3;

extern "C" void CombatCoverUtilities_SetCoverOffsetData(uint8_t* self, uint8_t value, uint8_t flag)
{
    uint32_t state = DAT_145ad74fc;
    if ((state & 1) == 0) {
        DAT_145ad74fc = state | 1;
        uioffset_3 = 0;
        state = 0;
    } else {
        state = uioffset_3;
    }
    uint8_t* p = self + state;
    *p &= 0xFC;
    uint8_t bits = (flag != 0) ? 2 : 0;
    *p |= bits | value;
}
}   // namespace f4m_14100da70

// @f4 0x14100daa0
// CombatCoverUtilities::GetCoverOffsetDirection   combatcoverutilities.cpp:2558
namespace f4m_14100dab0 {
extern "C" uint32_t DAT_145ad7504;
extern "C" uint32_t uioffset_2;

extern "C" uint32_t CombatCoverUtilities_GetCoverOffsetDirection(float value)
{
    uint32_t flags = DAT_145ad7504;
    if ((flags & 1) == 0) {
        DAT_145ad7504 = flags | 1;
        uioffset_2 = 0;
    }
    uint32_t index = uioffset_2;
    uint8_t byte = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&value) + index);
    return byte & 1;
}
}   // namespace f4m_14100dab0

// @f4 0x14100dae0
// CombatCoverUtilities::GetCoverOffsetEdge   combatcoverutilities.cpp:2568
namespace f4m_14100daf0 {
extern "C" uint32_t DAT_145ad750c;
extern "C" uint32_t uioffset_f;

extern "C" uint32_t CombatCoverUtilities_GetCoverOffsetEdge(float value)
{
    uint32_t flags = DAT_145ad750c;
    if ((flags & 1) == 0) {
        DAT_145ad750c = flags | 1;
        uioffset_f = 0;
    }
    uint32_t index = uioffset_f;
    uint8_t byte = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&value) + index);
    return (byte >> 1) & 1;
}
}   // namespace f4m_14100daf0

// @f4 0x14100dec0
// CombatCoverUtilities::UpdateCoverLocation   combatcoverutilities.cpp:2476
namespace f4m_14100ded0 {
struct CoverPoint {
  float x, y, z;
  CoverPoint &operator=(const CoverPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
struct CoverFrame {
  char basis[0x18];
  CoverPoint origin;
  char axes[0x18];
  CoverPoint direction;
  CoverPoint at(float t) const {
    CoverPoint p = {origin.x + direction.x * t, origin.y + direction.y * t,
                    origin.z + direction.z * t};
    return p;
  }
};
struct CoverSample {
  char header[0x10];
  CoverFrame frame;
  char bounds[0x16];
  unsigned char edges;
  float low, high;
  char span[8];
  CoverPoint first, second;
  char surface[0x10];
  unsigned kind, flags;
  float firstDistance, secondDistance;
  bool isEdge() const {
    switch (kind) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
inline bool usesEndpoints(int value) {
  switch (value) {
  case 2:
  case 3:
    return true;
  default:
    return false;
  }
}
struct CoverRequest {
  unsigned char kind;
  bool enabled, reverse;
};
struct CoverProvider;
struct CoverQuery {
  virtual void query0();
  virtual void query1();
  virtual void query2();
  virtual void query3();
  virtual void query4();
  virtual void query5();
  virtual void query6();
  virtual bool accepts(CoverRequest &, const CoverPoint &);
  char state[0x2c];
  unsigned flags;
};
struct CoverProvider {
  char state[0x22];
  bool enabled;
};
struct CombatContext {
  char state[0x48];
  CoverProvider *provider;
  char environment[0x60];
  CoverQuery *query;
};
struct CombatActor {
  char state[0x134];
  unsigned flags;
  char process[0x1f0];
  CombatContext *context;
};
struct CoverGeometry;
extern CoverGeometry *CombatState_GetTargetLocation(CoverProvider *);
extern float CombatCoverEdge_GetHeadingDelta(const CoverFrame &, const CoverPoint &,
                           CoverGeometry *);
extern float CombatCoverActorUtilities_CalculateActorCoverRadius(CombatActor *);
extern void CombatCoverUtilities_CalculateCoverLocations(CombatActor *, CoverSample *, CoverRequest &,
                          CoverGeometry *, float &, float &, CoverPoint &,
                          CoverPoint &);
extern float DAT_143720510;

void CombatCoverUtilities_UpdateCoverLocation(CombatActor *actor, CoverSample *sample) {
  if ((static_cast<unsigned char>(sample->flags >> 14) & 1) ||
      !sample->isEdge())
    return;
  unsigned posture = (actor->flags >> 11) & 7;
  if (unsigned(posture - 2) <= 3)
    return;
  CombatContext *ctx = actor->context;
  if (!ctx)
    return;
  CoverProvider *provider = ctx->provider;
  if (!provider->enabled || !ctx->query ||
      !(static_cast<unsigned char>(ctx->query->flags >> 7) & 1))
    return;
  CoverRequest request = {static_cast<unsigned char>(sample->kind), true,
                          (sample->flags & 8) == 0};
  CoverGeometry *geometry = CombatState_GetTargetLocation(provider);
  if (usesEndpoints(request.kind)) {
    float sign = request.reverse ? 1.f : -1.f;
    if (!(sign *
              CombatCoverEdge_GetHeadingDelta(sample->frame,
                            sample->isEdge() ? sample->second : sample->first,
                            geometry) >
          0))
      return;
    if (!actor->context->query->accepts(request, sample->second))
      return;
  } else {
    if ((sample->edges & 3) != 3)
      return;
    float distance = CombatCoverActorUtilities_CalculateActorCoverRadius(actor);
    float limit = DAT_143720510;
    limit *= distance;
    if (sample->high - sample->low >= limit)
      return;
    CoverPoint point = sample->frame.at((sample->low + sample->high) * .5f);
    float sign = request.reverse ? 1.f : -1.f;
    if (!(sign * CombatCoverEdge_GetHeadingDelta(sample->frame, point, geometry) > 0))
      return;
    CoverPoint opposite;
    float a = 0, b = 0;
    CombatCoverUtilities_CalculateCoverLocations(actor, sample, request, geometry, a, b, opposite, point);
    if (!actor->context->query->accepts(request, point))
      return;
    sample->first = opposite;
    sample->firstDistance = a;
    sample->second = point;
    sample->secondDistance = b;
  }
  if (request.reverse)
    sample->flags |= 8;
  else
    sample->flags &= ~8u;
}
}   // namespace f4m_14100ded0

// @f4 0x1410107b0
// CombatCoverUtilities::CalculateCoverLocations   combatcoverutilities.cpp:2068
namespace f4m_1410107c0 {
struct CoverPoint {
    float x, y, z;
    CoverPoint() {}
    CoverPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CoverPoint operator*(float scale) const {
        return CoverPoint(x * scale, y * scale, z * scale);
    }
    CoverPoint operator+(const CoverPoint& rhs) const {
        return CoverPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CoverPoint& operator+=(const CoverPoint& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    CoverPoint& operator=(const CoverPoint& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct CoverSlot {
    void* owner;
    unsigned short slot;
    unsigned flags, handle, generation;
    CoverPoint origin, end, normal, tangent;
};
struct CoverEdge {
    unsigned type, key;
    float span;
    CoverPoint direction;
};
struct CoverQuery {
    unsigned handle, flags;
    float settings[4], margin, sideDistance, endDistance, limit;
    unsigned char heightLimits[8];
    float parameters[3];
    CoverPoint origin;
    CoverPoint profile;
};
extern float DAT_1437201e0, DAT_1437201c8, DAT_1437201f8, DAT_143720210;
extern unsigned DAT_145ad750c, uioffset_f, DAT_145ad7504, uioffset_2;
extern float CombatCoverUtilities_CalculateLedgeCoverDistance(const CoverSlot*, float, const CoverPoint*, float);
extern float CombatCoverUtilities_CalculateCoverAttackOffset(const CoverSlot*, const CoverEdge*, CoverPoint*, float,
                           unsigned, float, float, const CoverPoint*);

static bool hasCoverSample(float encoded) {
    unsigned index;
    if (!(DAT_145ad750c & 1)) {
        DAT_145ad750c |= 1;
        uioffset_f = 0;
    }
    index = uioffset_f;
    return (reinterpret_cast<const unsigned char*>(&encoded)[index] & 2) != 0;
}
static unsigned coverSide(float encoded) {
    if (!(DAT_145ad7504 & 1)) {
        DAT_145ad7504 |= 1;
        uioffset_2 = 0;
    }
    return reinterpret_cast<const unsigned char*>(&encoded)[uioffset_2] & 1;
}
// src: reasoned from the cover slot geometry, edge type and paired point outputs
float ComputeCoverSamplePoints(const CoverSlot* slot, const CoverEdge* edge, const CoverQuery* query,
                    float position, CoverPoint& start, CoverPoint& finish) {
    start = slot->origin + slot->tangent * position;
    float margin = (edge->type == 2 ? DAT_1437201e0 : DAT_1437201c8) + query->margin;
    CoverPoint offset = slot->normal * margin;
    start += offset;
    finish = start;
    unsigned edgeType = edge->type;
    float result = -FLT_MAX;
    if (edgeType == 1) {
        float distance = CombatCoverUtilities_CalculateLedgeCoverDistance(slot, position, &query->profile,
                                       static_cast<float>(query->heightLimits[7]));
        if (!(distance >= margin + DAT_1437201f8)) {
            start += slot->normal * DAT_1437201f8;
            result = position;
        } else if (!(DAT_143720210 * distance >= margin + DAT_1437201f8)) {
            start += (slot->normal * distance) * DAT_143720210;
            finish = start;
        } else {
            result = FLT_MAX;
        }
    } else if (hasCoverSample(position)) {
        float baseMargin = query->margin;
        float sideLimit = edgeType == 6 ? query->sideDistance : query->endDistance;
        unsigned side = coverSide(position);
        result = CombatCoverUtilities_CalculateCoverAttackOffset(slot, edge, &start, position, side,
                               sideLimit, baseMargin, &query->origin);
        finish = (slot->origin + slot->tangent * result) + offset;
    }
    return result;
}
}   // namespace f4m_1410107c0

// @f4 0x141010c10
// CombatCoverUtilities::CheckThreatLOS   combatcoverutilities.cpp:2249
namespace f4m_141010c20 {
extern float DAT_142d5b3c8;

template <class T>
struct BSTArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" bool CombatUtilities_CheckNavmeshLineOfSight(BSPathingLocation& arLocation, const NiPoint3& arTarget);

struct CombatCoverUtilities
{
    static bool CheckThreatLOS(BSPathingLocation& arCoverLocation, const BSTArray<NiPoint3>& arThreatArray);
};

// src: PC_PDB_2019 0x141010c20
bool CombatCoverUtilities::CheckThreatLOS(BSPathingLocation& arCoverLocation, const BSTArray<NiPoint3>& arThreatArray)
{
    unsigned int index = 0;
    bool result = false;
    if (arThreatArray.size > index)
    {
        float maxDistSq = DAT_142d5b3c8;
        do
        {
            const NiPoint3& threat = arThreatArray.data[index];
            float dx = threat.x - arCoverLocation.Location.x;
            float dy = threat.y - arCoverLocation.Location.y;
            float dz = threat.z - arCoverLocation.Location.z;
            dx = dx * dx;
            dy = dy * dy;
            dz = dz * dz;
            float distSq = dy + dx + dz;
            if (!(distSq >= maxDistSq) && CombatUtilities_CheckNavmeshLineOfSight(arCoverLocation, threat))
            {
                result = true;
                break;
            }
            ++index;
        } while (index < arThreatArray.size);
    }
    return result;
}
}   // namespace f4m_141010c20

// @f4 0x1410110a0
// CombatCoverActorUtilities::CalculateActorCoverRadius   combatcoverutilities.cpp:2712
namespace f4m_1410110b0 {
extern const float DAT_142c4b1a0;

struct RangeSource {
    float Actor_GetWidth();
    float Actor_GetForwardLength();
    float CombatCoverActorUtilities_CalculateActorCoverRadius();
};

// The larger of the base value and the scaled secondary value.
float RangeSource::CombatCoverActorUtilities_CalculateActorCoverRadius() {
    float base = Actor_GetForwardLength();
    float scaled = Actor_GetWidth() * DAT_142c4b1a0;
    return scaled > base ? scaled : base;
}
}   // namespace f4m_1410110b0

// @f4 0x1410110e0
// CombatCoverActorUtilities::IsActorUsingCover   combatcoverutilities.cpp:2720
namespace f4m_1410110f0 {
struct Object;
struct Type1_328;

struct Object
{
	char pad00[0x328];
	Type1_328* p328;
};

struct Type1_328
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern char CombatCurrentCoverLocationKey_f[];
unsigned char CombatBlackboard_HasData(unsigned __int64, void*);

unsigned char CombatCoverActorUtilities_IsActorUsingCover(Object* apThis)
{
	Type1_328* v0 = apThis->p328;
	if (v0)
	{
	unsigned char r0 = CombatBlackboard_HasData(v0->u58, CombatCurrentCoverLocationKey_f);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1410110f0

// @f4 0x141011120
// CombatCoverActorUtilities::GetCoverType   combatcoverutilities.cpp:2728
namespace f4m_141011130 {
void* CombatCoverActorUtilities_GetCoverLocation(void);
void CombatCoverLocation_QCoverType(void*);

void CombatCoverActorUtilities_GetCoverType(void)
{
    void* result = CombatCoverActorUtilities_GetCoverLocation();
    if (result != 0)
    {
        CombatCoverLocation_QCoverType(result);
    }
}
}   // namespace f4m_141011130

// @f4 0x1410114d0
// CombatCoverActorUtilities::CheckCoverSafe   combatcoverutilities.cpp:2785
namespace f4m_1410114e0 {
enum ACTOR_STANCE : int {};
enum COVER_TYPE : int {};

class ActorStance {
public:
    ActorStance(unsigned char aucStance, unsigned char aucStanceModifier, bool abMirrored)
        : ucStance(aucStance), ucStanceModifier(aucStanceModifier), bMirrored(abMirrored) {}

    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

class Actor {
public:
    ActorStance GetFullStance() const;
    bool CanSneak() const;
    float GetSneakHeight(bool abIgnoreSneakState) const;
    float GetHeight() const;
};

template <class T>
class CombatFlagsT {
public:
    bool IsFlagSet(unsigned int auiBit) const { return ((static_cast<unsigned int>(Flags) >> auiBit) & 1) != 0; }

    T Flags;
};

class CombatCoverData {
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    CombatFlagsT<short> Flags;
};

class CombatCoverEdgeSegment : public CombatCoverData {
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverEdge {
public:
    void* hEdge[3];
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatObject {
public:
    virtual ~CombatObject();
    unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
    CombatCoverEdge CoverEdge;
    CombatCoverEdgeSegment CoverEdgeSegment;
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
    NiPoint3 ThreatLocation;
    unsigned int hActor;
    ACTOR_STANCE eActorStance;
    CombatFlagsT<int> Flags;
    float fCoverOffset;
    float fAttackOffset;
    unsigned char ucMinHeight;
    unsigned char ucMaxHeight;

    const NiPoint3& QStanceLocation() const
    {
        switch (eActorStance) {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment, const NiPoint3& arLocation,
        unsigned int auiSide, const NiPoint3& arThreatLocation);
    static bool CheckCoverAngle(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arThreatLocation,
        bool abStanding, unsigned int auiSide, float afAngle);
    static bool CheckLedgeCover(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arThreatLocation,
        float afHeight);
};

extern const float DEG_1_f;  // DEG_1
extern const float DAT_1437202d0;
extern const float DAT_1437202b8;
extern const float DAT_143720228;
extern const float DAT_142c48d60;

namespace CombatCoverActorUtilities {

bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatLocation);

// src: PC_PDB_2019 0x1410114e0
bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatLocation)
{
    bool bSafe = true;
    ActorStance coverStance = apCoverLocation->Flags.IsFlagSet(13)
        ? apActor->GetFullStance()
        : ActorStance((unsigned char)apCoverLocation->eActorStance, 1, apCoverLocation->Flags.IsFlagSet(3));

    if ((!apCoverLocation->Flags.IsFlagSet(10) || !apCoverLocation->CoverEdgeSegment.Flags.IsFlagSet(2))
        && !CombatCoverUtilities::CheckCover(apCoverLocation->CoverEdge, apCoverLocation->CoverEdgeSegment,
               apCoverLocation->QStanceLocation(), !coverStance.bMirrored, arThreatLocation)) {
        bSafe = false;
    } else if (apCoverLocation->CoverEdgeSegment.Flags.IsFlagSet(2)
        && !CombatCoverUtilities::CheckCoverAngle(apCoverLocation->CoverEdge, apCoverLocation->AttackLocation,
               arThreatLocation, coverStance.ucStance >= 4, !coverStance.bMirrored,
               (apCoverLocation->Flags.IsFlagSet(10) ? DAT_1437202d0 : DAT_1437202b8) * DEG_1_f)) {
        bSafe = false;
    } else if (apCoverLocation->Flags.IsFlagSet(1)) {
        const float height = apActor->CanSneak() ? apActor->GetSneakHeight(false) : apActor->GetHeight();
        const unsigned int uiFlags = apCoverLocation->Flags.Flags;
        const float ledgeHeight = (((uiFlags >> 10) & 1) ? DAT_143720228 : DAT_142c48d60) * height;
        if (!CombatCoverUtilities::CheckLedgeCover(apCoverLocation->CoverEdge, apCoverLocation->QStanceLocation(),
                arThreatLocation, ledgeHeight) != ((unsigned char)(uiFlags >> 10) & 1))
            bSafe = false;
    }
    return bSafe;
}

}
}   // namespace f4m_1410114e0

// @f4 0x141011910
// CombatCoverActorUtilities::StartAttackFromCover   combatcoverutilities.cpp:2835
namespace f4m_141011920 {
struct Object {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    uint32_t unk130;
    uint32_t flags134;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    uint32_t unk438;
    uint32_t flags43c;
};

bool CombatAnimation_Execute(Object* self, uint32_t id, uint32_t value) throw();

bool CombatCoverActorUtilities_StartAttackFromCover(Object* self)
{
    uint32_t flags = self->flags134;
    if (((flags >> 11) & 7) - 2 <= 3) {
        if ((((flags >> 14) & 0xf) - 6 & 0xfffffffd) != 0) {
            float zero = 0.0f;
            if (!CombatAnimation_Execute(self, 0x15, *(uint32_t*)&zero))
                return false;
        }
        self->flags43c &= 0xffefffff;
    }
    return true;
}
}   // namespace f4m_141011920

// @f4 0x141011980
// CombatCoverActorUtilities::StopAttackFromCover   combatcoverutilities.cpp:2851
namespace f4m_141011990 {
extern uint32_t BGSEquipIndex_INVALID;

struct Actor_141011990
{
    char pad000[0x134];
    volatile uint32_t flags134;
    char pad138[0x43c - 0x138];
    volatile uint32_t flags43c;
};

void Actor_StopAttack(Actor_141011990* self, uint32_t v) throw();
void CombatAnimation_Execute(Actor_141011990* self, uint32_t id, uint32_t v) throw();

void CombatCoverActorUtilities_StopAttackFromCover(Actor_141011990* self)
{
    if (((self->flags134 >> 11) & 7) - 2 <= 3)
    {
        self->flags43c |= 0x100000;
        if ((((self->flags134 >> 14) & 0xf) - 6 & 0xfffffffd) == 0)
        {
            Actor_StopAttack(self, BGSEquipIndex_INVALID);
            union { float f; uint32_t u; } zero;
            zero.f = 0.0f;
            CombatAnimation_Execute(self, 0x16, zero.u);
        }
    }
}
}   // namespace f4m_141011990

// @f4 0x141011a00
// CombatCoverActorUtilities::DodgeBehindCover   combatcoverutilities.cpp:2870
namespace f4m_141011a10 {
extern uint32_t BGSEquipIndex_INVALID;

// A float passed in an integer register (a one-member struct).
struct FUN_141011a10_Value
{
    float value;
};

// A flag word set through its own member.
struct FUN_141011a10_Flags
{
    uint32_t bits;
    void Set(uint32_t flag) { bits |= flag; }
};

// Reasoned: an actor whose state bits at 0x134 gate the update.
struct FUN_141011a10_Actor
{
    void Actor_StopAttack(uint32_t value);
    bool CombatAnimation_Execute(int32_t id, FUN_141011a10_Value value);
    bool CombatCoverActorUtilities_DodgeBehindCover();

    uint8_t  unk000[0x134];
    uint32_t unk134Low : 11;  // 0x134
    uint32_t state     : 3;   // bits 11-13
    uint32_t mode      : 4;   // bits 14-17
    uint32_t unk134High : 14;
    uint8_t  unk138[0x304];
    FUN_141011a10_Flags flags43C; // 0x43c
};

bool FUN_141011a10_Actor::CombatCoverActorUtilities_DodgeBehindCover()
{
    if (state - 2u <= 3)
    {
        flags43C.Set(0x100000);
        if (mode == 6 || mode == 8)
        {
            Actor_StopAttack(BGSEquipIndex_INVALID);
            FUN_141011a10_Value zero = { 0.0f };
            return CombatAnimation_Execute(0x1f, zero);
        }
    }
    return false;
}
}   // namespace f4m_141011a10

// @f4 0x141011a80
// CombatCoverActorUtilities::SetCoverAimAngles   combatcoverutilities.cpp:2893
namespace f4m_141011a90 {
// What the animation graph currently reports for the actor's aim (returned by value).
struct AimGraphState {
    uint8_t mode;
    bool unk01;
    bool flipped;
};

// A handle returned by value from the actor's process.
struct ObjectHandle {
    ObjectHandle();

    uint32_t value;
};

// The offsets the aim update reads.
struct AimData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint16_t unk6c;
    int16_t aimFlags;
    uint64_t unk70;
    float offsets[2];
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    float baseOffset;
    float centre;

    bool UsesOffsets() const { return (static_cast<uint32_t>(aimFlags) >> 2) & 1; }
};

struct Actor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134Low : 11;
    uint32_t aimMode : 3;
    uint32_t unk134High : 18;

    AimGraphState Actor_GetFullStance();
    ObjectHandle Actor_GetRangedWeaponEquipIndex();
    void CombatCoverActorUtilities_SetCoverAimAngles(AimData* data);
};

float Actor_GetRadius(Actor* actor);
float Actor_GetFireLocationHorizontalOffset(Actor* actor, ObjectHandle handle, const AimGraphState* state);
float CombatAIFormulas_Interpolate(float value, float inMin, float inMid, float inMax, float outMin, float outMid, float outMax);
void Actor_SetMaximumAimHeadingAngles(Actor* actor, float first, float second);

// Pushes the actor's aim angles to its animation graph: fixed values in modes 2 and 3, and in modes 4 and 5 the
// aim offset remapped into the graph's range (the two angles swap places when the graph reports the aim flipped).
void Actor::CombatCoverActorUtilities_SetCoverAimAngles(AimData* data)
{
    uint32_t mode = aimMode;
    if (mode < 2 || mode > 5) {
        return;
    }
    if (mode >= 4) {
        AimGraphState state = Actor_GetFullStance();
        float limit = Actor_GetRadius(this);
        float offset;
        if (data->UsesOffsets()) {
            offset = data->offsets[state.flipped ? 0 : 1];
            offset -= Actor_GetFireLocationHorizontalOffset(this, Actor_GetRangedWeaponEquipIndex(), &state);
        } else {
            offset = data->baseOffset;
        }
        float delta;
        if (state.flipped) {
            delta = offset - data->centre;
        } else {
            delta = data->centre - offset;
        }
        float angle = CombatAIFormulas_Interpolate(delta, -limit, 0.0f, limit, -30.0f, 10.0f, 30.0f);
        Actor_SetMaximumAimHeadingAngles(this, state.flipped ? 60.0f : angle, state.flipped ? angle : 60.0f);
    } else {
        Actor_SetMaximumAimHeadingAngles(this, 65.0f, 65.0f);
    }
}
}   // namespace f4m_141011a90

// @f4 0x141011ec0
// CombatCoverActorUtilities::StartMantleAnimation   combatcoverutilities.cpp:2968
namespace f4m_141011ed0 {
class Actor;
enum ACTOR_STANCE { kStance_Normal = 0 };

namespace ActionInput
{
	struct Data
	{
		Data() { bytes[0] = bytes[1] = bytes[2] = bytes[3] = 0; }
		uint8_t bytes[4];
	};
}

class CombatAnimation
{
public:
	enum ANIM { kMantle = 0x1C };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data akData);
};

class CombatCoverLocation
{
public:
	float GetCoverWorldHeight() const;
};

class IAnimationGraphManagerHolder
{
public:
	bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

class AIProcess
{
public:
	bool CombatController_ChangeStance(uint32_t auiFlag);
};

extern const BSFixedString FixedStrings_strMantleHeight;  // mantle height graph variable
extern const BSFixedString FixedStrings_strMantleDistance;  // second mantle graph variable

class Actor
{
public:
	void SetStance(ACTOR_STANCE aeStance);

	uint8_t unk000[0x48];
	IAnimationGraphManagerHolder animGraphHolder;  // 48
	uint8_t unk49[0x8F];
	float fLocationZ;                              // D8
	uint8_t unkDC[0x24C];
	AIProcess* currentProcess;                     // 328
};

namespace CombatCoverActorUtilities
{
	bool StartMantleAnimation(Actor& arActor, const CombatCoverLocation* apCoverLocation);

	// src: PC_PDB_2019 0x141011ed0
	bool StartMantleAnimation(Actor& arActor, const CombatCoverLocation* apCoverLocation)
	{
		if (!arActor.currentProcess)
			return false;
		ActionInput::Data kData;
		if (CombatAnimation::Execute(&arActor, CombatAnimation::kMantle, kData)) {
			const float fHeight = apCoverLocation ? apCoverLocation->GetCoverWorldHeight() - arActor.fLocationZ : 0.0f;
			arActor.animGraphHolder.SetGraphVariable(FixedStrings_strMantleHeight, fHeight);
			arActor.animGraphHolder.SetGraphVariable(FixedStrings_strMantleDistance, 0.0f);
			if (arActor.currentProcess->CombatController_ChangeStance(1))
				arActor.SetStance(kStance_Normal);
			return true;
		}
		return false;
	}
}
}   // namespace f4m_141011ed0

// @f4 0x141011f80
// CombatCoverActorUtilities::SetupMantleAnimationData   combatcoverutilities.cpp:2988
namespace f4m_141011f90 {
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
};

extern char FixedStrings_strMantleHeight[];
extern char FixedStrings_strMantleDistance[];
void IAnimationGraphManagerHolder_SetGraphVariable(void*, void*, float);

void CombatCoverActorUtilities_SetupMantleAnimationData(Object* apThis, float afArg1, float afArg2)
{
	IAnimationGraphManagerHolder_SetGraphVariable(&apThis->k48, FixedStrings_strMantleHeight, afArg1);
	IAnimationGraphManagerHolder_SetGraphVariable(&apThis->k48, FixedStrings_strMantleDistance, afArg2);
}
}   // namespace f4m_141011f90

// @f4 0x141011fd0
// CombatPathingGoalPolicyFindCover::IsGoal   combatcoverutilities.cpp:3001
namespace f4m_141011fe0 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

class BSNavmesh;
struct BSFastNavmeshTriangleHandle {
    BSNavmesh* navmesh;
    uint16_t triangleIndex;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriangleHandle {
public:
    enum TYPE : uint8_t { kTriangle, kCoverEdges, kCoverLocation };

    NiPoint3 position;
    unsigned char searchData[0xa];
    TYPE type;
};

struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;
template <class Node, class Edge> class AStarNode;
template <class T, unsigned int Capacity> class BSTSmallArray;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CoverSearchNode;

class CombatNavmeshSearch {
public:
    virtual ~CombatNavmeshSearch();
    virtual bool GetNodeConnections(const CoverSearchNode*, BSTSmallArray<CoverSearchNode*, 3>&);
    virtual bool IsGoalNode(const CoverSearchNode*);
    virtual CoverSearchNode* AddStartNode(const BSFastNavmeshTriLocation&, float);
    virtual void AddStartNodes();
    virtual CoverSearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, CoverSearchNode*, float);
    virtual CoverSearchNode* AddGoalNode(CoverSearchNode&, const NiPoint3&, uint16_t);

    unsigned char searchData[0x110];
    CoverSearchNode* currentNode;
};

class CombatCoverEdge {
public:
    NiPoint3 GetPosition(float distance) const { return start + direction * distance; }

    unsigned char edgeData[0x18];
    NiPoint3 start;
    NiPoint3 end;
    unsigned char navmeshData[0xc];
    NiPoint3 direction;
    unsigned char coverData[0x10];
};

class CombatCoverEdgeLocation {
public:
    uint16_t edgeIndex;
    uint16_t segmentIndex;
    float distance;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(this->data); }
};

class CombatCoverEdgeSegmentArray : public BSTArray<unsigned char> {};
class CombatCoverSearch {
public:
    const CombatCoverEdge* GetCoverEdges() const { return coverEdges.GetData(); }
    const CombatCoverEdgeLocation* GetCoverEdgeLocations() const { return coverLocations.GetData(); }

    unsigned char searchData[0x88];
    BSTArray<CombatCoverEdge> coverEdges;
    CombatCoverEdgeSegmentArray coverSegments;
    BSTArray<CombatCoverEdgeLocation> coverLocations;
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatNavmeshSearchNode&, CombatCoverSearch*);
    static bool CheckCoverEdges(const CombatNavmeshSearchNode&, CombatCoverSearch*);
    static bool CheckCoverLocation(const CombatNavmeshSearchNode&, CombatCoverSearch*);
};

class CombatPathingGoalPolicy {
public:
    enum RESULT { kNotGoal, kGoal, kPartialGoal, kRequeue, kAddedGoals };
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& node) const;
private:
    CombatNavmeshSearch* navmeshSearch;
    CombatCoverSearch* coverSearch;
};

// src: PC_PDB_2019 0x141011fe0
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindCover::IsGoal(const CombatNavmeshSearchNode& node) const {
    RESULT result = kNotGoal;
    switch (node.type) {
    case CombatNavmeshSearchNode::kTriangle:
        result = CombatCoverUtilities::CheckCover(node, coverSearch) ? kRequeue : kNotGoal;
        break;
    case CombatNavmeshSearchNode::kCoverEdges: {
        const unsigned int previousCount = coverSearch->coverLocations.size;
        if (CombatCoverUtilities::CheckCoverEdges(node, coverSearch)) {
            for (unsigned int locationIndex = previousCount; locationIndex < coverSearch->coverLocations.size; ++locationIndex) {
                CombatNavmeshSearch& navSearch = *navmeshSearch;
                const CombatCoverEdgeLocation* location = coverSearch->GetCoverEdgeLocations() + locationIndex;
                const uint16_t edgeIndex = location->edgeIndex;
                const float distance = location->distance;
                const NiPoint3 position = coverSearch->GetCoverEdges()[edgeIndex].GetPosition(distance);
                navSearch.AddGoalNode(*navSearch.currentNode, position, static_cast<uint16_t>(locationIndex));
            }
            result = kAddedGoals;
        }
        break;
    }
    case CombatNavmeshSearchNode::kCoverLocation:
        result = CombatCoverUtilities::CheckCoverLocation(node, coverSearch) ? kGoal : kNotGoal;
        break;
    }
    return result;
}
}   // namespace f4m_141011fe0

// @f4 0x141012130
// CombatPathingGoalPolicyFindCover::GetGoalHeuristic   combatcoverutilities.cpp:3036
namespace f4m_141012140 {
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty;
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult;

class CombatCoverEdgeLocation
{
public:
    unsigned short usCoverEdgeIndex;
    unsigned short usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

class CombatNavmeshSearchNode
{
public:
    uint64_t BaseLocationData[4];
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

template <class Node, class Link>
struct AStarNode
{
    float fCost;
    float fHeuristic;
};

class CombatCoverSearch
{
public:
    uint64_t SearchStateData[23];
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;

    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation& arLocation) const;
};

class CombatNavmeshSearch
{
public:
    uint64_t NavmeshSearchData[35];
    AStarNode<CombatNavmeshSearchNode, void>* pLastSearchedNode;
};

class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x141012140
float CombatPathingGoalPolicyFindCover::GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const
{
    float fResult = 0.0f;
    switch (arNode.ucGoalIndex + 1)
    {
    case 1:
        fResult = pSearch->pLastSearchedNode->fHeuristic;
        break;
    case 2:
    {
        fResult = GetHeuristic(arNode);
        if (fResult > 0.0f)
        {
            fResult = fResult * fCombatCoverGoalHeuristicOutsideRangeMult.uValue.f +
                fCombatCoverGoalHeuristicOutsideRangePenalty.uValue.f;
        }
        const CombatCoverEdgeLocation* pLocations =
            static_cast<const CombatCoverEdgeLocation*>(spCoverSearch->CoverEdgeLocationArray.data);
        unsigned int uiRank = spCoverSearch->CalculateCoverRank(*(pLocations + arNode.usUserData));
        fResult += static_cast<float>(6 - uiRank) * fCombatCoverGoalHeuristicCoverRankMult.uValue.f;
        break;
    }
    }
    return fResult;
}
}   // namespace f4m_141012140

// @f4 0x141012290
// CombatPathingGoalPolicyFindCover::SaveGame   combatcoverutilities.cpp:3068
namespace f4m_1410122a0 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void CombatObjectT_Save(unsigned __int64, void*);
void CombatPathingGoalPolicyFindCover_SaveGame(Obj* self, unsigned __int64 a) { CombatObjectT_Save(a, self->m_v); }
}   // namespace f4m_1410122a0

// @f4 0x1410122b0
// CombatPathingGoalPolicyFindCover::LoadGame   combatcoverutilities.cpp:3077
namespace f4m_1410122c0 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefHolder_1410122c0
{
    uint64_t unk00;
    RefCountedObject* object;
};

RefCountedObject* CombatObjectT_Load(void* source);

void CombatPathingGoalPolicyFindCover_LoadGame(RefHolder_1410122c0* holder, void* source)
{
    RefCountedObject* incoming = CombatObjectT_Load(source);
    RefCountedObject* previous = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_1410122c0

// @f4 0x141012340
// CombatEnterCoverPathController::CombatEnterCoverPathController   combatcoverutilities.cpp:3099
namespace f4m_141012350 {
extern long NiRefObject_ms_uiObjects;
extern float DAT_1437207e0, DAT_143720840, DAT_143720858, DAT_143720870;

// src: RTTI
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

class CombatObject : public NiRefObject {};
class CombatCoverLocation : public CombatObject {};
class CombatAimController : public NiRefObject {};
class CombatPathingTweener : public NiRefObject {};
class CombatPathController : public NiRefObject {
public:
    CombatPathController() {}
    virtual ~CombatPathController();
    NiPointer<NiRefObject> spUnk10;
};
// src: RTTI
class CombatEnterCoverPathController : public CombatPathController {
public:
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
    virtual ~CombatEnterCoverPathController();

    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x18
    NiPointer<CombatAimController> spDisableAimController;  // 0x20
    NiPointer<CombatPathingTweener> spTweener;          // 0x28
    float fEnterCoverDistance;      // 0x30
    float fEnterCoverTweenTime;     // 0x34
    float fCoverSprintDistanceMin;  // 0x38
    float fCoverSprintDistanceMax;  // 0x3c
};

// src: PC_PDB_2019 0x141012350
CombatEnterCoverPathController::CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax)
    : spCoverLocation(apCoverLocation),
      fEnterCoverDistance(afEnterCoverDistance >= 0.0f ? afEnterCoverDistance : DAT_1437207e0),
      fEnterCoverTweenTime(afEnterCoverTweenTime >= 0.0f ? afEnterCoverTweenTime : DAT_143720840),
      fCoverSprintDistanceMin(afCoverSprintDistanceMin >= 0.0f ? afCoverSprintDistanceMin : DAT_143720858),
      fCoverSprintDistanceMax(afCoverSprintDistanceMax >= 0.0f ? afCoverSprintDistanceMax : DAT_143720870)
{
}
}   // namespace f4m_141012350

// @f4 0x1410123f0
// CombatEnterCoverPathController::Start   combatcoverutilities.cpp:3109
namespace f4m_141012400 {
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
template <class T, class U> class BSPointerHandle { public: unsigned int h; };
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiPoint3 { public: float x, y, z; NiPoint3() {} NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject RefObj;
    char pad2[0xd0 - 0x30];
    NiPoint3 Location;   // 0xd0
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer
{
public:
    T* p;
    char spare[8];
    NiPointer() : p(0) {}
    void Release() { if (p) p->RefObj.DecRefCount(); }
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& h, NiPointer<Actor>& out);

class CombatCoverLocation
{
public:
    char pad[0x80];
    NiPoint3 Primary;     // 0x80
    NiPoint3 Secondary;   // 0x8c
    char pad2[0xa8 - 0x98];
    int eType;            // 0xa8
    __forceinline const NiPoint3& GetLocation() const
    {
        switch (eType) {
        case 2: case 3: case 4: case 5: return Secondary;
        default: return Primary;
        }
    }
};

class CombatPathController
{
public:
    char pad[0x13a];
    bool bFailed;   // 0x13a
};

class CombatPath
{
public:
    virtual void v0();
    char padBase[8];
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual CombatPathController* GetPathController();   // slot 17
    ActorHandle hActor;   // 0x10
};

extern "C" float CombatUtilities_CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
extern "C" float CombatPath_CalculateSpeed(Actor* apActor, int aeSpeed);
extern "C" bool CombatUtilities_CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStart, NiPoint3& arEnd, float afSpeed, float afTolerance);
class CombatEnterCoverPathController;
extern "C" bool CombatEnterCoverPathController_EnterCoverLocation(CombatEnterCoverPathController* apSelf, Actor* apActor, CombatPath* apPath);
extern const float DAT_142c4b1f0;

class CombatEnterCoverPathController
{
public:
    virtual void v0();
    char pad[0x10];
    CombatCoverLocation* spCoverLocation;   // 0x18
    char pad1[0x10];
    float fEnterCoverDistance;              // 0x30
    virtual void Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141012400
void CombatEnterCoverPathController::Start(CombatPath* apPath)
{
    NiPointer<Actor> spactor;
    ActorHandle hActor = apPath->hActor;
    BSPointerHandleManagerInterface_GetSmartPointer(hActor, spactor);
    Actor* pActor = spactor.p;
    if (pActor) {
        NiPoint3 coverLocation(spCoverLocation->GetLocation());
        bool bEntered = false;
        switch (spCoverLocation->eType) {
        case 2: case 3: case 4: case 5: {
            float fDistanceSq = CombatUtilities_CalculateDistanceSquared(pActor, spCoverLocation->GetLocation());
            if (!(fDistanceSq >= fEnterCoverDistance * fEnterCoverDistance)) {
                if (CombatUtilities_CheckStraightPath(pActor, pActor->Location, coverLocation, CombatPath_CalculateSpeed(pActor, 5), DAT_142c4b1f0)) {
                    CombatEnterCoverPathController_EnterCoverLocation(this, pActor, apPath);
                    bEntered = true;
                }
            }
            break;
        }
        default: break;
        }
        if (!bEntered)
            apPath->GetPathController()->bFailed = true;
        pActor->RefObj.DecRefCount();
    }
}

static_assert(sizeof(CombatCoverLocation) == 0xac, "size");
}   // namespace f4m_141012400

// @f4 0x141012870
// CombatEnterCoverPathController::Finish   combatcoverutilities.cpp:3187
namespace f4m_141012880 {
typedef uint64_t code_t(...);

uint64_t BSPointerHandleManagerInterface_GetSmartPointer(uint64_t, uint64_t);
void CombatCoverActorUtilities_SetCoverAimAngles(int64_t, int64_t);
bool CombatEnterCoverPathController_EnterCoverLocation(int64_t a1,uint64_t a2,uint64_t a3);

void CombatEnterCoverPathController_Finish(int64_t a1,int64_t a2)
{
  uint32_t *pu2;
  int i3;
  int64_t l4;
  char c5;
  uint32_t h10 [2];
  uint64_t s18 [2];
  int64_t path = a2;

  h10[0] = *(uint32_t *)(a2 + 0x10);
  s18[0] = 0;
  BSPointerHandleManagerInterface_GetSmartPointer((uint64_t)(h10),(uint64_t)(s18));
  l4 = s18[0];
  if (0 != s18[0]) {
    if ((*(float *)(a1 + 0x30) < 0.0 && *(float *)(a1 + 0x30) != 0.0) || (c5 = CombatEnterCoverPathController_EnterCoverLocation(a1,s18[0],path), c5 != '\0')) {
      CombatCoverActorUtilities_SetCoverAimAngles(l4,*(uint64_t *)(a1 + 0x18));
      pu2 = (uint32_t *)(*(int64_t *)(0x18 + a1) + 0xac);
      *pu2 = *pu2 | 0x2000;
    }
    int64_t *sub90 = (int64_t *)(l4 + 0x20);
    i3 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i3 - 1U & 0x3ff) == 0) {
      (**(code_t **)(*sub90 + 8))(sub90);
    }
    return;
  }
  return;
}
}   // namespace f4m_141012880

// @f4 0x1410129c0
// CombatEnterCoverPathController::SetDisableAimController   combatcoverutilities.cpp:3248
namespace f4m_1410129d0 {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};

extern "C" void FUN_140313390_Destructor(void* self);

extern "C" void CombatEnterCoverPathController_SetDisableAimController(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace f4m_1410129d0

// @f4 0x141012a00
// CombatEnterCoverPathController::SaveGame   combatcoverutilities.cpp:3255
namespace f4m_141012a10 {
// The byte buffer the record is written into.  src: reasoned name
struct WriteBuffer
{
    char pad0[8];
    char* m_pData;             // +0x08
    unsigned int m_uiCapacity; // +0x10
    unsigned int m_uiPos;      // +0x14
};

// Grows the buffer to hold the requested position.  src: reasoned name
void BGSSaveGameBuffer_ExpandBuffer(WriteBuffer* aBuffer, unsigned int aPosition);

// Writes one pointer through the buffer.  src: reasoned name
void CombatObjectT_Save(WriteBuffer* aBuffer, const void* aValue);

// Writes the record's shared preamble.  src: reasoned name
void CombatPathController_SaveGame(void* aRecord, WriteBuffer* aBuffer);

// Appends one float.  src: reasoned name
static __forceinline void AppendFloat(WriteBuffer* aBuffer, float aValue)
{
    unsigned int position = aBuffer->m_uiPos + 4;
    if (position > aBuffer->m_uiCapacity)
        BGSSaveGameBuffer_ExpandBuffer(aBuffer, position);
    *(float*)(aBuffer->m_pData + aBuffer->m_uiPos) = aValue;
    aBuffer->m_uiPos = position;
}

// The record that is serialised: three pointers and four floats.
// src: reasoned name
struct SerialisedRecord
{
    char pad0[0x18];
    const void* m_pField18;  // +0x18
    const void* m_pField20;  // +0x20
    const void* m_pField28;  // +0x28
    float m_fField30;        // +0x30
    float m_fField34;        // +0x34
    float m_fField38;        // +0x38
    float m_fField3C;        // +0x3C
};

// Serialises the record into the buffer.  src: reasoned name
void CombatEnterCoverPathController_SaveGame(SerialisedRecord* aRecord, WriteBuffer* aBuffer)
{
    CombatPathController_SaveGame(aRecord, aBuffer);
    CombatObjectT_Save(aBuffer, aRecord->m_pField18);
    CombatObjectT_Save(aBuffer, aRecord->m_pField20);
    CombatObjectT_Save(aBuffer, aRecord->m_pField28);
    AppendFloat(aBuffer, aRecord->m_fField30);
    AppendFloat(aBuffer, aRecord->m_fField34);
    AppendFloat(aBuffer, aRecord->m_fField38);
    AppendFloat(aBuffer, aRecord->m_fField3C);
}
}   // namespace f4m_141012a10

// @f4 0x141012b00
// CombatEnterCoverPathController::LoadGame   combatcoverutilities.cpp:3270
namespace f4m_141012b10 {
// addr: 0x141012b10
// src: reasoned from PC_PDB_2019 0x141012b10 (CombatEnterCoverPathController::LoadGame)

class NiRefObject_141012b10 {
public:
    virtual void Reserved() = 0;
    virtual void DeleteThis() = 0;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long uiRefCount;
};

template <class T>
class NiPointer_141012b10 {
public:
    NiPointer_141012b10& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BGSLoadGameBuffer_141012b10 {
public:
    // LoadDataEndian
    void BGSLoadGameBuffer_LoadDataEndian(void* pData, unsigned int uiSize, unsigned int uiCount);
};

class CombatObject_141012b10 : public NiRefObject_141012b10 {
public:
    // CombatObjectT::Load
    static CombatObject_141012b10* CombatObjectT_Load(BGSLoadGameBuffer_141012b10* apLoadGameBuffer);
};
class CombatCoverLocation_141012b10 : public CombatObject_141012b10 {};
class CombatAimController_141012b10 : public CombatObject_141012b10 {};
class CombatPathingTweener_141012b10 : public CombatObject_141012b10 {};

class CombatPathController_141012b10 {
public:
    // CombatPathController::LoadGame
    void CombatPathController_LoadGame(BGSLoadGameBuffer_141012b10* apLoadGameBuffer);
    virtual void Reserved();
    char reserved[16];
};

class CombatEnterCoverPathController_141012b10 : public CombatPathController_141012b10 {
public:
    void CombatEnterCoverPathController_LoadGame(BGSLoadGameBuffer_141012b10* apLoadGameBuffer);

    NiPointer_141012b10<CombatCoverLocation_141012b10> spCoverLocation;
    NiPointer_141012b10<CombatAimController_141012b10> spDisableAimController;
    NiPointer_141012b10<CombatPathingTweener_141012b10> spTweener;
    float fEnterCoverDistance;
    float fEnterCoverTweenTime;
    float fCoverSprintDistanceMin;
    float fCoverSprintDistanceMax;
};

void CombatEnterCoverPathController_141012b10::CombatEnterCoverPathController_LoadGame(BGSLoadGameBuffer_141012b10* apLoadGameBuffer)
{
    CombatPathController_LoadGame(apLoadGameBuffer);

    spCoverLocation = static_cast<CombatCoverLocation_141012b10*>(CombatObject_141012b10::CombatObjectT_Load(apLoadGameBuffer));
    spDisableAimController = static_cast<CombatAimController_141012b10*>(CombatObject_141012b10::CombatObjectT_Load(apLoadGameBuffer));
    spTweener = static_cast<CombatPathingTweener_141012b10*>(CombatObject_141012b10::CombatObjectT_Load(apLoadGameBuffer));

    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fEnterCoverDistance, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fEnterCoverTweenTime, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fCoverSprintDistanceMin, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fCoverSprintDistanceMax, 4, 4);
}
}   // namespace f4m_141012b10

// @f4 0x141012c10
// CombatEnterCoverPathController::GetObjectType   combatcoverutilities.cpp:153
namespace f4m_141012c20 {
extern uint32_t DAT_145ad74e4, DAT_145ad74e0;
extern const char DAT_142d5a550[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatEnterCoverPathController; caches the registered type ID.
uint32_t CombatEnterCoverPathController_GetObjectType() {
    if (!(DAT_145ad74e4 & 1)) {
        DAT_145ad74e4 |= 1;
        return DAT_145ad74e0 = CombatObjectBase_GenerateClassType(DAT_142d5a550);
    }
    return DAT_145ad74e0;
}
}   // namespace f4m_141012c20

// @f4 0x141012dd0
// CombatMantlePathController::CombatMantlePathController   combatcoverutilities.cpp:3290
namespace f4m_141012de0 {
extern long NiRefObject_ms_uiObjects;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long m_uiRefCount;
};

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatCoverLocation : public CombatObject
{
public:
    virtual ~CombatCoverLocation();
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() : pController(0) {}
    virtual ~CombatPathController();

    void* pController;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct bhkCollisionQueryResultHandle
{
    void* pHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* m_pObject;
};

class CombatMantlePathController : public CombatPathController
{
public:
    CombatMantlePathController(CombatCoverLocation* apCoverLocation);
    virtual ~CombatMantlePathController();

    BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> CollisionQueryArray;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// src: PC_PDB_2019 0x141012de0
CombatMantlePathController::CombatMantlePathController(CombatCoverLocation* apCoverLocation)
    : spCoverLocation(apCoverLocation)
{
}
}   // namespace f4m_141012de0

// @f4 0x1410135d0
// CombatMantlePathController::GetObjectType   combatcoverutilities.cpp:3384
namespace f4m_1410135e0 {
class CombatMantlePathController {
public:
    uint32_t GetTypeId() const;
};

extern uint32_t DAT_145ad74e8;
extern uint32_t DAT_145ad74ec;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

// src: string "CombatMantlePathController" used to register the controller type.
uint32_t CombatMantlePathController::GetTypeId() const
{
    const uint32_t flags = DAT_145ad74ec;
    if ((flags & 1) == 0) {
        DAT_145ad74ec = flags | 1;
        const uint32_t typeId = CombatObjectBase_GenerateClassType("CombatMantlePathController");
        DAT_145ad74e8 = typeId;
        return typeId;
    }
    return DAT_145ad74e8;
}
}   // namespace f4m_1410135e0

// @f4 0x141013610
// CombatCoverSearchDebugData::SaveGame   combatcoverutilities.cpp:3510
namespace f4m_141013620 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_2(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class CombatCoverSearch : public CombatObjectSaved
{
};

class CombatPathingDebugData : public CombatObjectSaved
{
};

class CombatPathingSearchArea : public CombatObjectSaved
{
};

// src: PC_PDB_2019 (CombatCoverSearchDebugData)
class CombatCoverSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatCoverSearchDebugData::EdgeData)
    struct EdgeData
    {
        // src: reasoned name (the edge end points, saved as one block of floats)
        struct Segment
        {
            float values[6];
        };

        enum RESULT
        {
        };

        Segment Edge;           // 00 src: reasoned name
        float fScore;           // 18 src: reasoned name
        uint32_t uiFlags;       // 1c src: reasoned name
        RESULT eResult;         // 20 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    NiPointer<CombatCoverSearch> spCoverSearch;             // 10
    NiPointer<CombatPathingDebugData> spPathingDebugData;   // 18
    NiPointer<CombatPathingSearchArea> spSearchArea;        // 20
    BSTArray<EdgeData> ResultArray;                         // 28
    NiPoint3 ThreatLocation;                                // 40
    NiPoint3 ThreatAimLocation;                             // 4c
};

// src: PC_PDB_2019 0x141013620
void CombatCoverSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    CombatObjectSaved::Save(apSaveGameBuffer, spCoverSearch.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPathingDebugData.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spSearchArea.m_pObject);
    const BSTArray<EdgeData>* results = &ResultArray;
    const uint32_t count = results ? ResultArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const EdgeData& data = (*results)[i];
        apSaveGameBuffer->SaveDataEndian(&data.Edge, sizeof(data.Edge), sizeof(float), 0);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->Write(data.uiFlags);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->Write(ThreatAimLocation);
}
}   // namespace f4m_141013620

// @f4 0x141013810
// CombatCoverSearchDebugData::LoadGame   combatcoverutilities.cpp:3531
namespace f4m_141013820 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    bool pad0[0x10];
    Object3* m10; // +0x10
    Object4* m18; // +0x18
    Object5* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10u];
    unsigned char m40; // +0x40
    uint8_t pad41[0xb];
    unsigned char m4c; // +0x4c
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int32_t m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    unsigned char m20; // +0x20
};


int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* BSTArray_SetSize_2(void*, uint32_t);
Object2* CombatObjectT_Load(void*);
void* CombatObjectT_LoadGame(void*, void*);

void CombatCoverSearchDebugData_LoadGame(Object* apArg1, void* apArg2)
{
    CombatObjectT_LoadGame(apArg1, apArg2);
    Object2* result2 = (Object2*)CombatObjectT_Load(apArg2);
    if ((void*)apArg1->m10 != (void*)result2)
    {
        Object3* value4 = apArg1->m10;
        if (result2 != 0)
        {
            void* value3 = apArg1->m10;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (Object3*)value3;
        }
        apArg1->m10 = (Object3*)result2;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (0 == count0)
            {
                value4->vf1();
            }
        }
    }
    Object2* result4;
    result4 = (Object2*)CombatObjectT_Load(apArg2);
    if ((void*)apArg1->m18 != (void*)result4)
    {
        Object4* value8 = apArg1->m18;
        if (result4 != 0)
        {
            void* value7 = (&apArg1->m18)[0];
            _InterlockedIncrement((long*)&result4->m8);
            value8 = (Object4*)value7;
        }
        apArg1->m18 = (Object4*)result4;
        if (value8 != 0)
        {
            if (_InterlockedDecrement((long*)&value8->m8) == 0)
            {
                value8->vf1();
            }
        }
    }
    Object2* result6 = (Object2*)CombatObjectT_Load(apArg2);
    if ((void*)apArg1->m20 != (void*)result6)
    {
        Object5* value12;
        value12 = apArg1->m20;
        if (result6)
        {
            void* value11;
            value11 = apArg1->m20;
            value12 = (Object5*)value11;
            _InterlockedIncrement((long*)&result6->m8);
        }
        apArg1->m20 = (Object5*)result6;
        if (value12 != 0)
        {
            if (_InterlockedDecrement((long*)&value12->m8) == 0)
            {
                value12->vf1();
            }
        }
    }
    int result8 = BGSLoadGameBuffer_LoadVariableSizedValue(apArg2);
    BSTArray_SetSize_2(&apArg1->m28, result8);
    if (result8 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result8;
        Object6* value18;
        do
        {
            value18 = (Object6*)((uint8_t*)apArg1->m28 + cur);
            BGSLoadGameBuffer_LoadDataEndian(apArg2, (int8_t*)apArg1->m28 + cur, 4 + 0x14, 4);
            BGSLoadGameBuffer_LoadDataEndian(apArg2, &value18->m18, 4, 4);
            BGSLoadGameBuffer_LoadDataEndian(apArg2, &value18->m1c, 4, 4);
            cur2 = cur2 - 1;
            BGSLoadGameBuffer_LoadDataEndian(apArg2, &value18->m20, 4, 4);
            cur = cur + 0x24;
        } while ((cur2) != 0);
    }
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m40, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m4c, 8 + 4, 4);
}
}   // namespace f4m_141013820

// @f4 0x1410139c0
// <lambda_d07c7cfd48e35404f2e5b5928de23bc3>::operator()   combatcoverutilities.cpp:2336
namespace f4m_1410139d0 {
struct BSNavmesh;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* navmesh;
    uint16_t edge;
    __declspec(align(8)) int triangle;
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) { navmesh = o.navmesh; edge = o.edge; triangle = o.triangle; return *this; }
};

struct CombatCoverEdge {
    BSFastNavmeshEdgeHandle handle;
    NiPoint3 points[4];
    float extra0;
    float extra1;
    uint16_t indexLeft;
    uint16_t indexRight;

    __forceinline CombatCoverEdge& operator=(const CombatCoverEdge& o)
    {
        handle = o.handle;
        points[0] = o.points[0];
        points[1] = o.points[1];
        points[2] = o.points[2];
        points[3] = o.points[3];
        extra0 = o.extra0;
        extra1 = o.extra1;
        indexLeft = o.indexLeft;
        indexRight = o.indexRight;
        return *this;
    }
};

CombatCoverEdge* CombatCoverEdge_ctor(CombatCoverEdge* self, const BSFastNavmeshEdgeHandle& h, uint16_t l, uint16_t r, const NiPoint3& p, const NiPoint3& q);
void BSNavmeshCoverUtilities_GetCoverEdgeVertices(const BSNavmesh* navmesh, uint16_t l, uint16_t r, NiPoint3& a, NiPoint3& b);
bool BSNavmesh_GetEdgeForCoverEdge(const BSNavmesh* navmesh, uint16_t cover, uint16_t& edge, int& tri);

extern const float DAT_1437204f8;

struct CoverEdgeSearch {
    BSNavmesh** navmesh;
    CombatCoverEdge* edge;
    bool* found;
};

static inline float absDiff(float a, float b) { float d = a - b; return d < 0.0f ? -d : d; }

// src: PC_PDB_2019 0x1410139d0
bool lambda_d07c7cfd_op_call(CoverEdgeSearch* self, uint16_t ausCoverIndexLeft, uint16_t ausCoverIndexRight)
{
    NiPoint3 vertexArray[2];
    BSNavmeshCoverUtilities_GetCoverEdgeVertices(*self->navmesh, ausCoverIndexLeft, ausCoverIndexRight, vertexArray[0], vertexArray[1]);
    const float* v = (const float*)vertexArray;
    const CombatCoverEdge* e = self->edge;
    if (!(absDiff(v[0], e->points[0].x) >= DAT_1437204f8 || absDiff(v[1], e->points[0].y) >= DAT_1437204f8
          || absDiff(v[2], e->points[0].z) >= DAT_1437204f8 || absDiff(v[3], e->points[1].x) >= DAT_1437204f8
          || absDiff(v[4], e->points[1].y) >= DAT_1437204f8 || absDiff(v[5], e->points[1].z) >= DAT_1437204f8)) {
        BSFastNavmeshEdgeHandle handle;
        handle.navmesh = *self->navmesh;
        handle.edge = 0xffff;
        handle.triangle = 0xffff;
        if (BSNavmesh_GetEdgeForCoverEdge(*self->navmesh, ausCoverIndexLeft, handle.edge, handle.triangle)) {
            CombatCoverEdge tmp;
            *self->edge = *CombatCoverEdge_ctor(&tmp, handle, ausCoverIndexLeft, ausCoverIndexRight, vertexArray[0], vertexArray[1]);
            *self->found = true;
        }
    }
    return !*self->found;
}
}   // namespace f4m_1410139d0

// @f4 0x141013bc0
// StartEnteringCoverLocation   combatcoverutilities.cpp:2602
namespace f4m_141013bd0 {
// src: reasoned names for reference counts and object layout
class BSIntrusiveRefCounted {
public:
    virtual void* Destroy(unsigned flags);

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }

    long refCount;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESBoundObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool ActivateRef(TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
};

class Actor : public TESObjectREFR {};

// src: PC_PDB_2019, smart pointer types used by the navigation and handle calls
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}

    void Release() const {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}

    void Release() const {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }

private:
    T* ptr;
};

template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

// src: PC_PDB_2019, door accessors and open state
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) {
        Manager::GetSmartPointer(handle, *this);
    }
};

class PathingDoor : public BSIntrusiveRefCounted {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

class BSPathingDoor : public PathingDoor {};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE {
        kClosed = 3,
        kClosing = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR*);
};

// src: reasoned names for the scrap allocator and array operations
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void Deallocate();

protected:
    void* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }

    void ClearAndRelease() {
        if (data) {
            if (size) {
                T* item = static_cast<T*>(data);
                size_t remaining = size;
                do {
                    item->Release();
                    ++item;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BSTArrayIterator<T> begin() {
        T* first = static_cast<T*>(data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() {
        T* last;
        if (size == 0)
            last = 0;
        else
            last = static_cast<T*>(data) + size;
        return BSTArrayIterator<T>(last);
    }
};

// src: PC_PDB_2019, navigation types and accessors
class BSNavmeshInfo;

struct BSNavmeshTriHandle {
    const BSNavmeshInfo* navmeshInfo;
    uint16_t triangleIndex;
};

struct BSNavmeshTriangle {
    enum { kDoor = 8 };

    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t coverFlags;
    uint32_t traversalFlags;
    uint32_t flags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    static BSNavmeshTriangle* GetTriangle(const BSNavmeshTriHandle&);
    bool GetClosedDoorInfoForTriangle(uint16_t, BSScrapArray<BSTSmartPointer<BSPathingDoor> >&);
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>&) const;
};

// src: reasoned names for the cover location fields
class CombatCoverLocation {
public:
    virtual ~CombatCoverLocation();

    long refCount;
    BSNavmeshTriHandle triangle;
};

// src: reasoned name for the operation applied to each cover door
struct OpenCoverDoor {
    typedef BSTArrayIterator<BSTSmartPointer<BSPathingDoor> > DoorIterator;

    OpenCoverDoor(Actor*& actor, uint8_t& result, const DoorIterator& door) : actor(actor), result(result), door(door) {}

    BSPathingDoor* GetDoor() const { return (*door).operator->(); }

    int TryActivate(TESObjectREFR* ref) const {
        const BGSOpenCloseForm::OPEN_STATE state = BGSOpenCloseForm::GetOpenState(ref);
        if (state == BGSOpenCloseForm::kClosed)
            return ref->ActivateRef(actor, 0, 1, false, false, false);
        return state != BGSOpenCloseForm::kClosing;
    }

    BSContainer::ForEachResult Activate(TESObjectREFR* ref) const {
        const uint8_t canEnter = static_cast<uint8_t>(TryActivate(ref));
        result = canEnter;
        return canEnter ? BSContainer::kContinue : BSContainer::kStop;
    }

    Actor*& actor;
    uint8_t& result;
    const DoorIterator& door;
};

// src: PC_PDB_2019 0x141013bd0
uint8_t StartEnteringCoverLocation(Actor* apActor, const CombatCoverLocation* apCoverLocation) {
    uint8_t bresult = 1;
    BSTSmartPointer<BSNavmesh> spnavmesh;
    const BSNavmeshTriangle* triangle = BSNavmesh::GetTriangle(apCoverLocation->triangle);
    if (triangle && (triangle->flags & BSNavmeshTriangle::kDoor) &&
        apCoverLocation->triangle.navmeshInfo->GetNavMesh(spnavmesh)) {
        BSScrapArray<BSTSmartPointer<BSPathingDoor> > doorArray;
        if (spnavmesh->GetClosedDoorInfoForTriangle(apCoverLocation->triangle.triangleIndex, doorArray)) {
            auto door = doorArray.begin();
            const auto end = doorArray.end();
            OpenCoverDoor openDoor(apActor, bresult, door);
            for (; door != end; ++door) {
                const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > doorRef(openDoor.GetDoor()->QDoor());
                TESObjectREFR* ref = doorRef;
                const BSContainer::ForEachResult action = openDoor.Activate(ref);
                if (ref)
                    ref->DecRef();
                if (action != BSContainer::kContinue)
                    break;
            }
        }
        doorArray.ClearAndRelease();
    }
    spnavmesh.Release();
    return bresult;
}
}   // namespace f4m_141013bd0

// @f4 0x141013f70
// <lambda_6a753561400bf94e81b27bb73385b279>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141013f80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_6a753561_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141013f80

// @f4 0x141014080
// <lambda_6cc6b56743072dbc0305017cd6e1473c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141014090 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6cc6b567_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141014090

// @f4 0x1410140a0
// <lambda_6cc6b56743072dbc0305017cd6e1473c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410140b0 {
extern void BSResource_EntryDB_Force(void* object, void* arg);
extern void* DAT_1438ccfd8;

bool lambda_6cc6b567(void* arg)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_1410140b0

// @f4 0x1410141d0
// <lambda_1807c3b363ebf6d2c9c22b1fd602b724>::operator()   combatsharedpath.inl:260
namespace f4m_1410141e0 {
struct Object_1410141e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410141e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410141e0 handleRef;
};

struct PathSource_1410141e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410141e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1410141e0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1410141e0 {
    Params_1410141e0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410141e0 {
    Reference_1410141e0* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1410141e0** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1410141e0* reference, const void* points);

static inline const void* PointsOrNull_1410141e0(const PathSource_1410141e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410141e0(const Filter_1410141e0* self, Reference_1410141e0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1410141e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410141e0
int lambda_1807c3b3_op_call(Filter_1410141e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410141e0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_1410141e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410141e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410141e0

// @f4 0x1410142a0
// <lambda_a9fc9d722fbbc8a15dbf8906c6f740af>::operator()   combatsharedpath.inl:260
namespace f4m_1410142b0 {
struct Reference_1410141e0;
struct Reference_140853bf0;

struct Object_1410142b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410142b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410142b0 handleRef;
};

struct PathSource_1410142b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410142b0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1410142b0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1410142b0 {
    Params_1410142b0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410142b0 {
    Reference_1410142b0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1410141e0**);
float CombatUtilities_CalculateDistanceSquared(Reference_1410141e0*,const void*);

static inline const void* PointsOrNull_1410142b0(const PathSource_1410142b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410142b0(const Filter_1410142b0* self, Reference_1410142b0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1410141e0*)((Reference_140853bf0*)reference), PointsOrNull_1410142b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410142b0
int lambda_a9fc9d72_op_call(Filter_1410142b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410142b0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_1410141e0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1410142b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410142b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410142b0

// @f4 0x1410144a0
// BSTArray<`anonymous namespace'::CoverSegment,BSTSmallArrayHeapAllocator<384> >::Add<unsigned short,unsigned short,enum COVER_TYPE,unsigned char,unsigned char>   bstarray.inl:677
namespace f4m_1410144b0 {
// The inline/heap allocator used by the owning collection's functor. src: RTTI (vtable of the
// functor instantiated with this allocator in the original function).
template <int N>
class BSTSmallArrayHeapAllocator {};

// One 12-byte element appended by the target.
struct ArrayElem {
    uint32_t value;
    uint8_t  flags;
    uint8_t  index;
    uint16_t reserved;
    uint16_t first;
    uint16_t second;
};

// Stand-in for the owning object: a small-array header at offset 0 and a BSTArray at 0x188.
struct Owner {
    uint32_t count;                       // +0x00; bit 31 selects inline storage
    uint32_t flags;                       // +0x04
    union {
        ArrayElem* heapItems;             // +0x08; valid when bit 31 is clear
        ArrayElem inlineItems[1];         // +0x08; valid when bit 31 is set
    };
    char reserved[0x188 - 0x18];          // remainder of the inline allocator storage
    BSTArrayBase array;                   // +0x188

    // Append an element, returning the new slot. src: reasoned name from the AddUninitialized call
    // and the 12-byte element stores.
    uint32_t BSTArray_Add(uint16_t a, uint16_t b, uint32_t value, uint8_t flags, uint8_t index);
};

uint32_t Owner::BSTArray_Add(uint16_t a, uint16_t b, uint32_t value, uint8_t flags, uint8_t index) {
    uint32_t cap = count & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<384>*>(this));
    uint32_t slot = array.AddUninitialized(functor, cap, sizeof(ArrayElem));
    if (slot != (uint32_t)-1) {
        ArrayElem* items = (count & 0x80000000u) ? inlineItems : heapItems;
        ArrayElem* elem = &items[slot];
        if (elem) {
            elem->value = value;
            elem->first = a;
            elem->flags = flags;
            elem->second = b;
            elem->index = index;
            elem->reserved = 0;
        }
    }
    return slot;
}
}   // namespace f4m_1410144b0

// @f4 0x141014550
// BSTArray<CombatCoverEdgeLocation,BSTArrayHeapAllocator>::Add<unsigned int,unsigned int,float>   bstarray.inl:653
namespace f4m_141014560 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned short u0;
	unsigned short u2;
	float f4;
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm28, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = afArg3;
	v1->u0 = (unsigned short)((unsigned int)auiArg1);
	v1->u2 = (unsigned short)((unsigned int)auiArg2);
	}
	}
	return r0;
}
}   // namespace f4m_141014560

// @f4 0x141014640
// BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >::Add<CombatCoverEdgeLocation,float,unsigned int>   bstarray.inl:653
namespace f4m_141014650 {
struct Effect;
struct EffectArray;

struct EffectHandle
{
    Effect* object;
};

struct EffectEntry
{
    EffectHandle effect;
    float weight;
    uint8_t flags;

    EffectEntry(const EffectHandle& effect, float weight, uint32_t flags)
        : effect(effect), weight(weight), flags(static_cast<uint8_t>(flags))
    {
    }
};

struct EffectArrayAllocator
{
    const void* dispatch;
    EffectArray* array;
};

extern const void* const DAT_142d47ad8[];
uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, EffectArrayAllocator* allocator,
    uint32_t capacity, uint32_t elementSize);

struct EffectArray
{
    uint32_t capacityAndStorage;
    union
    {
        EffectEntry* allocated;
        unsigned char local[0x100];
    };
    uint32_t size;

    EffectEntry* Data()
    {
        return (capacityAndStorage & 0x80000000u)
            ? reinterpret_cast<EffectEntry*>(local) : allocated;
    }

    uint32_t BSTArray_Add_4(EffectHandle effect, float weight, uint32_t flags);
};

uint32_t EffectArray::BSTArray_Add_4(EffectHandle effect, float weight, uint32_t flags)
{
    EffectArrayAllocator allocator = { DAT_142d47ad8, this };
    const uint32_t index = BSTArrayBase_AddUninitialized(&size, &allocator,
        capacityAndStorage & 0x7fffffffu, sizeof(EffectEntry));
    if (index != UINT32_MAX)
        new (Data() + index) EffectEntry(effect, weight, flags);
    return index;
}
}   // namespace f4m_141014650

// @f4 0x141014720
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_1807c3b363ebf6d2c9c22b1fd602b724> >   bstarray.h:614
namespace f4m_141014730 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141014730

// @f4 0x141014930
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_a9fc9d722fbbc8a15dbf8906c6f740af> >   bstarray.h:614
namespace f4m_141014940 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141014940

// @f4 0x141014f90
// BSTArray<`anonymous namespace'::CoverSegment,BSTSmallArrayHeapAllocator<384> >::ConstructItems<unsigned short,unsigned short,enum COVER_TYPE,unsigned char,unsigned char>   bstarray.inl:1408
namespace f4m_141014fa0 {
struct Item
{
    uint32_t value;
    uint8_t fourth;
    uint8_t third;
    uint16_t unknown006;
    uint16_t first;
    uint16_t second;
};

struct EntryArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Item* elements;
};

void BSTArray_ConstructItems(EntryArray* object, uint32_t index, uint32_t count, uint16_t first, uint16_t second, uint32_t value, uint8_t fourth, uint8_t third)
{
    Item* entries = (object->flags & 0x80000000) ? (Item*)&object->elements : object->elements;
    Item* current = entries + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            if (current)
            {
                current->value = value;
                current->fourth = fourth;
                current->third = third;
                current->unknown006 = 0;
                current->first = first;
                current->second = second;
            }
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141014fa0

// @f4 0x141015640
// `anonymous namespace'::FindCoverSegments<`anonymous namespace'::BetweenFunctor<unsigned char>,A0x159ac8ed::GreaterOrEqualFunctor<float> >   combatcoverutilities.cpp:1633
namespace f4m_141015650 {
// src: PC_PDB_2019 0x141015650

struct CoverData_141015650 {
    uint32_t unk00;
    uint32_t flags;
};

struct CoverEntry_141015650 {
    uint8_t cover;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    float weight;
};

struct SearchData_141015650 {
    uint32_t flags;
    uint32_t unk04;
    union {
        CoverEntry_141015650* entries;
        CoverEntry_141015650 inlineEntries[0x40];
    };
    uint32_t count;
    uint8_t unk20c;
    uint8_t unk20d;
    uint8_t unk20e;
    uint8_t unk20f;
    uint8_t minCover;
    uint8_t maxCover;
};

struct CoverRange_141015650 {
    uint8_t min;
    uint8_t max;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(const CoverData_141015650* data, uint32_t coverType);
extern "C" void BSTArray_Add(void* context, uint16_t firstIndex, uint16_t lastIndex, uint32_t coverType,
                   uint8_t minCover, uint8_t maxCover);

void FindCoverSegments_f(const CoverData_141015650* coverData,
                   SearchData_141015650* search,
                   uint32_t coverType,
                   uint16_t startIndex,
                   const CoverRange_141015650* range,
                   const float* threshold,
                   void* context)
{
    uint8_t coverHeight = CombatCoverSearchData_GetCoverHeight(coverData, coverType);
    if (coverHeight >= 0xffu)
        return;

    uint32_t flags = coverData->flags;
    uint16_t index = 0;
    uint8_t mode = static_cast<uint8_t>(flags >> 11);
    unsigned int valid = 1u;
    if ((mode & 1) != 0) {
        valid = (unsigned int)((int)coverType >= 6);
    } else if ((flags & 5) == 0) {
        if ((int)coverType < 3) return;
    }
    if (valid == 0) return;

    if (search->minCover > range->max || search->maxCover < range->min)
        return;

    uint16_t first = 0xffffu;
    float total = 0.0f;
    uint8_t lowest = 0xffu;
    uint8_t highest = 0u;

    for (; index < search->count + 1u; ++index)
    {
        if (index >= search->count)
            goto flush;

        uint8_t cover = ((search->flags >> 31) ? search->inlineEntries : search->entries)[index].cover;
        if (cover == 0 || cover < range->min || cover > range->max)
            goto flush;

        first = first < index ? first : index;
        lowest = lowest < cover ? lowest : cover;
        highest = highest > cover ? highest : cover;
        total += ((search->flags >> 31) ? search->inlineEntries : search->entries)[index].weight;
        goto next;

    flush:
        if (first != 0xffffu) {
            if (total >= *threshold) {
                BSTArray_Add(context, startIndex + first,
                              startIndex + static_cast<uint16_t>(index - 1),
                              coverType, lowest, highest);
            }
            first = 0xffffu;
            lowest = 0xffu;
            highest = 0u;
            total = 0.0f;
        }
    next: ;
    }
}
}   // namespace f4m_141015650

// @f4 0x141015800
// `anonymous namespace'::FindCoverSegments<`anonymous namespace'::EqualFunctor<unsigned char>,A0x159ac8ed::GreaterOrEqualFunctor<float> >   combatcoverutilities.cpp:1633
namespace f4m_141015810 {
// src: PC_PDB_2019 0x141015810

struct CombatCoverSearchData_141015810 {
    uint8_t unk00;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t flags;
};

struct Entry_141015810 {
    uint8_t type;
    uint8_t unk01[3];
    float weight;
};

struct CoverTable_141015810 {
    uint32_t flags;
    uint8_t unk04[4];
    Entry_141015810* entries;
    uint8_t unk010[0x1f8];
    uint32_t count;
    uint8_t unk20c[4];
    uint8_t minType;
    uint8_t maxType;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CombatCoverSearchData_141015810* data, int coverType);
extern "C" void BSTArray_Add(void* output, uint16_t first, uint16_t last, int coverType,
                   uint8_t minType, uint8_t maxType);

static inline Entry_141015810* GetEntries_141015810(Entry_141015810** slot, uint32_t inlineFlag)
{
    if (inlineFlag)
        return reinterpret_cast<Entry_141015810*>(slot);
    return *slot;
}

void FindCoverSegments_2(CombatCoverSearchData_141015810* data, CoverTable_141015810* table,
                   int coverType, uint16_t baseIndex, const uint8_t* wantedType,
                   const float* threshold, void* output)
{
    int type = coverType;

    if (CombatCoverSearchData_GetCoverHeight(data, coverType) >= 0xff)
        return;

    uint32_t searchFlags = data->flags;
    uint16_t i = 0;

    uint8_t mode = static_cast<uint8_t>(searchFlags >> 11);
    unsigned int ok = 1u;
    if ((mode & 1) != 0) {
        ok = (unsigned int)(type >= 6);
    } else if ((searchFlags & 5) == 0) {
        if (type < 3) return;
    }
    if (ok == 0) return;

    if (table->minType > *wantedType || table->maxType < *wantedType)
        return;

    uint16_t bestIndex = 0xffff;
    uint8_t minType = 0xff;
    uint8_t maxType = 0;
    float total = 0.0f;

    for (; i < table->count + 1; ++i) {
        if (i < table->count) {
            Entry_141015810** slot = &table->entries;
            uint32_t inlineFlag = table->flags >> 31;
            uint8_t cover = GetEntries_141015810(slot, inlineFlag)[i].type;
            if (cover != 0 && cover == *wantedType) {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                minType = (minType < cover) ? minType : cover;
                maxType = (maxType > cover) ? maxType : cover;
                total += GetEntries_141015810(slot, inlineFlag)[i].weight;
                continue;
            }
        }
        if (bestIndex != 0xffff) {
            if (total >= *threshold)
                BSTArray_Add(output, baseIndex + bestIndex,
                              baseIndex + static_cast<uint16_t>(i - 1),
                              type, minType, maxType);
            bestIndex = 0xffff;
            minType = 0xff;
            maxType = 0;
            total = 0.0f;
        }
    }
}
}   // namespace f4m_141015810

// @f4 0x1410159b0
// `anonymous namespace'::FindCoverSegments<`anonymous namespace'::GreaterOrEqualFunctor<unsigned char>,A0x159ac8ed::GreaterOrEqualFunctor<float> >   combatcoverutilities.cpp:1633
namespace f4m_1410159c0 {
// src: PC_PDB_2019 0x1410159c0

struct CoverSearchData_1410159c0 {
    uint32_t unk00;                  
    uint32_t flags;                  
};

struct Entry_1410159c0 {
    uint8_t quality;                 
    uint8_t unk01[3];                
    float weight;                    
};

struct CoverList_1410159c0 {
    uint32_t flags;                  
    Entry_1410159c0* entries;        
    uint8_t unk010[0x1f8];           
    uint32_t count;                  
    uint8_t unk20c[5];               
    uint8_t qualityLimit;            
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CoverSearchData_1410159c0* search, int coverType);
extern "C" void BSTArray_Add(void* output, uint16_t first, uint16_t last, int coverType,
                   uint8_t minQuality, uint8_t maxQuality);

static inline Entry_1410159c0* GetEntries_1410159c0(Entry_1410159c0** slot, uint32_t inlineFlag)
{
    if (inlineFlag)
        return reinterpret_cast<Entry_1410159c0*>(slot);
    return *slot;
}

void FindCoverSegments_3(CoverSearchData_1410159c0* search, CoverList_1410159c0* list,
                   int coverType, uint16_t start, const uint8_t* minRequired,
                   const float* minScore, void* output)
{
    int type = coverType;

    if (CombatCoverSearchData_GetCoverHeight(search, coverType) >= 0xff)
        return;

    uint32_t searchFlags = search->flags;
    uint16_t i = 0;

    uint8_t mode = static_cast<uint8_t>(searchFlags >> 11);
    unsigned int ok = 1u;
    if ((mode & 1) != 0) {
        ok = (unsigned int)(type >= 6);
    } else if ((searchFlags & 5) == 0) {
        if (type < 3) return;
    }
    if (ok == 0) return;

    if (list->qualityLimit < *minRequired)
        return;

    uint16_t bestIndex = 0xffff;
    uint8_t minQuality = 0xff;
    uint8_t maxQuality = 0;
    float total = 0.0f;

    for (; i < list->count + 1; ++i) {
        if (i < list->count) {
            Entry_1410159c0** slot = &list->entries;
            uint32_t inlineFlag = list->flags >> 31;
            uint8_t quality = GetEntries_1410159c0(slot, inlineFlag)[i].quality;
            if (quality != 0 && quality >= *minRequired) {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                minQuality = (minQuality < quality) ? minQuality : quality;
                maxQuality = (maxQuality > quality) ? maxQuality : quality;
                total += GetEntries_1410159c0(slot, inlineFlag)[i].weight;
                continue;
            }
        }
        if (bestIndex != 0xffff) {
            if (total >= *minScore)
                BSTArray_Add(output, start + bestIndex,
                              start + static_cast<uint16_t>(i - 1),
                              type, minQuality, maxQuality);
            bestIndex = 0xffff;
            minQuality = 0xff;
            maxQuality = 0;
            total = 0.0f;
        }
    }
}
}   // namespace f4m_1410159c0

// @f4 0x141015c70
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::ForEach<<lambda_48f9435a62ee3665f01fa8c9c709cd6d> >   bstarray.h:700
namespace f4m_141015c80 {
int lambda_48f9435a_op_call(void* visitor, void** item);

// An object holding an array of pointers after its first field.
struct ItemList {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Visits every item in turn; stops at the first visit that does not return 1 and returns its result.
int BSTArray_ForEach_2(ItemList* list, void* visitor)
{
    void** it = 0;
    if (list->base.size)
        it = (void**)list->allocator.data;
    void** end = 0;
    if (list->base.size)
        end = (void**)list->allocator.data + list->base.size;
    int result = 1;
    for (; it != end; ++it) {
        result = lambda_48f9435a_op_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141015c80

// @f4 0x141015e80
// BSNavmeshCoverUtilities::ForEachContinuousCoverEdge<<lambda_d07c7cfd48e35404f2e5b5928de23bc3> >   bsnavmeshcoveredge.h:132
namespace f4m_141015e90 {
// BSNavmeshCoverUtilities_ForEachContinuousCoverEdge: splits the list into runs separated by entries carrying the excluded flags,
// handing each run [start, end) to the visitor; stops when the visitor asks to.

struct RunEntry
{
    unsigned int unk00;
    unsigned int flags;
};

extern unsigned int DAT_1438a55e8;

struct RunVisitor;

unsigned int lambda_d07c7cfd_op_call(RunVisitor* a_visitor, unsigned short a_start, unsigned short a_end);

struct RunList
{
    unsigned int BSNavmeshCoverUtilities_ForEachContinuousCoverEdge(RunVisitor* a_visitor);
    unsigned short BSNavmesh_QCoverEdgeCount();
    RunEntry* BSNavmesh_QCoverEdge(unsigned short a_index);
};

unsigned int RunList::BSNavmeshCoverUtilities_ForEachContinuousCoverEdge(RunVisitor* a_visitor)
{
    unsigned int result = 1;
    unsigned short start = 0;
    for (unsigned short i = start; i < BSNavmesh_QCoverEdgeCount() && result == 1; ++i) {
        if (!(BSNavmesh_QCoverEdge(i)->flags & DAT_1438a55e8)) {
            result = lambda_d07c7cfd_op_call(a_visitor, start, i);
            start = i + 1;
        }
    }
    return result;
}
}   // namespace f4m_141015e90

// @f4 0x141015f40
// CombatBlackboard::Get<NiPointer<CombatCoverLocation> >   combatblackboard.inl:58
namespace f4m_141015f50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();


    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arRHS)
    {
        if (m_pObject != arRHS.m_pObject) {
            T* pOld = m_pObject;
            T* pObject = arRHS.m_pObject;
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;               // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arData) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141015f50
template <>
bool CombatBlackboard::Get<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey,
                                                          NiPointer<CombatCoverLocation>& arData) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0xffffffff;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        arData = *(NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset);
    const bool bresult = !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace f4m_141015f50

// @f4 0x1410162a0
// CombatBlackboard::GetValue<NiPointer<CombatCoverLocation> >   combatblackboard.inl:89
namespace f4m_1410162b0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject) { m_pObject = AddRef(m_pObject); }

    // Takes a reference on apObject (if any) and returns it.  src: reasoned name
    static T* AddRef(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(&apObject->m_uiRefCount);
        return apObject;
    }

    NiPointer& operator=(const NiPointer& arRHS)
    {
        T* pObject = arRHS.m_pObject;
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;               // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1410162b0
template <>
NiPointer<CombatCoverLocation> CombatBlackboard::GetValue<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0;
    char buffer[sizeof(NiPointer<CombatCoverLocation>)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const NiPointer<CombatCoverLocation>& rvalue = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000)
                                    ? *(const NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset)
                                    : *new (buffer) NiPointer<CombatCoverLocation>();
    NiPointer<CombatCoverLocation> value = rvalue;
    lock.Release();
    return value;
}
}   // namespace f4m_1410162b0

// @f4 0x141016830
// CombatBlackboard::Set<NiPointer<CombatCoverLocation> >   combatblackboard.inl:38
namespace f4m_141016840 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arRHS)
    {
        T* pObject = arRHS.m_pObject;
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* m_pObject;               // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141016840
template <>
void CombatBlackboard::Set<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey,
                                                            const NiPointer<CombatCoverLocation>& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace f4m_141016840

// @f4 0x1410172f0
// AutoRegisterCombatObject<CombatMantlePathController>::AutoRegisterCombatObject<CombatMantlePathController>   combatobject.h:106
namespace f4m_141017300 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5a8e8;
extern char DAT_142d5a928;
extern unsigned int DAT_145ad74e8;
extern unsigned int DAT_145ad74ec;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_10(Registrant* object)
{
    if ((DAT_145ad74ec & 1) == 0) {
        DAT_145ad74ec |= 1;
        DAT_145ad74e8 = CombatObjectBase_GenerateClassType("CombatMantlePathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad74e8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5a8e8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5a928;
    return object;
}
}   // namespace f4m_141017300

// @f4 0x141017810
// AutoRegisterCreator<CombatMantlePathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatMantlePathController,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_141017820 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMantlePathController;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141017820

// @f4 0x141017b80
// AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathC   bstfactory.h:205
namespace f4m_141017b90 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMantlePathController;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141017b90

// @f4 0x141018b90
// `anonymous namespace'::CoverHeightArray::CoverHeightArray   combatcoverutilities.cpp:1613
namespace f4m_141018ba0 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* pBase);

struct Object {
    uint32_t m_uField00;
    uint8_t m_pad04[0x204];
    BSTArrayBase m_kBase208;
    uint32_t m_uField20c;
    uint8_t m_ucField210;
    uint8_t m_ucField211;
};

Object* CoverHeightArray_ctor(Object* self)
{
    self->m_uField00 = 0x80000000;
    BSTArrayBase_ctor(&self->m_kBase208);
    self->m_ucField210 = 0xff;
    self->m_ucField211 = 0;
    return self;
}
}   // namespace f4m_141018ba0

// @f4 0x141019220
// BSTSmallArray<float,6>::~BSTSmallArray<float,6>
namespace f4m_141019230 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141019230 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141019230 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141019230 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_141019230::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141019230

// @f4 0x141019260
// BSTSmallArray<float,32>::~BSTSmallArray<float,32>
namespace f4m_141019270 {
// BSTSmallArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141019270 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141019270 {
    void BSTSmallArray_dtor_2();

    SmallArrayAllocator_141019270 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141019270::BSTSmallArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141019270

// @f4 0x1410192a0
// BSTSmallArray<BSTTuple<unsigned char,float>,64>::~BSTSmallArray<BSTTuple<unsigned char,float>,64>
namespace f4m_1410192b0 {
// BSTSmallArray_dtor_3: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410192b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1410192b0 {
    void BSTSmallArray_dtor_3();

    SmallArrayAllocator_1410192b0 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_1410192b0::BSTSmallArray_dtor_3()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1410192b0

// @f4 0x1410192e0
// BSTSmallArray<CombatCoverEdgeSegment,16>::~BSTSmallArray<CombatCoverEdgeSegment,16>
namespace f4m_1410192f0 {
// A cover edge segment held by a combat cover array.  src: PDB 1.10.155
struct CombatCoverEdgeSegment {
    uint32_t eCoverType;
    uint8_t ucMinCoverHeight;
    uint8_t ucMaxCoverHeight;
    uint16_t Flags;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

// The count and storage core of a small-array allocator with an inline buffer.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        CombatCoverEdgeSegment InternalBuffer[16];
        void* pExternal;
    } Buffer;
};

// A small array: the allocator followed by the element count.  src: PDB 1.10.155
struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    BSTArrayBase Base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* pCore);
void BSTArrayBase_dtor(BSTArrayBase* pBase);

// BSTSmallArray<CombatCoverEdgeSegment,16>::~BSTSmallArray<CombatCoverEdgeSegment,16>  // src: PDB 1.10.155
void BSTSmallArray_dtor_4(BSTSmallArrayExtendedBuffer* pThis)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer)
        pBuffer = pThis->Core.Buffer.InternalBuffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&pThis->Core);
        pThis->Base.size = 0;
    }
    BSTArrayBase_dtor(&pThis->Base);
}
}   // namespace f4m_1410192f0

// @f4 0x141019320
// BSTSmallArray<`anonymous namespace'::CoverSegment,32>::~BSTSmallArray<`anonymous namespace'::CoverSegment,32>
namespace f4m_141019330 {
// BSTSmallArray_dtor_5: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141019330 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141019330 {
    void BSTSmallArray_dtor_5();

    SmallArrayAllocator_141019330 allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray_141019330::BSTSmallArray_dtor_5()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141019330

// @f4 0x141019820
// `anonymous namespace'::CoverHeightArray::~CoverHeightArray
namespace f4m_141019830 {
// CoverHeightArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141019830 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141019830 {
    void CoverHeightArray_dtor();

    SmallArrayAllocator_141019830 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_141019830::CoverHeightArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141019830

// @f4 0x141019ee0
// AutoRegisterCombatObject<CombatMantlePathController>::`scalar deleting destructor'
namespace f4m_141019ef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMantlePathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMantlePathController@@@@)
template <>
class AutoRegisterCombatObject<CombatMantlePathController> : public AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMantlePathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMantlePathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMantlePathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141019ef0

// @f4 0x14101a330
// AutoRegisterCreator<CombatMantlePathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_14101a340 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMantlePathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101a340

// @f4 0x14101a6a0
// AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_14101a6b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101a6b0

// @f4 0x14101aab0
// BSTDerivedCreator<CombatMantlePathController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_14101aac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMantlePathController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMantlePathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMantlePathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101aac0

// @f4 0x14101b0b0
// CombatCoverSearch::`scalar deleting destructor'
namespace f4m_14101b0c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoverSearch;

void CombatCoverSearch_dtor(CombatCoverSearch* object);  // CombatCoverSearch's destructor

// src: RTTI (slot 0 of CombatCoverSearch's vtable, .?AVCombatCoverSearch@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatCoverSearch* object, unsigned int flags)
{
    CombatCoverSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b0c0

// @f4 0x14101b1d0
// CombatEnterCoverPathController::`scalar deleting destructor'
namespace f4m_14101b1e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatEnterCoverPathController;

void CombatEnterCoverPathController_dtor(CombatEnterCoverPathController* object);  // CombatEnterCoverPathController's destructor

// src: RTTI (slot 0 of CombatEnterCoverPathController's vtable, .?AVCombatEnterCoverPathController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatEnterCoverPathController* object, unsigned int flags)
{
    CombatEnterCoverPathController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b1e0

// @f4 0x14101b230
// CombatMantlePathController::`scalar deleting destructor'
namespace f4m_14101b240 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMantlePathController;

void CombatMantlePathController_dtor(CombatMantlePathController* object);  // CombatMantlePathController's destructor

// src: RTTI (slot 0 of CombatMantlePathController's vtable, .?AVCombatMantlePathController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMantlePathController* object, unsigned int flags)
{
    CombatMantlePathController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14101b240

// @f4 0x14101bbf0
// `anonymous namespace'::CoverHeightArray::AddHeight   combatcoverutilities.cpp:1615
namespace f4m_14101bc00 {
extern "C" void BSTArray_Add_7(void* array, unsigned char height, float length);

template<class T> inline T MinValue(T a, T b) { return b < a ? b : a; }
template<class T> inline T MaxValue(T a, T b) { T result = b; if (a > b) result = a; return result; }

namespace {
struct CoverHeightArray
{
    uint8_t pad00[0x210];
    uint8_t minHeight;
    uint8_t maxHeight;

    // src: PC_PDB_2019 0x14101bc00
    void AddHeight(unsigned char aucHeight, float afLength)
    {
        BSTArray_Add_7(this, aucHeight, afLength);
        minHeight = MinValue(aucHeight, minHeight);
        maxHeight = MaxValue(maxHeight, aucHeight);
    }
};
}

void CoverHeightArray_AddHeight(CoverHeightArray* obj, unsigned char aucHeight, float afLength)
{
    obj->AddHeight(aucHeight, afLength);
}
}   // namespace f4m_14101bc00

// @f4 0x14101d1e0
// BSTDerivedCreator<CombatEnterCoverPathController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14101d1f0 {
struct MemoryManager;
struct CombatPath;
struct CoverLocation;
struct CoverReservation;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    NiRefObject() throw() : referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

private:
    long referenceCount;
};

class CombatPathController : public NiRefObject
{
protected:
    CombatPathController() throw() : activePath(0) {}

private:
    CombatPath* activePath;
};

template <class Object>
struct Reference
{
    Object* pointer;
    Reference() throw() : pointer(0) {}
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
    CombatEnterCoverPathController() throw() {}

private:
    Reference<CoverLocation> cover;
    Reference<CombatPath> approach;
    Reference<CoverReservation> reservation;
    float targetPosition[3];
    uint32_t pathFlags;
};

CombatEnterCoverPathController* BSTDerivedCreator_Create_6()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(CombatEnterCoverPathController), 0, false);
    return memory ? new (memory) CombatEnterCoverPathController() : 0;
}
}   // namespace f4m_14101d1f0

// @f4 0x14101dd80
// BSTDerivedCreator<CombatMantlePathController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dd90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_11(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dd90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101e610
// CombatCoverLocation::GetCoverWorldHeight   combatcoverutilities.h:516
namespace f4m_14101e620 {
struct MovementQuery
{
    uint8_t queryState[0x44];
    float scale;
    uint8_t rangeState[0x30];
    float baseCost;
    uint8_t costState[0x24];
    float distance;

    uint8_t CombatCoverEdge_GetCoverHeight(float distance);
};

struct MovementEvaluator
{
    uint8_t evaluatorState[0x10];
    MovementQuery query;

    float CombatCoverLocation_GetCoverWorldHeight();
};

float MovementEvaluator::CombatCoverLocation_GetCoverWorldHeight()
{
    const float scaledCost = query.scale * 0.0f + query.baseCost;
    const uint8_t extraCost = query.CombatCoverEdge_GetCoverHeight(query.distance);
    return static_cast<float>(extraCost) + scaledCost;
}
}   // namespace f4m_14101e620

// @f4 0x14101fac0
// CombatCoverLocation::HasCoverStance   combatcoverutilities.h:506
namespace f4m_14101fad0 {
// Nothing in the executable names this function or the object it reads: no name covers the address and
// nothing anywhere refers to either, so both keep a placeholder built from the address.  The structure
// below is the read and nothing more - the code touches one dword at +0xa8 and writes nothing at all, so
// everything before that offset stays one opaque block rather than fields invented to fill it.
struct Holder_14101fad0
{
    unsigned char gap_00[0xa8];                 // +0x00: never looked at here
    unsigned int field_a8;                      // +0xa8: the only storage this function reaches
};

// Asks whether the stored value sits inside the closed range 2 through 5.  The value is read once and the
// question is then asked of it twice, at both ends; that single read is what the code does rather than two
// reads of the member, and it is why the value is held here.  The answer occupies one byte and every way
// through the function answers it the same way, so the whole job is the comparison.
//
// The bounds are left as the two ends of the range on purpose: the code reaches one subtraction and one
// unsigned comparison, which is where a compiler folds a two-ended question, and writing the subtraction
// out by hand instead - even at the same length - lands the load in a different register and subtracts the
// other way round.  Which side of the range the value comes from is not part of the question: read as a
// signed number the same two ends fold the same way, so nothing here says how the field was declared.
bool CombatCoverLocation_HasCoverStance(const Holder_14101fad0 *self)
{
    unsigned int value = self->field_a8;

    return value >= 2 && value <= 5;
}
}   // namespace f4m_14101fad0

// @f4 0x14101fde0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_14101fdf0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown14101fdf0SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown14101fdf0SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x14101fdf0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_14101fdf0

// @f4 0x1410204e0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_1410204f0 {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown1410204f0HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown1410204f0SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown1410204f0SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown1410204f0HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1410204f0
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410204f0

// @f4 0x1410207f0
// CombatCoverLocation::QCurrentCoverLocation   combatcoverutilities.h:497
namespace f4m_141020800 {
struct MovementState {
    const NiPoint3* CombatCoverLocation_QCurrentCoverLocation() const;

    uint8_t unk00[0x80];
    NiPoint3 basePosition;
    NiPoint3 activePosition;
    uint8_t unk98[0x10];
    int32_t state;
};

// The position to use for the current state.
const NiPoint3* MovementState::CombatCoverLocation_QCurrentCoverLocation() const {
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
        return &activePosition;
    default:
        return &basePosition;
    }
}
}   // namespace f4m_141020800

// @f4 0x141020870
// `anonymous namespace'::CoverSegment::QEndIndex   combatcoverutilities.cpp:1601
namespace f4m_141020880 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int CoverSegment_QEndIndex(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_141020880

// @f4 0x141020880
// BSNavmeshCoverEdge::QExtendEdge   bsnavmeshcoveredge.h:86
namespace f4m_141020890 {
extern const uint32_t BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[];

class BSNavmeshCoverEdge
{
public:
    uint16_t usVertexArray[4];
    uint32_t uiData;

    unsigned int QExtendEdge(unsigned int auiDirection) const;
};

// src: PC_PDB_2019 0x141020890
unsigned int BSNavmeshCoverEdge::QExtendEdge(unsigned int auiDirection) const
{
    uint64_t index = auiDirection;
    uint32_t data = *(const uint32_t*)((const uint8_t*)this + 4);
    const uint8_t* table = (const uint8_t*)BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK;
    index += index;
    data &= *(const uint32_t*)(table + index * 8);
    uint32_t shift = *(const uint32_t*)(table + index * 8 + 12);
    return data >> shift;
}
}   // namespace f4m_141020890

// @f4 0x141020960
// BSNavmeshCoverEdge::QHasLOS   bsnavmeshcoveredge.h:84
namespace f4m_141020970 {
struct FUN_141020970_Info
{
    uint32_t mask;
    uint8_t  unk04[0xc];
};

extern const FUN_141020970_Info BSNavmeshCoverEdgeBase_LOS_MASK[]; // 16-byte entries

// Reasoned: this object's flags (0x04) under the mask for entry i.
struct FUN_141020970_Object
{
    uint32_t BSNavmeshCoverEdge_QHasLOS(uint32_t index) const;

    uint32_t unk00;
    uint32_t flags; // 0x04
};

uint32_t FUN_141020970_Object::BSNavmeshCoverEdge_QHasLOS(uint32_t index) const
{
    return BSNavmeshCoverEdgeBase_LOS_MASK[index].mask & flags;
}
}   // namespace f4m_141020970

// @f4 0x141020a00
// FixedStrings::QMantleDistance   globalfunc.h:725
namespace f4m_141020a10 {
extern char FixedStrings_strMantleDistance;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QMantleDistance() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QMantleDistance() const
{
    return &FixedStrings_strMantleDistance;
}
}   // namespace f4m_141020a10

// @f4 0x141020a10
// FixedStrings::QMantleHeight   globalfunc.h:724
namespace f4m_141020a20 {
extern char FixedStrings_strMantleHeight;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QMantleHeight() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QMantleHeight() const
{
    return &FixedStrings_strMantleHeight;
}
}   // namespace f4m_141020a20

// @f4 0x141020a30
// `anonymous namespace'::CoverHeightArray::QMaxHeight   combatcoverutilities.cpp:1617
namespace f4m_141020a40 {
// CoverHeightArray_QMaxHeight: byte getter at far offset 0x211.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char CoverHeightArray_QMaxHeight(void* self) { return *(unsigned char*)((char*)self + 0x211); }
}   // namespace f4m_141020a40

// @f4 0x141020a70
// `anonymous namespace'::CoverHeightArray::QMinHeight   combatcoverutilities.cpp:1616
namespace f4m_141020a80 {
// CoverHeightArray_QMinHeight: byte getter at far offset 0x210.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char CoverHeightArray_QMinHeight(void* self) { return *(unsigned char*)((char*)self + 0x210); }
}   // namespace f4m_141020a80

// @f4 0x141020ad0
// FixedStrings::QPartialCover   globalfunc.h:689
namespace f4m_141020ae0 {
extern char FixedStrings_strPartialCover;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QPartialCover() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QPartialCover() const
{
    return &FixedStrings_strPartialCover;
}
}   // namespace f4m_141020ae0

// @f4 0x141020b80
// `anonymous namespace'::CoverSegment::QStartIndex   combatcoverutilities.cpp:1600
namespace f4m_141020b90 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int CoverSegment_QStartIndex(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141020b90

// @f4 0x1410213d0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_1410213e0 {
struct Object;

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
	Member178_Object k178;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u170);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k178, auiArg1);
}
}   // namespace f4m_1410213e0

// @f4 0x141021430
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_141021440 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType_2), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_4(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_4(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_4(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch; // +0x08 (+0x1d8)
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
protected:
    bool StartSearch();
};

// src: PC_PDB_2019 0x141021440
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        if (StartSearch()) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141021440

// @f4 0x1410216e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1410216f0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType_2), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_4(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_4(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_4(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch; // +0x08 (+0x1d8)
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
protected:
    bool StartSearch();
};

// src: PC_PDB_2019 0x1410216f0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        if (StartSearch()) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1410216f0

// @f4 0x141022090
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1410220a0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Counted_1410220a0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;           // 0x08
};

struct Slot_1410220a0
{
    char pad00[0x18];
    Counted_1410220a0* held;          // 0x18
};

struct Inner_1410220a0
{
    char pad00[0x130];
    Slot_1410220a0* slot;             // 0x130
};

class Checker_1410220a0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool Check(void* owner);  // 0x48
};

struct Owner_1410220a0
{
    char pad00[0x118];
    void* flagged;                    // 0x118
    char pad120[0x170 - 0x120];
    Checker_1410220a0* checker;       // 0x170
    char pad178[0x1d8 - 0x178];
    Inner_1410220a0* inner;           // 0x1d8

    bool CombatNavmeshSearchT_StartSearch();
};

//@@BODY
bool Owner_1410220a0::CombatNavmeshSearchT_StartSearch()
{
    bool result = flagged != 0;
    if (!result && checker->Check(this))
    {
        Slot_1410220a0* s = inner->slot;
        if (s)
        {
            Counted_1410220a0* p = s->held;
            if (p)
            {
                s->held = 0;
                if (AtomicDecrement(&p->refCount) == 0)
                    p->DeleteThis();
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1410220a0

// @f4 0x141022120
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_141022130 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Counted_1410220a0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;           // 0x08
};

struct Slot_1410220a0
{
    char pad00[0x18];
    Counted_1410220a0* held;          // 0x18
};

struct Inner_1410220a0
{
    char pad00[0x130];
    Slot_1410220a0* slot;             // 0x130
};

class Checker_1410220a0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool Check(void* owner);  // 0x48
};

struct Owner_1410220a0
{
    char pad00[0x118];
    void* flagged;                    // 0x118
    char pad120[0x170 - 0x120];
    Checker_1410220a0* checker;       // 0x170
    char pad178[0x1d8 - 0x178];
    Inner_1410220a0* inner;           // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_2();
};

//@@BODY
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch in the 2019 PC symbols; placeholder name kept (template: CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch)
bool Owner_1410220a0::CombatNavmeshSearchT_StartSearch_2()
{
    bool result = flagged != 0;
    if (!result && checker->Check(this))
    {
        Slot_1410220a0* s = inner->slot;
        if (s)
        {
            Counted_1410220a0* p = s->held;
            if (p)
            {
                s->held = 0;
                if (AtomicDecrement(&p->refCount) == 0)
                    p->DeleteThis();
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_141022130

// @f4 0x142ab7e00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab7e10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab7e10

// @f4 0x142ab7e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab7e20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab7e20

// @f4 0x142ab7e20
// `dynamic initializer for 'CombatCurrentCoverLocationKey''   combatcoverutilities.cpp:147
namespace f4m_142ab7e30 {
extern char DAT_142d5ada8;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatCurrentCoverLocationKey_f;
extern char DAT_142d5ad68;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_4();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatCurrentCoverLocationKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatCurrentCoverLocationKey() {
    CombatBlackboardMemberBase_ctor(&CombatCurrentCoverLocationKey_f, &DAT_142d5ada8);
    CombatCurrentCoverLocationKey_f.vtable = &DAT_142d5ad68;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_4();
    CombatBlackboardManager_AddMember(manager, &CombatCurrentCoverLocationKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatCurrentCoverLocationKey);
}
}   // namespace f4m_142ab7e30

// @f4 0x142ab7f50
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestFindCover''   combatcoverutilities.cpp:124
namespace f4m_142ab7f60 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestFindCover();

extern StaticSlot DAT_145ad7450;
extern StaticSlot DAT_145ad7458;
extern StaticSlot DAT_145ad7460;
extern StaticSlot DAT_145ad7468;
extern StaticSlot DAT_145ad7470;
extern StaticSlot DAT_145ad7478;
extern char DAT_142d5ac60;
extern char DAT_142d5ac80;
extern char DAT_142d5ac98;
extern char DAT_142d5acb8;
extern char DAT_142d5acd8;
extern char DAT_142d5acf8;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindCover() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&DAT_145ad7450, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ad7458, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ad7460);
    DAT_145ad7450.vtable = &DAT_142d5ac60;
    DAT_145ad7458.vtable = &DAT_142d5ac80;
    DAT_145ad7460.vtable = &DAT_142d5ac98;
    DAT_145ad7468.vtable = &DAT_142d5acb8;
    DAT_145ad7470.vtable = &DAT_142d5acd8;
    DAT_145ad7478.vtable = &DAT_142d5acf8;
    atexit_f(destroy_autoRegisterCombatPathingRequestFindCover);
}
}   // namespace f4m_142ab7f60

// @f4 0x142ab7ff0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab8000 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab8000

// @f4 0x142ab8070
// `anonymous namespace'::`dynamic initializer for 'registerCombatCoverLocation''   combatcoverutilities.cpp:118
namespace f4m_142ab8080 {
struct GlobalObject;
extern GlobalObject DAT_145ad7430;
void AutoRegisterCombatObject_ctor_5(GlobalObject* object);
void destroy_registerCombatCoverLocation();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverLocation()
{
    AutoRegisterCombatObject_ctor_5(&DAT_145ad7430);
    return atexit_f(destroy_registerCombatCoverLocation);
}
}   // namespace f4m_142ab8080

// @f4 0x142ab8090
// `anonymous namespace'::`dynamic initializer for 'registerCombatCoverSearch''   combatcoverutilities.cpp:116
namespace f4m_142ab80a0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7420;
void AutoRegisterCombatObject_ctor_6(GlobalObject* object);
void destroy_registerCombatCoverSearch();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearch()
{
    AutoRegisterCombatObject_ctor_6(&DAT_145ad7420);
    return atexit_f(destroy_registerCombatCoverSearch);
}
}   // namespace f4m_142ab80a0

// @f4 0x142ab80b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatCoverSearchDebugData''   combatcoverutilities.cpp:119
namespace f4m_142ab80c0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7438;
void AutoRegisterCombatObject_ctor_7(GlobalObject* object);
void destroy_registerCombatCoverSearchDebugData();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearchDebugData()
{
    AutoRegisterCombatObject_ctor_7(&DAT_145ad7438);
    return atexit_f(destroy_registerCombatCoverSearchDebugData);
}
}   // namespace f4m_142ab80c0

// @f4 0x142ab80d0
// `anonymous namespace'::`dynamic initializer for 'registerCombatCoverSearchResult''   combatcoverutilities.cpp:117
namespace f4m_142ab80e0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7428;
void AutoRegisterCombatObject_ctor_8(GlobalObject* object);
void destroy_registerCombatCoverSearchResult();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearchResult()
{
    AutoRegisterCombatObject_ctor_8(&DAT_145ad7428);
    return atexit_f(destroy_registerCombatCoverSearchResult);
}
}   // namespace f4m_142ab80e0

// @f4 0x142ab80f0
// `anonymous namespace'::`dynamic initializer for 'registerCombatEnterCoverPathController''   combatcoverutilities.cpp:120
namespace f4m_142ab8100 {
struct GlobalObject;
extern GlobalObject DAT_145ad7440;
void AutoRegisterCombatObject_ctor_9(GlobalObject* object);
void destroy_registerCombatEnterCoverPathController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatEnterCoverPathController()
{
    AutoRegisterCombatObject_ctor_9(&DAT_145ad7440);
    return atexit_f(destroy_registerCombatEnterCoverPathController);
}
}   // namespace f4m_142ab8100

// @f4 0x142ab8110
// `anonymous namespace'::`dynamic initializer for 'registerCombatMantlePathController''   combatcoverutilities.cpp:121
namespace f4m_142ab8120 {
struct GlobalObject;
extern GlobalObject DAT_145ad7448;
void AutoRegisterCombatObject_ctor_10(GlobalObject* object);
void destroy_registerCombatMantlePathController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMantlePathController()
{
    AutoRegisterCombatObject_ctor_10(&DAT_145ad7448);
    return atexit_f(destroy_registerCombatMantlePathController);
}
}   // namespace f4m_142ab8120

// @f4 0x142ab8130
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab8140 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad74b4;
extern float DAT_145ad74b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad74b4 = fBS2HkScaleSC_f;
	DAT_145ad74b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab8140

// @f4 0x142ab8160
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab8170 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad74a4;
extern float DAT_145ad74a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad74a4 = fHk2BSScaleSC;
	DAT_145ad74a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab8170

// @f4 0x142bea0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bea0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bea0b0

// @f4 0x142bea0b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bea0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bea0c0

// @f4 0x142bea0c0
// `dynamic atexit destructor for 'CombatCurrentCoverLocationKey''
namespace f4m_142bea0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatCurrentCoverLocationKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatCurrentCoverLocationKey() { CombatBlackboardMemberBase_dtor(&CombatCurrentCoverLocationKey_f); }
}   // namespace f4m_142bea0d0

// @f4 0x142bea0d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestFindCover''
namespace f4m_142bea0e0 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145ad7450;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestFindCover()
{
    DAT_145ad7450.~CreatorRegistrations();
}
}   // namespace f4m_142bea0e0

// @f4 0x142bea110
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatCoverLocation''
namespace f4m_142bea120 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations DAT_145ad7430;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_registerCombatCoverLocation()
{
    DAT_145ad7430.~CreatorRegistrations();
}
}   // namespace f4m_142bea120

// @f4 0x142bea120
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatCoverSearch''
namespace f4m_142bea130 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7420;

void destroy_registerCombatCoverSearch()
{
    DAT_145ad7420 = &DAT_142d096b8;
}
}   // namespace f4m_142bea130

// @f4 0x142bea130
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatCoverSearchDebugData''
namespace f4m_142bea140 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7438;

void destroy_registerCombatCoverSearchDebugData()
{
    DAT_145ad7438 = &DAT_142d096b8;
}
}   // namespace f4m_142bea140

// @f4 0x142bea140
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatCoverSearchResult''
namespace f4m_142bea150 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7428;

void destroy_registerCombatCoverSearchResult()
{
    DAT_145ad7428 = &DAT_142d096b8;
}
}   // namespace f4m_142bea150

// @f4 0x142bea150
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatEnterCoverPathController''
namespace f4m_142bea160 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7440;

void destroy_registerCombatEnterCoverPathController()
{
    DAT_145ad7440 = &DAT_142d096b8;
}
}   // namespace f4m_142bea160

// @f4 0x142bea160
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMantlePathController''
namespace f4m_142bea170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7448;

void destroy_registerCombatMantlePathController()
{
    DAT_145ad7448 = &DAT_142d096b8;
}
}   // namespace f4m_142bea170
