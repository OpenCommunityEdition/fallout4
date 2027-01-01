#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141eb4480
// hclBoneSpaceMeshMeshDeformPOperator::executeCpu   hclbonespacemeshmeshdeformpoperatorcpu.cpp:45
namespace f4m_141eb4490 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot of the per-thread hkMonitorStream.
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;

    void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
};

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void timerCommand(const char* command) {
        if (m_end < m_capacityMinus16) {
            hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(m_end);
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

class hclVectorBuffer {
public:
    enum {
        FLAG_ALIGNED = 0x1
    };

    void* m_bufferStart;
    int m_bufferStride;
    int m_unknown0C;
    unsigned char m_flags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
};

struct hclBoneSpaceDeformer {
    struct LocalBlockP {};
    struct LocalBlockUnpackedP {};
};

namespace hclNSBoneSpaceDeformer {
struct PackedBlockData {};
struct UnpackedBlockData {};
struct FloatComponent {};
struct SIMDComponent {};
struct IgnoreComponent {};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceMeshMeshDeformOperator {
public:
    virtual ~hclBoneSpaceMeshMeshDeformOperator();

protected:
    template <class LOCAL_BLOCK, class BLOCK_DATA, class P_COMPONENT, class N_COMPONENT, class T_COMPONENT, class B_COMPONENT>
    void _executeCpu(const LOCAL_BLOCK* localBlocks, const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
};

class hclBoneSpaceMeshMeshDeformPOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;
};

// src: PC_PDB_2019 0x141eb4490
void hclBoneSpaceMeshMeshDeformPOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const {
    using namespace hclNSBoneSpaceDeformer;

    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    mStream.timerCommand("TtBone-Space Mesh Mesh Deform (P)");

    if (m_localPs.getSize() > 0) {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, FloatComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        }
    } else {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, FloatComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        }
    }

    mStream.timerCommand("Et");
}
}   // namespace f4m_141eb4490
