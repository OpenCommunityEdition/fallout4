#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarCsgOperand;
class hkcdPlanarGeometry;
struct hkContainerHeapAllocator;
struct hkcdBspBooleanImpl;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; template <class COLLECTION> class CollectionManager; }

struct hkcdBspBooleanImpl : public hkcdPlanarGeometryBooleanUtil::BooleanState {
    struct StackEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(StackEntry);
        void set(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, int, int, int, int, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>);
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> getNodeIdA() const;
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> getNodeIdB() const;
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> getParentNodeIdA() const;
        hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> getParentNodeIdB() const;
        hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> getRegionId() const;
        int getIdxTreeA() const;
        int getChildIdx() const;
        int isEnabledResultA() const;
        int isEnabledResultB() const;
    protected:
        unsigned int m_nodeIdA;
        unsigned int m_nodeIdB;
        unsigned int m_parentNodeIdA;
        unsigned int m_parentNodeIdB;
        unsigned int m_regionId;
        unsigned int m_flags;
    };
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    typedef hkcdPlanarSolid::NodeTypes NodeType;
    typedef hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    typedef hkcdPlanarCsgOperand CsgOperand;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdBspBooleanImpl);
    hkcdBspBooleanImpl();
    void operator=(const hkcdBspBooleanImpl &);
    void setOperands(const hkcdPlanarCsgOperand *, const hkcdPlanarCsgOperand *, int, hkcdPlanarGeometryBooleanUtil::Operation, bool, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> *, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection> *);
    void setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand *, hkcdPlanarGeometry &);
    void merge(hkcdPlanarGeometryBooleanUtil::Operation, bool, bool, bool);
    void mergeInPlace(const hkcdPlanarCsgOperand *, hkcdPlanarGeometryBooleanUtil::Operation, bool);
    void finalizeInPlaceMerge(hkcdPlanarCsgOperand &, bool);
    void setOperatorsForInPlaceMerge2d(hkcdPlanarCsgOperand *, hkcdPlanarGeometry &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
    void mergeInPlace2d(const hkcdPlanarCsgOperand *, hkcdPlanarGeometryBooleanUtil::Operation, bool);
    void finalizeInPlaceMerge2d(hkcdPlanarCsgOperand &, bool);
protected:
    hkcdPlanarSolid::NodeTypes eval(hkcdPlanarSolid::NodeTypes, hkcdPlanarGeometryBooleanUtil::Operation, hkcdPlanarSolid::NodeTypes);
    void doMerge(const hkcdPlanarCsgOperand *, hkcdPlanarGeometryBooleanUtil::Operation, hkcdPlanarCsgOperand *, hkcdPlanarCsgOperand *);
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> nodeIdFromLabel(hkcdPlanarSolid *, hkcdPlanarSolid::NodeTypes);
    void initializeStackWithLeavesForDualOp(hkcdPlanarCsgOperand *, hkcdPlanarCsgOperand *, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkArray<StackEntry, hkContainerHeapAllocator> &);
    void initializeStackWithLeaves(const hkcdPlanarSolid *, hkArray<StackEntry, hkContainerHeapAllocator> &);
public:
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D *m_regions;
    hkcdConvexCellsTree2D *m_regions2d;
    bool m_swapInputTrees;
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];
};
