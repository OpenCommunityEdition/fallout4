#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>

// @f4 0x14248cd60
// BSPathing::FindClosestOpenEdge   bspathfind.cpp:464
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14248cd70 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (ScopedMemoryContext: sets the thread's memory context for a scope)
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSNavmesh;
struct BSNavmeshTriangle;

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;         // 0x00
    unsigned short usTriangle;   // 0x08
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: a triangle and one of its edges)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriHandle Triangle;   // 0x00
    unsigned int uiEdge;               // 0x10
};

// src: PC_PDB_2019 (BSNavmeshEdgeLocation, 40 bytes: an edge and the point Location on it)
struct BSNavmeshEdgeLocation
{
    BSFastNavmeshEdgeHandle Edge;   // 0x00
    NiPoint3 Location;              // 0x18
};

class BSPathing
{
public:
    // src: PC_PDB_2019 (BSPathing::EdgeFoundVisitor)
    struct EdgeFoundVisitor
    {
        virtual ~EdgeFoundVisitor() {}
        virtual bool operator()(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge) = 0;
    };

    bool FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation& arRetEdge);
};

bool GatherOpenEdges_f(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const BSNavmeshTriangle& arTriangle, unsigned char aucTraversalFlags);   // (anon)::GatherOpenEdges
void ForEachEdgeWithinRadius_f(bool (&arFilter)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char), BSPathingLocation& arLocation, float afRadius,
    unsigned char aucTraversalFlags, BSPathing::EdgeFoundVisitor& arVisitor);   // (anon)::ForEachEdgeWithinRadius<GatherOpenEdges>

namespace
{
    // Keeps the open edge closest to a point.
    // src: PC_PDB_2019 (FindClosestOpenEdgeFunctor; member names assumed)
    struct FindClosestOpenEdgeFunctor : public BSPathing::EdgeFoundVisitor
    {
        FindClosestOpenEdgeFunctor(const NiPoint3& arPosition, float afRadius) : Position(arPosition), fRadius(afRadius), fBestDistanceSquared(FLT_MAX) {}

        virtual bool operator()(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge);

        NiPoint3 Position;                  // 0x08
        float fRadius;                    // 0x14
        BSNavmeshEdgeLocation BestEdge;   // 0x18
        float fBestDistanceSquared;       // 0x40
    };
}

// Finds the open navmesh edge closest to the location within the radius.
// src: PC_PDB_2019 0x14248cd70
bool BSPathing::FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation& arRetEdge)
{
    ScopedMemoryContext kContext(0x47);
    FindClosestOpenEdgeFunctor findClosestEdgeFunctor(arLocation.Location, afMaxRadius);
    ForEachEdgeWithinRadius_f(GatherOpenEdges_f, arLocation, afMaxRadius, aucActorTraversalFlags, findClosestEdgeFunctor);
    const bool bFound = findClosestEdgeFunctor.fRadius * findClosestEdgeFunctor.fRadius > findClosestEdgeFunctor.fBestDistanceSquared;
    if (bFound)
    {
        arRetEdge = findClosestEdgeFunctor.BestEdge;
    }
    return bFound;
}
}   // namespace f4m_14248cd70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
