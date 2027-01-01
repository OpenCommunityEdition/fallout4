#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <nmmintrin.h>
#include <tmmintrin.h>
#include <cstdint>

// @f4 0x14184be30
// hkcdSimdTree::aabbOverlaps_OutOfLine   hkcdsimdtreeoutofline.cpp:421
namespace f4m_14184be40 {
struct CallbackTarget_14184be40
{
    virtual void unk00() = 0;
    virtual void unk08(void* buffer, int32_t count) = 0;
};

struct WorkBuffer_14184be40
{
    uint8_t data[0x100];                  
    int32_t count;                        
    CallbackTarget_14184be40* target;     
};

void hkcdSimdTree_aabbOverlaps(void* arg0, void* arg1, WorkBuffer_14184be40* buffer);

void hkcdSimdTree_aabbOverlaps_OutOfLine(void* arg0, void* arg1, CallbackTarget_14184be40* target)
{
    WorkBuffer_14184be40 buffer;
    buffer.target = target;
    buffer.count = 0;
    hkcdSimdTree_aabbOverlaps(arg0, arg1, &buffer);
    int32_t count = buffer.count;
    if (count > 0)
        buffer.target->unk08(&buffer, count);
}
}   // namespace f4m_14184be40

// @f4 0x14184be80
// hkcdSimdTree::aabbOverlapsNearMiss_OutOfLine   hkcdsimdtreeoutofline.cpp:429
namespace f4m_14184be90 {
struct Handler_14184be90 {
    virtual void unk00() = 0;
    virtual void unk08(void* data, int32_t count) = 0;
};

struct Context_14184be90 {
    uint8_t buffer[0x100];         
    int32_t count;                 
    Handler_14184be90* handler;    
};

extern "C" void hkcdSimdTree_aabbOverlapsNearMiss(void* first, void* second, void* buffer, void* fourth, uint32_t value);

void hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(void* first, void* second, Handler_14184be90* handler, void* fourth, uint32_t value)
{
    Context_14184be90 context;
    context.handler = handler;
    context.count = 0;
    hkcdSimdTree_aabbOverlapsNearMiss(first, second, context.buffer, fourth, value);
    int32_t count = context.count;
    if (count > 0)
        context.handler->unk08(context.buffer, count);
}
}   // namespace f4m_14184be90

// @f4 0x14184bee0
// hkcdSimdTree::treeOverlaps   hkcdsimdtreeoutofline.cpp:413
namespace f4m_14184bef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern Object* hkSingleton_s_instance;
void hkcdSimdTreeUtils_treeOverlaps(void*, void*, void*, void*, int);
void hkcdSimdTreeUtils_treeOverlaps_2(void*, void*, void*, void*, int);

void hkcdSimdTree_treeOverlaps(void* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5)
{
    if ((hkSingleton_s_instance->m14 & 0x820040) == 0x820040)
    {
        hkcdSimdTreeUtils_treeOverlaps_2(apArg1, apArg2, apArg3, apArg4, apArg5);
        return;
    }
    hkcdSimdTreeUtils_treeOverlaps(apArg1, apArg2, apArg3, apArg4, apArg5);
}
}   // namespace f4m_14184bef0

// @f4 0x14184bf20
// hkcdSimdTree::aabbOverlaps<hkcdSimdTreeUtils::LeafCollectorQuery>   hkcdsimdtree.inl:1185
namespace f4m_14184bf30 {
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline();

void hkcdSimdTree_aabbOverlaps_2(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline();
    return;
}
}   // namespace f4m_14184bf30

// @f4 0x14184bf30
// hkcdSimdTree::aabbOverlaps<hkcdSimdTreeUtils::LeafCollectorQuery>   hkcdsimdtree.inl:1177
namespace f4m_14184bf40 {
struct hkVector4f
{
    __m128 v;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdSimdTreeUtils
{
struct LeafCollectorQuery
{
    unsigned int m_leaves[256];
    int m_numLeaves;
    unsigned int pad108;
    void* m_collector;
};
}

struct hkcdSimdTree
{
    unsigned char pad00[8];
    unsigned char m_nodes[16];

    struct TransposedAabb
    {
        __m128 m_x0;
        __m128 m_x1;
        __m128 m_y0;
        __m128 m_y1;
        __m128 m_z0;
        __m128 m_z1;
    };

