#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        bool operator==(const hkVertexFormat::Element &) const;
        bool operator!=(const hkVertexFormat::Element &) const;
        void set(hkVertexFormat::ComponentUsage, hkVertexFormat::ComponentType, int, int, int);
        int calculateAlignedSize() const;
        int calculateSize() const;
        void getText(hkStringBuf &) const;
        static const hkInternalClassMember Members[0];
        hkEnum<hkVertexFormat::ComponentType, unsigned char> m_dataType;  // 0x0
        unsigned char m_numValues;  // 0x1
        hkEnum<hkVertexFormat::ComponentUsage, unsigned char> m_usage;  // 0x2
        unsigned char m_subUsage;  // 0x3
        hkFlags<hkVertexFormat::HintFlags, unsigned char> m_flags;  // 0x4
        unsigned char m_pad[3];  // 0x5
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVertexFormat(const hkVertexFormat &);
    hkVertexFormat();
    hkVertexFormat(hkFinishLoadedObjectFlag);
    ~hkVertexFormat();
    bool operator==(const hkVertexFormat &) const;
    bool operator!=(const hkVertexFormat &) const;
    void set(const hkVertexFormat &);
    void operator=(const hkVertexFormat &);
    void clear();
    void makeCanonicalOrder();
    bool isCanonicalOrder() const;
    int findElementIndex(hkVertexFormat::ComponentUsage, int) const;
    int findNextSubUsage(hkVertexFormat::ComponentUsage) const;
    void addElement(const hkVertexFormat::Element &);
    void addElement(hkVertexFormat::ComponentUsage, hkVertexFormat::ComponentType, int, int);
    hkVertexFormat::SharingType calculateSharingType() const;
    static const hkInternalClassMember Members[0];
    static const char * const s_typeText[0];
    static const char * const s_usageText[0];
    static const unsigned char s_dataTypeToSize[0];
    hkVertexFormat::Element m_elements[32];  // 0x0
    int m_numElements;  // 0x100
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
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            void next();
            void * m_start;  // 0x0
            int m_stride;  // 0x8
            hkVertexFormat::Element m_element;  // 0xc
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int findBufferIndex(hkVertexFormat::ComponentUsage, int) const;
        hkMeshVertexBuffer::LockedVertices::Buffer m_buffers[32];  // 0x0
        int m_numBuffers;  // 0x300
        int m_numVertices;  // 0x304
        hkBool m_isInterleaved;  // 0x308
    };
    enum Flags {
        ACCESS_READ = 1,
        ACCESS_WRITE,
        ACCESS_READ_WRITE,
        ACCESS_WRITE_DISCARD,
        ACCESS_ELEMENT_ARRAY = 8,
    };
    struct LockInput {
        LockInput();
        int m_startVertex;  // 0x0
        int m_numVertices;  // 0x4
        hkBool m_noWait;  // 0x8
        hkBool m_contiguousAccess;  // 0x9
        int m_lockFlags;  // 0xc
    };
    struct PartialLockInput {
        PartialLockInput();
        int m_numLockFlags;  // 0x0
        int m_elementIndices[32];  // 0x4
        unsigned char m_lockFlags[32];  // 0x84
    };
    virtual hkMeshVertexBuffer * clone() = 0;
    virtual bool isSharable() = 0;
    virtual void getVertexFormat(hkVertexFormat &) = 0;
    virtual int getNumVertices() = 0;
    virtual hkMeshVertexBuffer::LockResult lock(const hkMeshVertexBuffer::LockInput &, hkMeshVertexBuffer::LockedVertices &) = 0;
    virtual hkMeshVertexBuffer::LockResult partialLock(const hkMeshVertexBuffer::LockInput &, const hkMeshVertexBuffer::PartialLockInput &, hkMeshVertexBuffer::LockedVertices &) = 0;
    virtual void getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, float *) = 0;
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, const float *) = 0;
    virtual void getElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, int *) = 0;
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, const int *) = 0;
    virtual void unlock(const hkMeshVertexBuffer::LockedVertices &) = 0;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMeshVertexBuffer(hkFinishLoadedObjectFlag);
    hkMeshVertexBuffer();
    static const hkInternalClassMember Members[0];
};
