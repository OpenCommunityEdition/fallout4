#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>

// @f4 0x14249cbc0
// BSPathingSolution::ComputeVirtualPathLength   bspathingsolution.cpp:134
namespace f4m_14249cbd0 {
class BSVirtualPathingNode
{
public:
	float x;
	float y;
	float z;
	unsigned int unk0C;
	unsigned int unk10;
	unsigned int unk14;
	unsigned int unk18;
	unsigned int unk1C;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2C;
	unsigned int unk30;
	unsigned int unk34;

	bool IsVirtualTeleportDoorNode() const;
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
	unsigned int uiFlags;
	union
	{
		T* pHeap;
		char cLocal[sizeof(T) * N];
	};
	unsigned int uiSize;
	const T* GetData() const { return (uiFlags & 0x80000000) ? (const T*)cLocal : pHeap; }
	const T& operator[](unsigned int i) const { return GetData()[i]; }
};

class BSIntrusiveRefCounted
{
public:
	volatile unsigned int uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
	BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
	int iFirstLoadedVirtualNodeIndex;
	int iLastLoadedVirtualNodeIndex;

	float ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const;
};

// src: PC_PDB_2019 0x14249cbd0
float BSPathingSolution::ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const
{
	float fLength = 0.0f;
	for (unsigned int i = aiFirstNode + 1; i <= aiLastNode; ++i)
	{
		const BSVirtualPathingNode& kPrev = VirtualPathingNodes[i - 1];
		if (!kPrev.IsVirtualTeleportDoorNode())
		{
			const BSVirtualPathingNode& kCur = VirtualPathingNodes[i];
			float fDX = kCur.x - kPrev.x;
			float fDY = kCur.y - kPrev.y;
			fLength += sqrtf(fDX * fDX + fDY * fDY);
		}
	}
	return fLength;
}
}   // namespace f4m_14249cbd0

// @f4 0x14249cca0
// BSPathingSolution::ComputeVirtualDistanceBetweenParameters   bspathingsolution.cpp:168
namespace f4m_14249ccb0 {
struct Point2 {
  float x, y;
  Point2(float a, float b) : x(a), y(b) {}
  Point2 operator-(const Point2 &b) const { return Point2(x - b.x, y - b.y); }
  float length() const { return sqrtf(x * x + y * y); }
};
struct PathNode {
  Point2 position;
  char pathState[48];
};

extern bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(const PathNode *node);

struct SmallPathNodes {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    PathNode *heap;
    unsigned char local[sizeof(PathNode) * 2];
  } nodes;
  unsigned count;

  const PathNode *data() const {
    return local ? reinterpret_cast<const PathNode *>(nodes.local) : nodes.heap;
  }
  const PathNode &operator[](unsigned i) const { return data()[i]; }
};
struct Path {
  void *owner;
  SmallPathNodes points;
  const PathNode &operator[](unsigned i) const { return points[i]; }
  float segmentLength(unsigned i, unsigned next) const {
    const PathNode &a = (*this)[i];
    const PathNode &b = (*this)[next];
    return (b.position - a.position).length();
  }
};

float BSPathingSolution_ComputeVirtualDistanceBetweenParameters(const Path &path, float start, float end) {
  float total = 0.0f;
  if (path.points.count >= 2) {
    float span = end - start;
    if (span > 0.0001f) {
      unsigned first = static_cast<unsigned>(start);
      unsigned last = static_cast<unsigned>(end - 0.0001f);
      if (first == last) {

        const PathNode &a = path[first];
        const PathNode &b = path[first + 1];
        if (!BSVirtualPathingNode_IsVirtualTeleportDoorNode(&a)) {
          Point2 delta = b.position - a.position;
          total = delta.length() * span;
        }
      } else {
        float beginFraction = start - first;
        total = beginFraction * path.segmentLength(first, first + 1);
        float endFraction = end - last;
        total += endFraction * path.segmentLength(last, last + 1);
        for (unsigned i = first + 1; i < last; ++i)
          total += path.segmentLength(i, i + 1);
      }
    }
  }
  return total;
}
}   // namespace f4m_14249ccb0

// @f4 0x14249d0a0
// BSPathingSolution::ComputeDetailedPathLength   bspathingsolution.cpp:227
namespace f4m_14249d0b0 {
struct PathPoint {
    float x, y, z;