    void aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const;
};

void hkcdSimdTree_aabbOverlaps_2(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root);

// src: PC_PDB_2019 0x14184bf40
void hkcdSimdTree::aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const
{
    TransposedAabb aabbT;
    __m128 min = aabb.m_min.v;
    __m128 max = aabb.m_max.v;

    aabbT.m_x0 = _mm_shuffle_ps(min, min, 0x00);
    aabbT.m_y0 = _mm_shuffle_ps(min, min, 0x55);
    aabbT.m_z0 = _mm_shuffle_ps(min, min, 0xaa);

    aabbT.m_x1 = _mm_shuffle_ps(max, max, 0x00);
    aabbT.m_y1 = _mm_shuffle_ps(max, max, 0x55);
    aabbT.m_z1 = _mm_shuffle_ps(max, max, 0xaa);

    hkcdSimdTree_aabbOverlaps_2(this, aabbT, query, root);
}
}   // namespace f4m_14184bf40

// @f4 0x14184f230
// hkcdSimdTreeUtils::aabbOverlaps_Internal<hkcdSimdTreeUtils::CompactAndCount_SSE42,0,0,1,hkcdSimdTreeUtils::PairwiseQueryWrapper<1,hkcdSimdTreeUtils::BufferedQuery> >   hkcdsimdtree.inl:718
namespace f4m_14184f240 {
struct hkcdFourAabb

{

	hkVector4 m_lx;

	hkVector4 m_hx;

	hkVector4 m_ly;

	hkVector4 m_hy;

	hkVector4 m_lz;

	hkVector4 m_hz;

};

namespace hkcdSimdTree

{

	struct TransposedAabb : public hkcdFourAabb

	{

	};

	struct Node : public hkcdFourAabb

	{

		unsigned int m_data[4];

	};

}

extern "C" const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];

namespace hkcdSimdTreeUtils

{

	struct CompactAndCount_SSE42

	{

		static __forceinline int compact(hkVector4ComparisonParameter mask, hkIntVector& v)

		{

			const int m = mask.getMask();

			v.m_quad = _mm_shuffle_epi8(v.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);

			return _mm_popcnt_u32(m);

		}

	};

	struct BufferedQueryCallback

	{

		virtual ~BufferedQueryCallback();

		virtual void processPairs(const unsigned int* a, const unsigned int* b, int count) = 0;

	};

	struct BufferedQuery

	{

		unsigned int m_bufferA[256];

		unsigned int m_bufferB[256];

		BufferedQueryCallback* m_callback;

		int m_count;

		__forceinline void process(const hkIntVector& a, const hkIntVector& b, int n)

		{

			a.storeNotAligned<4>(m_bufferA + m_count);

			b.storeNotAligned<4>(m_bufferB + m_count);

			m_count += n;

		}

		__forceinline void flushIfNeeded()

		{

			if (m_count >= 192)

			{

				m_callback->processPairs(m_bufferA, m_bufferB, m_count);

				m_count = 0;

			}

		}

	};

	template <int N, typename QUERY>

	struct PairwiseQueryWrapper

	{

		hkIntVector m_operand;

		QUERY& m_query;

		__forceinline void process(const hkIntVector& leaves, int n)

		{

			m_query.process(m_operand, leaves, n);

		}

		__forceinline void flushIfNeeded()

		{

			m_query.flushIfNeeded();

		}

	};

	template <typename COMPACT, int A, int B, int C, typename QUERY>

	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QUERY& query, const unsigned int* stackBase, unsigned int* __restrict stack)

	{

		hk_size_t stackSize = stack - stackBase;

		while (stackSize)

		{

			const hkcdSimdTree::Node& node = nodes[*--stack];

			hkIntVector data; data.load<4>(node.m_data);
			hkIntVector children; children.setShiftRight32<1>(data);

			hkVector4Comparison y; y.setAnd(aabbT.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabbT.m_hy));

			hkVector4Comparison x; x.setAnd(aabbT.m_lx.lessEqual(node.m_hx), node.m_lx.lessEqual(aabbT.m_hx));

			hkVector4Comparison z; z.setAnd(aabbT.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabbT.m_hz));

			hkVector4Comparison mask; mask.setAnd(y, x); mask.setAnd(mask, z);

			hkIntVector lowBit; lowBit.setShiftLeft32<31>(data);

			const hkVector4Comparison isInternal = lowBit.equalZeroS32();

			hkVector4Comparison leafMask; leafMask.setAndNot(mask, isInternal);

			mask.m_mask = _mm_and_ps(mask.m_mask, isInternal.m_mask);

			hkIntVector internals = children;

			const int numInternals = COMPACT::compact(mask, internals);

			internals.storeNotAligned<4>(stack);

			stack += numInternals;

			hkIntVector leaves = children;

			const int numLeaves = COMPACT::compact(leafMask, leaves);

			stackSize = stack - stackBase;

			query.process(leaves, numLeaves);

