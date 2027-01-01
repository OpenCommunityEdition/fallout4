#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141edfa90
// hkbHandIkControlsModifier::hkbHandIkControlsModifier   hkbhandikcontrolsmodifier.cpp:25
namespace f4m_141edfaa0 {
// src: PC_PDB_2019 141edfaa0 hkbHandIkControlsModifier::hkbHandIkControlsModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbHandIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbHandIkControlsModifier();
  hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbHandIkControlsModifier::hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x4e;
}
}   // namespace f4m_141edfaa0

// @f4 0x141ee0020
// hkbHandIkControlsModifier::~hkbHandIkControlsModifier
namespace f4m_141ee0030 {
class Object_141ee8730;

class Allocator_141ee0030 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141ee8730 hkContainerHeapAllocator_s_alloc;

void hkbNode_dtor(void* object);

struct Object_141ee0030 {
    uint8_t unk000[0x58];
    void* data;
    uint32_t unk60;
    int32_t count;
};

void hkbHandIkControlsModifier_dtor(Object_141ee0030* object)
{
    int32_t count = object->count;
    object->unk60 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_141ee0030* allocator = reinterpret_cast<Allocator_141ee0030*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(object);
}
}   // namespace f4m_141ee0030