    float distanceTo(const PathPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct PathNode {
    PathPoint position;
    unsigned char nodeData[60];
};

struct PathNodes : BSTArrayHeapAllocator, BSTArrayBase {
    const PathNode& operator[](unsigned index) const {
        return static_cast<const PathNode*>(data)[index];
    }
};

struct NavigationPath {
    unsigned char pathState[0x90];
    PathNodes nodes;
};

float BSPathingSolution_ComputeDetailedPathLength(const NavigationPath* path) {
    float length = 0.0f;
    for (unsigned i = 1; i < path->nodes.size; ++i) {
        length += path->nodes[i].position.distanceTo(path->nodes[i - 1].position);
    }
    return length;
}
}   // namespace f4m_14249d0b0

// @f4 0x14249d680
// BSPathingSolution::ComputeDistanceToNode   bspathingsolution.cpp:573
namespace f4m_14249d690 {
struct PathPoint {
    float x, y, z;

    float distanceTo(const PathPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct PathNode {
    PathPoint position;
    unsigned char nodeData[60];
};

struct PathNodes : BSTArrayHeapAllocator, BSTArrayBase {
    const PathNode& operator[](unsigned index) const {
        return static_cast<const PathNode*>(data)[index];
    }
};

struct NavigationPath {
    unsigned char pathState[0x90];
    PathNodes nodes;
};

extern float BSPathingSolution_ComputeDetailedPathLength(const NavigationPath* path);

float BSPathingSolution_ComputeDistanceToNode(const NavigationPath* path, unsigned endIndex) {
    if (!path->nodes.size)
        return 0.0f;
    if (endIndex >= path->nodes.size - 1)
        return BSPathingSolution_ComputeDetailedPathLength(path);
    float length = 0.0f;
    for (unsigned i = 0; i < endIndex; ++i) {
        length += path->nodes[i].position.distanceTo(path->nodes[i + 1].position);
    }
    return length;
}
}   // namespace f4m_14249d690

// @f4 0x14249d8d0
// BSPathingSolution::ComputeDistanceBetweenNodes   bspathingsolution.cpp:600
namespace f4m_14249d8e0 {
struct CurveVector
{
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    CurveVector operator-(const CurveVector &other) const
    {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }
    float lengthSquared() const
    {
        return x * x + y * y + z * z;
    }
};

struct CurveKnot
{
    CurveVector position;
    unsigned char knotData[44];
    CurveVector tangent;
    float parameter;
};
struct KnotStorage
{
    CurveKnot *knots;
    unsigned capacity;
};
struct CurvePath
{
    unsigned char pathData[0x90];
    KnotStorage storage;
    unsigned count;
};

// src: reasoned from the waypoint range and accumulated segment lengths
float MeasurePathLength(const CurvePath &path, unsigned first, unsigned last)
{
    float distance = 0.0f;
    if (path.count) {
        unsigned end = last < path.count - 1 ? last : path.count - 1;
        for (unsigned i = first; i < end; ++i) {
            CurveVector delta = path.storage.knots[i].position - path.storage.knots[i + 1].position;
            distance += sqrtf(delta.lengthSquared());
        }
    }
    return distance;
}
}   // namespace f4m_14249d8e0

// @f4 0x14249ddd0
// BSPathingSolution::ComputeLocationFromParameter   bspathingsolution.cpp:266
namespace f4m_14249dde0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 { public: void Set(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; } };
extern NiPoint3 NiPoint3_ZERO;
extern float DAT_142c48d68;
class BSPathingSpline {
    NiPoint3 start,end,tangentA,tangentB,offset; float scale;
public:
    BSPathingSpline():start(NiPoint3_ZERO),end(NiPoint3_ZERO),tangentA(NiPoint3_ZERO),tangentB(NiPoint3_ZERO),offset(NiPoint3_ZERO),scale(DAT_142c48d68) {}
    void SetKeys(const NiPoint3&,const NiPoint3&,const NiPoint3&,const NiPoint3&,bool);
    void Interpolate(float,NiPoint3&);
};
struct BSPathingNode { NiPoint3 position; char pathData[44]; NiPoint3 tangent; unsigned flags; };
class BSPathingSolution {
    char virtualNodes[144]; BSTArrayHeapAllocator currentNodes; BSTArrayBase nodeCount;
    const BSPathingNode& node(unsigned i) const { return static_cast<const BSPathingNode*>(currentNodes.data)[i]; }
public: bool ComputeLocationFromParameter(float,NiPoint3A&) const;
};
// src: PC_PDB_2019 0x14249dde0
bool BSPathingSolution::ComputeLocationFromParameter(float parameter,NiPoint3A& out) const {
    unsigned last = nodeCount.size - 1;
    int index = static_cast<int>(parameter);
    float fraction = parameter - index;
    bool valid = index >= 0;
    if (valid) {
        if (index < static_cast<int>(last)) {
            BSPathingSpline spline;
            const BSPathingNode& a = node(index);
            const BSPathingNode& b = node(index+1);
            spline.SetKeys(a.position,a.tangent,b.position,b.tangent,false);
            spline.Interpolate(fraction,out);
        } else {
            out.Set(node(last).position);
            valid = index == static_cast<int>(last) && fraction == 0.0f;
        }
    } else out.Set(node(last).position);
    return valid;
}
}   // namespace f4m_14249dde0

// @f4 0x14249e810
// BSPathingSolution::GetSplineParametersFromPercentage   bspathingsolution.cpp:716
namespace f4m_14249e820 {
// src: PC_PDB_2019 0x14249e820


class BSVirtualPathingNode {
public:
    char cData[0x38];
};

class BSPathingNode {
public:
    NiPoint3 kPosition;
    char cData[0x48 - 0xc];
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity;
};

template <uint32_t BYTES>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        char cLocal[BYTES];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

extern const float DAT_142c48d60;   // 1.0f

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    float GetSplineParametersFromPercentage(float afPathPercent, float afPathLength, unsigned int& ariOutNodeIndex) const;