			query.flushIfNeeded();

		}

	}

	// src: PC_PDB_2019 0x14184f240

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, 0, 0, 1, PairwiseQueryWrapper<1, BufferedQuery> >(const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, PairwiseQueryWrapper<1, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);

}
}   // namespace f4m_14184f240

// @f4 0x14184f3e0
// hkcdSimdTreeUtils::aabbOverlaps_Internal<hkcdSimdTreeUtils::CompactAndCount_SSE42,0,0,1,hkcdSimdTreeUtils::PairwiseQueryWrapper<0,hkcdSimdTreeUtils::BufferedQuery> >   hkcdsimdtree.inl:718
namespace f4m_14184f3f0 {
struct hkcdFourAabb

{

	hkVector4 m_lx;

	hkVector4 m_hx;

	hkVector4 m_ly;

	hkVector4 m_hy;

	hkVector4 m_lz;

	hkVector4 m_hz;

};

namespace hkcdSimdTree

{

	struct TransposedAabb : public hkcdFourAabb

	{

	};

	struct Node : public hkcdFourAabb

	{

		unsigned int m_data[4];

	};

}

extern "C" const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];

namespace hkcdSimdTreeUtils

{

	struct CompactAndCount_SSE42

	{

		static __forceinline int compact(hkVector4ComparisonParameter mask, hkIntVector& v)

		{

			const int m = mask.getMask();

			v.m_quad = _mm_shuffle_epi8(v.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);

			return _mm_popcnt_u32(m);

		}

	};

	struct BufferedQueryCallback

	{

		virtual ~BufferedQueryCallback();

		virtual void processPairs(const unsigned int* a, const unsigned int* b, int count) = 0;

	};

	struct BufferedQuery

	{

		unsigned int m_bufferA[256];

		unsigned int m_bufferB[256];

		BufferedQueryCallback* m_callback;

		int m_count;

		__forceinline void process(const hkIntVector& a, const hkIntVector& b, int n)

		{

			a.storeNotAligned<4>(m_bufferA + m_count);

			b.storeNotAligned<4>(m_bufferB + m_count);

			m_count += n;

		}

		__forceinline void flushIfNeeded()

		{

			if (m_count >= 192)

			{

				m_callback->processPairs(m_bufferA, m_bufferB, m_count);

				m_count = 0;

			}

		}

	};

	template <int N, typename QUERY>

	struct PairwiseQueryWrapper

	{

		hkIntVector m_operand;

		QUERY& m_query;

		__forceinline void process(const hkIntVector& leaves, int n)

		{

			m_query.process(leaves, m_operand, n);

		}

		__forceinline void flushIfNeeded()

		{

			m_query.flushIfNeeded();

		}

	};

	template <typename COMPACT, int A, int B, int C, typename QUERY>

	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QUERY& query, const unsigned int* stackBase, unsigned int* __restrict stack)

	{

		hk_size_t stackSize = stack - stackBase;

		while (stackSize)

		{

			const hkcdSimdTree::Node& node = nodes[*--stack];

			hkIntVector data; data.load<4>(node.m_data);
			hkIntVector children; children.setShiftRight32<1>(data);

			hkVector4Comparison y; y.setAnd(aabbT.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabbT.m_hy));

			hkVector4Comparison x; x.setAnd(aabbT.m_lx.lessEqual(node.m_hx), node.m_lx.lessEqual(aabbT.m_hx));

			hkVector4Comparison z; z.setAnd(aabbT.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabbT.m_hz));

			hkVector4Comparison mask; mask.setAnd(y, x); mask.setAnd(mask, z);

			hkIntVector lowBit; lowBit.setShiftLeft32<31>(data);

			const hkVector4Comparison isInternal = lowBit.equalZeroS32();

			hkVector4Comparison leafMask; leafMask.setAndNot(mask, isInternal);

			mask.m_mask = _mm_and_ps(mask.m_mask, isInternal.m_mask);

			hkIntVector internals = children;

			const int numInternals = COMPACT::compact(mask, internals);

			internals.storeNotAligned<4>(stack);

			stack += numInternals;

			hkIntVector leaves = children;

			const int numLeaves = COMPACT::compact(leafMask, leaves);

			stackSize = stack - stackBase;

			query.process(leaves, numLeaves);

			query.flushIfNeeded();

		}

	}

	// src: PC_PDB_2019 0x14184f3f0

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, 0, 0, 1, PairwiseQueryWrapper<0, BufferedQuery> >(const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, PairwiseQueryWrapper<0, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);

}
}   // namespace f4m_14184f3f0

// @f4 0x14184fee0
// hkcdSimdTreeUtils::queryHasFlush::flushIfNeeded<hkcdSimdTreeUtils::PairwiseQueryWrapper<1,hkcdSimdTreeUtils::BufferedQuery> >   hkcdsimdtree.inl:705
namespace f4m_14184fef0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14184fef0

