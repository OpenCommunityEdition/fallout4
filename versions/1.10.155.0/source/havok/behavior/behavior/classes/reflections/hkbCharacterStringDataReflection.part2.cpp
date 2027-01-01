#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x1419b46b0
// hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair   hkbcharacterstringdata.h:45
namespace f4m_1419b46c0 {
// src: PC_PDB_2019 0x1419b46c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbCharacterStringData {
class FileNameMeshNamePair
{
public:
    FileNameMeshNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_fileName;   // 00
    hkStringPtr m_meshName;   // 08
};
}


hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair(hkFinishLoadedObjectFlag flag)
    : m_fileName(flag), m_meshName(flag)
{
}
}   // namespace f4m_1419b46c0
