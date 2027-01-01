#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxVertexDescription;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexDescription {
public:
    enum DataType {
        HKX_DT_NONE,
        HKX_DT_UINT8,
        HKX_DT_INT16,
        HKX_DT_UINT32,
        HKX_DT_FLOAT,
    };
    enum DataUsage {
        HKX_DU_NONE,
        HKX_DU_POSITION,
        HKX_DU_COLOR,
        HKX_DU_NORMAL = 4,
        HKX_DU_TANGENT = 8,
        HKX_DU_BINORMAL = 16,
        HKX_DU_TEXCOORD = 32,
        HKX_DU_BLENDWEIGHTS = 64,
        HKX_DU_BLENDINDICES = 128,
        HKX_DU_USERDATA = 256,
    };
    struct ElementDecl {
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ElementDecl(hkFinishLoadedObjectFlag);
        ElementDecl(hkxVertexDescription::DataUsage, hkxVertexDescription::DataType, unsigned char, const char *);
        ElementDecl();
        static const hkInternalClassMember Members[0];
        unsigned int m_byteOffset;  // 0x0
        hkEnum<hkxVertexDescription::DataType, unsigned short> m_type;  // 0x4
        hkEnum<hkxVertexDescription::DataUsage, unsigned short> m_usage;  // 0x6
        unsigned int m_byteStride;  // 0x8
        unsigned char m_numElements;  // 0xc
        hkStringPtr m_channelID;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxVertexDescription(hkFinishLoadedObjectFlag);
    hkxVertexDescription();
    unsigned int getUsageCount(hkxVertexDescription::DataUsage dt) const;
    hkxVertexDescription::ElementDecl * getElementDeclByIndex(int);
    const hkxVertexDescription::ElementDecl * getElementDeclByIndex(int) const;
    hkxVertexDescription::ElementDecl * getElementDecl(hkxVertexDescription::DataUsage, int);
    const hkxVertexDescription::ElementDecl * getElementDecl(hkxVertexDescription::DataUsage, int) const;
    unsigned int getElementStride(hkxVertexDescription::DataUsage, int) const;
    hkxVertexDescription::DataType getElementType(hkxVertexDescription::DataUsage, int) const;
    unsigned int getMask() const;
    unsigned int getByteSizeForType(hkxVertexDescription::DataType, int) const;
    bool operator==(const hkxVertexDescription &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator> m_decls;  // 0x0
};
