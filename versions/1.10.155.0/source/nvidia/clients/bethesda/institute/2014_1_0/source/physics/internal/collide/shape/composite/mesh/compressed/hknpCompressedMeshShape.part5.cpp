#include "f4_common.h"
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x141583180
// hkcdRayCastTriangle::_rayTriangleImpl<1,1,1>   hkcdraycasttriangle.inl:65
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141583190 {
// hkcdRayCastTriangle::safeUsingDynamicTolerance  // src: PC_PDB_2019 0x141583190
// Written after the Havok 2014.1.0 SDK: the declaration is in Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h;
// the body of the function it forwards to (_rayTriangleImpl, declared forced-inline there) is in an .inl that is not
// shipped, so it follows the SDK's own compiled hkcdInternal.lib (statement order, calls and variable names of its debug
// build). Which template parameter each condition tests was read from the two instances in that library
// (<true,true,true> and <false,true,false>).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (hkcdRayQueryFlags and hkcdRayCastResult);
// private stand-ins until include/ has them
struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 1 << 3,
	};
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
struct hkcdRayCastResult
{
	enum Enum
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1 << 0,
		FRONT_FACE_HIT = 1 << 1,
		INSIDE_HIT = 1 << 2
	};

	hkcdRayCastResult() {}
	hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
	explicit hkcdRayCastResult(int i) { m_value = (hkUint32)i; }

	hkUint32 m_value;
};

// src: PDB 1.10.155 (hkcdRayCastTriangle::g_tolerance, a global the shared map does not name)
extern hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;
// src: PDB 1.10.155 (hkcdRayCastTriangle::flagsToRayResultTable, a global the shared map does not name)
extern const char hkcdRayCastTriangle_flagsToRayResultTable[];

namespace hkcdRayCastTriangle
{
	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h line 89 (declared forced-inline there)
	template<bool ENABLE_DYNAMIC_TOLERANCE, bool SORT_EDGES, bool ENABLE_BEVEL_PLANE_CHECK>
	__forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
		hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
	{
		hkVector4f vAB;	vAB.setSub(vB, vA);
		hkVector4f vCA;	vCA.setSub(vA, vC);

		hkVector4f vN;	vN.setCross(vAB, vCA);
		hkVector4f vAP;	vAP.setSub(ray.m_origin, vA);
		hkVector4f end0;	end0.setAddMul(vAP, ray.m_direction, fractionInOut);

		hkSimdFloat32 d = vN.dot<3>(vAP);
		hkSimdFloat32 e = vN.dot<3>(end0);

		if ((d * e).isGreaterEqualZero())
		{
			return hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
		}

		hkSimdFloat32 fraction;	fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(d, d - e);
		nonUnitNormalOut.setFlipSign(vN, d);

		hkVector4f vBC;	vBC.setSub(vC, vB);

		hkVector4f c0;	c0.setCross(vAB, ray.m_direction);
		hkVector4f c1;	c1.setCross(vBC, ray.m_direction);
		hkVector4f c2;	c2.setCross(vCA, ray.m_direction);

		fractionInOut = fraction * fractionInOut;

		hkVector4f edgeLenSqrd;
		int side;
		if (ENABLE_DYNAMIC_TOLERANCE)
		{
			hkVector4Util::dot3_4vs4(vAB, vAB, vBC, vBC, vCA, vCA, ray.m_direction, ray.m_direction, edgeLenSqrd);
			side = d.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		}

		hkVector4f r0, r1, r2;
		if (SORT_EDGES)
		{
			r0.setAdd(vA, vB);
			r1.setAdd(vB, vC);
			r2.setAdd(vC, vA);
			hkVector4f o2;	o2.setAdd(ray.m_origin, ray.m_origin);
			r0.setSub(o2, r0);
			r1.setSub(o2, r1);
			r2.setSub(o2, r2);
		}
		else
		{
			r0.setSub(ray.m_origin, vA);
			r1.setSub(ray.m_origin, vB);
			r2.setSub(ray.m_origin, vC);
		}

		hkVector4f edgeLengths;
		hkVector4f eps4;
		if (ENABLE_DYNAMIC_TOLERANCE)
		{
			edgeLengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(edgeLenSqrd);
			hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			hkSimdFloat32 rayLength = edgeLengths.getW();
			hkVector4f crossMag;	crossMag.setMul(edgeLengths, rayLength);

			hkSimdFloat32 eps;	eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
			if (SORT_EDGES)
			{
				eps.add(eps);
			}
			eps4.setMul(crossMag, eps);
		}

		hkVector4f dots;
		hkVector4Util::dot3_3vs3(c0, r0, c1, r1, c2, r2, dots);

		if (!ENABLE_DYNAMIC_TOLERANCE)
		{
			hkVector4fComparison notOutside = dots.lessZero();
			int mask = notOutside.getMask();

			int maskIndex = (flags.get() & 3) * 16 + mask;
			return hkcdRayCastResult((int)hkcdRayCastTriangle_flagsToRayResultTable[maskIndex]);
		}

		hkVector4f negEps;	negEps.setNeg<4>(eps4);
		hkVector4fComparison notInside = dots.greater(eps4);
		hkVector4fComparison notOutside = dots.less(negEps);
		int imask = notInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		int omask = notOutside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		int hit = (side >> imask) | (side >> omask);
		int invFlags = flags.get() ^ 3;
		int check = side & invFlags;
		int isHit = hit & check;

		if (!ENABLE_BEVEL_PLANE_CHECK)
		{
			return hkcdRayCastResult(isHit);
		}

		if (!flags.anyIsSet(hkcdRayQueryFlags::ENABLE_EXTRA_TRIANGLE_BEVELPLANES))
		{
			return hkcdRayCastResult(isHit);
		}

		hkSimdFloat32 maxEdgeLen = edgeLengths.horizontalMax<3>();
		hkSimdFloat32 areaSqrd = vN.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
		if ((maxEdgeLen * maxEdgeLen) < (areaSqrd * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
		{
			return hkcdRayCastResult(isHit);
		}

		hkVector4f edgePlaneLenSqrd;
		hkVector4Util::dot3_3vs3(c0, c0, c1, c1, c2, c2, edgePlaneLenSqrd);
		hkVector4f edgePlaneLenInv;	edgePlaneLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(edgePlaneLenSqrd);

		hkVector4f c0S;	c0S.setMul(c0, edgePlaneLenInv.getComponent<0>());
		hkVector4f c1S;	c1S.setMul(c1, edgePlaneLenInv.getComponent<1>());
		hkVector4f c2S;	c2S.setMul(c2, edgePlaneLenInv.getComponent<2>());

		hkVector4f b0;	b0.setAdd(c2S, c0S);
		hkVector4f b1;	b1.setAdd(c0S, c1S);
		hkVector4f b2;	b2.setAdd(c1S, c2S);
		hkVector4f bcrossLenSqrd;
		hkVector4Util::dot3_4vs4(b0, b0, b1, b1, b2, b2, ray.m_direction, ray.m_direction, bcrossLenSqrd);

		hkVector4f bdots;
		{
			hkVector4f r0;	r0.setSub(ray.m_origin, vA);
			hkVector4f r1;	r1.setSub(ray.m_origin, vB);
			hkVector4f r2;	r2.setSub(ray.m_origin, vC);

			hkVector4f bcrossMag;	bcrossMag.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(bcrossLenSqrd);
			hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			hkSimdFloat32 rayLength = bcrossMag.getW();

			hkSimdFloat32 eps;	eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_2>());
			hkVector4f beps;	beps.setMul(bcrossMag, eps);

			hkVector4Util::dot3_3vs3(b0, r0, b1, r1, b2, r2, bdots);
			bdots.setFlipSign(bdots, d);
			hkVector4fComparison notBInside = bdots.greater(beps);
			int bimask = notBInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
			if (bimask)
			{
				return hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
			}
		}

		return hkcdRayCastResult(isHit);
	}
}

template hkcdRayCastResult hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(
	const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut);
}   // namespace f4m_141583190
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141589210
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::binary<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64   hkcdtreequeries.inl:93
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141589220 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: PDB 1.10.155
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

