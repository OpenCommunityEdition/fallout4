#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSEffectShaderMaterial;
class BSTriShape;
class NavMesh;
class NiAVObject;
class NiAlphaProperty;
class NiNode;
class TESObjectCELL;

class NavMeshRender : public BSTSingletonSDM<NavMeshRender, BSTSingletonSDMOpStaticBuffer> {
public:
    enum NAVMESH_RENDER_COLOR_KEY_TYPE {
        NRC_DELETED_KEY = 1,
        NRC_HOVER_KEY,
        NRC_SELECTED_KEY = 4,
        NRC_SELECTED_HOVER_KEY = 8,
        NRC_HIDDEN_KEY = 16,
        NRC_DISABLED_KEY = 32,
        NRC_TRI_NORMAL_KEY = 64,
        NRC_TRI_OBSTACLE_KEY = 128,
        NRC_TRI_OBSTACLE_BOUNDS_KEY = 256,
        NRC_TRI_PREFERRED_KEY = 512,
        NRC_TRI_WATER_KEY = 0x400,
        NRC_TRI_AVOID_KEY = 0x800,
        NRC_TRI_FLOAT_KEY = 0x1000,
        NRC_TRI_NOLARGECREATURE_KEY = 0x2000,
        NRC_TRI_HASDOORPORTAL_KEY = 0x4000,
        NRC_TRI_DOOR_KEY = 0x8000,
        NRC_TRI_COVER0_KEY = 0x10000,
        NRC_TRI_COVER1_KEY = 0x20000,
        NRC_TRI_COVER2_KEY = 0x40000,
        NRC_TRI_COVER3_KEY = 0x80000,
        NRC_VERT_NORMAL_KEY = 0x100000,
        NRC_VERT_PREFERREDCONNECTOR_KEY = 0x200000,
        NRC_VERT_NONCONNECTOR_KEY = 0x400000,
        NRC_VERT_FREE_KEY = 0x800000,
        NRC_VERT_COVER_KEY = 0x1000000,
        NRC_EDGE_NORMAL_KEY = 0x2000000,
        NRC_EDGE_OUTSIDE_KEY = 0x4000000,
        NRC_EDGE_HASCOVER_KEY = 0x8000000,
        NRC_EDGE_PORTAL_KEY = 0x10000000,
        NRC_EDGE_LEDGE_KEY = 0x20000000,
        NRC_EDGE_BAD_KEY = 0x40000000,
    };
    enum NAVMESH_RENDER_COLOR_TYPE {
        NRC_DELETED_COLOR,
        NRC_HOVER_COLOR,
        NRC_SELECTED_COLOR,
        NRC_SELECTED_HOVER_COLOR,
        NRC_HIDDEN_COLOR,
        NRC_DISABLED_COLOR,
        NRC_TRI_NORMAL_COLOR,
        NRC_TRI_OBSTACLE_COLOR,
        NRC_TRI_OBSTACLE_BOUNDS_COLOR,
        NRC_TRI_PREFERRED_COLOR,
        NRC_TRI_WATER_COLOR,
        NRC_TRI_AVOID_COLOR,
        NRC_TRI_FLOAT_COLOR,
        NRC_TRI_NOLARGECREATURE_COLOR,
        NRC_TRI_HASDOORPORTAL_COLOR,
        NRC_TRI_DOOR_COLOR,
        NRC_TRI_COVER0_COLOR,
        NRC_TRI_COVER1_COLOR,
        NRC_TRI_COVER2_COLOR,
        NRC_TRI_COVER3_COLOR,
        NRC_VERT_NORMAL_COLOR,
        NRC_VERT_PREFERREDCONNECTOR_COLOR,
        NRC_VERT_NONCONNECTOR_COLOR,
        NRC_VERT_FREE_COLOR,
        NRC_VERT_COVER_COLOR,
        NRC_EDGE_NORMAL_COLOR,
        NRC_EDGE_OUTSIDE_COLOR,
        NRC_EDGE_HASCOVER_COLOR,
        NRC_EDGE_PORTAL_COLOR,
        NRC_EDGE_LEDGE_COLOR,
        NRC_EDGE_BAD_COLOR,
        NRC_COLOR_COUNT,
    };
    enum NAVMESH_RENDER_MODE {
        NAVMESH_RENDER_MODE_STANDARD,
        NAVMESH_RENDER_MODE_NAVMESH_ON_TOP,
        NAVMESH_RENDER_MODE_NAVMESH_ONLY,
        NAVMESH_RENDER_MODE_COUNT,
        NAVMESH_RENDER_MODE_INVALID = 3,
    };
    NavMeshRender();
    ~NavMeshRender();
    void Clear();
    void Update();
    void SetDraw(bool abDraw);
    bool GetDraw() { return bDraw; }
    void SetRenderMode(NavMeshRender::NAVMESH_RENDER_MODE aeNewMode);
    NavMeshRender::NAVMESH_RENDER_MODE GetRenderMode() const;
    void CycleRenderMode();
    void SetDrawCover(bool);
    bool IsDrawingCover() const;
    void ToggleDrawCover() { bDrawCover = !bDrawCover; }
    void SetDrawTunnels(bool);
    bool IsDrawingTunnels() const;
    void ToggleDrawTunnels() { bDrawTunnels = !bDrawTunnels; }
    void SetDrawWaypoints(bool);
    bool IsDrawingWaypoints() const;
    void ToggleDrawWaypoints() { bDrawWaypoints = !bDrawWaypoints; }
    void SetDrawLinkage(bool);
    bool IsDrawingLinkage() const;
    void ToggleDrawLinkage() { bDrawLinkage = !bDrawLinkage; }
    void SetDrawConnections(bool);
    bool IsDrawingConnections() const;
    void ToggleDrawConnections() { bDrawConnections = !bDrawConnections; }
    void SetDrawHeights(bool);
    bool IsDrawingHeights() const;
    void ToggleDrawHeights() { bDrawHeights = !bDrawHeights; }
    void SetDrawPortals(bool);
    bool IsDrawingPortals() const;
    void ToggleDrawPortals() { bDrawPortals = !bDrawPortals; }
    void UpdateRenderOnlyNavMeshes();
    void Refresh();
    void SetNeedsUpdate(const bool abNeedsUpdate);
    void CreateRenderBaseNode();
    NiPointer<NiNode> GetOrCreateNavMeshBaseNode(BSTSmartPointer<NavMesh> apNavMesh);
    NiPointer<NiNode> CreateNavMeshBaseNode(BSTSmartPointer<NavMesh> apNavMesh, unsigned int aiChildCount);
    void AttachToNavMeshBaseNode(BSTSmartPointer<NavMesh> apNavMesh, NiAVObject *apNewChild);
    void AddDrawOnlyNavMeshes(TESObjectCELL *apCell, bool abUpdate);
    void RemoveDrawOnlyNavMeshes(TESObjectCELL *apCell);
    bool GetOrCreateTriShape(const unsigned int auiMaterialKey, NiPointer<BSTriShape> &arOutTriShapePtr);
    void SetTransparentOverLayMode(bool abTransparent);
private:
    BSEffectShaderMaterial *GetOrCreateTriangleMaterial(const unsigned int auiMaterialKey);
    BSEffectShaderMaterial *GetOrCreateEdgeAndVertexMaterial(const unsigned int auiMaterialKey);
    unsigned int GetTriangleMaterialKey(const NavMesh *const apNavmesh, const unsigned short aTriangleIndex) const;
    void GetColorFromMaterialKey(const unsigned int auiMaterialKey, NiColorA &arOutColor) const;
    void UpdateMaterialTransparency();
    void LoadColorSchemeFromSettings();
public:
    NiPointer<NiNode> sp3DNode;
    NiPointer<NiNode> spSelectedPathGeometry;
    NiPointer<NiNode> spLOSMapGeometry;
    NiPointer<NiNode> spCoverGeometry;
    NiPointer<NiNode> spTunnelGeometry;
    NiPointer<NiNode> spWaypointGeometry;
    NiPointer<NiNode> spLinkageGeometry;
    BSTHashMap<NavMesh *, NiPointer<NiNode> > NavMeshNodes;
    BSTHashMap<TESObjectCELL *, NiPointer<NiNode> > NavMeshCellMap;
private:
    BSTHashMap<unsigned int, BSEffectShaderMaterial *> TriangleMaterialMap;
    BSTHashMap<unsigned int, BSEffectShaderMaterial *> EdgeAndVertexMaterialMap;
    BSTHashMap<unsigned int, NiPointer<BSTriShape> > spVertPoints;
    NiColorA ColorValues[31];
    NiPointer<NiAlphaProperty> spAlphaProp;
    NavMeshRender::NAVMESH_RENDER_MODE eRenderMode;
    bool bDrawCover;
    bool bDrawTunnels;
    bool bDrawWaypoints;
    bool bDrawLinkage;
    bool bDrawConnections;
    bool bDraw;
    bool bInTransparentMode;
    bool bDrawHeights;
    bool bDrawPortals;
    bool bNeedsUpdate;
};
