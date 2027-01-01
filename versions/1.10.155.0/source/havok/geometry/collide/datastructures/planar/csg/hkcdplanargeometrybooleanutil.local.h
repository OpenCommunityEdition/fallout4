#pragma once
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarCsgOperand;
class hkcdPlanarGeometry;
struct hkContainerHeapAllocator;
struct hkcdBspBooleanImpl;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; template <class T> class CollectionManager; }

struct hkcdBspBooleanImpl : public hkcdPlanarGeometryBooleanUtil::BooleanState {
    struct StackEntry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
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
        unsigned int m_nodeIdA;  // 0x0
        unsigned int m_nodeIdB;  // 0x4
        unsigned int m_parentNodeIdA;  // 0x8
        unsigned int m_parentNodeIdB;  // 0xc
        unsigned int m_regionId;  // 0x10
        unsigned int m_flags;  // 0x14
    };
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    typedef hkcdPlanarSolid::NodeTypes NodeType;
    typedef hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    typedef hkcdPlanarCsgOperand CsgOperand;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    void initializeStackWithLeavesForDualOp(hkcdPlanarCsgOperand *, hkcdPlanarCsgOperand *, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator> &);
    void initializeStackWithLeaves(const hkcdPlanarSolid *, hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator> &);
public:
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;  // 0x0
    hkcdConvexCellsTree3D * m_regions;  // 0x8
    hkcdConvexCellsTree2D * m_regions2d;  // 0x10
    bool m_swapInputTrees;  // 0x18
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];  // 0x20
};
