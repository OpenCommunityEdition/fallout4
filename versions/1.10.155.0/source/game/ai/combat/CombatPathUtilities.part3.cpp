#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cmath>

// @f4 0x1411fabb0
// CombatPathingGoalPolicyRetreat::GetHeuristic   combatpathutilities.cpp:1043
namespace f4m_1411fabc0 {

struct NiPoint3
{
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference = {x - other.x, y - other.y, z - other.z};
        return difference;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float SqrLength() const { return Dot(*this); }
};

class BSFastNavmeshTriLocation
{
public:
    unsigned char unk00[0x10];
    NiPoint3 location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {};
class CombatPathingGoalPolicyRetreat
{
public:
    unsigned char unk00[8];
    NiPoint3 Location;
    float fMinDistance;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x1411fabc0
float CombatPathingGoalPolicyRetreat::GetHeuristic(const CombatNavmeshSearchNode& arNode)
{
    const float minimum = fMinDistance;
    const float minSquared = minimum * minimum;
    const float distanceSquared = (arNode.location - Location).SqrLength();
    float heuristic = 0.0f;
    if (distanceSquared < minSquared)
        heuristic = minimum - sqrtf(distanceSquared);
    return heuristic;
}

}   // namespace f4m_1411fabc0

// @f4 0x1411fc360
// <lambda_3d75c1aca4dd167f2c1083dedfa87ff6>::operator()   combatpathutilities.cpp:607
namespace f4m_1411fc370 {
struct PathPoint {
  float x, y, z;
  PathPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  PathPoint operator-(const PathPoint &p) const {
    return PathPoint(x - p.x, y - p.y, z - p.z);
  }
  float dot(const PathPoint &p) const { return x * p.x + y * p.y + z * p.z; }
  float squared() const { return dot(*this); }
};

struct PathLine {
  PathPoint origin, direction;
  float lengthSquared;
  PathLine(const PathPoint &a, const PathPoint &b)
      : origin(a), direction(b - a), lengthSquared(direction.squared()) {}
  float project(const PathPoint &point) const {
    return direction.dot(point - origin) / lengthSquared;
  }
};
struct PathSpan {
  PathPoint start, end;
  unsigned knot;
  float parameter;
};
struct CurveSearch {
  PathPoint CombatPathingSolution_FindClosestPoint(const PathSpan &span, const PathPoint &query) const;
};
struct PathHit {
  PathPoint point;
  float distance;
  int compare(const PathHit &other) const {
    if (other.distance > distance)
      return 1;
    if (distance > other.distance)
      return -1;
    return 0;
  }
  PathHit(const PathPoint &p, float d) : point(p), distance(d) {}
};

class ScrapHeap;
bool BSTArrayBase_InsertUninitialized(BSTArrayBase &,
                   BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &, void *,
                   unsigned, unsigned, unsigned);
struct PathHits : BSScrapArrayAllocator, BSTArrayBase {
  PathHit &at(unsigned i) { return static_cast<PathHit *>(data)[i]; }
  void find(const PathHit &hit, unsigned &result) {
    unsigned index = ~0u;
    int lo = 0;
    if (!size)
      index = 0;
    else {
      int hi = size - 1;
      while (lo <= hi && index == ~0u) {
        unsigned mid = lo + ((hi - lo) >> 1);
        int order = at(mid).compare(hit);
        if (order < 0)
          hi = mid - 1;
        else if (order > 0)
          lo = mid + 1;
        else
          index = mid;
      }
      if (index == ~0u)
        index = lo;
    }
    result = index;
  }
};
struct PathVisitor {
  const PathPoint &query;
  const CurveSearch &curve;
  float &limit;
  PathHits &hits;
};
int lambda_3d75c1ac_op_call(PathVisitor &visitor, const PathSpan &span) {
  PathPoint a = span.start;
  PathPoint b = span.end;
  PathLine line(a, b);
  float t = line.project(visitor.query);
  if (t >= 0.0f) {
    PathPoint nearest =
        t >= 1.0f ? b : visitor.curve.CombatPathingSolution_FindClosestPoint(span, visitor.query);
    float d = (nearest - visitor.query).squared();
    if (d < visitor.limit) {
      PathHit hit(nearest, d);
      PathHits &hits = visitor.hits;
      unsigned index;
      hits.find(hit, index);
      if (index != ~0u) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&hits);
        if (BSTArrayBase_InsertUninitialized(hits, allocator, hits.data, hits.capacity, index,
                          sizeof(PathHit)))
          new (static_cast<PathHit *>(hits.data) + index) PathHit(hit);
      }
    }
  } else {
    if (span.parameter > 0.0f) {
      float d = (a - visitor.query).squared();
      visitor.limit = visitor.limit < d ? visitor.limit : d;
    }
  }
  return 1;
}
}   // namespace f4m_1411fc370

