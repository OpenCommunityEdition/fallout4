#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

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
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ElementDecl);
        ElementDecl(hkFinishLoadedObjectFlag f) : m_channelID(f) {}
        ElementDecl(DataUsage, DataType, unsigned char, const char *);
        ElementDecl() : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID("") {}
        static const hkInternalClassMember Members[];
        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        hkStringPtr m_channelID;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkxVertexDescription);
    static const hkClass &staticClass();
    hkxVertexDescription(hkFinishLoadedObjectFlag);
    hkxVertexDescription();
    unsigned int getUsageCount(DataUsage dt) const;
    ElementDecl *getElementDeclByIndex(int);
    const ElementDecl *getElementDeclByIndex(int) const;
    ElementDecl *getElementDecl(DataUsage usage, int index) {
        int count = 0;
        for (int i = 0; i < m_decls.getSize(); ++i) {
            if (m_decls[i].m_usage == usage) {
                if (count == index) {
                    return &m_decls[i];
                }
                ++count;
            }
        }
        return 0;
    }

    const ElementDecl *getElementDecl(DataUsage usage, int index) const {
        return const_cast<hkxVertexDescription *>(this)->getElementDecl(usage, index);
    }

    unsigned int getElementStride(DataUsage, int) const;
    DataType getElementType(DataUsage, int) const;
    unsigned int getMask() const;
    unsigned int getByteSizeForType(DataType type, int numElements) const {
        switch (type) {
        case HKX_DT_UINT8: return numElements;
        case HKX_DT_INT16: return numElements * sizeof(short);
        case HKX_DT_UINT32: return numElements * sizeof(unsigned int);
        case HKX_DT_FLOAT:
            // Three floats take the room of a vector, too.
            if (numElements == 3 || numElements == 4) {
                return 4 * sizeof(float);
            }
            if (numElements < 3) {
                return numElements * sizeof(float);
            }
            break;
        }
        return 0;
    }

    bool operator==(const hkxVertexDescription &) const;
    static const hkInternalClassMember Members[];
    hkArray<ElementDecl, hkContainerHeapAllocator> m_decls;
};