struct hknpCollisionQueryCollector : hkBaseObject
{
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

namespace hkAabbUtil
{
	// src: PC_PDB_2019 0x1417c3bd0
	void __cdecl calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector raw[2], bits[2];
		raw[0].load<1>((const hkUint32*)&childA);
		bits[0].setSplit8To32(raw[0]);
		raw[1].load<1>((const hkUint32*)&childB);
		bits[1].setSplit8To32(raw[1]);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits[0]);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits[1]);
		hkIntVector imaxA; imaxA.setAnd(bits[0], hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits[1], hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

// src: PDB 1.10.155
struct Codec3Axis4 : Codec3Axis
{
	unsigned char m_data;

	// src: PC_PDB_2019 0x1415e8c90
	__forceinline unsigned int isInternal() const { return m_data & 1; }

	// src: PC_PDB_2019 0x1415e5e70
	__forceinline int getDelta() const { return m_data & 0xfe; }
};

// src: PDB 1.10.155
struct Codec3Axis5 : Codec3Axis
{
	unsigned char m_hiData;
	unsigned char m_loData;

	// src: PC_PDB_2019 0x1415e8ca0
	__forceinline unsigned int isInternal() const { return m_hiData & 0x80; }

	// src: PC_PDB_2019 0x1415e5e60
	__forceinline int getData() const { return (m_hiData << 8) | m_loData; }

	__forceinline int getDelta() const { return (((m_hiData & 0x7f) << 8) | m_loData) * 2; }
};

// src: PDB 1.10.155
template<typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }

	__forceinline CodecType* getNode(int index) { return &m_nodes[index]; }
	__forceinline const CodecType* getNode(int index, bool useCache) const { (void)useCache; return &m_nodes[index]; }
};

// src: PDB 1.10.155
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

// src: PDB 1.10.155
class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

// src: PDB 1.10.155
template<typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}
};
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline void load(const float* parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned char m_indices[4];
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			__forceinline unsigned int getFirstShared() const { return m_data >> 8; }
			__forceinline unsigned int getFirstLocal() const { return m_data & 0xff; }

			unsigned int m_data;
		};
		struct Primitives
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};
		struct DataRuns
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};

		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;

	// src: PC_PDB_2019 0x1415e61d0
	__forceinline const Section& getLeafTree(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
	{
		return m_sections[context.m_node->getData()];
	}
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	unsigned char m_index;
	unsigned char m_count;
};

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
};

// src: PDB 1.10.155
template<>
struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> : hkcdStaticMeshTreeBase
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTreeType;

	struct Decoder
	{
		// src: PC_PDB_2019 0x141601ec0
		__forceinline void setSection(int sectionIndex, bool requireSectionTree)
		{
			if (sectionIndex != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != sectionIndex))
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = requireSectionTree ? sectionIndex : -1;
				m_sectionIndex = sectionIndex;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
				m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
				m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
				m_packedParms.load(m_section->m_codecParms);
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
			}
		}

		// src: PC_PDB_2019 0x141601db0
		__forceinline void setSection(const hkcdStaticMeshTreeBase::Section*& section)
		{
			const int sectionIndex = static_cast<int>(section - m_mesh->m_sections.begin());
			setSection(sectionIndex, true);
		}

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const MeshTreeType* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		// src: PC_PDB_2019 0x1415e4290
		__forceinline unsigned int enterSubTrees(const MeshTreeType& meshA, const hkcdStaticMeshTreeBase::Section*& sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&, const MeshTreeType& meshB, const hkcdStaticMeshTreeBase::Section*& sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&)
		{
			m_decoders[0].setSection(sectionA);
			m_decoders[1].setSection(sectionB);
			return 1;
		}

		// src: PC_PDB_2019 0x1415e8f10
		__forceinline void leaveSubTrees(const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&, const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&) const
		{
		}

		Decoder m_decoders[2];
	};

	hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpBody;
struct hknpShape;
struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	unsigned __int64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpCompressedMeshShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

