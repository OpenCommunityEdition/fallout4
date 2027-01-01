#include "f4_common.h"


// @f4 0x141e0c570
// hknpCompressedMeshShapeData::hknpCompressedMeshShapeData   hknpcompressedmeshshapeinternals.h:89
namespace f4m_141e0c580 {
// src: PC_PDB_2019 0x141e0c580 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkcdStaticMeshTreeBase
{
public:
    hkcdStaticMeshTreeBase(hkFinishLoadedObjectFlag);
    ~hkcdStaticMeshTreeBase();

    uint8_t data[0xa0];
};

struct hkcdSimdTree
{
public:
    hkcdSimdTree(hkFinishLoadedObjectFlag);
    ~hkcdSimdTree();

    uint8_t data[0x20];
};

class hknpCompressedMeshShapeData : public hkReferencedObject
{
public:
    hknpCompressedMeshShapeData(hkFinishLoadedObjectFlag);

    hkcdStaticMeshTreeBase m_meshTree;   // 10
    hkcdSimdTree m_simdTree;   // B0
};

hknpCompressedMeshShapeData::hknpCompressedMeshShapeData(hkFinishLoadedObjectFlag flag)
    : m_meshTree(flag), m_simdTree(flag)
{
}
}   // namespace f4m_141e0c580