// @f4 0x14184ff30
// hkcdSimdTreeUtils::queryHasFlush::flushIfNeeded<hkcdSimdTreeUtils::PairwiseQueryWrapper<0,hkcdSimdTreeUtils::BufferedQuery> >   hkcdsimdtree.inl:705
namespace f4m_14184ff40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_2(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14184ff40

// @f4 0x141850920
// hkcdSimdTreeUtils::processAA<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:215
namespace f4m_141850930 {
// src: PC_PDB_2019 0x141850930
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16]; }

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);

		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);

		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);

		*keysOut = k3;
		*valuesOut = v3;
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
	static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
	{
		VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
		VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
		VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

		VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
		VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
		VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

		VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
		VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
		VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

		*keysOut = k3;
		*values0Out = v30;
		*values1Out = v31;
	}
};

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
		template <int I>
		__forceinline void splat(const hkcdFourAabb& aabb)
		{
			m_lx.setBroadcast<I>(aabb.m_lx);
			m_hx.setBroadcast<I>(aabb.m_hx);
			m_ly.setBroadcast<I>(aabb.m_ly);
			m_hy.setBroadcast<I>(aabb.m_hy);
			m_lz.setBroadcast<I>(aabb.m_lz);
			m_hz.setBroadcast<I>(aabb.m_hz);
		}
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
	template <int OV>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b);

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<0>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<4>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(b.m_hy.greaterEqual(a.m_ly), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<8>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), b.m_ly.lessEqual(a.m_hy));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<16>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(b.m_hz.greaterEqual(a.m_lz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<32>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), b.m_lz.lessEqual(a.m_hz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, idx, &sortedKeys, valsOut, idxOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421)); // Q14:
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT, int OV = 0>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4_M<OV>(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(internals, overlaps);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, int OV, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		ptrdiff_t count = top - stack;
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = top - stack;
				if (HAS_FLUSH) { query.flushIfNeeded(); }
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, int OV3, int OV2, int OV1, int OVE, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4_M<0>(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, OV3>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, OV2>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, OV1>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true, OVE>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template <typename COMPACT, typename QUERY>
	__forceinline void processAA(
		const hkcdSimdTree::Node* nodes,
		const hkcdSimdTree::Node& node,
		unsigned int* __restrict& sameTop,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		QUERY& query)
	{
		hkIntVector data; data.load<4>(node.m_data);
		hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
		hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
		hkcdSimdTree::TransposedAabb b[4];
		b[0].splat<0>(node);
		b[1].splat<1>(node);
		b[2].splat<2>(node);
		b[3].splat<3>(node);
		hkVector4fComparison validInternals; validInternals.setAndNot(dataMasked.equalZeroS32(), dataValues.equalZeroS32());
		hkVector4ComparisonMask::Mask maskInt = validInternals.getMask();
		hkIntVector sameIds;
		int nSame = COMPACT::compactAndCount(validInternals, dataValues, &sameIds);
		sameIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
		sameTop += nSame;
		processAxAs<COMPACT, 0, 0, 0, 0, 0>(nodes, query, topA, topB, sameTop, b, node, dataValues, validInternals, maskInt);
		processAxAs<COMPACT, 1, 8, 16, 8, 0>(nodes, query, topA, topB, sameTop, b, node, dataValues, validInternals, maskInt);
		processAxAs<COMPACT, 2, 8, 4, 32, 0>(nodes, query, topA, topB, sameTop, b, node, dataValues, validInternals, maskInt);
	}

	template void processAA<CompactAndCount_GenericSimd, BufferedQuery>(
			const hkcdSimdTree::Node*, const hkcdSimdTree::Node&,
			unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&, BufferedQuery&);
}
}   // namespace f4m_141850930

