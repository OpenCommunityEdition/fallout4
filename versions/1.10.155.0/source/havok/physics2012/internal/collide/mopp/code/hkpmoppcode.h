#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpMoppChunk {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppChunk);
    unsigned char data[512];
};

struct hkpMoppCodeReindexedTerminal {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppCodeReindexedTerminal);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
    unsigned int m_origShapeKey;
    unsigned int m_reindexedShapeKey;
};

class hkpMoppCode : public hkReferencedObject {
public:
    enum BuildType {
        BUILT_WITH_CHUNK_SUBDIVISION,
        BUILT_WITHOUT_CHUNK_SUBDIVISION,
        BUILD_NOT_SET,
    };
    struct CodeInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CodeInfo);
        static const hkClass &staticClass();
        float getScale() const { return m_offset.m_quad.m128_f32[3]; }
        void setScale(float);
        static const hkInternalClassMember Members[];
        hkVector4f m_offset;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppCode);
    static const hkClass &staticClass();
    hkpMoppCode(const CodeInfo &info, const unsigned char *moppData, int moppBytes, BuildType buildType);
    hkpMoppCode(hkFinishLoadedObjectFlag);
    hkpMoppCode();
    virtual ~hkpMoppCode() {}
    int getCodeSize() const { return m_data.getSize(); }
    void initialize(const CodeInfo &, const unsigned char *, int, BuildType);
    static const hkInternalClassMember Members[];
    CodeInfo m_info;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    hkEnum<BuildType, signed char> m_buildType;
};