    float GetSegmentLength(int aiIndex) const {
        if (aiIndex >= static_cast<int>(CurrentPathingNodes.GetSize()) - 1) {
            return 0.0f;
        }
        const NiPoint3& rStart = CurrentPathingNodes[aiIndex].kPosition;
        const NiPoint3& rEnd = CurrentPathingNodes[aiIndex + 1].kPosition;
        float fX = rStart.x - rEnd.x;
        float fY = rStart.y - rEnd.y;
        float fZ = rStart.z - rEnd.z;
        return sqrtf(fX * fX + fY * fY + fZ * fZ);
    }

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

float BSPathingSolution::GetSplineParametersFromPercentage(float afPathPercent, float afPathLength, unsigned int& ariOutNodeIndex) const {
    float fPercent = afPathPercent > 1.0f ? 1.0f : (afPathPercent >= 0.0f ? afPathPercent : 0.0f);
    float fTargetLength = fPercent * afPathLength;
    float fParameter;
    ariOutNodeIndex = 0;
    uint32_t uiNodeCount = CurrentPathingNodes.GetSize();
    float fLength = 0.0f;
    for (uint32_t i = 0; i < uiNodeCount - 1; ++i) {
        float fSegmentLength = GetSegmentLength(i);
        float fNewLength = fSegmentLength + fLength;
        if (fNewLength >= fTargetLength) {
            ariOutNodeIndex = i;
            if (fSegmentLength != 0.0f)
                fParameter = (fTargetLength - fLength) / fSegmentLength;
            else
                fParameter = 0.0f;
            goto Done;
        }
        fLength = fNewLength;
    }
    ariOutNodeIndex = uiNodeCount - 2;
    fParameter = 1.0f;
Done:
    return static_cast<float>(ariOutNodeIndex) + fParameter;
}
}   // namespace f4m_14249e820

// @f4 0x14249e920
// BSPathingSolution::GetPrevAndNextNodeIndex   bspathingsolution.cpp:1124
namespace f4m_14249e930 {
struct Key_14249e930 { char data[0x38]; };

bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(Key_14249e930* key);

struct KeyTrack_14249e930 {
    Key_14249e930* Get(uint32_t i) { return &((Key_14249e930*)GetData())[i]; }
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    void BSPathingSolution_GetPrevAndNextNodeIndex(float time, uint32_t* index, uint32_t* nextIndex);

