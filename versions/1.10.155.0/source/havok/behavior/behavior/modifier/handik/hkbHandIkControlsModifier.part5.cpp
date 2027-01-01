#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141edf840
// hkbHandIkControlsModifier::deactivate   hkbhandikcontrolsmodifier.cpp:33
namespace f4m_141edf850 {
// src: PC_PDB_2019 0x141edf850
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void getClass();
    virtual void getStatistics();
    virtual void deleteThis();
    union { volatile long references; struct { unsigned short count, allocatedSize; }; };
    void removeReference() {
        if (!allocatedSize) return;
        long before,after;
        do {
            before=references;
            union PackedCount { long word; struct { unsigned count : 16; unsigned allocation : 16; }; } next;
            next.word = before;
            --next.count;
            after = next.word;
        } while (_InterlockedCompareExchange(&references,after,before)!=before);
        if (!static_cast<unsigned short>(after)) deleteThis();
    }
};
class hkbContext;
class hkbHandIkControlsModifier {
    struct Hand { char controls[48]; hkReferencedObject* target; char handState[56]; };
    char modifierState[0x50];
    Hand* hands; int count;
public:
    virtual void deactivate(const hkbContext&);
};
void hkbHandIkControlsModifier::deactivate(const hkbContext&) {
    for (int i=0; i<count; ++i) {
        if (hands[i].target) {
            hands[i].target->removeReference();
            hands[i].target=0;
        }
    }
}
}   // namespace f4m_141edf850

// @f4 0x141edfa30
// hkbHandIkControlsModifier::cloneNode   hkbhandikcontrolsmodifier.cpp:79
namespace f4m_141edfa40 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbHandIkControlsModifier_ctor(uint64_t, uint64_t);

void hkbHandIkControlsModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbHandIkControlsModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141edfa40

// @f4 0x141edfa80
// hkbHandIkControlsModifier::modify   hkbhandikcontrolsmodifier.cpp:84
namespace f4m_141edfa90 {
void hkbHandIkControlsModifierUtils_modifyInternal(void*, void*, void*);

void hkbHandIkControlsModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbHandIkControlsModifierUtils_modifyInternal(apArg1, apArg3, apArg3);
}
}   // namespace f4m_141edfa90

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
