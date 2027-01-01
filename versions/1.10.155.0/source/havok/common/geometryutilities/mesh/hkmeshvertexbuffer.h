#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshVertexBuffer;
class hkStringBuf;
struct hkInternalClassMember;
struct hkVertexFormat;

struct hkVertexFormat {
    enum ComponentUsage {
        USAGE_NONE,
        USAGE_POSITION,
        USAGE_NORMAL,
        USAGE_COLOR,
        USAGE_TANGENT,
        USAGE_BINORMAL,
        USAGE_BLEND_MATRIX_INDEX,
        USAGE_BLEND_WEIGHTS,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
        USAGE_TEX_COORD,
        USAGE_POINT_SIZE,
        USAGE_USER,
        USAGE_LAST,
    };
    enum SharingType {
        SHARING_ALL_SHARED,
        SHARING_ALL_NOT_SHARED,
        SHARING_MIXTURE,
    };
    enum ComponentType {
        TYPE_NONE,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST,
    };
    enum HintFlags {
        FLAG_READ = 1,
        FLAG_WRITE,
        FLAG_DYNAMIC = 4,
        FLAG_NOT_SHARED = 8,
    };
    struct Element {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Element);
        bool operator==(const Element &other) const {
            return m_dataType == other.m_dataType && m_numValues == other.m_numValues && m_usage == other.m_usage && m_subUsage == other.m_subUsage &&
                   m_flags == other.m_flags;
        }

        bool operator!=(const Element &other) const { return !(*this == other); }
        void set(ComponentUsage, ComponentType, int, int, int);
        int calculateAlignedSize() const { return (calculateSize() + 3) & ~3; }
        int calculateSize() const {
            if (m_dataType.val() == 8)
                return 4;
            return hkVertexFormat::s_dataTypeToSize[m_dataType.val()] * m_numValues;
        }
        void getText(hkStringBuf &) const;
        static const hkInternalClassMember Members[];
        hkEnum<ComponentType, unsigned char> m_dataType;
        unsigned char m_numValues;
        hkEnum<ComponentUsage, unsigned char> m_usage;
        unsigned char m_subUsage;
        hkFlags<HintFlags, unsigned char> m_flags;
        unsigned char m_pad[3];
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVertexFormat);
    hkVertexFormat(const hkVertexFormat &);
    hkVertexFormat();
    hkVertexFormat(hkFinishLoadedObjectFlag) {}
    ~hkVertexFormat() {}
    bool operator==(const hkVertexFormat &) const;
    bool operator!=(const hkVertexFormat &format) const { return !(*this == format); }
    void set(const hkVertexFormat &);
    void operator=(const hkVertexFormat &);
    void clear() { m_numElements = 0; }
    void makeCanonicalOrder();
    bool isCanonicalOrder() const;
    int findElementIndex(ComponentUsage, int) const;
    int findNextSubUsage(ComponentUsage) const;
    void addElement(const Element &);
    void addElement(ComponentUsage, ComponentType, int, int);
    SharingType calculateSharingType() const;
    static const hkInternalClassMember Members[];
    static const char *const s_typeText[0];
    static const char *const s_usageText[0];
    static const unsigned char s_dataTypeToSize[0];
    Element m_elements[32];
    int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject {
public:
    enum LockResult {
        RESULT_FAILURE,
        RESULT_SUCCESS,
        RESULT_IN_USE,
    };
    struct LockedVertices {
        struct Buffer {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Buffer);
            void next();
            void *m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LockedVertices);
        int findBufferIndex(hkVertexFormat::ComponentUsage, int) const;
        LockedVertices::Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        hkBool m_isInterleaved;
    };
    enum Flags {
        ACCESS_READ = 1,
        ACCESS_WRITE,
        ACCESS_READ_WRITE,
        ACCESS_WRITE_DISCARD,
        ACCESS_ELEMENT_ARRAY = 8,
    };
    struct LockInput {
        LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(3) {}
        int m_startVertex;
        int m_numVertices;
        hkBool m_noWait;
        hkBool m_contiguousAccess;
        int m_lockFlags;
    };
    struct PartialLockInput {
        PartialLockInput() : m_numLockFlags(0) {}
        int m_numLockFlags;
        int m_elementIndices[32];
        unsigned char m_lockFlags[32];
    };
    virtual hkMeshVertexBuffer *clone() = 0;
    virtual bool isSharable() = 0;
    virtual void getVertexFormat(hkVertexFormat &) = 0;
    virtual int getNumVertices() = 0;
    virtual LockResult lock(const LockInput &, LockedVertices &) = 0;
    virtual LockResult partialLock(const LockInput &, const PartialLockInput &, LockedVertices &) = 0;
    virtual void getElementVectorArray(const LockedVertices &, int, float *) = 0;
    virtual void setElementVectorArray(const LockedVertices &, int, const float *) = 0;
    virtual void getElementIntArray(const LockedVertices &, int, int *) = 0;
    virtual void setElementIntArray(const LockedVertices &, int, const int *) = 0;
    virtual void unlock(const LockedVertices &) = 0;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMeshVertexBuffer);
    hkMeshVertexBuffer(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    hkMeshVertexBuffer() {}
    static const hkInternalClassMember Members[];
};