    char pad00[8];
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    union {
        void* heap;
        char local[0x70];
    };                      // 0x10
    uint32_t size;          // 0x80
};

void KeyTrack_14249e930::BSPathingSolution_GetPrevAndNextNodeIndex(float time, uint32_t* index, uint32_t* nextIndex)
{
    if (time == (float)(size - 1)) {
        *index = size - 2;
        *nextIndex = size - 1;
        return;
    }
    *index = (int)time;
    float fraction = time - (float)(int)*index;
    if (fraction == 0.0f) {
        if (BSVirtualPathingNode_IsVirtualTeleportDoorNode(Get(*index)))
            --*index;
    }
    *nextIndex = *index + 1;
}
}   // namespace f4m_14249e930

// @f4 0x14249eec0
// BSPathingSolution::FindPointOnVirtualPath   bspathingsolution.cpp:1511
namespace f4m_14249eed0 {
struct PathSurface;
struct SurfaceMethods {
  void (*destroy)(PathSurface *, unsigned);
  void *queries[10];
  bool (*connected)(PathSurface *, PathSurface *const &);
};
struct PathSurface {
  SurfaceMethods *methods;
  long refs;
  void retain() { _InterlockedIncrement(&refs); }
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
struct PathPoint {
  float x, y, z;
  PathPoint operator-(const PathPoint &rhs) const {
    PathPoint result = *this;
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  void scale(float s) {
    x *= s;
    y *= s;
    z *= s;
  }
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct PathLocation {
  PathPoint point;
  char locationData[0x30 - 12];
};
struct PathNode : PathLocation {
  void *link;
  PathSurface *const &BSPathingLocation_GetCell() const;
  bool BSVirtualPathingNode_IsVirtualTeleportDoorNode() const;
};
extern PathLocation *BSPathingLocation_ctor(PathLocation *, const PathPoint &,
                                   const PathLocation &);
extern void BSPathingLocation_op_assign(PathLocation *, const PathLocation &);
extern void BSPathingLocation_dtor(PathLocation *);
struct NavigationPath {
  char pathHeader[8];
  unsigned flags;
  union {
    PathNode *allocated;
    PathNode inPlace[2];
  } storage;
  unsigned count;
  unsigned local() const { return flags >> 31; }
  PathNode &at(unsigned i) {
    return (local() ? storage.inPlace : storage.allocated)[i];
  }
  bool BSPathingSolution_FindPointOnVirtualPath(float parameter, float distance, bool forward,
                     float &outParameter, PathLocation &out);
};
bool NavigationPath::BSPathingSolution_FindPointOnVirtualPath(float parameter, float distance,
                                   bool forward, float &outParameter,
                                   PathLocation &out) {
  int first, second;
  if (parameter == float(count - 1)) {
    first = count - 2;
    second = count - 1;
  } else {
    first = int(parameter);
    if (parameter - float(first) == 0.0f && at(first).BSVirtualPathingNode_IsVirtualTeleportDoorNode())
      --first;
    second = first + 1;
  }
  float fraction =
      forward ? parameter - float(first) : float(second) - parameter;
  bool found = false;
  while (!found) {
    if (forward) {
      if (second >= int(count))
        break;
    } else if (second <= 0)
      break;
    PathNode &start = at(first), &end = at(second);
    PathSurface *left = start.BSPathingLocation_GetCell();
    if (left)
      left->retain();
    PathSurface *const &surface = end.BSPathingLocation_GetCell();
    PathSurface *right = surface;
    if (surface)
      surface->retain();
    if (left && right && left->methods->connected(left, right)) {
      const PathPoint &origin = start.point;
      const PathPoint &finish = end.point;
      PathPoint delta = finish - origin;
      if (!forward)
        delta.scale(-1.0f);
      float remaining = delta.length() * (1.0f - fraction);
      if (remaining > distance) {
        float t = fraction + distance / remaining;
        PathPoint point = {origin.x + delta.x * t, origin.y + delta.y * t,
                           origin.z + delta.z * t};
        PathLocation result;
        BSPathingLocation_op_assign(&out, *BSPathingLocation_ctor(&result, point, start));
        BSPathingLocation_dtor(&result);
        outParameter = float(first) + t;
        found = true;
      } else
        distance -= remaining;
    }
    fraction = 0.0f;
    if (forward) {
      ++second;
      ++first;
    } else {
      --second;
      --first;
    }
    if (right)
      right->release();
    if (left)
      left->release();
  }
  return found;
}
}   // namespace f4m_14249eed0

// @f4 0x14249f320
// BSPathingSolution::ComputeDistanceFromPathAndGoal   bspathingsolution.cpp:1195
namespace f4m_14249f330 {
extern const float DAT_142c48d68;

struct PathSpaceRef;

class PathSpace {
public:
    virtual ~PathSpace();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual bool IsCompatible(const PathSpaceRef& other) const;
};

struct PathSpaceRef {
    PathSpace* object;

    PathSpace* operator->() const { return object; }
};

// A position on a path together with the space it lies in.
struct PathLocation {
    float x;
    float y;
    float z;
    float unk0C;
    void* unk10;
    void* unk18;
    PathSpaceRef space;