// @f4 0x1418537e0
// hkcdSimdTreeUtils::processAA<hkcdSimdTreeUtils::CompactAndCount_SSE42,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:215
namespace f4m_1418537f0 {
// src: PC_PDB_2019 0x1418537f0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16]; }

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
		template <int I>
		__forceinline void splat(const hkcdFourAabb& aabb)
		{
			m_lx.setBroadcast<I>(aabb.m_lx);
			m_hx.setBroadcast<I>(aabb.m_hx);
			m_ly.setBroadcast<I>(aabb.m_ly);
			m_hy.setBroadcast<I>(aabb.m_hy);
			m_lz.setBroadcast<I>(aabb.m_lz);
			m_hz.setBroadcast<I>(aabb.m_hz);
		}
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
	template <int OV>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b);

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<0>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<8>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), b.m_ly.lessEqual(a.m_hy));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<16>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(b.m_hz.greaterEqual(a.m_lz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<32>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), b.m_lz.lessEqual(a.m_hz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	__forceinline int countBitsSet(unsigned int mask)
	{
		return (int)_mm_popcnt_u32(mask);
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_SSE42
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			const __m128i* p = &hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m];
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, *p);
			idxOut->m_quad = _mm_shuffle_epi8(idx.m_quad, *p);
			int count = countBitsSet((unsigned int)m);
			return count;
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return countBitsSet((unsigned int)m);
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT, int OV = 0>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4_M<OV>(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, int OV, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		ptrdiff_t count = top - stack;
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = top - stack;
				if (HAS_FLUSH) { query.flushIfNeeded(); }
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, int OV3, int OV2, int OV1, int OVE, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4_M<0>(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, OV3>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, OV2>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, OV1>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true, OVE>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template <typename COMPACT, typename QUERY>
	__forceinline void processAA(
		const hkcdSimdTree::Node* nodes,
		const hkcdSimdTree::Node& node,
		unsigned int* __restrict& sameTop,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		QUERY& query)
	{
		hkIntVector data; data.load<4>(node.m_data);
		hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
		hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
		hkcdSimdTree::TransposedAabb b[4];
		b[0].splat<0>(node);
		b[1].splat<1>(node);
		b[2].splat<2>(node);
		b[3].splat<3>(node);
		hkVector4fComparison z0; z0.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(dataMasked.m_quad, _mm_setzero_si128())); // Q14: match comparison order
		hkVector4fComparison validInternals; validInternals.setAndNot(z0, dataValues.equalZeroS32());
		hkVector4ComparisonMask::Mask maskInt = validInternals.getMask();
		hkIntVector sameIds;
		int nSame = COMPACT::compactAndCount(validInternals, dataValues, &sameIds);
		sameIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
		sameTop += nSame;
		processAxAs<COMPACT, 0, 0, 0, 0, 0>(nodes, query, topA, topB, sameTop, b, node, dataValues, validInternals, maskInt);
		processAxAs<COMPACT, 1, 8, 0, 16, 32>(nodes, query, topA, topB, sameTop, b, node, dataValues, validInternals, maskInt);
		processAxAs<COMPACT, 2, 32, 8, 16, 0>(nodes, query, topA, topB, sameTop, b, node, dataValues, validInternals, maskInt);
	}

	template void processAA<CompactAndCount_SSE42, BufferedQuery>(
			const hkcdSimdTree::Node*, const hkcdSimdTree::Node&,
			unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&, BufferedQuery&);
}
}   // namespace f4m_1418537f0

// @f4 0x1418591a0
// hkcdSimdTreeUtils::processAxAs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,1,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:160
namespace f4m_1418591b0 {
// src: PC_PDB_2019 0x1418591b0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16]; }

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);

		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);

		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);

		*keysOut = k3;
		*valuesOut = v3;
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
	static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
	{
		VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
		VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
		VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

		VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
		VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
		VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

		VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
		VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
		VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

		*keysOut = k3;
		*values0Out = v30;
		*values1Out = v31;
	}
};

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
	template <int OV>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b);

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<0>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<8>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), b.m_ly.lessEqual(a.m_hy));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<36>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(b.m_hy.greaterEqual(a.m_ly), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), b.m_lz.lessEqual(a.m_hz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, idx, &sortedKeys, valsOut, idxOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT, int OV = 0>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4_M<OV>(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, int OV, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4_M<0>(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 36>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 36>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 8>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true, 0>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_GenericSimd, 1, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
}   // namespace f4m_1418591b0

// @f4 0x14185a0f0
// hkcdSimdTreeUtils::processAxAs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,2,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:160
namespace f4m_14185a100 {
// src: PC_PDB_2019 0x14185a100
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16]; }

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);

		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);

		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);

		*keysOut = k3;
		*valuesOut = v3;
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
	static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
	{
		VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
		VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
		VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

		VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
		VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
		VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

		VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
		VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
		VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

		*keysOut = k3;
		*values0Out = v30;
		*values1Out = v31;
	}
};

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
	template <int OV>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b);

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<0>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<8>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), b.m_ly.lessEqual(a.m_hy));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<36>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(b.m_hy.greaterEqual(a.m_ly), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), b.m_lz.lessEqual(a.m_hz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, idx, &sortedKeys, valsOut, idxOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT, int OV = 0>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4_M<OV>(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, int OV, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4_M<0>(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 36>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 36>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 8>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true, 0>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_GenericSimd, 2, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
}   // namespace f4m_14185a100

// @f4 0x14185b050
// hkcdSimdTreeUtils::processAxAs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,0,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:160
namespace f4m_14185b060 {
// src: PC_PDB_2019 0x14185b060
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16]; }

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);

		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);

		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);

		*keysOut = k3;
		*valuesOut = v3;
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
	static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
	{
		VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
		VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
		VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

		VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
		VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
		VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

		VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
		VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
		VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

		*keysOut = k3;
		*values0Out = v30;
		*values1Out = v31;
	}
};

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, idx, &sortedKeys, valsOut, idxOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &keys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_GenericSimd, 0, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
}   // namespace f4m_14185b060