namespace hknpCompressedMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	// src: PC_PDB_2019 0x1415b7e50
	template<typename NodeContextType>
	void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB);
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryUnscaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3930
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		hkAabb aabbBinA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

		hkVector4f centerB;
		aabbBinA.getCenter(centerB);
		hkVector4f halfExtentsB;
		aabbBinA.getHalfExtents(halfExtentsB);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(aabbA.m_min, halfExtentsB);
		aabbSum.m_max.setAdd(aabbA.m_max, halfExtentsB);

		hkVector4f closestPoint;
		closestPoint.setMax(aabbSum.m_min, centerB);
		closestPoint.setMin(aabbSum.m_max, closestPoint);
		return centerB.distanceToSquared(closestPoint);
	}

	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared = m_collector->getEarlyOutThreshold();
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), maxDistanceSquared);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		return distanceSquared(a.m_aabb, b.m_aabb).isLessEqual(maxDistanceSquared);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
// src: PDB 1.10.155
template<int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }

	__forceinline ElementType& push()
	{
		return m_stack.expandOne();
	}

	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename QueryType>
	struct UseTwoWayBinary
	{
		enum { Exist = 0 };
	};

	template<typename QueryType>
	struct IfProcessSelf
	{
		template<typename NodeContextType>
		__forceinline static unsigned int call(QueryType&, const NodeContextType&)
		{
			return 0;
		}
	};

	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		__forceinline SlotPair() {}
		__forceinline SlotPair(const typename TreeA::Slot& a, const typename TreeB::Slot& b) : m_nodeA(a), m_nodeB(b) {}

		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);

	template<typename QueriesType, int HasSubTreesA, int HasSubTreesB>
	struct BinaryTrampoline
	{
		template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
		__forceinline static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			const auto& sectionA = treeA.getLeafTree(contextA);
			const auto& sectionB = treeB.getLeafTree(contextB);
			processSubTrees(self, treeA, treeB, sectionA, sectionB, stackInstance, query, contextA, contextB);
		}

		template<typename TreeA, typename TreeB, typename SubTreeA, typename SubTreeB, typename StackType, typename QueryType>
		__forceinline static void processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB, const SubTreeA& subTreeA, const SubTreeB& subTreeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			const SubTreeA* subTreeA_Addr = &subTreeA;
			const SubTreeB* subTreeB_Addr = &subTreeB;
			if (query.enterSubTrees(treeA, subTreeA_Addr, contextA, treeB, subTreeB_Addr, contextB))
				Forwarder<TreeA, TreeB, 1>::template forward<SubTreeA, SubTreeB, StackType, QueryType>(self, treeA, treeB, subTreeA, subTreeB, stackInstance, query, contextA, contextB);
			query.leaveSubTrees(subTreeA, treeA, subTreeB, treeB);
		}

		template<typename TreeA, typename TreeB, int Forward>
		struct Forwarder
		{
			template<typename SubTreeA, typename SubTreeB, typename StackType, typename QueryType>
			__forceinline static void forward(bool self, const TreeA&, const TreeB&, const SubTreeA& subTreeA, const SubTreeB& subTreeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext&, const typename TreeB::NodeContext&)
			{
				QueriesType::template binary<SubTreeA, SubTreeB, StackType, QueryType>(self, subTreeA, subTreeB, stackInstance, query, 0, 0);
			}
		};
	};
};