    const PathSpaceRef& BSPathingLocation_GetCell() const;
};

struct PathProjection {
    float x;
    float y;
    float z;
    float distance;
    float horizontalDistance;
    float distanceFromStart;
    float distanceToEnd;
};

struct PathLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const PathLocation* GetData() const { return size == 0 ? 0 : static_cast<const PathLocation*>(data); }
};

float FindClosestPointFunctor_f(const void* path, float parameter);

class PathFollower {
public:
    bool BSPathingSolution_ComputeDistanceFromPathAndGoal(const PathLocation& location, PathProjection& projection);

    void BSPathingSolution_FindClosestPointOnPathImpl(float (*distance)(const void*, float), const PathLocation& location, float start, float* parameter, PathProjection& projection);
    float BSPathingSolution_ComputeDistanceBetweenParameters(float from, float to);

    PathLocationArray& GetLocations() { return *reinterpret_cast<PathLocationArray*>(reinterpret_cast<uint8_t*>(this) + 0x90); }
};

bool PathFollower::BSPathingSolution_ComputeDistanceFromPathAndGoal(const PathLocation& location, PathProjection& projection) {
    if (GetLocations().size != 0) {
        PathSpace* space = location.BSPathingLocation_GetCell().object;
        const PathSpaceRef& other = GetLocations().GetData()->BSPathingLocation_GetCell();
        if (space->IsCompatible(other)) {
            float parameter = DAT_142c48d68;
            BSPathingSolution_FindClosestPointOnPathImpl(FindClosestPointFunctor_f, location, 0.0f, &parameter, projection);
            float dx = projection.x - location.x;
            float dy = projection.y - location.y;
            float dz = projection.z - location.z;
            projection.distance = sqrtf(dx * dx + dy * dy + dz * dz);
            projection.horizontalDistance = sqrtf(dx * dx + dy * dy);
            projection.distanceFromStart = BSPathingSolution_ComputeDistanceBetweenParameters(0.0f, parameter);
            projection.distanceToEnd = BSPathingSolution_ComputeDistanceBetweenParameters(parameter, static_cast<float>(GetLocations().GetSize() - 1));
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14249f330

// @f4 0x14249f460
// BSPathingSolution::FindMaximumSpeedAtParameter   bspathingsolution.cpp:1434
namespace f4m_14249f470 {
// src: PC_PDB_2019 0x14249f470
class NiPoint3
{
public:
    float GetZAngleFromVector() const;
    float x, y, z;
};
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

namespace MovementUtils
{
    float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float afA, float afB, float afC, float afDistance, float afAngle);
}

static inline float NormalizeAngle_14249f470(float afAngle)
{
    if (afAngle > 3.14159265f)
        return fmodf(afAngle - -3.14159265f, 6.28318531f) - 3.14159265f;
    if (afAngle < -3.14159265f)
        return fmodf(afAngle - -3.14159265f, 6.28318531f) + 3.14159265f;
    return afAngle;
}

class BSPathingSolution
{
public:
    bool FindTangentOnPath(float afParameter, NiPoint3& arTangent) const;
    float FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC, float afA, float afB, float afC) const;
};

float BSPathingSolution::FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC, float afA, float afB, float afC) const
{
    float fSpeed = 3.402823466e+38f;
    NiPoint3 tangentOnPath = NiPoint3_ZERO;
    if (FindTangentOnPath(aParameterC, tangentOnPath) && (tangentOnPath.x != 0.0f || tangentOnPath.y != 0.0f))
    {
        float fAngle = NormalizeAngle_14249f470(tangentOnPath.GetZAngleFromVector() - aCurrentYawAngleC);
        fSpeed = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(afA, afB, afC, aParameterDistanceC, fAngle);
    }
    return fSpeed;
}
}   // namespace f4m_14249f470

// @f4 0x14249f580
// BSPathingSolution::FindMaximumSpeedAtDistanceAheadOfParameter   bspathingsolution.cpp:1454
namespace f4m_14249f590 {
class NiPoint3 {
public:
    float GetZAngleFromVector() const;
    bool IsZeroXY() const { return x == 0.0f && y == 0.0f; }

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSPathingNode;

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        explicit SqrLengthFromPointFunctor(const NiPoint3& point) : point(&point) {}

    private:
        const NiPoint3* point;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float parameter, NiPoint3A& location) const;
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;
    float FindMaximumSpeedAtParameter(float heading, float parameter, float distance, float acceleration,
                                      float maxTurnRate, float maxSpeed);
    float FindMaximumSpeedAtDistanceAheadOfParameter(float parameter, float distance, float acceleration,
                                                     float maxTurnRate, float maxSpeed);


