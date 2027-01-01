#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1418ba900
// hkaSkeletonMapper::hkaSkeletonMapper   hkaskeletonmapper.h:255
namespace f4m_1418ba910 {
// src: PC_PDB_2019 0x1418ba910 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkaSkeletonMapperData
{
public:
    hkaSkeletonMapperData(hkFinishLoadedObjectFlag);
    ~hkaSkeletonMapperData();

    uint8_t data[0xb0];
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapper(hkFinishLoadedObjectFlag);

    hkaSkeletonMapperData m_mapping;   // 10
};

hkaSkeletonMapper::hkaSkeletonMapper(hkFinishLoadedObjectFlag f)
    : m_mapping(f)
{
}
}   // namespace f4m_1418ba910