// src: PC_PDB_2019 0x141589220
template<> template<> void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::binary<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>(bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >& stackInstance, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* rootContextA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* rootContextB)
{
	typedef hknpCompressedMeshShapeTree TreeA;
	typedef hknpCompressedMeshShapeTree TreeB;
	typedef SlotPair<TreeA, TreeB> PairType;

	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	const int stackBase = stackInstance.getSize();

	TreeA::NodeContext contextA;
	if (rootContextA) contextA = *rootContextA; else treeA.initializeRootContext(contextA, true);
	TreeB::NodeContext contextB;
	if (rootContextB) contextB = *rootContextB; else treeB.initializeRootContext(contextB, true);
	TreeA::Slot slotA; treeA.setSlotFromContext(contextA, slotA);
	TreeB::Slot slotB; treeB.setSlotFromContext(contextB, slotB);

	if (self || query.processNodes(contextA, contextB))
	{
		for (;;)
		{
			if (self && contextA.m_node == contextB.m_node)
			{
				if (contextA->isInternal())
				{
					TreeA::NodeContext children[2];
					treeA.fetchChildren(contextA, children, true);
					slotA = children[0];
					slotB = children[1];

					stackInstance.push() = PairType(slotB, slotB);

					if (query.processNodes(children[0], children[1]))
					{
						stackInstance.push() = PairType(slotA, slotB);
					}

					slotB = slotA;
					contextA = children[0];
					contextB = contextA;
					continue;
				}
				else if (IfProcessSelf<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>::call(query, contextA))
				{
					BinaryTrampoline<hkcdTreeQueries, 1, 1>::processLeaves(self, treeA, treeB, stackInstance, query, contextA, contextB);
				}
			}
			else if (contextA->isInternal())
			{
				TreeA::NodeContext childrenA[2];
				treeA.fetchChildren(contextA, childrenA, true);

				if (contextB->isInternal())
				{
					if (UseTwoWayBinary<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>::Exist)
					{
						hkVector4f extentsA;
						contextA.m_aabb.getExtents(extentsA);
						hkVector4f extentsB;
						contextB.m_aabb.getExtents(extentsB);
						if (extentsA.lengthSquared<3>() > extentsB.lengthSquared<3>())
							goto descendA;
						else
							goto descendB;
					}

					TreeB::NodeContext childrenB[2];
					treeB.fetchChildren(contextB, childrenB, true);

					const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
					const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
					const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);
					const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);

					TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
					TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

					if (c11)
					{
						stackInstance.push() = PairType(childrenA[1], slotsB1);
					}
					if (c10)
					{
						stackInstance.push() = PairType(childrenA[1], slotsB0);
					}
					if (c01)
					{
						stackInstance.push() = PairType(childrenA[0], slotsB1);
					}
					if (c00)
					{
						stackInstance.push() = PairType(childrenA[0], slotsB0);
					}
				}
				else
				{
				descendA:
					const unsigned int c0 = query.processNodes(childrenA[0], contextB);
					const unsigned int c1 = query.processNodes(childrenA[1], contextB);
					if (c1)
					{
						stackInstance.push() = PairType(childrenA[1], slotB);
					}
					if (c0)
					{
						stackInstance.push() = PairType(childrenA[0], slotB);
					}
				}
			}
			else if (contextB->isInternal())
			{
			descendB:
				TreeB::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);

				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);

				TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
				TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

				if (c1)
				{
					stackInstance.push() = PairType(slotA, slotsB1);
				}
				if (c0)
				{
					stackInstance.push() = PairType(slotA, slotsB0);
				}
			}
			else
			{
				BinaryTrampoline<hkcdTreeQueries, 1, 1>::processLeaves(self, treeA, treeB, stackInstance, query, contextA, contextB);
			}

			if (stackInstance.getSize() > stackBase)
			{
				const PairType& slotPair = stackInstance.pop();
				slotA = slotPair.m_nodeA;
				slotB = slotPair.m_nodeB;
				treeA.setContextFromSlot(slotA, contextA, true);
				treeB.setContextFromSlot(slotB, contextB, true);
			}
			else
			{
				break;
			}
		}
	}
}
}   // namespace f4m_141589220
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415c4e40
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueri   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415c4e50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, m_query->m_filterData, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey, hknpQueryFilterData(), hknpQueryFilterData());
				}
			}
			return 1;
		}

		// A shape-key array keeps only the key of each hit.
		__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			hits->pushBack(shapeKey);
		}

		// A collector gets a full AABB-query result.
		__forceinline void addHit(hknpCollisionQueryCollector* collector, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			const hknpBody* targetBody = m_targetShapeInfo->m_body;
			hknpCollisionResult hit;
			hit.m_position.setZero();
			hit.m_normal.setZero();
			hit.m_fraction = 3.40282e38f;
			const hknpBody* queryBody = m_queryShapeInfo->m_body;
			hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
			hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
			hit.m_hitResult = 0;
			hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
			hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
			hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
			hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
			hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
			hit.m_hitBodyInfo.m_shapeKey = shapeKey;
			hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
			hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
			hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
			collector->addHit(hit);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c4e50
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsArrayQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsArrayQuery>& query);
}   // namespace f4m_1415c4e50
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415c5570
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueri   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415c5580 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// A body's index in the world's body array.
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 i) : hknpBodyIdBase(i) {}
	__forceinline hknpBodyId(hknpBodyIdBase b) : hknpBodyIdBase(b) {}
};

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// An index into the world's material library.
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline explicit hknpMaterialId(hkUint16 i) : hknpMaterialIdBase(i) {}
	__forceinline hknpMaterialId(hknpMaterialIdBase b) : hknpMaterialIdBase(b) {}
};
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline hknpBodyId getBodyId(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId(hknpBodyId::invalid());
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId(hknpBodyId::invalid());
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c5580
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsCollectorQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsCollectorQuery>& query);
}   // namespace f4m_1415c5580
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415c5dd0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueri   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415c5de0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, m_query->m_filterData, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey, hknpQueryFilterData(), hknpQueryFilterData());
				}
			}
			return 1;
		}

		// A shape-key array keeps only the key of each hit.
		__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			hits->pushBack(shapeKey);
		}

		// A collector gets a full AABB-query result.
		__forceinline void addHit(hknpCollisionQueryCollector* collector, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			const hknpBody* targetBody = m_targetShapeInfo->m_body;
			hknpCollisionResult hit;
			hit.m_position.setZero();
			hit.m_normal.setZero();
			hit.m_fraction = 3.40282e38f;
			const hknpBody* queryBody = m_queryShapeInfo->m_body;
			hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
			hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
			hit.m_hitResult = 0;
			hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
			hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
			hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
			hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
			hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
			hit.m_hitBodyInfo.m_shapeKey = shapeKey;
			hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
			hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
			hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
			collector->addHit(hit);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c5de0
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery>& query);
}   // namespace f4m_1415c5de0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415c63f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueri   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415c6400 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// A body's index in the world's body array.
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 i) : hknpBodyIdBase(i) {}
	__forceinline hknpBodyId(hknpBodyIdBase b) : hknpBodyIdBase(b.value()) {}
};

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// An index into the world's material library.
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline explicit hknpMaterialId(hkUint16 i) : hknpMaterialIdBase(i) {}
	__forceinline hknpMaterialId(hknpMaterialIdBase b) : hknpMaterialIdBase(b.value()) {}
};
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 targetShapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(targetShapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 targetShapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData,
		const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(targetShapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData,
		const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
		collector->addHit(result);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hkcdSimdTree
{
	// Receives the leaves a SIMD tree query batches up.
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
	};
}

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery, public hkcdSimdTree::LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_targetShape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_collector, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_collector, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<RESULT*> m_collector;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c6400
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsCollectorQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsCollectorQuery>& query);
}   // namespace f4m_1415c6400
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415cf830
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueries<h   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415cf840 {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
};
struct Codec3Axis5 : Codec3Axis {
  unsigned char m_hiData, m_loData;
  hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
  int branchOffset() const { return (((m_hiData & 127) << 8) | m_loData) * 2; }
};
struct Codec3Axis4;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  struct Slot {
    friend hkBool::CompileTimeTrueType operator==(const Slot &,
                                                   const hkTrait::TypeIsPod &);
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    const Codec3Axis5 *m_node;
  };
  void fetchChildren(const NodeContext &context,
                     NodeContext (&children)[2]) const {
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + context.m_node->branchOffset();
    hkVector4f scale;
    scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());
    children[0].m_node = this->m_nodes.begin() + children[0].m_index;
    children[1].m_node = this->m_nodes.begin() + children[1].m_index;
    const hkAabb &parent = context.m_aabb;
    const hkIntVector &mask = hkcdStaticTree_Codec3Axis_v_mask;
    hkVector4f hi0, lo0, hi1, lo1;
    hkIntVector packed0;
    packed0.loadNotAligned<1>(
        reinterpret_cast<const hkUint32 *>(children[0].m_node->m_xyz));
    packed0.setSplit8To32(packed0);
    hkIntVector packed1;
    packed1.loadNotAligned<1>(
        reinterpret_cast<const hkUint32 *>(children[1].m_node->m_xyz));
    packed1.setSplit8To32(packed1);
    hkIntVector highBits0;
    highBits0.setShiftRight32<4>(packed0);
    hkIntVector lowBits0;
    lowBits0.setAnd(packed0, mask);
    hkIntVector highBits1;
    highBits1.setShiftRight32<4>(packed1);
    hkIntVector lowBits1;
    lowBits1.setAnd(packed1, mask);
    highBits0.convertS32ToF32(hi0);
    lowBits0.convertS32ToF32(lo0);
    highBits1.convertS32ToF32(hi1);
    lowBits1.convertS32ToF32(lo1);
    hi0.mul(hi0);
    lo0.mul(lo0);
    hi1.mul(hi1);
    lo1.mul(lo1);
    children[0].m_aabb.m_min.setAddMul(parent.m_min, hi0, scale);
    children[0].m_aabb.m_max.setSubMul(parent.m_max, lo0, scale);
    children[1].m_aabb.m_min.setAddMul(parent.m_min, hi1, scale);
    children[1].m_aabb.m_max.setSubMul(parent.m_max, lo1, scale);
  }
  template <class OtherSlot>
  void setContextFromSlot(NodeContext &context, const OtherSlot &slot) const {
    context.m_index = slot.m_index;
    context.m_node = this->m_nodes.begin() + slot.m_index;
    context.m_aabb = slot.m_aabb;
  }
  template <class OtherSlot>
  static void setSlotFromContext(OtherSlot &slot, const NodeContext &context) {
    slot.m_aabb = context.m_aabb;
    slot.m_index = context.m_index;
  }
};
} // namespace hkcdStaticTree
struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    unsigned char m_indices[4];
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const unsigned *m_packedVertices;
  const hkUint64 *m_sharedVertices;
  const unsigned short *m_sharedVerticesIndex;
  const unsigned *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  __forceinline void
  setSection(const hkcdStaticMeshTreeBase::Section &section) {
    const hkcdStaticMeshTreeBase::Section *sections =
        m_mesh->m_sections.begin();
    const int index = static_cast<int>(&section - sections);
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = m_mesh->m_sections.begin() + index;
    m_sectionIndex = m_nodeSectionIndex = index;
    m_packedVertices =
        m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
    m_sharedVertices =
        m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() +
                          (hkUlong(m_section->m_dataRuns.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() +
                   (hkUlong(m_section->m_primitives.m_data) >> 8);
    const float *parms = m_section->m_codecParms;
    m_packedParms.load(parms);
    m_sharedVerticesIndex =
        m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
  }
};
} // namespace hknpCompressedMeshShapeInternals
struct hknpCompressedMeshShapeData {
  char referenceHeader[16];
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape {
public:
  char m_compositeShape[96];
  hknpCompressedMeshShapeData *m_data;
};
namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
  const void *m_vtable;
  const hknpCompressedMeshShape *m_shape;
  hkArray<unsigned> m_filter;
  bool enabled(int node) const {
    int base = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
    return ((m_filter.begin()[hkLong(base) + node / 32] >> (node % 32)) & 1) !=
           0;
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const KeyMask *m_mask;
};
} // namespace hknpCompressedMeshShapeInternals
struct hknpCollisionQueryCollector : hkBaseObject {
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
namespace hknpCompressedMeshShapeInternals {
struct ShapeCastQueryBase : BaseUnaryQuery {
  hkTransformf m_queryToMesh;
  void *m_queryContext;
  const void *m_query, *m_queryShapeInfo, *m_targetShapeFilterData,
      *m_targetShapeTagCodec, *m_targetShapeInfo, *m_targetShape;
  bool m_queryAndTargetSwapped;
  hknpCollisionQueryCollector *m_collector;
};
struct ShapeCastQueryUnscaled : ShapeCastQueryBase {};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;
};
namespace hkcdTreeQueriesStacks {
template <int C, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct BaseWrapper {
    Q *m_query;
  };
  template <class Q> struct AabbCastWrapperExternal : BaseWrapper<Q> {
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
    static __forceinline void getInterval(const hkAabb &interval,
                                          hkSimdFloat32Parameter limit,
                                          hkSimdFloat32 &nearTime,
                                          hkSimdFloat32 &farTime) {
      hkVector4f lo, hi;
      lo.setMin(interval.m_min, interval.m_max);
      hi.setMax(interval.m_min, interval.m_max);
      nearTime.setMax(lo.horizontalMax<3>(),
                      hkSimdFloat32::getConstant<HK_QUADREAL_0>());
      farTime.setMin(hi.horizontalMin<3>(), limit);
    }
    template <typename NODE_CONTEXT>
    __forceinline int processChildren(const NODE_CONTEXT *children) {
      hkSimdFloat32 d0, d1, end0, end1;
      hkAabb left, right;
      left.m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
      left.m_max.setAdd(m_halfExtent, children[0].m_aabb.m_max);
      right.m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
      right.m_max.setAdd(m_halfExtent, children[1].m_aabb.m_max);
      left.m_min.sub(m_ray.m_origin);
      left.m_max.sub(m_ray.m_origin);
      left.m_min.mul(m_ray.m_invDirection);
      left.m_max.mul(m_ray.m_invDirection);
      const hkSimdFloat32 threshold0 =
          this->m_query->m_collector->m_earlyOutThreshold;
      getInterval(left, threshold0, d0, end0);
      int bit0;
      if (d0.isLessEqual(end0))
        bit0 = 1;
      else
        bit0 = 0;
      right.m_min.sub(m_ray.m_origin);
      right.m_max.sub(m_ray.m_origin);
      right.m_min.mul(m_ray.m_invDirection);
      right.m_max.mul(m_ray.m_invDirection);
      const hkSimdFloat32 threshold1 =
          this->m_query->m_collector->m_earlyOutThreshold;
      getInterval(right, threshold1, d1, end1);
      int bit1;
      if (d1.isLessEqual(end1))
        bit1 = 2;
      else
        bit1 = 0;
      const int mask = bit0 | bit1;
      if (mask == 3)
        m_selectResult = d1.isLess(d0) != 0;
      return mask;
    }
  };
  template <class Tree, class Stack, class Query>
  static void unary(const Tree &, Stack &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;
typedef hkcdTreeQueriesStacks::Dynamic<64, StackSlot> MeshStack;
typedef Queries::AabbCastWrapperExternal<
    hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
    Cast;
typedef hkcdStaticMeshTreeBase::Section Section;
typedef hknpCompressedMeshShapeTree Mesh;
// src: PC_PDB_2019 0x1415cf840
template <>
template <>
void Queries::unary<Mesh, MeshStack, Cast>(const Mesh &tree,
                                           MeshStack &stackInstance,
                                           Cast &query) {
  if (!tree.m_nodes.getSize())
    return;
  // Q14: references to invDirection and halfExtent before context setup keep context.m_node in r8 and halfExtent loaded once.
  const hkVector4f &invDir = query.m_ray.m_invDirection;
  const hkVector4f &halfExtent = query.m_halfExtent;
  const int stackBase = stackInstance.m_stack.getSize();
  Mesh::NodeContext context;
  context.m_index = 0;
  context.m_node = tree.m_nodes.begin();
  context.m_aabb = tree.m_domain;

  {
    hkSimdFloat32 nearTime, farTime;
    // Q14: local pointer to query.m_query before box setup and by-value limit before getInterval match the 0x141539b90 load-fold order so both loads reuse rcx.
    const hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled *q =
        query.m_query;
    hkAabb box;
    box.m_min.setSub(context.m_aabb.m_min, halfExtent);
    box.m_max.setAdd(halfExtent, context.m_aabb.m_max);
    box.m_min.sub(query.m_ray.m_origin);
    box.m_max.sub(query.m_ray.m_origin);
    // Q14: copy invDir and multiply box.m_min before interval.m_max so lowerTimes loads via rdi into xmm4 and upper stays a memory operand.
    hkVector4f lowerTimes = invDir;
    lowerTimes.mul(box.m_min);
    hkAabb interval;
    interval.m_min = lowerTimes;
    interval.m_max.setMul(box.m_max, invDir);
    const hkSimdFloat32 limit = q->m_collector->m_earlyOutThreshold;
    Cast::getInterval(interval, limit, nearTime, farTime);
    if (!nearTime.isLessEqual(farTime))
      return;
  }
  for (;;) {
    const hkcdStaticTree::Codec3Axis5 &node = *context.m_node;
    if (node.m_hiData & 128) {
      Mesh::NodeContext children[2];
      tree.fetchChildren(context, children);
      int mask = query.processChildren(children);
      switch (mask) {
      case 0:
        // A miss resumes with the next pending slot.
        goto nextSlot;
      case 1:
        context = children[0];
        continue;
      case 2:
        context = children[1];
        continue;
      case 3: {
        int first = query.m_selectResult;
        StackSlot &slot = stackInstance.m_stack.expandOne();
        tree.setSlotFromContext(slot, children[1 - first]);
        context = children[first];
        continue;
      }
      }
    } else {
      const Section &section = tree.m_sections.begin()[node.getData()];
      if (!query.m_query->m_mask ||
          query.m_query->m_mask->enabled(context.m_index)) {
        query.m_query->m_decoder.setSection(section);
        Queries::unary(section, stackInstance, query);
      }
    }
  nextSlot:
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    const StackSlot &slot = stackInstance.m_stack.back();
    stackInstance.m_stack.popBack();
    tree.setContextFromSlot(context, slot);
  }
}
}   // namespace f4m_1415cf840
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d0810
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueries<h   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d0820 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		// The child's box inside its parent's.
		__forceinline void unpackScaled(const hkAabb& parent, hkVector4Parameter scale, hkAabb& aabbOut) const
		{
			hkIntVector data; loadBytes(data);
			hkVector4 minOffset, maxOffset; decompressOffsets(data, scale, minOffset, maxOffset);
			aabbOut.m_min.setAdd(parent.m_min, minOffset);
			aabbOut.m_max.setSub(parent.m_max, maxOffset);
		}

