#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141838de0
// hkcdDynamicSimdTree::checkIntegrity   hkcdsimdtree.cpp:1205
namespace f4m_141838df0 {
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct Node : hkcdFourAabb {
        unsigned m_data[4];
    };
    hkArray<Node> m_nodes;
    virtual void checkIntegrity() const;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;
    };
    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leafLocations;
    __forceinline unsigned getLeafData(const Location* target) const {
        const Location& loc = *target;
        unsigned parent = loc.m_node;
        unsigned child = loc.m_child;
        return m_nodes.begin()[parent].m_data[child];
    }
    virtual void checkIntegrity() const;
};

extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];

static __forceinline void reportTreeError(int id, const char* message, int line) {
    char buffer[512];
    hkErrStream stream(buffer, sizeof(buffer));
    stream << message;
    if (hkError::messageError(id, buffer, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", line))
        __debugbreak();
}

// src: PC_PDB_2019 0x141838df0
void hkcdDynamicSimdTree::checkIntegrity() const {
    hkcdSimdTree::checkIntegrity();
    for (int i = 0; i < m_leafLocations.getSize(); ++i) {
        const Location& loc = m_leafLocations[i];
        if (loc.m_node && loc.m_node != 0xfffffff) {
            unsigned value = getLeafData(&loc);
            unsigned encoded = (unsigned(i) << 1) | 1;
            if (value != encoded) reportTreeError(0x237bbadd, "Invalid leaf informations.", 1218);
        }
    }

    hkInplaceArray<int, 64> stack;
    stack.pushBackUnchecked(1);
    hkArray<hkUint8> visited;
    visited.setSize(m_nodes.getSize(), 0);
    do {
        const hkLong current = stack.back();
        stack.popBack();
        const Node& node = m_nodes.begin()[current];
        visited.begin()[current] = 1;
        for (int child = 0; child < 4; ++child) {
            unsigned data = node.m_data[child];
            if (!data) continue;
            if (data & 1) {
                unsigned index = data >> 1;
                const Location& loc = m_leafLocations[index];
                if (loc.m_node != unsigned(current) || loc.m_child != unsigned(child))
                    reportTreeError(0x236bb5de, "Invalid handle location.", 1240);
                if (index >= unsigned(m_leafLocations.getSize()))
                    reportTreeError(0x236bb5df, "Leaf data out-of-range.", 1244);
            } else {
                unsigned index = data >> 1;
                Location loc = m_nodesParents[index];
                if (loc.m_node != unsigned(current) || loc.m_child != unsigned(child))
                    reportTreeError(0x236bb5dd, "Invalid parent.", 1253);
                stack.pushBack(index);
            }
        }
    } while (stack.getSize());

    for (int i = 0; i < m_nodes.getSize(); ++i) {
        if (!visited[i]) continue;
        const Node& node = m_nodes[i];
        __m128i children = _mm_load_si128(reinterpret_cast<const __m128i*>(node.m_data));
        int mask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(children, _mm_setzero_si128())));
        const Location& parent = m_nodesParents[i];
        if (mask) {
            if (!parent.m_node && i != 1)
                reportTreeError(0xb35ef6ef, "Invalid parent from valid node.", 1271);
            if (parent.m_node && hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask] < 2)
                reportTreeError(0xb35ef6ef, "Node contains only one valid child.", 1276);
        } else if (parent.m_node)
            reportTreeError(0xb35ef6ef, "Valid parent from invalid node.", 1281);
    }
}
}   // namespace f4m_141838df0

// @f4 0x14183ac30
// hkcdDynamicSimdTree::allocateNode   hkcdsimdtree.cpp:1569
namespace f4m_14183ac40 {
// src: PC_PDB_2019 0x14183ac40
// int hkcdDynamicSimdTree::allocateNode(bool hasThreadContext) (Havok/Geometry/Internal/DataStructures/SimdTree/
// hkcdSimdTree.cpp): takes a node from the free list, or appends a cleared one.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// HK_QUADREAL_MAX, HK_QUADREAL_MINUS_MAX
extern const hkQuadFloat32 DAT_143828660;
extern const hkQuadFloat32 DAT_1438286b0;

// src: Havok (hkCriticalSection on Windows, a CRITICAL_SECTION)
class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(m_section)); }
    void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(m_section)); }

    __declspec(align(8)) char m_section[0x28];
};

