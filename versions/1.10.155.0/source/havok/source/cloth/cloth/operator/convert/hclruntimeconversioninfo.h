#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hclRuntimeConversionInfo {
    enum VectorConversion {
        VC_FLOAT4,
        VC_FLOAT3,
        VC_BYTE4,
        VC_SHORT3,
        VC_HFLOAT3,
        VC_CUSTOM_A = 20,
        VC_CUSTOM_B,
        VC_CUSTOM_C,
        VC_CUSTOM_D,
        VC_CUSTOM_E,
        VC_NONE = 250,
    };
    struct SlotConversion {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned char m_elements[4];  // 0x0
        unsigned char m_numElements;  // 0x4
        unsigned char m_index;  // 0x5
        hkBool m_partialWrite;  // 0x6
    };
    struct ElementConversion {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned char m_index;  // 0x0
        unsigned char m_offset;  // 0x1
        hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char> m_conversion;  // 0x2
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    void clear();
    bool needsElement(unsigned char);
    static const hkInternalClassMember Members[0];
    hclRuntimeConversionInfo::SlotConversion m_slotConversions[4];  // 0x0
    hclRuntimeConversionInfo::ElementConversion m_elementConversions[4];  // 0x1c
    unsigned char m_numSlotsConverted;  // 0x28
    unsigned char m_numElementsConverted;  // 0x29
};