// @f4 0x1411fd0e0
// CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>,CombatHandlePtr<Actor> >   combatutilities.h:139
namespace f4m_1411fd0f0 {
float CombatUtilities_CalculateDistanceSquared(void* a, void* b); // squared distance

// Reasoned: the distance between this object's position (0x08) and another's.
struct FUN_1411fd0f0_Object
{
    float CombatUtilities_CalculateDistance(const FUN_1411fd0f0_Object* other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

float FUN_1411fd0f0_Object::CombatUtilities_CalculateDistance(const FUN_1411fd0f0_Object* other) const
{
    return sqrtf(CombatUtilities_CalculateDistanceSquared(position, other->position));
}
}   // namespace f4m_1411fd0f0

// @f4 0x14121b2e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_14121b2f0 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct ChargeTunnelCostPolicy {
  char state[0x18];
  float fallback;
  float price(const PathNodeLocation &parent, const PathNodeLocation &location,
              const SearchEdge &edge, float length) const;
};
struct ChargeTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x238 - 0x178];
  ChargeTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const ChargeTunnelCostPolicy &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const SearchEdge &, float);
inline float ChargeTunnelCostPolicy::price(const PathNodeLocation &parent,
                                           const PathNodeLocation &location,
                                           const SearchEdge &edge,
                                           float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;

SearchNode *CombatNavmeshSearchT_AddGoalNode(ChargeTunnelSearch *search, SearchNode *source,
                          const PathPoint &position, unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;

    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, location, segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_14121b2f0

// @f4 0x14121b560
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::AddGoalNode   combatpathbuilder.inl:266
namespace f4m_14121b570 {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint &operator=(const PathPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  PathPoint operator-(const PathPoint &v) const {
    return PathPoint(x - v.x, y - v.y, z - v.z);
  }
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const PathPoint &p) const {
    PathPoint delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct SearchEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  SearchEdge entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
struct SearchSettings {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CoverSet *cover;
};
struct StandardCostPolicy {};
struct FollowStandardSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x238 - 0x178];
  StandardCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const PathPoint &, float);
inline Coverage classify(const SearchSettings &settings,
                         const PathPoint &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardCostPolicy &, const PathNodeLocation &,
                           const PathNodeLocation &, const SearchEdge &, float);
extern void *BSTObjectArena_Reserve(void *);
extern void AStarQueue_AddNode(void *, SearchNode *);
extern float DAT_143724398;
extern const float DAT_142c48d68;
// src: RTTI identifies the Follow goal and Standard search policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_2(FollowStandardSearch *search, SearchNode *source,
                          const PathPoint &position, unsigned short edge) {
  SearchNode *result = 0;
  TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source->location.depth;
  float lengthSoFar = source->location.distance;
  Coverage covered = classify(*search->settings, source->location.position);
  PathNodeLocation location(source->location);
  location.edge = edge;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const PathPoint candidatePoint = location.position;
  float cost = source->location.hasTraversalFlag() ? DAT_143724398 : 1.0f;
  cost *= DAT_142c48d68;
  if (cost < DAT_142c48d68) {
    SearchNode *parent = source->parent ? source->parent : source;
    SearchEdge segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment = CombatPathingSearchPolicyStandard_CalculateCost(search->policy, parent->location, location,
                                  segmentKey, length);
    if (segment < DAT_142c48d68) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve(search->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = source->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace f4m_14121b570

// @f4 0x14121b7e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode   combatpathbuilder.inl:242
namespace f4m_14121b7f0 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_14121b7f0
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_14121b7f0
{
    NavMesh_FUN_14121b7f0* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_14121b7f0
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_14121b7f0
{
    float cost;
    Location_FUN_14121b7f0 location;
};

struct OpenNode_FUN_14121b7f0
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_14121b7f0* parent;
};

struct Search_FUN_14121b7f0;


struct Policy_FUN_14121b7f0
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_FUN_14121b7f0* policy, Location_FUN_14121b7f0* from, Location_FUN_14121b7f0* to, Parent_FUN_14121b7f0* edge, float distance);
OpenNode_FUN_14121b7f0* AStarSearch_AddNode(Search_FUN_14121b7f0* search, unsigned int key, Location_FUN_14121b7f0* location, float cost, float distance);

struct Search_FUN_14121b7f0
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0x44];
    Policy_FUN_14121b7f0 policy;
};

void CombatNavmeshSearchT_AddNode(Search_FUN_14121b7f0* self, Location_FUN_14121b7f0* location, Parent_FUN_14121b7f0* edge, Node_FUN_14121b7f0* node, float scale)
{
    Location_FUN_14121b7f0* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_14121b7f0* policy = &self->policy;
    float cost;
    if (edge->triangle == 0xffff)
        cost = policy->defaultCost;
    else
        cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_14121b7f0* open = AStarSearch_AddNode(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_14121b7f0

// @f4 0x14121b940
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::AddNode   combatpathbuilder.inl:242
namespace f4m_14121b950 {
// CombatNavmeshSearchT<goal policy, CombatPathingSearchPolicyStandard>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_14121b950
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_14121b950
{
    NavMesh_FUN_14121b950* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_14121b950
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_14121b950
{
    float cost;
    Location_FUN_14121b950 location;
};

struct OpenNode_FUN_14121b950
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_14121b950* parent;
};

struct Search_FUN_14121b950;


struct Policy_FUN_14121b950
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_FUN_14121b950* policy, Location_FUN_14121b950* from, Location_FUN_14121b950* to, Parent_FUN_14121b950* edge, float distance);
OpenNode_FUN_14121b950* AStarSearch_AddNode(Search_FUN_14121b950* search, unsigned int key, Location_FUN_14121b950* location, float cost, float distance);

struct Search_FUN_14121b950
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0x44];
    Policy_FUN_14121b950 policy;
};

void CombatNavmeshSearchT_AddNode_2(Search_FUN_14121b950* self, Location_FUN_14121b950* location, Parent_FUN_14121b950* edge, Node_FUN_14121b950* node, float scale)
{
    Location_FUN_14121b950* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_14121b950* policy = &self->policy;
    float cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_14121b950* open = AStarSearch_AddNode(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_14121b950

// @f4 0x14121ba90
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_14121baa0 {
struct _14121baa0_Vec3 { float x, y, z; };
struct _14121baa0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _14121baa0_Obj { _14121baa0_Vt* vtbl; };
struct _14121baa0_Src { _14121baa0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _14121baa0_Vec3 pos; };
struct _14121baa0_State {
    _14121baa0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _14121baa0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _14121baa0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_14121baa0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _14121baa0_Sub* p170;
    uint8_t pad178[0x70];
    _14121baa0_Vec3 target;
    void InitStartNode_14121baa0(_14121baa0_Src* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_AddNode(CombatNavmeshSearchT_14121baa0* self, uint32_t packed, _14121baa0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_14121baa0::InitStartNode_14121baa0(_14121baa0_Src* src, float arg3)
{
    _14121baa0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _14121baa0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _14121baa0_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_14121baa0

// @f4 0x14121bbe0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_14121bbf0 {
struct _14121bbf0_Vec3 { float x, y, z; };
struct _14121bbf0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _14121bbf0_Obj { _14121bbf0_Vt* vtbl; };
struct _14121bbf0_Src { _14121bbf0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _14121bbf0_Vec3 pos; };
struct _14121bbf0_State {
    _14121bbf0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _14121bbf0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _14121bbf0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_14121bbf0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _14121bbf0_Sub* p170;
    uint8_t pad178[0x70];
    _14121bbf0_Vec3 target;
    void InitStartNode_14121bbf0(_14121bbf0_Src* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_AddNode(CombatNavmeshSearchT_14121bbf0* self, uint32_t packed, _14121bbf0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_14121bbf0::InitStartNode_14121bbf0(_14121bbf0_Src* src, float arg3)
{
    _14121bbf0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && CombatPathingSearchArea_CheckPreferredLocation(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _14121bbf0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _14121bbf0_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_AddNode(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_14121bbf0

// @f4 0x14121fb30
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CreateNode   combatpathbuilder.inl:503
namespace f4m_14121fb40 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const PathLocation &start, const PathLocation &dest,
                     const PathEdge &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchFollow {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  char goalOptions[64];
  CostPolicy policy;
};
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: RTTI identifies the calling tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode(TunnelSearchFollow *search, SearchNode *source,
                          const PathLocation &dest, const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(dest.position.squaredDistance(search->goal));
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_14121fb40

// @f4 0x14121fef0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::CreateNode   combatpathbuilder.inl:503
namespace f4m_14121ff00 {
struct NavMeshInfo {
  virtual ~NavMeshInfo();
  virtual unsigned GetID() const;
};
struct PathPoint {
  float x, y, z;
  PathPoint &operator=(const PathPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float squaredDistance(const PathPoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct PathEdge {
  PathTriangle surface;
  unsigned edge;
};
struct PathLocation {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  PathLocation() : distance(0), edge(0), depth(0), flags(0) {}
  PathLocation &operator=(const PathLocation &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  PathLocation location;
  PathEdge entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct SearchLimits {
  char request[0x10];
  PathPoint center;
  char filter[0x130];
  float radius, distance;
};
struct CostPolicy {
  void *context[3];
  float fallback;
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct CombatNavmeshSearchFollow {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  unsigned char goalOptions[64];
  CostPolicy policy;
};
extern const float DAT_142c48d68;
extern void *BSTObjectArena_Reserve(void *);
extern bool BSTBTreePolicy_SetAtImpl(SearchIndex *, const PathKey &, SearchNode *const &);
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const PathLocation &,
                           const PathLocation &, const PathEdge &, float);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_2(CombatNavmeshSearchFollow *search, SearchNode *source,
                          const PathLocation &dest, const PathEdge &edge) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= DAT_142c48d68 ||
        dest.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(dest.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, dest, edge, length);
        if (cost < DAT_142c48d68) {
          SearchIndex &index = search->frontierState.index;
          cost += source->cost;
          PathKey key = (dest.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(dest.surface.triangle);
          NodeUpdate status;
          if (index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve(search->frontierState.pool);
            if (storage)
              node = ::new (storage) SearchNode;
            else
              node = 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl(&index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = dest;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(dest.position.squaredDistance(search->goal));
            node->entry = edge;
            break;
          case Improved:
            node->entry = edge;
            node->location.position = dest.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace f4m_14121ff00

// @f4 0x141225410
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_141225420 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class BSPathingSolution;
template <class A, class B, class C> struct BSTTuple3 {
  A first;
  B second;
  C third;
};
class CombatPathingSolution {
public:
  BSTSmartPointer<BSPathingSolution> spSolution;
};
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  BSPointerHandle<Actor> hFollowTarget;
  float fTargetDistance;
  float fPathingRadius;
  float fFollowDistance;
  BSTArray<BSTTuple3<unsigned int, float, NiPoint3> > PathPoints;
  int iStartIndex;
  int iEndIndex;
  CombatPathingSolution TargetPath;
  float fTargetPathDistance;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141225420
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFollow,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_141225420

// @f4 0x141225a00
// CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::GetNodeConnections   combatpathbuilder.inl:394
namespace f4m_141225a10 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct BlockedEdges {
  char requestState[0x60];
  BlockedEdgeList list;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  BlockedEdges *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicy {
protected:
  CombatNavmeshSearch *pSearch;
};
class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class BSPathingSolution;
template <class A, class B, class C> struct BSTTuple3 {
  A first;
  B second;
  C third;
};
class CombatPathingSolution {
public:
  BSTSmartPointer<BSPathingSolution> spSolution;
};
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  BSPointerHandle<Actor> hFollowTarget;
  float fTargetDistance;
  float fPathingRadius;
  float fFollowDistance;
  BSTArray<BSTTuple3<unsigned int, float, NiPoint3> > PathPoints;
  int iStartIndex;
  int iEndIndex;
  CombatPathingSolution TargetPath;
  float fTargetPathDistance;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float DAT_1437240f8;
extern const float DAT_142c4caf0;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *DAT_142c49db8[], *DAT_142c6ca70[], *DAT_142c496c8[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {DAT_142c6ca70, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_2(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141225a10
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->list.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > DAT_142c4caf0 ? lengthSq : DAT_142c4caf0);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * DAT_1437240f8;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_2(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace f4m_141225a10

// @f4 0x141238b60
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>::Search   combattunnelpath.inl:103
namespace f4m_141238b70 {
extern "C" {
int CombatNavmeshSearchT_Search(void* self);
}

struct _141238b70_Vec3 {
    float x;
    float y;
    float z;
    _141238b70_Vec3& operator+=(const _141238b70_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _141238b70_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _141238b70_Mesh {
    uint8_t pad00[0x10];
    _141238b70_Vec3* verts;
    uint8_t pad18[0x10];
    _141238b70_Tri* tris;
};

struct _141238b70_Item40 {
    _141238b70_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _141238b70_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _141238b70_Item24 {
    _141238b70_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _141238b70_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_Insert(_141238b70_Array<_141238b70_Item40>* arr, uint32_t idx, const _141238b70_Item40* item);
void BSTArray_Insert_2(_141238b70_Array<_141238b70_Item24>* arr, uint32_t idx, const _141238b70_Item24* item);
void BSTArray_Add_2(void* arr1a8, _141238b70_Item40* item);
}

struct CombatPathingGoalPolicyFollow_141238b70 {};
struct CombatPathingSearchPolicyStandard_141238b70 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_141238b70 {
    uint8_t pad000[0x178];
    _141238b70_Array<_141238b70_Item40> a178;
    _141238b70_Array<_141238b70_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x94];
    uint8_t flag;
    int UpdateSearchTunnel_141238b70();
};

static inline uint32_t _141238b70_Find(_141238b70_Array<_141238b70_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_141238b70<T0, T1>::UpdateSearchTunnel_141238b70() {
    int ret = CombatNavmeshSearchT_Search(this);
    if (this->flag) {
        _141238b70_Array<_141238b70_Item24>* p190 = &this->a190;
        _141238b70_Array<_141238b70_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _141238b70_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _141238b70_Item40* arr = p178->data_ptr();
            _141238b70_Mesh* mesh = arr[idx].mesh;
            const _141238b70_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _141238b70_Vec3* verts = mesh->verts;
            _141238b70_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _141238b70_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_Insert(p178, 0, &tmp);
                }
                {
                    _141238b70_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_Insert_2(p190, 0, &tmp2);
                }
                BSTArray_Add_2(p1a8, p178->data_ptr());
                idx = 1;
            }
            _141238b70_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_Add_2(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_141238b70<CombatPathingGoalPolicyFollow_141238b70, CombatPathingSearchPolicyStandard_141238b70>::UpdateSearchTunnel_141238b70();
}   // namespace f4m_141238b70