// src: Havok (hkcdSimdTree)
struct hkcdSimdTree
{
    // src: Havok (hkcdSimdTree::Node: four children's AABBs in SoA form, and their data)
    struct Node
    {
        void clear()
        {
            lx.m_quad = DAT_143828660;
            ly.m_quad = DAT_143828660;
            lz.m_quad = DAT_143828660;
            hx.m_quad = DAT_1438286b0;
            hy.m_quad = DAT_1438286b0;
            hz.m_quad = DAT_1438286b0;
            m_data[2] = 0;
            m_data[3] = 0;
            m_data[0] = 0;
            m_data[1] = 0;
        }

        hkVector4f lx, hx, ly, hy, lz, hz;  // 00
        hkUint32 m_data[4];                 // 60
    };

    void* m_buildContext;                                   // 00
    hkArray<Node, hkContainerHeapAllocator> m_nodes;        // 08
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, 0x288 bytes)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct Location
    {
        hkUint32 m_data;
    };

    int allocateNode(bool hasThreadContext);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 018
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    hkCriticalSection m_allocationLock;                                         // 258
    int m_numAllocations;                                                       // 280
};

int hkcdDynamicSimdTree::allocateNode(bool hasThreadContext)
{
    if (hasThreadContext)
        m_allocationLock.enter();
    m_numAllocations++;

    int index;
    if (m_freeNodes.getSize())
    {
        index = m_freeNodes.back();
        m_freeNodes.popBack();
    }
    else
    {
        const Node* oldNodes = m_nodes.begin();
        index = m_nodes.getSize();
        m_nodes.expandOne().clear();
        m_nodesParents.expandOne().m_data = 0;
        if (hasThreadContext && m_nodes.begin() != oldNodes)
        {
            if (1)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Nodes array has been reallocated, this will break the data-structure in multithreaded.";
                if (hkError::messageError(0xfdbc34be, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1591))
                {
                    __debugbreak();
                }
            }
        }
    }

    if (hasThreadContext)
        m_allocationLock.leave();
    return index;
}
}   // namespace f4m_14183ac40

// @f4 0x1418456e0
// hkcdSimdTreeUtils::Build::build   hkcdsimdtree.cpp:778
namespace f4m_1418456f0 {
// src: PC_PDB_2019 0x1418456f0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; extern const int DAT_142dcbaf8[5]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	struct IParallelBuild
	{
		struct IRunnable
		{
			virtual ~IRunnable() {}
			virtual void run() = 0;
		};
		virtual ~IParallelBuild() {}
		virtual void buildBranches(IRunnable* task, int numTasks) = 0;
		virtual void branchCompleted(int branchIdx, int root, int origin, int size) = 0;
		virtual void waitForCompletion() = 0;
	};

	struct BuildContext
	{
		virtual ~BuildContext() {}
		virtual void onBuildHierarchy(bool isParallel, int numBranches, int numNodes) {}
		IParallelBuild* m_parallel;
		int m_numLevelToUnfold;
		int m_log2ClusterSize;
		int m_singlePassThreshold;
		bool m_refitOnly;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
	};

