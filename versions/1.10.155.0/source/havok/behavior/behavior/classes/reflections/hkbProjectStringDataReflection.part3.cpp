#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1418e23f0
// hkbProjectStringData::hkbProjectStringData   hkbprojectstringdata.h:75
namespace f4m_1418e2400 {
// src: PC_PDB_2019 0x1418e2400 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

extern char DAT_142dd31a8[];

void* hkStringPtr_ctor(void* self);
void* hkStringPtr_ctor_2(void* self, hkFinishLoadedObjectFlag);

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag);

    void* vtable00;
    uint8_t pad08[0x8];
    uint8_t m_animationFilenames[0x10];   // 10 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_behaviorFilenames[0x10];   // 20 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_characterFilenames[0x10];   // 30 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_eventNames[0x10];   // 40 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_animationPath[0x8];   // 50 hkStringPtr
    uint8_t m_behaviorPath[0x8];   // 58 hkStringPtr
    uint8_t m_characterPath[0x8];   // 60 hkStringPtr
    uint8_t m_scriptsPath[0x8];   // 68 hkStringPtr
    uint8_t m_fullPathToSource[0x8];   // 70 hkStringPtr
    uint8_t m_rootPath[0x8];   // 78 hkStringPtr
};

hkbProjectStringData::hkbProjectStringData(hkFinishLoadedObjectFlag flag)
{
    ((void**)this)[0] = (void*)DAT_142dd31a8;
    hkStringPtr_ctor_2(&m_animationPath, flag);
    hkStringPtr_ctor_2(&m_behaviorPath, flag);
    hkStringPtr_ctor_2(&m_characterPath, flag);
    hkStringPtr_ctor_2(&m_scriptsPath, flag);
    hkStringPtr_ctor_2(&m_fullPathToSource, flag);
    hkStringPtr_ctor(&m_rootPath);
}
}   // namespace f4m_1418e2400
