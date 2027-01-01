#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141eb7ed0
// hclObjectSpaceMeshMeshDeformPOperator::executeCpu   hclobjectspacemeshmeshdeformpoperatorcpu.cpp:45
namespace f4m_141eb7ee0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];  // "Et"
extern const char DAT_142e9c5d8[];  // "TtObject-Space Mesh Mesh Deform (P)"
extern unsigned hkMonitorStream_m_instance;

struct hclBuffer {
    char pad[0x20];
    uint8_t m_flags;
};

struct hclObjectSpaceMeshMeshDeformPOperator {
    char pad[0xa8];
    void* m_localPs_data;              // 0xa8
    int32_t m_localPs_size;            // 0xb0
    char pad2[0x4];
    void* m_localUnpackedPs_data;      // 0xb8
};

extern "C" {
void hclObjectSpaceMeshMeshDeformOperator_executeCpu(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_2(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_3(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_4(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
}

void __fastcall hclObjectSpaceMeshMeshDeformPOperator_executeCpu(
    hclObjectSpaceMeshMeshDeformPOperator* pOperator,
    const hclBuffer* pInputMesh,
    const hclBuffer* pBufferOut)  // src: PDB 1.10.155 (hclObjectSpaceMeshMeshDeformPOperator::executeCpu)
{
    unsigned long slotID = hkMonitorStream_m_instance;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];

    if (cursor < pValue[3]) {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142e9c5d8;
        uint32_t timeLow = (uint32_t)__rdtsc();
        *(uint32_t*)(cursor + 8) = timeLow;
        pValue[1] = cursor + 16;
    }

    if (pOperator->m_localPs_size > 0) {
        void* pData = pOperator->m_localPs_data;
        if (pBufferOut->m_flags & 1) {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_2(pOperator, pData, pInputMesh, pBufferOut);
        } else {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu(pOperator, pData, pInputMesh, pBufferOut);
        }
    } else {
        void* pData = pOperator->m_localUnpackedPs_data;
        if (pBufferOut->m_flags & 1) {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_4(pOperator, pData, pInputMesh, pBufferOut);
        } else {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_3(pOperator, pData, pInputMesh, pBufferOut);
        }
    }

    unsigned __int64 cursor2 = pValue[1];
    if (cursor2 < pValue[3]) {
        *(unsigned __int64*)cursor2 = (unsigned __int64)DAT_142c630d0;
        *(uint32_t*)(cursor2 + 8) = (uint32_t)__rdtsc();
        pValue[1] = cursor2 + 16;
    }
}
}   // namespace f4m_141eb7ee0