    bool FindPointOnPath(float parameter, float distance, bool forward, float& parameterOut,
                         NiPoint3A& locationOut, float tolerance) const
    {
        bool found = HasPath();
        if (found) {
            NiPoint3A location;
            ComputeLocationFromParameter(parameter, location);
            BSPathingSpline::SqrLengthFromPointFunctor distanceFromLocation(location);
            found = FindPointOnPathImpl(distanceFromLocation, parameter, distance, forward, parameterOut, locationOut,
                                        tolerance);
        }
        return found;
    }
private:
    template <class Functor>
    bool FindPointOnPathImpl(Functor& functor, float parameter, float distance, bool forward,
                             float& parameterOut, NiPoint3& locationOut, float tolerance) const;

    bool HasPath() const { return nodes.size > 0; }

    unsigned char pathState[0x90];
    BSTArray<BSPathingNode> nodes;
};

// src: PC_PDB_2019 0x14249f590
float BSPathingSolution::FindMaximumSpeedAtDistanceAheadOfParameter(float parameter, float distance,
                                                                   float acceleration, float maxTurnRate,
                                                                   float maxSpeed)
{
    float speed = FLT_MAX;
    float parameterAhead = parameter;
    NiPoint3 tangent;
    NiPoint3A locationAhead;
    if (FindPointOnPath(parameter, distance, true, parameterAhead, locationAhead, 1.0f) &&
        FindTangentOnPath(parameter, tangent) && !tangent.IsZeroXY()) {
        speed = FindMaximumSpeedAtParameter(tangent.GetZAngleFromVector(), parameterAhead, distance, acceleration,
                                            maxTurnRate, maxSpeed);
    }
    return speed;
}
}   // namespace f4m_14249f590

// @f4 0x1424a07e0
// `anonymous namespace'::FindClosestPointFunctor   bspathingsolution.cpp:890
namespace f4m_1424a07f0 {
struct Vec3 { float x, y, z; };
void BSNavmeshMath_ProjectPointOntoSegment(Vec3* a, Vec3* b, Vec3* c, float* t, Vec3* out);

bool FindClosestPointFunctor_f(Vec3* a, Vec3* b, Vec3* c, Vec3* closest, float* distance, float* t)
{
    BSNavmeshMath_ProjectPointOntoSegment(a, b, c, t, closest);
    float dx = a->x - closest->x;
    float dy = a->y - closest->y;
    float dz = a->z - closest->z;
    float d2 = dx*dx;
    d2 += dy*dy;
    d2 += dz*dz;
    *distance = sqrtf(d2);
    return true;
}
}   // namespace f4m_1424a07f0

// @f4 0x1424a0c10
// BSPathingSolution::FindClosestPointOnPathImpl<bool __cdecl(NiPoint3 const &,NiPoint3 const &,NiPoint3 const &,NiPoint3 &,float &,float &)>   bspathingsolution.cpp:950
namespace f4m_1424a0c20 {
struct CurveVector
{
    float x, y, z;

    CurveVector()
    {
    }
    CurveVector(const CurveVector &other) : x(other.x), y(other.y), z(other.z)
    {
    }