	void clear();

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}
			int m_origin;
			int m_size;
			int m_root;
		};

		struct IRefit
		{
			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;
		};

		struct EmptyRunnable : hkcdSimdTree::IParallelBuild::IRunnable
		{
			virtual void run();
		};

		struct Task : hkcdSimdTree::IParallelBuild::IRunnable
		{
			virtual void run();
			const IRefit* m_refit;
			hkcdSimdTree::BuildContext* m_context;
			hkcdSimdTree::Node* m_treeNodes;
			hkcdSimdTree::Node* m_branchNodesBase;
			const Range* m_ranges;
			int m_nodeCapacityPerBranch;
			unsigned int* m_nextBranchIndex;
		};

		static __forceinline void computeMeansAndBounds(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			hkVector4f* __restrict meanOut,
			hkAabb* __restrict boundsOut)
		{
			hkAabb bounds;
			bounds.setEmpty();
			hkVector4f mean;
			mean.setZero();
			hkVector4f* points = context.m_points.begin() + range.m_origin;
			for (int i = 0; i < range.m_size; ++i)
			{
				mean.add(points[i]);
				bounds.includePoint(points[i]);
			}
			const hkReal invSize = 1.0f / (hkReal)range.m_size;
			meanOut->setMul(mean, hkSimdFloat32::fromFloat(invSize));
			*boundsOut = bounds;
		}

		static __forceinline void splitRange(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			int axis,
			hkReal pivot,
			int minSize,
			Range* __restrict left,
			Range* __restrict right)
		{
			const int origin = range.m_origin;
			const int size = range.m_size;
			hkVector4f* l = context.m_points.begin() + origin;
			hkVector4f* r = l + size - 1;
			hkVector4f* base = l;
			while (l <= r && (*l)(axis) < pivot) { ++l; }
			while (r > l && (*r)(axis) >= pivot) { --r; }
			if (l < r)
			{
				do
				{
					hkMath::swap(*l, *r);
					do { ++l; } while (l < r && (*l)(axis) < pivot);
					do { --r; } while (r > l && (*r)(axis) >= pivot);
				} while (l < r);
			}
			left->m_origin = origin;
			left->m_size = (int)(l - base);
			right->m_origin = left->m_origin + left->m_size;
			right->m_size = size - left->m_size;
			if (left->m_size < minSize || right->m_size < minSize)
			{
				left->m_size = size >> 1;
				right->m_origin = left->m_origin + left->m_size;
				right->m_size = size - left->m_size;
			}
		}

		static void splitRangeInTwo(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict left,
			Range* __restrict right);

		static void splitRangeInFourSinglePass(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges);

		static __forceinline int splitRangeInFour(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges,
			int minSplitSize,
			bool allowSinglePass)
		{
			int numRanges = 2;
			if (allowSinglePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
			{
				splitRangeInFourSinglePass(context, range, outRanges);
				numRanges = 4;
			}
			else
			{
				splitRangeInTwo(context, range, &outRanges[0], &outRanges[1]);
				do
				{
					int bestIdx = 0;
					int bestSize = outRanges[0].m_size;
					for (int i = 1; i < numRanges; ++i)
					{
						if (outRanges[i].m_size > bestSize)
						{
							bestSize = outRanges[i].m_size;
							bestIdx = i;
						}
					}
					if (outRanges[bestIdx].m_size > minSplitSize)
					{
						splitRangeInTwo(context, outRanges[bestIdx], &outRanges[bestIdx], &outRanges[numRanges++]);
					}
					else
					{
						break;
					}
				} while (numRanges < 4);
			}
			while (numRanges < 4)
			{
				int idx2 = -1;
				for (int i = 0; i < numRanges; ++i)
				{
					if (outRanges[i].m_size == 2)
					{
						idx2 = i;
						break;
					}
				}
				if (idx2 != -1)
				{
					outRanges[numRanges] = outRanges[idx2];
					outRanges[numRanges].m_size = 1;
					outRanges[numRanges].m_origin += 1;
					outRanges[idx2].m_size = 1;
					++numRanges;
				}
				else
				{
					break;
				}
			}
			return numRanges;
		}

		static __forceinline void createInternals(
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges)
		{
			hkIntVector data;
			data.setZero();
			for (int i = 0; i < numRanges; ++i)
			{
				int childIndex = (int)(nextNode - base);
				data.setComponent(i, childIndex << 1);
				const Range& r = ranges[i];
				outRanges[numOutRanges++] = Range(r.m_origin, r.m_size, childIndex);
				++nextNode;
			}
			data.store<4, HK_IO_SIMD_ALIGNED>(node->m_data);
		}

		static __forceinline void createChildren(
			const hkcdSimdTree::BuildContext& context,
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges)
		{
			const int log2ClusterSize = context.m_log2ClusterSize;
			const int clusterSize = 1 << log2ClusterSize;
			const hkVector4f* points = context.m_points.begin();
			hkIntVector data;
			data.setZero();
			for (int i = 0; i < numRanges; ++i)
			{
				const Range* r = &ranges[i];
				const int numClusters = (r->m_size + clusterSize - 1) >> log2ClusterSize;
				if (numClusters > 1)
				{
					const int childIdx = (int)(nextNode - base);
					data.setComponent(i, childIdx << 1);
					if (numClusters > 4 || log2ClusterSize != 0)
					{
						outRanges[numOutRanges++] = Range(r->m_origin, r->m_size, childIdx);
					}
					else
					{
						hkIntVector leafData;
						leafData.set(
							points[r->m_origin].getInt24W(),
							points[r->m_origin + 1].getInt24W(),
							points[r->m_origin + 2].getInt24W(),
							points[r->m_origin + 3].getInt24W());
						hkVector4fComparison mask;
						mask.set((hkVector4ComparisonMask::Mask)DAT_142dcbaf8[r->m_size]);
						leafData.setShiftLeft32<1>(leafData);
						leafData.setOr(leafData, hkIntVector::getConstant<HK_QUADINT_1>());
						leafData.setSelect(mask, leafData, hkIntVector::getConstant<HK_QUADINT_0>());
						leafData.store<4, HK_IO_SIMD_ALIGNED>(nextNode->m_data);
					}
					++nextNode;
				}
				else
				{
					unsigned int leafId;
					if (log2ClusterSize != 0)
					{
						leafId = (r->m_origin << log2ClusterSize) | (r->m_size - 1);
					}
					else
					{
						leafId = points[r->m_origin].getInt24W();
					}
					data.setComponent(i, (leafId << 1) | 1);
				}
			}
			data.store<4, HK_IO_SIMD_ALIGNED>(node->m_data);
		}

		static __forceinline void buildHierarchy(
			hkcdSimdTree::BuildContext& context,
			const Range& rootRange,
			hkcdSimdTree::Node* base,
			hkcdSimdTree::Node*& nextNode)
		{
			Range stack[256];
			const int minSplitSize = hkMath::max2(4, 1 << context.m_log2ClusterSize);
			int stackSize = 1;
			stack[0] = rootRange;
			if (rootRange.m_size > 4)
			{
				do
				{
					const Range r = stack[--stackSize];
					Range children[4];
					const int numChildren = splitRangeInFour(context, r, children, minSplitSize, true);
					createChildren(context, children, numChildren, base, base + r.m_root, nextNode, stack, stackSize);
				} while (stackSize != 0);
			}
			else
			{
				createChildren(context, stack, 1, base, base + rootRange.m_root, nextNode, stack, stackSize);
			}
		}

		static void build(hkcdSimdTree::BuildContext& context, hkcdSimdTree& tree, const IRefit* refit);
	};
}

