#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141879530
// hkbCharacterSetup::getRetargetingSkeletonMapper   hkbcharactersetup.cpp:83
namespace f4m_141879540 {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int64_t hkbCharacterSetup_getRetargetingSkeletonMapper(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  int value2;
  int value3;
  int64_t value4;

  value3 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value4 = 0;
    do {
      value1 = *(int64_t *)(value4 + *(int64_t *)(argument1 + 0x10));
      value2 = (int)hkString_strCmp((uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10) & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value2 == 0) {
        return value1;
      }
      value3 = value3 + 1;
      value4 = value4 + 8;
    } while (value3 < *(int *)(argument1 + 0x18));
  }
  return 0;
}
}   // namespace f4m_141879540

// @f4 0x141879660
// hkbCharacterSetup::hkbCharacterSetup   hkbcharactersetup.cpp:116
namespace f4m_141879670 {
// src: PC_PDB_2019 0x141879670 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkCriticalSection;
class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkaSkeleton_const
{
    hkRefPtr_hkaSkeleton_const() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkbCharacterSetup(hkFinishLoadedObjectFlag);

    uint8_t m_retargetingSkeletonMappers[0x10];   // 10 hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator>
    uint8_t m_animationSkeleton[0x8];   // 20 hkRefPtr<hkaSkeleton const >
    uint8_t m_ragdollToAnimationSkeletonMapper[0x8];   // 28 hkRefPtr<hkaSkeletonMapper const >
    uint8_t m_animationToRagdollSkeletonMapper[0x8];   // 30 hkRefPtr<hkaSkeletonMapper const >
    uint8_t m_animationBindingSet[0x8];   // 38 hkRefPtr<hkbAnimationBindingSet>
    uint8_t m_data[0x8];   // 40 hkRefPtr<hkbCharacterData>
    hkRefPtr_hkaSkeleton_const m_unscaledAnimationSkeleton;   // 48 hkRefPtr<hkaSkeleton const >
    uint8_t m_mirroredSkeleton[0x8];   // 50 hkRefPtr<hkaMirroredSkeleton>
    uint8_t m_characterPropertyIdMap[0x8];   // 58 hkRefPtr<hkbSymbolIdMap>
    hkCriticalSection* m_criticalSection;   // 60
};

hkbCharacterSetup::hkbCharacterSetup(hkFinishLoadedObjectFlag flag)
    : m_unscaledAnimationSkeleton()
{
}
}   // namespace f4m_141879670

// @f4 0x141879c60
// hkbCharacterSetup::`scalar deleting destructor'
namespace f4m_141879c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterSetup_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141879c70(hkObj* self, uint32_t flags) {
    hkbCharacterSetup_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141879c70
