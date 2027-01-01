#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f56e40
// hkSkinnedMeshShape::~hkSkinnedMeshShape   hkskinnedmeshshape.cpp:35
namespace f4m_141f56e50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkSkinnedMeshShape_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f56e50

// @f4 0x141f57e70
// hkStorageSkinnedMeshShape::getNumBoneSections   hkskinnedmeshshape.cpp:307
namespace f4m_141f57e80 {
// src: PC_PDB_2019 0x141f57e80
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumBoneSections() const;
};

int hkStorageSkinnedMeshShape::getNumBoneSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_141f57e80

// @f4 0x141f57f50
// hkStorageSkinnedMeshShape::getNumParts   hkskinnedmeshshape.cpp:342
namespace f4m_141f57f60 {
// src: PC_PDB_2019 0x141f57f60
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumParts() const;
};

int hkStorageSkinnedMeshShape::getNumParts() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace f4m_141f57f60

// @f4 0x141f58180
// hkStorageSkinnedMeshShape::setName   hkskinnedmeshshape.cpp:404
namespace f4m_141f58190 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void hkStringPtr_op_assign(void*);

void hkStorageSkinnedMeshShape_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m50);
}
}   // namespace f4m_141f58190