inline void hkcdSimdTreeUtils::Build::splitRangeInTwo(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict left,
	Range* __restrict right)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	splitRange(context, range, axis, mean(axis), 1, left, right);
}

inline void hkcdSimdTreeUtils::Build::splitRangeInFourSinglePass(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict outRanges)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	const hkReal p0 = mean(axis);
	const hkReal p1 = (bounds.m_min(axis) + p0) / 2.0f;
	const hkReal p2 = (bounds.m_max(axis) + p0) / 2.0f;
	Range half[2];
	splitRange(context, range, axis, p0, 2, &half[0], &half[1]);
	splitRange(context, half[0], axis, p1, 1, &outRanges[0], &outRanges[1]);
	splitRange(context, half[1], axis, p2, 1, &outRanges[2], &outRanges[3]);
}

void hkcdSimdTreeUtils::Build::build(hkcdSimdTree::BuildContext& context, hkcdSimdTree& tree, const IRefit* refit)
{
	if (context.m_refitOnly)
	{
		if (context.m_parallel != 0)
		{
			do
			{
				char assertBuf[0x200];
				hkErrStream ostr(assertBuf, 0x200);
				ostr << "Refit not supported with multithreading.";
				if (hkError::messageError((int)0xb4529be7, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 0x311))
				{
					__debugbreak();
				}
			} while (0);
		}
		refit->refitBranch(context.m_points.begin(), context.m_log2ClusterSize, tree.m_nodes.begin(), 1, tree.m_nodes.getSize() - 1);
		return;
	}
	tree.clear();
	const int numLeaves = context.m_points.getSize();
	if (numLeaves == 0)
	{
		return;
	}
	const int minParallelLeaves = hkMath::max2(128, 1 << (context.m_log2ClusterSize + 4));
	if (context.m_parallel != 0 && numLeaves > minParallelLeaves)
	{
		const int maxBranches = 64;
		const int numTopNodes = (int)hkMath::pow(4.0f, (hkReal)context.m_numLevelToUnfold);
		hkcdSimdTree::Node* nextNode = tree.m_nodes.expandBy(numTopNodes);
		hkcdSimdTree::Node* firstTopNode = nextNode;
		Range rangeBuffers[2][maxBranches];
		Range* curRanges = rangeBuffers[0];
		Range* nextRanges = rangeBuffers[1];
		int numCurRanges = 1;
		int numNextRanges = 0;
		curRanges[0] = Range(0, numLeaves, 1);
		for (int level = 0; level < context.m_numLevelToUnfold; ++level)
		{
			for (int i = 0; i < numCurRanges; ++i)
			{
				Range children[4];
				const int numChildren = splitRangeInFour(context, curRanges[i], children, 4, false);
				createInternals(children, numChildren, tree.m_nodes.begin(), &tree.m_nodes[curRanges[i].m_root], nextNode, nextRanges, numNextRanges);
			}
			hkMath::swap(curRanges, nextRanges);
			numCurRanges = numNextRanges;
			numNextRanges = 0;
		}
		const int numUnfoldedNodes = (int)(nextNode - firstTopNode) + 1;
		int maxBranchLeaves = 0;
		for (int i = 0; i < numCurRanges; ++i)
		{
			maxBranchLeaves = hkMath::max2(maxBranchLeaves, curRanges[i].m_size);
		}
		const int nodeCapPerBranch = (maxBranchLeaves + 0x43) & ~3;
		hkcdSimdTree::Node* branchBase = tree.m_nodes.expandBy(nodeCapPerBranch * numCurRanges);
		unsigned int nextBranchIdx = 0;
		Task task;
		task.m_refit = refit;
		task.m_context = &context;
		task.m_treeNodes = tree.m_nodes.begin();
		task.m_branchNodesBase = branchBase;
		task.m_ranges = curRanges;
		task.m_nodeCapacityPerBranch = nodeCapPerBranch;
		task.m_nextBranchIndex = &nextBranchIdx;
		context.onBuildHierarchy(true, numCurRanges, tree.m_nodes.getSize());
		context.m_parallel->buildBranches(&task, numCurRanges);
		context.m_parallel->waitForCompletion();
		refit->refitBranch(context.m_points.begin(), context.m_log2ClusterSize, tree.m_nodes.begin(), 1, numUnfoldedNodes);
	}
	else
	{
		const int capacity = ((numLeaves / 2) + 0x43) & ~3;
		hkcdSimdTree::Node* nextNode = tree.m_nodes.expandBy(capacity);
		context.onBuildHierarchy(false, 1, tree.m_nodes.getSize());
		buildHierarchy(context, Range(0, numLeaves, 1), tree.m_nodes.begin(), nextNode);
		tree.m_nodes.setSize((int)(nextNode - tree.m_nodes.begin()));
		refit->refitBranch(context.m_points.begin(), context.m_log2ClusterSize, tree.m_nodes.begin(), 1, tree.m_nodes.getSize() - 1);
		if (context.m_parallel != 0)
		{
			EmptyRunnable empty;
			context.m_parallel->buildBranches(&empty, 1);
			context.m_parallel->branchCompleted(0, 1, 0, numLeaves);
			context.m_parallel->waitForCompletion();
		}
	}
}
}   // namespace f4m_1418456f0
