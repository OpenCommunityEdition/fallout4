#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141e63410
// hclBoneSpaceSkinPNOperator::hclBoneSpaceSkinPNOperator   hclbonespaceskinpnoperatorcpu.cpp:22
namespace f4m_141e63420 {
extern "C" {
    extern void* DAT_142e861d8[];
    void __fastcall hclBoneSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141e63420_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e63420_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e63420_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e63420_Base(uint32_t id) { hclBoneSpaceSkinOperator_ctor(this, id); }
};

struct _141e63420_Mid : public _141e63420_Base {
    _141e63420_Mid(uint32_t id) : _141e63420_Base(id) {
        vtbl = DAT_142e861d8;
    }
};

struct _141e63420_Op : public _141e63420_Mid {
    _141e63420_Arr a1;
    _141e63420_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e63420_Op();
};

_141e63420_Op::_141e63420_Op() : _141e63420_Mid(0x13) {
    hkStringPtr_op_assign(nameSlot, "Bone-Space Skin Operator (PN)");
}
}   // namespace f4m_141e63420

// @f4 0x141e63480
// hclBoneSpaceSkinPNOperator::~hclBoneSpaceSkinPNOperator   hclbonespaceskinpnoperatorcpu.cpp:27
namespace f4m_141e63490 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e861d8[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;  ArrayStorage first,second;void hclBoneSpaceSkinOperator_dtor();void hclBoneSpaceSkinPNOperator_dtor();};
void Owner::hclBoneSpaceSkinPNOperator_dtor(){vtable=DAT_142e861d8;second.release(512);first.release(384);hclBoneSpaceSkinOperator_dtor();}
}   // namespace f4m_141e63490