    CurveVector &operator=(const CurveVector &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const CurveVector NiPoint3_ZERO;
extern const float DAT_142c52e94;
extern const CurveVector NiPoint3_INFINITY_POINT3;

struct HermiteSegment;
void BSPathingSpline_SetKeys(HermiteSegment &, const CurveVector &, const CurveVector &, const CurveVector &,
                   const CurveVector &, bool);
struct HermiteSegment
{
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
    HermiteSegment()
        : cubic(NiPoint3_ZERO), quadratic(NiPoint3_ZERO), linear(NiPoint3_ZERO), origin(NiPoint3_ZERO),
          displacement(NiPoint3_ZERO), inversePlanarLengthSquared(FLT_MAX)
    {
    }
};

struct CurveKnot
{
    CurveVector position;
    unsigned char knotData[44];
    CurveVector tangent;
    float parameter;
};
struct CurvePath
{
    unsigned char pathData[0x90];
    CurveKnot *knots;
    unsigned capacity;
    unsigned allocationState;
    unsigned count;
};

typedef bool (*CurveTest)(void*, const CurveVector&, const CurveVector&, CurveVector&, float&, float&);
void BSPathingSpline_FindClosestPointOnSpline(const HermiteSegment*, CurveTest, void*, float, unsigned, float&, CurveVector&, float&);

void BSPathingSolution_FindClosestPointOnPathImpl(const CurvePath* path, CurveTest test, CurveVector& query, float start,
                   float& parameter, CurveVector& point)
{
    unsigned count = path->count;
    unsigned initial = static_cast<unsigned>(start);
    if (initial + 1 < count) {
        unsigned key = initial;
        float local = start - static_cast<float>(key);
        float bestParameter = 0.0f;
        CurveVector bestPoint = NiPoint3_INFINITY_POINT3;
        float bestDistance = FLT_MAX;
        bool searching = true;
        for (; key + 1 < count && searching; ++key) {
            HermiteSegment segment;
            const CurveKnot& a = path->knots[key];
            const CurveKnot& b = path->knots[key + 1];
            BSPathingSpline_SetKeys(segment, a.position, a.tangent, b.position, b.tangent, false);
            float fraction = 0.0f;
            float distance = 0.0f;
            CurveVector hit;
            BSPathingSpline_FindClosestPointOnSpline(&segment, test, &query, local, 10, fraction, hit, distance);
            if (distance <= bestDistance) {
                bestDistance = distance;
                bestParameter = static_cast<float>(key) + fraction;
                if (bestParameter > static_cast<float>(count - 1))
                    bestParameter = static_cast<float>(count - 1);
                else if (bestParameter < 0.0f)
                    bestParameter = 0.0f;
                bestPoint = hit;
                searching = distance >= DAT_142c52e94;
            }
            local = 0.0f;
        }
        parameter = bestParameter;
        point = bestPoint;
    } else if (count) {
        parameter = static_cast<float>(count - 1);
        point = path->knots[count - 1].position;
    } else {
        parameter = 0.0f;
        point = query;
    }
}
}   // namespace f4m_1424a0c20

// @f4 0x1424a0f10
// BSPathingSpline::FindClosestPointOnSpline<bool __cdecl(NiPoint3 const &,NiPoint3 const &,NiPoint3 const &,NiPoint3 &,float &,float &)>   bspathingspline.h:438
namespace f4m_1424a0f20 {
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator+(const CurvePoint &p) const { return CurvePoint(x + p.x, y + p.y, z + p.z); }
    CurvePoint operator*(float f) const { return CurvePoint(x * f, y * f, z * f); }

    CurvePoint(const CurvePoint &p) : x(p.x), y(p.y), z(p.z) {}
    CurvePoint &operator=(const CurvePoint &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct CubicPath {
    CurvePoint cubic, quadratic, linear, origin;
    CurvePoint plane;
    float inverseNormal;

    void evaluate(float t, CurvePoint &point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (inverseNormal != FLT_MAX)
            point.z = (point.x * plane.x + point.y * plane.y) * plane.z * inverseNormal;
        point.x += origin.x;
        point.y += origin.y;
        point.z += origin.z;
    }
};
extern void BSPathingSpline_Interpolate(const CubicPath *, float, CurvePoint &);
typedef bool (*CurveTest)(void *, const CurvePoint &, const CurvePoint &, CurvePoint &, float &, float &);

void BSPathingSpline_FindClosestPointOnSpline(const CubicPath *path, CurveTest test, void *context, float start,
                   unsigned segments, float &parameter, CurvePoint &point, float &distance) {
    float bestParameter = -1.0f;
    float bestDistance = FLT_MAX;
    CurvePoint bestPoint = path->origin;
    if (segments < 1) segments = 1;
    else if (segments > 1000) segments = 1000;
    float step = 1.0f / segments;
    unsigned first = static_cast<unsigned>(start / step);
    CurvePoint previous;
    BSPathingSpline_Interpolate(path, start, previous);
    float nextT = (first + 1.0f) * step;
    float span = nextT - start;
    for (unsigned i = first; i < segments; ++i) {
        CurvePoint next;
        path->evaluate(nextT, next);
        CurvePoint hit = previous;
        float fraction = 0.0f, hitDistance = 0.0f;
        if (test(context, previous, next, hit, hitDistance, fraction) && hitDistance <= bestDistance) {
            bestDistance = hitDistance;
            bestParameter = start + fraction * span;
            if (bestParameter > 1.0f) bestParameter = 1.0f;
            else if (bestParameter < 0.0f) bestParameter = 0.0f;
            bestPoint = hit;
        }
        previous = next;
        start = nextT;
        span = step;
        nextT += step;
        if (nextT > 1.0f) nextT = 1.0f;
        else if (nextT < 0.0f) nextT = 0.0f;
    }
    parameter = bestParameter;
    point = bestPoint;
    distance = bestDistance;
}
}   // namespace f4m_1424a0f20

// @f4 0x1424a1ae0
// BSPathingSpline::FindPointOnSpline<BSPathingSpline::SqrLengthFromPointFunctor>   bspathingspline.h:256
namespace f4m_1424a1af0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& point) const
    {
        return NiPoint3(x + point.x, y + point.y, z + point.z);
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        float operator()(const NiPoint3& point) const { return (point - referencePoint).SqrLength(); }

