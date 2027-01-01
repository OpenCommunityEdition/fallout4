#pragma once
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"

class hkAabb;
class hkVector4f;
struct hkAabb16;
namespace hkTrait { template <bool B> struct TraitBool; }

namespace hkcdSimdTreeUtils {

struct Build {
    enum Config {
        RANGE_STACK_SIZE = 256,
    };
    struct Range {
        char operator==(const hkTrait::TraitBool<1> &) const;
        Range(int origin, int size, int root);
        Range();
        int m_origin;  // 0x0
        int m_size;  // 0x4
        int m_root;  // 0x8
    };
    struct EmptyRunnable : public hkcdSimdTree::IParallelBuild::IRunnable {
        virtual void run();
    };
    struct GetLeafAabbFromAabbs {
        GetLeafAabbFromAabbs(const hkAabb * aabbs);
        void operator()(unsigned int leaf, hkAabb * aabb) const;
        const hkAabb * m_aabbs;  // 0x0
    };
    struct GetLeafAabbFromAabbs16 {
        GetLeafAabbFromAabbs16(const hkIntSpaceUtil & intSpace, const hkAabb16 * aabbs, int stride);
        void operator()(unsigned int leaf, hkAabb * aabb) const;
        const hkIntSpaceUtil m_intSpace;  // 0x0
        const unsigned char * m_aabbs;  // 0x60
        const int m_stride;  // 0x68
    };
    struct GetLeafAabbFromSpheres {
        GetLeafAabbFromSpheres(const hkVector4f * spheres);
        void operator()(unsigned int leaf, hkAabb * aabb) const;
        const hkVector4f * m_spheres;  // 0x0
    };
    struct GetLeafAabbFromICustomRefit {
        GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit * customRefit);
        void operator()(unsigned int leaf, hkAabb * aabb) const;
        const hkcdSimdTree::ICustomRefit * m_customRefit;  // 0x0
    };
    struct IRefit {
        template <class T>
        struct GetClusterAabb {
            GetClusterAabb(const T & getLeafAabb, const hkVector4f * points, int log2ClusterSize);
            void operator()(unsigned int cluster, hkAabb * aabb) const;
            const T m_getLeafAabb;
            const hkVector4f * m_points;
            const int m_log2ClusterSize;
            const unsigned int m_clusterSizeMask;
        };
        virtual ~IRefit();
        virtual void refitBranch(const hkVector4f *, int, hkcdSimdTree::Node *, int, int) const = 0;
        virtual void refitNode(const hkVector4f *, int, const hkcdSimdTree::Node *, hkcdSimdTree::Node *) const = 0;
    };
    template <class T>
    struct RefitT : public hkcdSimdTreeUtils::Build::IRefit {
        RefitT(const T & getLeafAabb);
        virtual void refitBranch(const hkVector4f * points, int log2ClusterSize, hkcdSimdTree::Node * nodes, int firstNode, int numNodes) const;
        virtual void refitNode(const hkVector4f * points, int log2ClusterSize, const hkcdSimdTree::Node * nodes, hkcdSimdTree::Node * node) const;
        const T m_getLeafAabb;
    };
    struct Task : public hkcdSimdTree::IParallelBuild::IRunnable {
        virtual void run();
        const hkcdSimdTreeUtils::Build::IRefit * m_refit;  // 0x8
        hkcdSimdTree::BuildContext * m_context;  // 0x10
        hkcdSimdTree::Node * m_treeNodes;  // 0x18
        hkcdSimdTree::Node * m_branchNodesBase;  // 0x20
        const hkcdSimdTreeUtils::Build::Range * m_ranges;  // 0x28
        int m_nodeCapacityPerBranch;  // 0x30
        unsigned int * m_nextBranchIndex;  // 0x38
    };
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> ?$RefitT@UGetLeafAabbFromAabbs@Build@hkcdSimdTreeUtils@@;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> RefitWithAabbs;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> ?$RefitT@UGetLeafAabbFromAabbs16@Build@hkcdSimdTreeUtils@@;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> RefitWithAabbs16;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> ?$RefitT@UGetLeafAabbFromSpheres@Build@hkcdSimdTreeUtils@@;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> RefitWithSpheres;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> ?$RefitT@UGetLeafAabbFromICustomRefit@Build@hkcdSimdTreeUtils@@;
    typedef hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> RefitCustom;
    static void computeMeansAndBounds(hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range & range, hkVector4f * meansOut, hkAabb * boundsOut);
    static void splitRange(hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range & range, int axis, float axisValue, int minItems, hkcdSimdTreeUtils::Build::Range * lRange, hkcdSimdTreeUtils::Build::Range * rRange);
    static void splitRangeInTwo(hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range & range, hkcdSimdTreeUtils::Build::Range * lRange, hkcdSimdTreeUtils::Build::Range * rRange);
    static void splitRangeInFourSinglePass(hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range & range, hkcdSimdTreeUtils::Build::Range * ranges);
    static int splitRangeInFour(hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range & range, hkcdSimdTreeUtils::Build::Range * subRanges, int minRangeSize, bool singlePass);
    static void createChildren(const hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range * subRanges, int numSubRanges, const hkcdSimdTree::Node * nodeBase, hkcdSimdTree::Node * root, hkcdSimdTree::Node *& children, hkcdSimdTreeUtils::Build::Range * rangeStack, int & stackSize);
    static void createInternals(const hkcdSimdTreeUtils::Build::Range * subRanges, int numSubRanges, const hkcdSimdTree::Node * nodeBase, hkcdSimdTree::Node * root, hkcdSimdTree::Node *& children, hkcdSimdTreeUtils::Build::Range * rangeStack, int & stackSize);
    static void buildHierarchy(hkcdSimdTree::BuildContext & context, const hkcdSimdTreeUtils::Build::Range & rootRange, hkcdSimdTree::Node * treeNodes, hkcdSimdTree::Node *& freeNodes);
    static int computeBufferSize(int);
    static void markRange(hkcdSimdTreeUtils::Build::Range &);
    static void checkRangeMarked(const hkcdSimdTreeUtils::Build::Range &);
    static void build(hkcdSimdTree::BuildContext & context, hkcdSimdTree & tree, const hkcdSimdTreeUtils::Build::IRefit * refit);
};

}  // namespace hkcdSimdTreeUtils
