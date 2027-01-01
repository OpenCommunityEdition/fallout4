#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a88470
// hkxMesh::removeUserChannel   hkxmesh.cpp:71
namespace f4m_141a88480 {
class hkxMeshSection : public hkReferencedObject
{
public:
    uint8_t unk10[0x20];
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannels;
};

class hkxMesh : public hkReferencedObject
{
public:
    void removeUserChannel(int userChannelIndex);

    hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator> m_sections;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannelInfos;
};

// src: PC_PDB_2019 0x141a88480
void hkxMesh::removeUserChannel(int userChannelIndex)
{
    if (userChannelIndex >= 0 && userChannelIndex < m_userChannelInfos.getSize())
    {
        m_userChannelInfos.removeAt(userChannelIndex);
        for (int i = m_sections.getSize() - 1; i >= 0; --i)
            m_sections[i]->m_userChannels.removeAt(userChannelIndex);
    }
}
}   // namespace f4m_141a88480