		__forceinline void unpack(const hkAabb& parent, hkAabb& aabbOut) const
		{
			hkVector4 scale; scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			unpackScaled(parent, scale, aabbOut);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};


		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			NodeContext& left = children[0];
			NodeContext& right = children[1];
			left.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			left.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			right.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
			right.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryCollector;

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Collects the keys of the primitives that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		void* m_collector;
		BaseUnaryQuery m_base;
		RESULT* m_result;
	};
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				const int first = 0;
				return (query.processNode(children[first]) ? 1 : 0) | (query.processNode(children[1 - first]) ? 2 : 0);
			}
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		hkAabb m_aabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	{
		const hkVector4 queryMin = query.m_aabb.m_min;
		const hkVector4 queryMax = query.m_aabb.m_max;
		hkVector4Comparison maxcomp = context.m_aabb.m_min.lessEqual(queryMax);
		hkVector4Comparison mincomp = queryMin.lessEqual(context.m_aabb.m_max);
		hkVector4Comparison both;
		both.setAnd(mincomp, maxcomp);
		if (!both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
		{
			return;
		}
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
				{
					const int first = 0;
					context = children[first];
				}
				continue;
				case PROCESS_SECOND:
				{
					const int second = 1;
					context = children[second];
				}
				continue;
				case PROCESS_BOTH:
				{
					const int first = 0;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> hkNoEarlyExitArrayWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);

// src: PC_PDB_2019 0x1415d0820
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);
}   // namespace f4m_1415d0820
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d0c20
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueries<h   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d0c30 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		// The child's box inside its parent's.
		__forceinline void unpackScaled(const hkAabb& parent, hkVector4Parameter scale, hkAabb& aabbOut) const
		{
			hkIntVector data; loadBytes(data);
			hkVector4 minOffset, maxOffset; decompressOffsets(data, scale, minOffset, maxOffset);
			aabbOut.m_min.setAdd(parent.m_min, minOffset);
			aabbOut.m_max.setSub(parent.m_max, maxOffset);
		}

		__forceinline void unpack(const hkAabb& parent, hkAabb& aabbOut) const
		{
			hkVector4 scale; scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			unpackScaled(parent, scale, aabbOut);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};


		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			NodeContext& left = children[0];
			NodeContext& right = children[1];
			left.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			left.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			right.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
			right.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryCollector;

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Collects the keys of the primitives that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		void* m_collector;
		BaseUnaryQuery m_base;
		RESULT* m_result;
	};
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				const int first = 0;
				return (query.processNode(children[first]) ? 1 : 0) | (query.processNode(children[1 - first]) ? 2 : 0);
			}
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		hkAabb m_aabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	{
		const hkVector4 queryMin = query.m_aabb.m_min;
		const hkVector4 queryMax = query.m_aabb.m_max;
		hkVector4Comparison maxcomp = context.m_aabb.m_min.lessEqual(queryMax);
		hkVector4Comparison mincomp = queryMin.lessEqual(context.m_aabb.m_max);
		hkVector4Comparison both;
		both.setAnd(mincomp, maxcomp);
		if (!both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
		{
			return;
		}
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
				{
					const int first = 0;
					context = children[first];
				}
				continue;
				case PROCESS_SECOND:
				{
					const int second = 1;
					context = children[second];
				}
				continue;
				case PROCESS_BOTH:
				{
					const int first = 0;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsArrayQuery;
typedef hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> hkNoEarlyExitArrayWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);

// src: PC_PDB_2019 0x1415d0c30
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);
}   // namespace f4m_1415d0c30
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d1030
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueries<h   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d1040 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline hkAabb getDomain() const { return this->m_domain; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = getDomain();
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

// Key and vertex-packing parameters of a static mesh tree.
template <typename KEY, typename SECTION_KEY, int BITS_PER_PRIMITIVE_KEY, int BITS_PER_SECTION_KEY>
struct hkcdStaticMeshTreeCommonConfig
{
};

// The mesh tree with its vertex and per-primitive data storage.
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DATARUN> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryCollector;

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Closest points of the mesh to a convex shape, in the mesh's space.
	struct GetClosestPointsToConvexQueryUnscaled
	{
		// Per-child node filter the AABB-distance wrappers call after their distance test; nodes are filtered per section here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}

		BaseUnaryQuery m_base;
	};

	// Collects the keys of the primitives that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		void* m_collector;
		BaseUnaryQuery m_base;
		RESULT* m_result;
	};
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		QUERY* m_query;
	};

	// Visits the leaves within m_distanceSquared of the AABB (m_center, m_extents), the closer child first.
	template <typename QUERY>
	struct ClosestFromAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 emin; emin.setSub(context.m_aabb.m_min, m_extents);
			hkVector4 emax; emax.setAdd(context.m_aabb.m_max, m_extents);
			hkVector4 cp; cp.setMax(emin, m_center);
			cp.setMin(emax, cp);
			return m_center.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return distanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = distanceSquared(children[0]);
			const hkSimdReal d1 = distanceSquared(children[1]);
			const int mask = ((d0.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((d1.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		hkAabb m_aabb;
		hkVector4 m_center;
		hkVector4 m_extents;
		hkSimdReal m_distanceSquared;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hkcdTreeQueriesDynamic::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> hkClosestFromAabbConvexWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkClosestFromAabbConvexWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkClosestFromAabbConvexWrapper& query);

// src: PC_PDB_2019 0x1415d1040
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkClosestFromAabbConvexWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkClosestFromAabbConvexWrapper& query);
}   // namespace f4m_1415d1040
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d1510
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueries<h   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d1520 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline hkAabb getDomain() const { return this->m_domain; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = getDomain();
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

// Key and vertex-packing parameters of a static mesh tree.
template <typename KEY, typename SECTION_KEY, int BITS_PER_PRIMITIVE_KEY, int BITS_PER_SECTION_KEY>
struct hkcdStaticMeshTreeCommonConfig
{
};

// The mesh tree with its vertex and per-primitive data storage.
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DATARUN> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
struct hknpCollisionResult;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShapeTagCodec;

// Receives the hits of a query; m_earlyOutHitFraction bounds the hits still wanted.
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector() {}
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const = 0;

		hkPadSpu<hkUint32> m_hints;
		hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Ray cast against the primitives of the mesh, one section at a time.
	struct RayCastQueryBase
	{
		// Per-node filter of the tree walks; nodes are filtered per section here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}

		BaseUnaryQuery m_base;
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkUint32 m_flags;
	};

	// TYPE 1 also tests the shape key mask of each primitive.
	template <int TYPE>
	struct RayCastQuery : public RayCastQueryBase
	{
		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
	};
}

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		typedef typename TREE::NodeContext NodeContext;

		// Children test for queries without a processChildren member: each child through processNode.
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
			}
		};

		// Children test through the query's own processChildren.
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return query.template processChildren<TREE>(children);
			}
		};

		template <typename Q, int (Q::*)(const NodeContext*) const> struct ConstMemberCheck {};
		template <typename Q> static hkTrait::Yes hasProcessChildren(ConstMemberCheck<Q, &Q::template processChildren<TREE, NodeContext> >*);
		template <typename Q> static hkTrait::No hasProcessChildren(...);

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
		{
			typedef typename hkTrait::If<sizeof(hasProcessChildren<QUERY>(0)) == sizeof(hkTrait::Yes), Member, Default>::Type Test;
			return (IfProcessChildrenResult)Test::call(query, children);
		}
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		hkPadSpu<QUERY*> m_query;
	};

	// Ray cast whose early-out fraction lives in the query's collector.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			if (!this->m_query->isNodeEnabled(context))
			{
				return 0;
			}
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			if (!this->m_query->isNodeEnabled(children[0]) && !this->m_query->isNodeEnabled(children[1]))
			{
				return 0;
			}
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hkcdTreeQueriesDynamic::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > hkRayCastWrapper0;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkRayCastWrapper0>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkRayCastWrapper0& query);