// @f4 0x141e63540
// hclBoneSpaceSkinPNOperator::spuElfsSupported   hclbonespaceskinpnoperatorcpu.cpp:32
namespace f4m_141e63550 {
class hclBoneSpaceSkinPNOperator;

unsigned int hclBoneSpaceSkinPNOperator_spuElfsSupported(const hclBoneSpaceSkinPNOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e63550

// @f4 0x141e63550
// hclBoneSpaceSkinPNOperator::spuSupported   hclbonespaceskinpnoperatorcpu.cpp:37
namespace f4m_141e63560 {
unsigned char* hclBoneSpaceSkinPNOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e63560

// @f4 0x141e63560
// hclBoneSpaceSkinPNOperator::getBufferUsage   hclbonespaceskinpnoperatorcpu.cpp:87
namespace f4m_141e63570 {
extern "C" void hclBoneSpaceDeformer_flagVerticesWritten(void* self, void* arg, uint32_t count, uint32_t flag);

extern "C" void hclBoneSpaceSkinPNOperator_getBufferUsage(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hclBoneSpaceDeformer_flagVerticesWritten(p + 0x38, arg, *reinterpret_cast<uint32_t*>(p + 0x30), 0);
    hclBoneSpaceDeformer_flagVerticesWritten(p + 0x38, arg, *reinterpret_cast<uint32_t*>(p + 0x30), 1);
}
}   // namespace f4m_141e63570

// @f4 0x141e635b0
// hclBoneSpaceSkinPNOperator::executeCpu   hclbonespaceskinpnoperatorcpu.cpp:42
namespace f4m_141e635c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;

struct MonitorStream_141e635c0
{
    uint64_t unk00;
    char* end;
    uint64_t unk10;
    char* capacityEnd;
};

struct SkinParams_141e635c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char hasNormals;
    char unk21;
    uint16_t unk22;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    char hasTangents;
};

struct Skinner_141e635c0;

void hclBoneSpaceSkinOperator_executeCpu(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void hclBoneSpaceSkinOperator_executeCpu_2(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void hclBoneSpaceSkinOperator_executeCpu_3(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void hclBoneSpaceSkinOperator_executeCpu_4(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void hclBoneSpaceSkinOperator_executeCpu_5(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void hclBoneSpaceSkinOperator_executeCpu_6(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);

struct Skinner_141e635c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* indexedBones;
    int numIndices;
    uint32_t unk9c;
    void* bones;

    void hclBoneSpaceSkinPNOperator_executeCpu(void* output, SkinParams_141e635c0* params);
};

struct TimerCommand_141e635c0
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;

    void setTime()
    {
        m_time0 = (uint32_t)__rdtsc();
    }
};

struct TimeBlock_141e635c0
{
    static void Mark(MonitorStream_141e635c0& stream, const char* name)
    {
        if (stream.end < stream.capacityEnd)
        {
            TimerCommand_141e635c0* h = reinterpret_cast<TimerCommand_141e635c0*>(stream.end);
            h->m_commandAndMonitor = name;
            h->setTime();
            stream.end = (char*)(h + 1);
        }
    }
};

void Skinner_141e635c0::hclBoneSpaceSkinPNOperator_executeCpu(void* output, SkinParams_141e635c0* params)
{
    MonitorStream_141e635c0& stream = *(MonitorStream_141e635c0*)TlsGetValue(hkMonitorStream_m_instance);
    TimeBlock_141e635c0::Mark(stream, "TtBone-Space Skin (PN)");

    int mode = ((params->hasNormals & 1) << 4) + (params->hasTangents & 1);
    if (numIndices > 0)
    {
        switch (mode)
        {
        case 0x10:
            hclBoneSpaceSkinOperator_executeCpu_3(this, indexedBones, output, params);
            break;
        case 0x11:
            hclBoneSpaceSkinOperator_executeCpu_2(this, indexedBones, output, params);
            break;
        default:
            hclBoneSpaceSkinOperator_executeCpu(this, indexedBones, output, params);
            break;
        }
    }
    else
    {
        switch (mode)
        {
        case 0x10:
            hclBoneSpaceSkinOperator_executeCpu_6(this, bones, output, params);
            break;
        case 0x11:
            hclBoneSpaceSkinOperator_executeCpu_5(this, bones, output, params);
            break;
        default:
            hclBoneSpaceSkinOperator_executeCpu_4(this, bones, output, params);
            break;
        }
    }

    TimeBlock_141e635c0::Mark(stream, "Et");
}
}   // namespace f4m_141e635c0

// @f4 0x141e63760
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatComponent,hcl   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e63770 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e63770
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e63770
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e63900
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatComponent,hcl   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e63910 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e63910
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e63910
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e63aa0
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatComponent,hcl   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e63ab0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e63ab0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e63ab0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e645a0
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatCom   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e645b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e645b0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e645b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64710
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatCom   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64720 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64720
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64720
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64880
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatCom   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64890 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64890
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64890
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64e10
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::FloatComp   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64e20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64e20
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64e20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64f80
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::FloatComp   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64f90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64f90
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64f90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e650f0
// hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::FloatComp   hclbonespacedeformer.cxx:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e65100 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e65100
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e65100
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e67ab0
// hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatCompo   hclbonespacedeformer.cxx:349
namespace f4m_141e67ac0 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkPackedVector3 {
    short m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const
    {
        __m128i zero = _mm_setzero_si128();
        __m128i packed = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, packed);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, _mm_cvtepi32_ps(unpacked));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }

    __forceinline void rotateDir(const hkVector4f& b, hkVector4f& out) const
    {
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 r0 = _mm_mul_ps(m_col0.m_quad, b0);
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 r1 = _mm_mul_ps(m_col1.m_quad, b1);
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 r2 = _mm_mul_ps(m_col2.m_quad, b2);
        out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    bool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {
    };

    struct BaseComponent {
    };

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline PackedBlockData(const hkPackedVector3* p = 0) : m_currentPacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline UnpackedBlockData(const hkVector4f* p = 0) : m_currentUnpacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            *reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                           m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// src: PC_PDB_2019 0x141e67ac0
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
    const BLOCK* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const POS& positionAccess,
    const NRM& normalAccess,
    const TAN&,
    const BIT&)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    DATA normalData(currentBlendValues->m_localNormal);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        hkVector4f nOut; m.rotateDir(nIn, nOut);
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        localPos++;
        normalData.next();
        bones++;
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockPN,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockPN*,
    const hclBoneSpaceDeformer::OneBlendEntryBlock*,
    const hkMatrix4f*,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e67ac0

// @f4 0x141e67e90
// hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::   hclbonespacedeformer.cxx:349
namespace f4m_141e67ea0 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkPackedVector3 {
    short m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const
    {
        __m128i zero = _mm_setzero_si128();
        __m128i packed = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, packed);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, _mm_cvtepi32_ps(unpacked));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }

    __forceinline void rotateDir(const hkVector4f& b, hkVector4f& out) const
    {
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 r0 = _mm_mul_ps(m_col0.m_quad, b0);
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 r1 = _mm_mul_ps(m_col1.m_quad, b1);
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 r2 = _mm_mul_ps(m_col2.m_quad, b2);
        out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    bool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {
    };

    struct BaseComponent {
    };

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline PackedBlockData(const hkPackedVector3* p = 0) : m_currentPacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline UnpackedBlockData(const hkVector4f* p = 0) : m_currentUnpacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            *reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                           m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// src: PC_PDB_2019 0x141e67ea0
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
    const BLOCK* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const POS& positionAccess,
    const NRM& normalAccess,
    const TAN&,
    const BIT&)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    DATA normalData(currentBlendValues->m_localNormal);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        hkVector4f nOut; m.rotateDir(nIn, nOut);
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        localPos++;
        normalData.next();
        bones++;
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPN,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPN*,
    const hclBoneSpaceDeformer::OneBlendEntryBlock*,
    const hkMatrix4f*,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e67ea0

// @f4 0x141e681c0
// hclBoneSpaceSkinOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatComponent,hclNSBone   hclbonespaceskinoperatorcpu.cxx:18
namespace f4m_141e681d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    hclBoneSpaceDeformer_boneSpaceDeformCpu(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e681d0

// @f4 0x141e685e0
// hclBoneSpaceSkinOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSp   hclbonespaceskinoperatorcpu.cxx:18
namespace f4m_141e685f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_2(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_2(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_2(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e685f0

// @f4 0x141e68a00
// hclBoneSpaceSkinOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,hclNSBoneSpaceDeformer::PackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneS   hclbonespaceskinoperatorcpu.cxx:18
namespace f4m_141e68a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_3(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_3(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_3(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e68a10

// @f4 0x141e68e20
// hclBoneSpaceSkinOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::FloatComponent,hclNSBoneSpaceDeformer::FloatComponent   hclbonespaceskinoperatorcpu.cxx:18
namespace f4m_141e68e30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_4(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_4(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_4(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e68e30

// @f4 0x141e69240
// hclBoneSpaceSkinOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::SIMDComponent,h   hclbonespaceskinoperatorcpu.cxx:18
namespace f4m_141e69250 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_5(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_5(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_5(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e69250

// @f4 0x141e69660
// hclBoneSpaceSkinOperator::_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hclNSBoneSpaceDeformer::UnpackedBlockData,hclNSBoneSpaceDeformer::SIMDComponent,hclNSBoneSpaceDeformer::FloatComponent,   hclbonespaceskinoperatorcpu.cxx:18
namespace f4m_141e69670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_6(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_6(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_6(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e69670
