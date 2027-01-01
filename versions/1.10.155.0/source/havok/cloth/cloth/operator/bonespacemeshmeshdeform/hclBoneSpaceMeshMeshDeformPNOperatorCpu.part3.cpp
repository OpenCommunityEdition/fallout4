#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141eb4e10
// hclBoneSpaceMeshMeshDeformPNOperator::executeCpu   hclbonespacemeshmeshdeformpnoperatorcpu.cpp:45
namespace f4m_141eb4e20 {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPN;
    struct LocalBlockUnpackedPN;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}

class hclBuffer;

class hclBoneSpaceMeshMeshDeformOperator
{
    char m_baseData[152];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclBuffer
{
    char m_data[272];
};

class hclBoneSpaceMeshMeshDeformPNOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb4e20
void hclBoneSpaceMeshMeshDeformPNOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141eb4e20