// src: PC_PDB_2019 0x1415d1520
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkRayCastWrapper0>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkRayCastWrapper0& query);
}   // namespace f4m_1415d1520
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d1ab0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueries<h   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d1ac0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline hkAabb getDomain() const { return this->m_domain; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = getDomain();
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

// Key and vertex-packing parameters of a static mesh tree.
template <typename KEY, typename SECTION_KEY, int BITS_PER_PRIMITIVE_KEY, int BITS_PER_SECTION_KEY>
struct hkcdStaticMeshTreeCommonConfig
{
};

// The mesh tree with its vertex and per-primitive data storage.
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DATARUN> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
struct hknpCollisionResult;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShapeTagCodec;

// Receives the hits of a query; m_earlyOutHitFraction bounds the hits still wanted.
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector() {}
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const = 0;

		hkPadSpu<hkUint32> m_hints;
		hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Ray cast against the primitives of the mesh, one section at a time.
	struct RayCastQueryBase
	{
		// Per-node filter of the tree walks; nodes are filtered per section here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}

		BaseUnaryQuery m_base;
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkUint32 m_flags;
	};

	// TYPE 1 also tests the shape key mask of each primitive.
	template <int TYPE>
	struct RayCastQuery : public RayCastQueryBase
	{
		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
	};
}

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	const hkSimdReal fraction = *hitFractionInOut;
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		typedef typename TREE::NodeContext NodeContext;

		// Children test for queries without a processChildren member: each child through processNode.
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
			}
		};

		// Children test through the query's own processChildren.
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return query.template processChildren<TREE>(children);
			}
		};

		template <typename Q, int (Q::*)(const NodeContext*) const> struct ConstMemberCheck {};
		template <typename Q> static hkTrait::Yes hasProcessChildren(ConstMemberCheck<Q, &Q::template processChildren<TREE, NodeContext> >*);
		template <typename Q> static hkTrait::No hasProcessChildren(...);

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
		{
			typedef typename hkTrait::If<sizeof(hasProcessChildren<QUERY>(0)) == sizeof(hkTrait::Yes), Member, Default>::Type Test;
			return (IfProcessChildrenResult)Test::call(query, children);
		}
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		hkPadSpu<QUERY*> m_query;
	};

	// Ray cast whose early-out fraction lives in the query's collector.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			if (!this->m_query->isNodeEnabled(context))
			{
				return 0;
			}
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			if (!this->m_query->isNodeEnabled(children[0]) && !this->m_query->isNodeEnabled(children[1]))
			{
				return 0;
			}
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};

	// Visibility test: stops visiting the tree as soon as the query reports a hit.
	template <typename QUERY>
	struct VisibilityWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			if (m_isVisible)
			{
				if (!this->m_query->isNodeEnabled(context))
				{
					return 0;
				}
				hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
				return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
			}
			return 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			if (m_isVisible)
			{
				m_isVisible = this->m_query->processLeaf(leaf, m_ray) ? true : false;
			}
		}

		hkcdRay m_ray;
		hkBool m_isVisible;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
					tree.setSlotFromContext(children[1], stackInstance.push());
					context = children[0];
					continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hkcdTreeQueriesDynamic::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > hkVisibilityWrapper1;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkVisibilityWrapper1>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkVisibilityWrapper1& query);

