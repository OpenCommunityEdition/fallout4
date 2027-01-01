#pragma once
#include "bscore/bsscraparray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSCompressedNavmeshBounds;
class BSNavmesh;
class BSNavmeshBounds;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTriShape;
class EditorNavMeshBounds;
struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSNavmeshBounds {
public:
    struct NavMeshBoundsTriangle {
        void Read(BSPathingStreamRead & aStream);
        void Write(BSPathingStreamWrite & aStream) const;
        unsigned short Vertices[3];  // 0x0
    };
    BSNavmeshBounds();
    ~BSNavmeshBounds();
    void Read(BSPathingStreamRead & aStream);
    void Write(BSPathingStreamWrite & aStream);
    void Clear();
    void SetBoundingBox(const NiPoint3 & aBoxMin, const NiPoint3 & aboxMax);
    const NiPoint3 & GetBoundingBoxMin() const { return BoundingBoxMin; }
    const NiPoint3 & GetBoundingBoxMax() const { return BoundingBoxMax; }
    bool IsPointInBounds(const NiPoint3 & aPoint) const;
    NiPoint3 DistanceFromPointToBounds(const NiPoint3 & aPoint) const;
    void CopyTo(BSNavmeshBounds * apDestBounds) const;
    NiPointer<BSTriShape> CreateGeometry();
private:
    NiPoint3 BoundingBoxMin;  // 0x0
    NiPoint3 BoundingBoxMax;  // 0xc
    BSNavmeshBounds::NavMeshBoundsTriangle * pTriangles;  // 0x18
    NiPoint3 * pVertices;  // 0x20
    unsigned short uiNumTriangles;  // 0x28
    unsigned short uiNumVertices;  // 0x2a
};

class BSCompressedNavmeshBounds {
public:
    struct NavMeshBoundsTriangle {
        unsigned char Vertices[3];  // 0x0
    };
    struct NavMeshBoundsVertex {
        unsigned char Coords[3];  // 0x0
    };
    BSCompressedNavmeshBounds();
    ~BSCompressedNavmeshBounds();
    void FromBSNavmeshBounds(const BSNavmeshBounds & arBounds);
    void ToBSNavmeshBounds(BSNavmeshBounds & arBounds);
    void CopyTo(BSCompressedNavmeshBounds & arDestBounds) const;
private:
    static const float fMaxCoordSC;
    static const float fInvMaxCoordSC;
    NiPoint3 BoundingBoxMin;  // 0x0
    NiPoint3 BoundingBoxMax;  // 0xc
    BSCompressedNavmeshBounds::NavMeshBoundsTriangle * pTriangles;  // 0x18
    BSCompressedNavmeshBounds::NavMeshBoundsVertex * pVertices;  // 0x20
    unsigned char uiNumTriangles;  // 0x28
    unsigned char uiNumVertices;  // 0x29
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;  // 0x0
    BSScrapArray<EditorNavMeshBoundsTriangle *> Triangles;  // 0x10
    unsigned short iIndex;  // 0x30
    unsigned int iEdgeCounter;  // 0x34
};

struct EditorNavMeshBoundsTriangle {
    bool HasVert(const EditorNavMeshBoundsVertex * apVert) const {
        return Vertices[0] == apVert || Vertices[1] == apVert || Vertices[2] == apVert;
    }
    EditorNavMeshBoundsVertex * Vertices[3];  // 0x0
};

class EditorNavMeshBounds {
public:
    EditorNavMeshBounds();
    ~EditorNavMeshBounds();
    void Clear();
    void MakeConvex(const BSScrapArray<EditorNavMeshBounds *> & aOtherBounds);
    void Simplify();
    int GetVertexCount() const;
    void FromNavMeshBounds(const BSNavmeshBounds * apBounds);
    void ToNavMeshBounds(BSNavmeshBounds * apBounds) const;
    void FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & apMesh);
private:
    float ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex * apVertToCollapse, const EditorNavMeshBoundsVertex * apVertToCollapseTo) const;
    void VertCollapse(EditorNavMeshBoundsVertex * apVertToCollapse, EditorNavMeshBoundsVertex * apVertToCollapseTo);
    bool IsOutsideVert(const EditorNavMeshBoundsVertex * apVertex);
    void GetAdjacentVerts(const EditorNavMeshBoundsVertex * apVertex, BSScrapArray<EditorNavMeshBoundsVertex *> * apAdjacentVerts);
    void GetConnectedVerts(const EditorNavMeshBoundsVertex * apVertex, BSScrapArray<EditorNavMeshBoundsVertex *> * apAdjancentVerts);
    bool CanMakeTriangle(const EditorNavMeshBoundsVertex * apEdgeVert0, const EditorNavMeshBoundsVertex * apEdgeVert1, const EditorNavMeshBoundsVertex * apEdgeVert2, const BSScrapArray<EditorNavMeshBounds *> & aOtherBounds) const;
    bool CheckEdgeAgainstTriangle(const EditorNavMeshBoundsVertex * apEdgeVert1, const EditorNavMeshBoundsVertex * apEdgeVert3, const EditorNavMeshBoundsTriangle * apTriangle) const;
    void RemoveTriangle(EditorNavMeshBoundsTriangle * apTriangle);
    void RemoveVertex(EditorNavMeshBoundsVertex * apVertex);
    EditorNavMeshBoundsTriangle * AddNewTri(EditorNavMeshBoundsVertex * apVert1, EditorNavMeshBoundsVertex * apVert2, EditorNavMeshBoundsVertex * apVert3);
    BSScrapArray<EditorNavMeshBoundsVertex *> Vertices;  // 0x0
    BSScrapArray<EditorNavMeshBoundsTriangle *> Triangles;  // 0x20
};