    private:
        const NiPoint3& referencePoint;
    };

    void Interpolate(float parameter, NiPoint3& point);

    template <class DistanceFunctor>
    bool FindPointOnSpline(DistanceFunctor& distanceTo, float start, float distance, bool forward,
                           float& resultParameter, NiPoint3& resultPoint, float tolerance);

private:
    NiPoint3 cubic;
    NiPoint3 quadratic;
    NiPoint3 linear;
    NiPoint3 origin;
    NiPoint3 displacement;
    float gradeScale;
};

extern const float BSPathingSpline_fCoarseParameterEpsilonMultiplierSC; // Tolerance scale when the endpoints bracket the distance.

static inline float Clamp(float value, float minimum, float maximum)
{
    if (value > maximum) {
        value = maximum;
    } else if (value < minimum) {
        value = minimum;
    }
    return value;
}

// src: PC_PDB_2019 0x1424a1af0
template <>
bool BSPathingSpline::FindPointOnSpline<BSPathingSpline::SqrLengthFromPointFunctor>(
    SqrLengthFromPointFunctor& distanceTo, float start, float distance, bool forward,
    float& resultParameter, NiPoint3& resultPoint, float tolerance)
{
    start = Clamp(start, 0.0f, 1.0f);
    bool found = tolerance >= distance;
    if (found) {
        Interpolate(start, resultPoint);
        resultParameter = start;
    } else {
        const float distanceSquared = distance * distance;
        const float maxDistance = distance + tolerance;
        const float minDistance = distance - tolerance;
        const float maxDistanceSquared = maxDistance * maxDistance;
        const float minDistanceSquared = minDistance * minDistance;
        const float inverseLength = 1.0f / displacement.Length();

        float lower;
        float upper;
        float parameter;
        if (forward) {
            lower = start;
            upper = 1.0f;
            parameter = start + inverseLength * distance * 1.5f;
        } else {
            lower = 0.0f;
            upper = start;
            parameter = start - inverseLength * distance * 1.5f;
        }
        parameter = Clamp(parameter, lower, upper);

        NiPoint3 point;
        float pointDistanceSquared;
        {
            NiPoint3 sample;
            Interpolate(parameter, sample);
            point = sample;
            pointDistanceSquared = distanceTo(point);
        }

        NiPoint3 lowerPoint;
        NiPoint3 upperPoint;
        Interpolate(lower, lowerPoint);
        Interpolate(upper, upperPoint);
        const float lowerDifference = distanceTo(lowerPoint) - distanceSquared;
        const float upperDifference = distanceTo(upperPoint) - distanceSquared;
        const float toleranceScale = lowerDifference * upperDifference < 0.0f ? BSPathingSpline_fCoarseParameterEpsilonMultiplierSC : 0.01f;
        float parameterTolerance = inverseLength * tolerance * toleranceScale;
        if (parameterTolerance > 0.1f) {
            parameterTolerance = 0.1f;
        } else if (parameterTolerance < 0.0001f) {
            parameterTolerance = 0.0001f;
        }

        for (;;) {
            if ((pointDistanceSquared < minDistanceSquared && forward) ||
                (pointDistanceSquared > maxDistanceSquared && !forward)) {
                if (parameter >= 1.0f - parameterTolerance) {
                    found = false;
                    break;
                }
                lower = parameter;
            } else if ((pointDistanceSquared > maxDistanceSquared && forward) ||
                       (pointDistanceSquared < minDistanceSquared && !forward)) {
                if (parameter <= parameterTolerance) {
                    found = false;
                    break;
                }
                upper = parameter;
            } else {
                found = true;
                break;
            }

            const float midpoint = (upper + lower) * 0.5f;
            if (midpoint == parameter) {
                found = true;
                break;
            }
            parameter = midpoint;
            NiPoint3 sample;
            Interpolate(parameter, sample);
            point = sample;
            pointDistanceSquared = distanceTo(point);
        }

        if (found) {
            resultParameter = parameter;
            resultPoint = point;
        } else if (forward) {
            resultParameter = 1.0f;
            resultPoint = origin + displacement;
        } else {
            resultParameter = 0.0f;
            resultPoint = origin;
        }
    }
    return found;
}
}   // namespace f4m_1424a1af0