// src: PC_PDB_2019 0x1415d1ac0
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkVisibilityWrapper1>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkVisibilityWrapper1& query);
}   // namespace f4m_1415d1ac0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d3cb0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hknpCompressedMes   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d3cc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

			__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb.m_min = this->m_domain.m_min;
			context.m_aabb.m_max = this->m_domain.m_max;
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			children[0].m_index = index0;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb.m_min = context.m_aabb.m_min;
			slot.m_aabb.m_max = context.m_aabb.m_max;
			slot.m_index = context.m_index;
		}

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb.m_min = slot.m_aabb.m_min;
			context.m_aabb.m_max = slot.m_aabb.m_max;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

// Key and vertex-packing parameters of a static mesh tree.
template <typename KEY, typename SECTION_KEY, int BITS_PER_PRIMITIVE_KEY, int BITS_PER_SECTION_KEY>
struct hkcdStaticMeshTreeCommonConfig
{
};

// The mesh tree with its vertex and per-primitive data storage.
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DATARUN> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShapeTagCodec;
class hknpShape;

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset() = 0;

		unsigned int m_hints;
		hkSimdFloat32 m_earlyOutHitFraction;
};

namespace hkAabbUtil
{
	void calcAabb(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

// Slab test of a ray against a box: the entry fraction is written back, a hit enters before *hitFractionInOut.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), *hitFractionInOut);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();
			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Casts a shape through the mesh: the decoding state, then the cast's own data.
	struct ShapeCastQueryBase : public BaseUnaryQuery
	{
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			return BaseUnaryQuery::enterSubTree(tree, subTree, leaf);
		}

		hkTransformf m_queryToTarget;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_queryShapeFilterData;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		bool m_queryAndTargetSwapped;
		const hknpShape* m_queryShape;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};