// @f4 0x14185bf90
// hkcdSimdTreeUtils::processAxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,1,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:160
namespace f4m_14185bfa0 {
// src: PC_PDB_2019 0x14185bfa0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16]; }

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_SSE42
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			idxOut->m_quad = _mm_shuffle_epi8(idx.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_SSE42, 1, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
}   // namespace f4m_14185bfa0

// @f4 0x14185c6f0
// hkcdSimdTreeUtils::processAxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,2,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:160
namespace f4m_14185c700 {
// src: PC_PDB_2019 0x14185c700
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16]; }

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_SSE42
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			idxOut->m_quad = _mm_shuffle_epi8(idx.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_SSE42, 2, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
}   // namespace f4m_14185c700

// @f4 0x14185ce50
// hkcdSimdTreeUtils::processAxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,0,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:160
namespace f4m_14185ce60 {
// src: PC_PDB_2019 0x14185ce60
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants
extern "C" { extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16]; }

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
	template <int OV>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b);

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<0>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<24>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), b.m_ly.lessEqual(a.m_hy));
		hkVector4fComparison cz; cz.setAnd(b.m_hz.greaterEqual(a.m_lz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<52>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(b.m_hy.greaterEqual(a.m_ly), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(b.m_hz.greaterEqual(a.m_lz), b.m_lz.lessEqual(a.m_hz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_SSE42
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			idxOut->m_quad = _mm_shuffle_epi8(idx.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT, int OV = 0>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4_M<OV>(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, int OV, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& topA,
		unsigned int* __restrict& topB,
		unsigned int* __restrict& sameTop,
		const hkcdSimdTree::TransposedAabb* b,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& validInternals,
		hkVector4ComparisonMask::Mask maskInt)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4_M<52>(b[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, validInternals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInternals);
		hkIntVector intIds;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &intIds);
		hkIntVector leafIds;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
		if (maskInt & (1 << C))
		{
			hkIntVector childId; childId.setBroadcast<C>(dataValues);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nInt;
			topB += nInt;
			PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
			childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			switch (nLeaf)
			{
				case 3:
					leafQuery.m_operand.setBroadcast<2>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 24>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
				case 2:
					leafQuery.m_operand.setBroadcast<1>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 52>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
				case 1:
					leafQuery.m_operand.setBroadcast<0>(leafIds);
					aabbOverlaps_Internal<COMPACT, false, false, true, 0>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValues.getU32<C>(), query);
			intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
			aabbOverlaps_Internal<COMPACT, false, false, true, 52>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), leafIds, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_SSE42, 0, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
}   // namespace f4m_14185ce60

// @f4 0x14185d590
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,1,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185d5a0 {
// src: PC_PDB_2019 0x14185d5a0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const hkQuadFloat32 DAT_143828730;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t DAT_142dcba30[16];
}

// src: PC_PDB_2019 0x14185d5a0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185d5a0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&DAT_143828730), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison testAabb(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185d5a0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlap = testAabb(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(overlap, isB);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba30[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 1, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185d5a0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185dbd0
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,2,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185dbe0 {
// src: PC_PDB_2019 0x14185dbe0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const hkQuadFloat32 DAT_143828730;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t DAT_142dcba50[16];
}

// src: PC_PDB_2019 0x14185dbe0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185dbe0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&DAT_143828730), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison testAabb(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185dbe0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlap = testAabb(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(overlap, isB);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba50[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 2, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185dbe0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185e210
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,3,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185e220 {
// src: PC_PDB_2019 0x14185e220
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const hkQuadFloat32 DAT_143828730;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t DAT_142dcba70[16];
}

// src: PC_PDB_2019 0x14185e220
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185e220
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&DAT_143828730), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison testAabb(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185e220
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlap = testAabb(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(overlap, isB);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba70[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 3, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185e220
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185e850
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_GenericSimd,0,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185e860 {
// src: PC_PDB_2019 0x14185e860
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const hkQuadFloat32 DAT_143828730;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits[16];
}

// src: PC_PDB_2019 0x14185e860
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185e860
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&DAT_143828730), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison testAabb(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185e860
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlap = testAabb(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(overlap, isB);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 0, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185e860
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185ee90
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_SSE42,1,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185eea0 {
// src: PC_PDB_2019 0x14185eea0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t DAT_142dcba30[16];
}

// src: PC_PDB_2019 0x14185eea0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185eea0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185eea0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(isB, overlap);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba30[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 1, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185eea0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185f270
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_SSE42,2,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185f280 {
// src: PC_PDB_2019 0x14185f280
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t DAT_142dcba50[16];
}

// src: PC_PDB_2019 0x14185f280
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185f280
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185f280
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(isB, overlap);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba50[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 2, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185f280
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185f650
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_SSE42,3,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185f660 {
// src: PC_PDB_2019 0x14185f660
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t DAT_142dcba70[16];
}

// src: PC_PDB_2019 0x14185f660
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185f660
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185f660
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(isB, overlap);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba70[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 3, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185f660
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185fa30
// hkcdSimdTreeUtils::processAxBs<hkcdSimdTreeUtils::CompactAndCount_SSE42,0,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185fa40 {
// src: PC_PDB_2019 0x14185fa40
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits[16];
}

// src: PC_PDB_2019 0x14185fa40
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185fa40
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185fa40
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(isB, overlap);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 0, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185fa40
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861000
// hkcdSimdTreeUtils::processBxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,1,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141861010 {
// src: PC_PDB_2019 0x141861010
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x141861010
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861010
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861010
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 1, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_141861010
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861270
// hkcdSimdTreeUtils::processBxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,2,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141861280 {
// src: PC_PDB_2019 0x141861280
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x141861280
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861280
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861280
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 2, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_141861280
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418614e0
// hkcdSimdTreeUtils::processBxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,3,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1418614f0 {
// src: PC_PDB_2019 0x1418614f0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x1418614f0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x1418614f0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x1418614f0
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 3, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_1418614f0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861750
// hkcdSimdTreeUtils::processBxAs<hkcdSimdTreeUtils::CompactAndCount_SSE42,0,hkcdSimdTreeUtils::BufferedQuery>   hkcdsimdtreeoutofline.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141861760 {
// src: PC_PDB_2019 0x141861760
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x141861760
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861760
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861760
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 0, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_141861760
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418619d0
// hkVectorSort::sort<1,hkVector4f,hkIntVector,hkIntVector>   hkvectorsort.inl:89
namespace f4m_1418619e0 {
// hkVectorSort::sort<HK_SORT_DESCENDING, hkVector4f, hkIntVector, hkIntVector>  // src: PC_PDB_2019 0x1418619e0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Vector/hkVectorSort.h and hkVectorSort.inl).
// Sorts the four keys in descending order with a three-stage compare-exchange network and carries the two value
// vectors along with them.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.h (the comparison and the member this file defines);
// a private stand-in until include/ has the struct
struct hkVectorSort
{
    /// Compare two hkIntVector.
    template <hkMathSortDir ORDER>
    static __forceinline hkVector4Comparison vectorCompareT(const hkIntVector& a, const hkIntVector& b) { return (ORDER == HK_SORT_ASCENDING) ? a.compareLessThanS32(b) : b.compareLessThanS32(a); }

    /// Compare two hkVector4.
    template <hkMathSortDir ORDER>
    static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) { return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a); }

    /// Sort a key and value pair of vectors.
    template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
    static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.inl
template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
__forceinline void hkVectorSort::sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
{
    // Compare exchange [XY,ZW]
    VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
    VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
    KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
    KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
    KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

    hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

    KEYS k1; k1.setSelect(c1, yxwz_k, keys);
    VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
    VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

    // Compare exchange [XZ,YW]
    VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
    VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
    KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
    KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
    KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

    hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

    KEYS k2; k2.setSelect(c2, zwxy_k, k1);
    VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
    VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

    // Compare exchange [YZ]
    VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
    VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
    KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
    KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
    KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

    hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

    KEYS k3; k3.setSelect(c3, xzyw_k, k2);
    VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
    VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

    // Store results.
    *keysOut = k3;
    *values0Out = v30;
    *values1Out = v31;
}

template void hkVectorSort::sort<HK_SORT_DESCENDING, hkVector4f, hkIntVector, hkIntVector>(const hkVector4f& keys, const hkIntVector& values0, const hkIntVector& values1,
                                                                                         hkVector4f* __restrict keysOut, hkIntVector* __restrict values0Out, hkIntVector* __restrict values1Out);
}   // namespace f4m_1418619e0

// @f4 0x14186ed00
// hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount   hkcdsimdtree.inl:504
namespace f4m_14186ed10 {
extern "C" {
extern const __m128 DAT_143828730;
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
}

namespace hkcdSimdTreeUtils {
struct CompactAndCount_GenericSimd {
    static int compactAndCount(const hkVector4fComparison& comp, const hkIntVector& vIn0,
                               const hkIntVector& vIn1, hkIntVector* __restrict vOut0,
                               hkIntVector* __restrict vOut1);
};
}

// src: PC_PDB_2019 0x14186ed10
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(
    const hkVector4fComparison& comp, const hkIntVector& vIn0,
    const hkIntVector& vIn1, hkIntVector* __restrict vOut0,
    hkIntVector* __restrict vOut1)
{
    hkVector4f keys;
    keys.m_quad = _mm_and_ps(comp.m_mask, DAT_143828730);

    hkIntVector s0, s1;
    {
        hkVector4f kSwap, kHigh, kLow;
        kSwap.setPermutation<hkVectorPermutation::YXWZ>(keys);
        kHigh.setPermutation<hkVectorPermutation::YYWW>(keys);
        kLow.setPermutation<hkVectorPermutation::XXZZ>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::YXWZ>(vIn0);
        t1.setPermutation<hkVectorPermutation::YXWZ>(vIn1);
        s0.setSelect(cmp, t0, vIn0);
        s1.setSelect(cmp, t1, vIn1);
    }
    {
        hkVector4f kSwap, kLow, kHigh;
        kSwap.setPermutation<hkVectorPermutation::ZWXY>(keys);
        kLow.setPermutation<hkVectorPermutation::XYXY>(keys);
        kHigh.setPermutation<hkVectorPermutation::ZWZW>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::ZWXY>(s0);
        t1.setPermutation<hkVectorPermutation::ZWXY>(s1);
        s0.setSelect(cmp, t0, s0);
        s1.setSelect(cmp, t1, s1);
    }
    {
        hkVector4f kSwap, kLow, kHigh;
        kSwap.setPermutation<hkVectorPermutation::XZYW>(keys);
        kLow.setPermutation<hkVectorPermutation::XYYW>(keys);
        kHigh.setPermutation<hkVectorPermutation::XZZW>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::XZYW>(s0);
        t1.setPermutation<hkVectorPermutation::XZYW>(s1);
        s0.setSelect(cmp, t0, s0);
        s1.setSelect(cmp, t1, s1);
    }
    vOut0->m_quad = s0.m_quad;
    vOut1->m_quad = s1.m_quad;
    return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
}
}   // namespace f4m_14186ed10

// @f4 0x14186ef60
// hkcdSimdTreeUtils::BufferedQuery::flush   hkcdsimdtreeoutofline.cpp:99
namespace f4m_14186ef70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object2* m800; // +0x800
    int m808; // +0x808
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*, void*, int);
};


void hkcdSimdTreeUtils_BufferedQuery_flush(Object* apArg1)
{
    if (apArg1->m808 > 0)
    {
        apArg1->m800->vf1(apArg1, &apArg1->m400, apArg1->m808);
        apArg1->m808 = 0;
    }
}
}   // namespace f4m_14186ef70

// @f4 0x14186efd0
// hkcdSimdTreeUtils::PairwiseQueryWrapper<1,hkcdSimdTreeUtils::BufferedQuery>::flushIfNeeded   hkcdsimdtreeoutofline.cpp:145
namespace f4m_14186efe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14186efe0

// @f4 0x14186f020
// hkcdSimdTreeUtils::PairwiseQueryWrapper<0,hkcdSimdTreeUtils::BufferedQuery>::flushIfNeeded   hkcdsimdtreeoutofline.cpp:145
namespace f4m_14186f030 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_2(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14186f030

// @f4 0x14186f070
// hkcdSimdTreeUtils::BufferedQuery::flushIfNeeded   hkcdsimdtreeoutofline.cpp:90
namespace f4m_14186f080 {
struct BufferOwner_14186f080
{
    uint8_t unk00[0x400];
    uint8_t buffer[0x400];
    void* iface;
    int32_t count;
};

struct BufferInterface_14186f080
{
    virtual void unk00();
    virtual void unk08(BufferOwner_14186f080* owner, uint8_t* buffer, int32_t count);
};

void hkcdSimdTreeUtils_BufferedQuery_flushIfNeeded(BufferOwner_14186f080* owner)
{
    int32_t count = owner->count;
    if (count >= 0xc0)
    {
        BufferInterface_14186f080* iface = (BufferInterface_14186f080*)owner->iface;
        iface->unk08(owner, owner->buffer, count);
        owner->count = 0;
    }
}
}   // namespace f4m_14186f080
