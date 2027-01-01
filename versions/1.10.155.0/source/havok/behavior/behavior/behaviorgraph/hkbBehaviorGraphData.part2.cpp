#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419af690
// hkbBehaviorGraphData::~hkbBehaviorGraphData   hkbbehaviorgraphdata.cpp:21
namespace f4m_1419af6a0 {
// src: PC_PDB_2019 0x1419af6a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem6 {
    uint16_t v[3];
};

class hkbBehaviorGraphData : public hkReferencedObject {
public:
    virtual ~hkbBehaviorGraphData();
    hkPodArray<uint32_t> m_unk10;         // +0x10
    hkPodArray<Elem6> m_unk20;            // +0x20
    hkPodArray<Elem6> m_unk30;            // +0x30
    hkPodArray<uint32_t> m_unk40;         // +0x40
    hkPodArray<uint64_t> m_unk50;         // +0x50
    hkReferencedObject* m_unk60;          // +0x60
    hkReferencedObject* m_unk68;          // +0x68
};

hkbBehaviorGraphData::~hkbBehaviorGraphData() {
    m_unk60->removeReference();
    if (m_unk68) {
        m_unk68->removeReference();
    }
    m_unk68 = 0;
}
}   // namespace f4m_1419af6a0

// @f4 0x1419afc50
// hkbBehaviorGraphData::addCharacterProperty   hkbbehaviorgraphdata.cpp:71
namespace f4m_1419afc60 {
struct hkbRoleAttribute {
  short m_role, m_flags;
};
class hkbVariableInfo {
public:
  enum VariableType { VARIABLE_TYPE_INVALID = -1, VARIABLE_TYPE_BOOL };
  hkbRoleAttribute m_role;
  hkEnum<VariableType, hkInt8> m_type;
};
struct hkbBehaviorGraphStringData {
  char pad[0x40];
  hkArray<hkStringPtr> m_characterPropertyNames;
};
class hkbBehaviorGraphData {
public:
  int addCharacterProperty(const char *name, hkbVariableInfo::VariableType type);
  char pad0[0x30];
  hkArray<hkbVariableInfo> m_characterPropertyInfos;
  char pad1[0x68 - 0x40];
  hkbBehaviorGraphStringData *m_stringData;
};

// src: PC_PDB_2019 0x1419afc60
int hkbBehaviorGraphData::addCharacterProperty(const char *name, hkbVariableInfo::VariableType type)
{
  hkbVariableInfo info;
  info.m_type = type;
  info.m_role.m_role = 0;
  info.m_role.m_flags = 0;
  m_stringData->m_characterPropertyNames.pushBack(name);
  const int index = m_characterPropertyInfos.getSize();
  m_characterPropertyInfos.pushBack(info);
  return index;
}
}   // namespace f4m_1419afc60