	// Casts a shape through a scaled mesh: the tree's boxes are moved into the cast's space before the slab test.
	struct ShapeCastQueryScaled : public ShapeCastQueryBase
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkUint32 processNode(const NODE_CONTEXT& node) const
		{
			hkSimdReal fraction = m_collector->m_earlyOutHitFraction;
			hkAabb aabb; hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, aabb);
			hkAabb expanded; expanded.m_min.setSub(aabb.m_min, m_halfExtent); expanded.m_max.setAdd(aabb.m_max, m_halfExtent);
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			hkAabb aabb0; hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabb aabb1; hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkAabb expanded0; expanded0.m_min.setSub(aabb0.m_min, m_halfExtent); expanded0.m_max.setAdd(aabb0.m_max, m_halfExtent);
			hkAabb expanded1; expanded1.m_min.setSub(aabb1.m_min, m_halfExtent); expanded1.m_max.setAdd(aabb1.m_max, m_halfExtent);
			hkSimdReal t0 = m_collector->m_earlyOutHitFraction;
			hkSimdReal t1 = t0;
			const int mask = (hkcdIntersectRayAabb(m_ray, expanded0, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, expanded1, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};

}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hknpCompressedMeshShapeInternals::ShapeCastQueryScaled hkShapeCastScaledQuery;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkShapeCastScaledQuery>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkShapeCastScaledQuery& query);

// src: PC_PDB_2019 0x1415d3cc0
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkShapeCastScaledQuery>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkShapeCastScaledQuery& query);
}   // namespace f4m_1415d3cc0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dbfc0
// hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::addLeaves   hknpcompressedmeshshapeinternals.h:278
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415dbfd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() { clear(); }

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline hknpBodyId getBodyId(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		// Selects the section a leaf belongs to and the decoding data of that section.
		__forceinline void setSection(int sectionIndex)
		{
			m_section = &m_mesh->m_sections[sectionIndex];
			m_nodeSectionIndex = sectionIndex;
			m_sectionIndex = sectionIndex;
			const hkcdStaticMeshTreeBase::Section& section = *m_section;
			m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
			m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
			m_firstSharedIndex = section.m_sharedVertices.getCount();
			m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
			m_decoder.m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
			m_decoder.m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
			m_decoder.m_scale.zeroComponent<3>();
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};

	template <typename RESULT>
	void AabbOverlaps<RESULT>::addLeaves(const hkUint32* leaves, int numLeaves)
	{
		for (int i = 0; i < numLeaves; ++i)
		{
			const hkUint32 leaf = leaves[i];
			const int sectionIndex = leaf >> 8;
			const int primitiveIndex = (leaf >> 1) & 0x7f;
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				setSection(sectionIndex);
			}
			processLeaf(primitiveIndex);
		}
	}
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

// src: PC_PDB_2019 0x1415dbfd0
template void hkAabbOverlapsCollectorQuery::addLeaves(const hkUint32* leaves, int numLeaves);
}   // namespace f4m_1415dbfd0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
