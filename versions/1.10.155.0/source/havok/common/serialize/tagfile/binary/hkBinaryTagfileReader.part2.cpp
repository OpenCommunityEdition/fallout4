#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417e32a0
// `anonymous namespace'::Reader::readObjectIntoValue<hkDataObject_Value>   hkbinarytagfilereader.cpp:639
namespace f4m_1417e32b0 {
// Twin of 0x1417e3080 (Reader::readObjectIntoValue<hkDataArray::Value>, same unit): this address has no PDB name;
// it is the hkDataObject::Value instantiation of the same template (the value is an object member handle and the
// pending reference goes to the second array).
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    // vtable slots 1-22: not used here, names unknown (no Havok 2014 serialize headers)
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22();
    // slot 23 (+0xb8): store an object into the member named by the handle
    virtual void assign(const void* handle, hkDataObjectImpl* value);
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataArray_Value { public: void* m_impl; int m_index; };
class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    const void* m_handle;
    void operator=(const hkDataObject& obj) const { m_impl->assign(m_handle, obj.m_impl); }
};
class hkDataClassImpl;
class hkIArchive {
public:
    void readArrayGeneric(void*, int, int);
    unsigned char read8() {
        unsigned char byte;
        readArrayGeneric(&byte, 1, 1);
        return byte;
    }
    void* m_stream;
    char archiveState[0x10];
};
namespace {
struct PendingReferences {
    hkArray<hkDataArray_Value> m_arrayValues;
    hkArray<hkDataObject_Value> m_objectValues;
    void add(hkDataObject_Value value) { m_objectValues.pushBack(value); }
    static void* operator new(size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
class Reader {
public:
    int m_version;
    hkIArchive m_archive;
    char stringAndClassTables[0x60 - 0x20];
    hkArray<hkDataObject> m_rememberedObjects;
    hkPointerMap<int,PendingReferences*> m_pending;
    hkDataObject Reader_readObjectTopLevel(int, const hkDataClassImpl*);
    // __forceinline: the game inlines this packed-int reader into each readObjectIntoValue (as in the matched twin 0x1417e3080)
    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
    template<class Value> void readObjectIntoValue(Value value);
};
// src: inferred (no PDB name at 0x1417e32b0), twin of PC_PDB_2019 0x1417e3080
template<> void Reader::readObjectIntoValue<hkDataObject_Value>(hkDataObject_Value value) {
    if (m_version >= 2) {
        int id = readInt();
        if (id < m_rememberedObjects.getSize()) {
            value = m_rememberedObjects[id];
        } else {
            hkPointerMap<int, PendingReferences*>::Iterator where = m_pending.findOrInsertKey(id, 0);
            PendingReferences* pending = m_pending.getValue(where);
            if (!pending) {
                pending = new PendingReferences;
                m_pending.setValue(where, pending);
            }
            pending->add(value);
        }
    } else {
        hkDataObject obj = Reader_readObjectTopLevel(0, 0);
        value = obj;
    }
}
}
}   // namespace f4m_1417e32b0

// @f4 0x1417e3710
// hkLocalArray<_hkDataObject_MemberHandle const *>::hkLocalArray<_hkDataObject_MemberHandle const *>   hklocalarray.h:35
namespace f4m_1417e3720 {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 0x1417e3720
template <>
hkLocalArray<const _hkDataObject_MemberHandle*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const _hkDataObject_MemberHandle*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace f4m_1417e3720

// @f4 0x1417e3870
// `anonymous namespace'::IntReader::IntReader   hkbinarytagfilereader.cpp:56
namespace f4m_1417e3880 {
// src: PC_PDB_2019 0x1417e3880

class hkIArchive;

namespace
{
struct IntReader
{
    IntReader(hkIArchive* archive, int size);

    int m_size;
    hkIArchive* m_archive;
    const hkUint8* m_cur;
    const hkUint8* m_end;
    hkArray<hkUint8, hkContainerTempAllocator> m_buf;
};
}

IntReader::IntReader(hkIArchive* archive, int size)
    : m_size(size)
    , m_archive(archive)
{
    m_buf.setSize(size);
    m_buf.clear();
    m_cur = m_buf.begin();
    m_end = m_buf.end();

}
}   // namespace f4m_1417e3880

// @f4 0x1417e3900
// `anonymous namespace'::Reader::Reader   hkbinarytagfilereader.cpp:133
namespace f4m_1417e3910 {
extern "C" const char DAT_142c4bb83[];

class hkStreamReader;

class hkIArchive {
public:
    char pad[0x20];
    hkIArchive(hkStreamReader* sr, hkBool byteSwap);
};

struct Obj_1417e3910 {
    int m_0;
    int m_pad4;
    hkIArchive m_archive;
    void* m_28;
    void* m_30;
    hkArray<void*> m_38;
    hkArray<const char*> m_48;
    int m_58;
    int m_pad5c;
    hkArray<void*> m_60;
    hkPointerMap<const void*, int> m_70;

    Obj_1417e3910(hkStreamReader* sr, void* p);
};

Obj_1417e3910::Obj_1417e3910(hkStreamReader* sr, void* p)
    : m_0(-1)
    , m_archive(sr, false)
    , m_28(p)
    , m_30(0)
    , m_58(0)
{
    m_38.pushBack(0);
    m_48.pushBack(DAT_142c4bb83);
    m_48.pushBack(0);
    m_58 = 2;
}
}   // namespace f4m_1417e3910

// @f4 0x1417e3d70
// hkLocalArray<_hkDataObject_MemberHandle const *>::~hkLocalArray<_hkDataObject_MemberHandle const *>   hklocalarray.h:54
namespace f4m_1417e3d80 {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 0x1417e3d80
template <>
hkLocalArray<const _hkDataObject_MemberHandle*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_1417e3d80

// @f4 0x1417e4010
// `anonymous namespace'::Reader::~Reader   hkbinarytagfilereader.cpp:144
namespace f4m_1417e4020 {
// src: PC_PDB_2019 0x1417e4020

class hkStreamReader;

// Reads primitive values from a stream.
class hkIArchive : public hkReferencedObject
{
public:
    virtual ~hkIArchive();

    hkStreamReader* m_streamReader;
};

namespace
{
    class Reader
    {
    public:
        ~Reader();

        void* m_layout;
        hkIArchive m_archive;
        void* m_stringStart;
        int m_stringCount;
        int m_version;
        void* m_reserved30;
        hkArray<char*> m_strings;
        hkArray<char*> m_allocations;
        int m_numPreallocated;
        hkArray<void*> m_classes;
        hkMap<hkUint64, hkUint64> m_remap;
    };

    Reader::~Reader()
    {
        for (int i = m_numPreallocated; i < m_allocations.getSize(); ++i)
        {
            hkDeallocate(m_allocations[i]);
        }
    }
}
}   // namespace f4m_1417e4020

// @f4 0x1417e4730
// `anonymous namespace'::Reader::_readArrayInts   hkbinarytagfilereader.cpp:323
namespace f4m_1417e4740 {
class hkIArchive
{
public:
    virtual ~hkIArchive();
};
struct hkDataArrayImpl;

class hkDataArray
{
public:
    hkDataArrayImpl* m_impl;
};

namespace {

class IntReader
{
public:
    IntReader(hkIArchive* pArchive, int iSize)
        : m_iSize(iSize), m_pArchive(pArchive)
    {
        m_aBuffer.reserveExactly(iSize);
        m_aBuffer.clear();
        m_pCur = m_aBuffer.begin();
        m_pEnd = m_aBuffer.begin();
    }

    int m_iSize;
    hkIArchive* m_pArchive;
    hkUint8* m_pCur;
    hkUint8* m_pEnd;
    hkArray<hkUint8, hkContainerTempAllocator> m_aBuffer;
};

}

// `anonymous namespace'::IntReader::readArray, src: PC_PDB_2019 0x1417e5ca0
void IntReader_readArray(IntReader* pReader, hkDataArray& arr);

namespace {

class Reader
{
public:
    void _readArrayInts(hkDataArray& arr, int size);

    void* m_pUnknown00;   // meaning unknown
    hkIArchive m_archive;
};

// src: PC_PDB_2019 0x1417e4740
void Reader::_readArrayInts(hkDataArray& arr, int size)
{
    if (size > 0)
    {
        IntReader reader(&m_archive, size);
        IntReader_readArray(&reader, arr);
    }
}

}
}   // namespace f4m_1417e4740

// @f4 0x1417e5e80
// `anonymous namespace'::Reader::readBinaryValue   hkbinarytagfilereader.cpp:525
namespace f4m_1417e5e90 {
class hkDataClassImpl;
struct _hkDataObject_MemberHandle;

int hkTypeManager_Type_getTupleSize(const void* type);
const char* hkTypeManager_Type_getTypeName(const void* type);

struct hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_VOID,
        SUB_TYPE_INVALID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE
    };

    struct Type
    {
        SubType m_subType;
        Type* m_parent;
        int m_size;

        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        bool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        bool isVec() const
        {
            return m_subType == SUB_TYPE_TUPLE && m_parent->m_subType == SUB_TYPE_REAL &&
                   ((m_size - 4) & ~0xc) == 0;
        }
    };

    Type* addClass(const char* name);
    Type* makeArray(Type* parent);
};

struct hkBinaryTagfile
{
    enum TagType
    {
        TAG_NONE,
        TAG_FILE_INFO,
        TAG_METADATA,
        TAG_OBJECT
    };
};

struct hkIArchive
{
    void* m_vtable;
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    void* m_streamReader;
    bool m_byteSwap;

    void readArrayGeneric(void* buf, int elemSize, int numElems);

    unsigned char read8u()
    {
        unsigned char u;
        readArrayGeneric(&u, 1, 1);
        return u;
    }

    float readFloat32()
    {
        float f;
        readArrayGeneric(&f, 4, 1);
        return f;
    }
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void addExternalReference()
    {
        ++m_count;
        ++m_externalCount;
    }

    void removeExternalReference()
    {
        --m_count;
        if (--m_externalCount == 0)
        {
            delete this;
        }
    }

    unsigned short m_count;
    int m_externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void unk08() = 0;
    virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle) = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void assignInt64(const _hkDataObject_MemberHandle* handle, __int64 valueIn) = 0;
    virtual void assignInt(const _hkDataObject_MemberHandle* handle, int valueIn) = 0;
    virtual void assignVec(const _hkDataObject_MemberHandle* handle, const float* r, int nreal) = 0;
    virtual void unk98() = 0;
    virtual void assignReal(const _hkDataObject_MemberHandle* handle, float r) = 0;
    virtual void assignString(const _hkDataObject_MemberHandle* handle, const char* s) = 0;
    virtual void unkB0() = 0;
    virtual void assignObject(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* obj) = 0;
};

class hkDataObject
{
public:
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

class hkDataArray
{
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    void setSize(int size) { m_impl->setSize(size); }

    hkDataArrayImpl* m_impl;
};

struct hkDataClass_MemberInfo
{
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataObject_Value
{
public:
    hkDataArray asArray() const { return m_impl->asArray(m_handle); }
    hkTypeManager::Type* getType() const;

    void operator=(int i) { m_impl->assignInt(m_handle, i); }
    void operator=(__int64 i) { m_impl->assignInt64(m_handle, i); }
    void operator=(float r) { m_impl->assignReal(m_handle, r); }
    void operator=(const char* s) { m_impl->assignString(m_handle, s); }
    void operator=(const hkDataObject& o) { m_impl->assignObject(m_handle, o.m_impl); }
    void setVec(const float* r, int nreal) { m_impl->assignVec(m_handle, r, nreal); }

    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataWorld
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, const _hkDataObject_MemberHandle* handle,
                                      const hkDataClass_MemberInfo& minfo) = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual hkDataClassImpl* findClass(const char* name) = 0;
    virtual void unk58() = 0;
    virtual hkTypeManager& getTypeManager() = 0;
};

namespace
{
class Reader
{
public:
    __forceinline int readInt()
    {
        unsigned char b = m_ar.read8u();
        int neg = b & 1;
        unsigned int u = (b >> 1) & ~0x40;
        int shift = 6;
        while (b & 0x80)
        {
            b = m_ar.read8u();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        return neg ? -int(u) : int(u);
    }

    __forceinline __int64 readInt64()
    {
        unsigned char b = m_ar.read8u();
        int neg = b & 1;
        unsigned __int64 u = (unsigned __int64(b) >> 1) & ~0x40ULL;
        int shift = 6;
        while (b & 0x80)
        {
            b = m_ar.read8u();
            u |= (unsigned __int64(b) & ~0x80ULL) << shift;
            shift += 7;
        }
        return neg ? -__int64(u) : __int64(u);
    }

    float readFloat();
    const char* readString();
    void _readArrayItems(hkDataArray& arr, int nelem);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType tag, const hkDataClassImpl* klass);
    template <typename Value> void readObjectIntoValue(Value value);
    void readBinaryValue(hkDataObject_Value value, const hkDataClass_MemberInfo& minfo);

    int m_fileVersion;
    hkIArchive m_ar;
    hkDataWorld* m_world;
    void* m_unk30;
    hkDataClassImpl** m_classes;
};
}

// Q14: stand-in body; it only reads the array handle, like the original.
void Reader::_readArrayItems(hkDataArray& arr, int nelem)
{
    for (int i = 0; i < nelem; i++)
    {
        arr.m_impl->setSize(readInt());
    }
}

// src: PC_PDB_2019 0x1417e5e90
void Reader::readBinaryValue(hkDataObject_Value value, const hkDataClass_MemberInfo& minfo)
{
    hkDataObject obj(value.m_impl);
    hkTypeManager::Type* type = minfo.m_type;

    if (type->isTuple() && !type->isVec())
    {
        hkDataArray arr = value.asArray();
        _readArrayItems(arr, hkTypeManager_Type_getTupleSize(type));
    }
    else if (type->isArray())
    {
        hkTypeManager& typeManager = m_world->getTypeManager();
        hkDataClass_MemberInfo _minfo = minfo;
        int asize = readInt();
        hkTypeManager::Type* valueType = value.getType();
        if (valueType->getParent()->isClass() && hkTypeManager_Type_getTypeName(valueType->getParent()) == 0)
        {
            int classIndex = readInt();
            _minfo.m_type = typeManager.makeArray(typeManager.addClass(m_classes[classIndex]->getName()));
        }
        hkDataArray arr = m_world->newArray(obj, value.m_handle, _minfo);
        arr.setSize(asize);
        _readArrayItems(arr, asize);
    }
    else
    {
        switch (type->getSubType())
        {
            case hkTypeManager::SUB_TYPE_BYTE:
            {
                value = int(m_ar.read8u());
                break;
            }
            case hkTypeManager::SUB_TYPE_INT:
            {
                value = readInt64();
                break;
            }
            case hkTypeManager::SUB_TYPE_REAL:
            {
                value = readFloat();
                break;
            }
            case hkTypeManager::SUB_TYPE_TUPLE:
            {
                if (type->isVec())
                {
                    float r[16];
                    int nreal = hkTypeManager_Type_getTupleSize(type);
                    for (int i = 0; i < nreal; i++)
                    {
                        r[i] = m_ar.readFloat32();
                    }
                    value.setVec(r, nreal);
                }
                break;
            }
            case hkTypeManager::SUB_TYPE_CLASS:
            {
                if (m_fileVersion >= 2)
                {
                    value = readObjectTopLevel(hkBinaryTagfile::TAG_OBJECT,
                                               m_world->findClass(hkTypeManager_Type_getTypeName(type)));
                    break;
                }
            }
            case hkTypeManager::SUB_TYPE_POINTER:
            {
                readObjectIntoValue(value);
                break;
            }
            case hkTypeManager::SUB_TYPE_CSTRING:
            {
                value = readString();
                break;
            }
            default:
            {
                break;
            }
        }
    }
}
}   // namespace f4m_1417e5e90

// @f4 0x1417e6510
// `anonymous namespace'::Reader::readClass   hkbinarytagfilereader.cpp:749
namespace f4m_1417e6520 {
struct hkLegacyType {
    // Relevant numeric codes are inferred from the serialized member dispatch.
    enum Type { TYPE_CLASS = 8, TYPE_STRUCT = 9, TYPE_TUPLE = 32 };
};
class hkTypeManager {
  public:
    struct Type;
    Type *getType(hkLegacyType::Type type, const char *className, int tupleSize);
};
class hkDataWorld;
class hkDataArrayImpl;
class hkDataObject;
class hkDataObjectImpl;
struct hkDataObject_Handle;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;

// src: PC_PDB_2019 hkDataRefCounted
class hkDataRefCounted {
  public:
    virtual ~hkDataRefCounted();
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};
// src: PC_PDB_2019 hkDataClassImpl
class hkDataClassImpl : public hkDataRefCounted {
  public:
    virtual hkDataWorld *getWorld() const = 0;
    virtual const char *getName() const = 0;
};
// src: PC_PDB_2019 hkDataClass::Cinfo
class hkDataClass {
  public:
    struct Cinfo {
        struct Member {
            const char *name;
            hkTypeManager::Type *type;
            const void *valuePtr;
        };
        const char *name;
        int version;
        const char *parent;
        hkArray<Member> members;
    };
};
// src: PC_PDB_2019 hkDataWorld
// The virtual prefix is corroborated by the dictionary world's table.
class hkDataWorld : public hkReferencedObject {
  public:
    enum DataWorldType { WORLD_NATIVE = 0, WORLD_DICTIONARY = 1 };
    virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &cinfo) = 0;
    virtual hkDataObjectImpl *newObject(const hkDataClass &klass,
                                        bool createdDuringPatching) const = 0;
    virtual hkDataArrayImpl *newArray(hkDataObject &owner, const _hkDataObject_MemberHandle *handle,
                                      const hkDataClass_MemberInfo &info) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void
    findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &classes) const = 0;
    virtual hkDataClassImpl *findClass(const char *name) const = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &handle) const = 0;
    virtual hkTypeManager &getTypeManager() = 0;
};
class hkStreamReader;
// src: PC_PDB_2019 hkIArchive
class hkIArchive : public hkReferencedObject {
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;

  public:
    void readArrayGeneric(void *buffer, int elementSize, int count);
    char read8() {
        char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }
};

// The original Reader has translation-unit-local linkage. Its string reader's address is stable.
extern "C" const char *Reader_readString(void *reader);
namespace {
// src: PC_PDB_2019 0x1417e6520
class Reader {
    // Field names are inferred where the anonymous class has no recorded layout.
    void *m_readerState;
    hkIArchive m_archive;
    hkDataWorld *m_world;
    void *m_unmodeledState;
    hkArray<hkDataClassImpl *> m_classes;

  public:
    hkResult readClass();
};

// src: PC_PDB_2019 0x1417e6520
hkResult Reader::readClass() {
    hkDataClass::Cinfo cinfo;
    cinfo.name = Reader_readString(this);
    {
        unsigned char firstByte;
        unsigned char nextByte;
        m_archive.readArrayGeneric(&firstByte, 1, 1);
        unsigned char byte = firstByte;
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            m_archive.readArrayGeneric(&nextByte, 1, 1);
            byte = nextByte;
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        cinfo.version =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
    }
    if (m_world->getType() == hkDataWorld::WORLD_NATIVE)
        return HK_FAILURE;

    int parentIndex;
    {
        unsigned char byte = static_cast<unsigned char>(m_archive.read8());
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            byte = static_cast<unsigned char>(m_archive.read8());
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        parentIndex =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
    }
    cinfo.parent =
        parentIndex >= 0 && m_classes[parentIndex] ? m_classes[parentIndex]->getName() : 0;
    int memberCount;
    {
        unsigned char firstByte;
        unsigned char nextByte;
        m_archive.readArrayGeneric(&firstByte, 1, 1);
        unsigned char byte = firstByte;
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            m_archive.readArrayGeneric(&nextByte, 1, 1);
            byte = nextByte;
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        memberCount =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
        cinfo.members.setSize(memberCount);
    }
    for (int i = 0; i < cinfo.members.getSize(); ++i) {
        hkDataClass::Cinfo::Member &member = cinfo.members[i];
        member.name = Reader_readString(this);
        hkLegacyType::Type type;
        {
            unsigned char byte = static_cast<unsigned char>(m_archive.read8());
            int negative = byte & 1;
            unsigned int value = (byte & ~0x80U) >> 1;
            int shift = 6;
            while (byte & 0x80U) {
                byte = static_cast<unsigned char>(m_archive.read8());
                value |= (byte & ~0x80U) << shift;
                shift += 7;
            }
            type = static_cast<hkLegacyType::Type>(negative ? -static_cast<int>(value)
                                                            : static_cast<int>(value));
        }
        int tupleSize;
        if (type & hkLegacyType::TYPE_TUPLE) {
            unsigned char byte = static_cast<unsigned char>(m_archive.read8());
            int negative = byte & 1;
            unsigned int value = (byte & ~0x80U) >> 1;
            int shift = 6;
            while (byte & 0x80U) {
                byte = static_cast<unsigned char>(m_archive.read8());
                value |= (byte & ~0x80U) << shift;
                shift += 7;
            }
            if (negative)
                value = static_cast<unsigned int>(-static_cast<int>(value));
            tupleSize = static_cast<int>(value);
        } else
            tupleSize = 0;
        const char *className;
        int baseType = type & 15;
        if (baseType == hkLegacyType::TYPE_CLASS || baseType == hkLegacyType::TYPE_STRUCT) {
            className = Reader_readString(this);
            if (className)
                m_world->findClass(className);
        } else {
            className = 0;
        }
        member.type = m_world->getTypeManager().getType(type, className, tupleSize);
    }
    m_classes.pushBack(m_world->newClass(cinfo));
    return HK_SUCCESS;
}
} // namespace
static_assert(sizeof(hkIArchive) == 32, "archive layout");
static_assert(sizeof(hkDataClass::Cinfo) == 40, "class description layout");
static_assert(sizeof(hkDataClass::Cinfo::Member) == 24, "member layout");
}   // namespace f4m_1417e6520

// @f4 0x1417e6f90
// `anonymous namespace'::Reader::readObjectTopLevel   hkbinarytagfilereader.cpp:673
namespace f4m_1417e6fa0 {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};

class hkDataClassImpl;
class hkDataRefCounted {
  public:
    virtual ~hkDataRefCounted();
    union {
        mutable hkUint32 m_memSizeAndExternalCount;
        struct {
            mutable hkUint16 m_externalCount, m_memSize;
        };
    };
    mutable int m_count;
    void addReference() const { ++m_count; }
    void removeReference() const {
        if (!--m_count)
            delete this;
    }
    void addExternalReference() const {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const {
        --m_externalCount;
        removeReference();
    }
};
class hkDataClass {
public:
    struct Cinfo;
    const hkDataClassImpl* m_impl;
};
class hkTypeManager {
public:
    struct Type;
};
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataWorld : public hkReferencedObject {
public:
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo&);
    virtual hkDataObjectImpl* newObject(const hkDataClass&, bool) const;
};
class hkDataClassImpl : public hkDataRefCounted {
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual hkDataWorld* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual hkBool isSuperClass(const hkDataClassImpl*) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int, MemberInfo&) const;
    virtual int getDeclaredMemberIndexByName(const char*) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int, MemberInfo&) const;
    virtual int getMemberIndexByName(const char*) const;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>&) const;
};
struct hkDataObject_Handle;
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* MemberHandle;

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle)
        : m_impl(impl), m_handle(handle) {}
};
class hkDataObjectImpl : public hkDataRefCounted {
public:
  virtual ~hkDataObjectImpl();
  virtual hkDataObject_Handle getHandle() const;
  virtual const hkDataClassImpl *getClass() const = 0;
  virtual hkDataObject_Value accessByName(const char *);
  virtual unsigned hasMember(const char *) const;
  virtual int getMemberIterator() const;
  virtual unsigned isValid(int) const;
  virtual int getNextMember(int) const;
  virtual const char *getMemberName(int) const;
  virtual const hkDataObject_Value getMemberValue(int) const;
  virtual hkDataArrayImpl *asArray(MemberHandle) = 0;
  virtual const char *asString(MemberHandle) = 0;
  virtual hkInt64 asInt(MemberHandle) = 0;
  virtual hkDataObjectImpl *asObject(MemberHandle) = 0;
  virtual const float *asVec(MemberHandle, int) = 0;
  virtual float asReal(MemberHandle) = 0;
  virtual void assign(MemberHandle, const hkDataObject_Value&);
  virtual void assign(MemberHandle, hkDataObjectImpl *);
  virtual void assign(MemberHandle, hkDataArrayImpl *);
  virtual void assign(MemberHandle, const char *);
  virtual void assign(MemberHandle, float);
  virtual void assign(MemberHandle, hkHalf);
  virtual void assign(MemberHandle, const float *, int);
  virtual void assign(MemberHandle, int);
  virtual void assign(MemberHandle, hkInt64);
  virtual void getMemberInfo(MemberHandle, hkDataClass_MemberInfo&);
  virtual hkBool32 isSet(MemberHandle);
  virtual hkBool32 createdDuringPatching() const;
  virtual void destroy();
  virtual void destroyMember(const char*);
  virtual void getAllMemberHandles(hkArrayBase<MemberHandle>&) const;
};
class hkDataObject {
  public:
    hkDataObjectImpl *m_impl;
    hkDataObject(hkDataObjectImpl *impl = 0) : m_impl(impl) {
        if (impl)
            impl->addExternalReference();
    }
    hkDataObject(const hkDataObject &obj) : m_impl(obj.m_impl) {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject() {
        if (m_impl)
            m_impl->removeExternalReference();
    }
};

class hkStreamReader;
class hkIArchive : public hkReferencedObject {
  hkStreamReader *m_streamReader;
  hkBool m_byteSwap;

public:
  void readArrayGeneric(void *, int, int);
  unsigned char read8() {
    unsigned char byte;
    readArrayGeneric(&byte, 1, 1);
    return byte;
  }
};
namespace hkBinaryTagfile {
enum TagType {
    TAG_INVALID = -1,
    TAG_FILE_INFO = 1,
    TAG_METADATA,
    TAG_OBJECT,
    TAG_OBJECT_REMEMBER,
    TAG_OBJECT_BACKREF,
    TAG_OBJECT_NULL,
    TAG_FILE_END
};
}

class hkStridedBasicArray;
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray&);
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl* swizzleObjectMember(const char*) const;
    virtual const float* asVec(int) const;
    virtual void setVec(int, const float*);
    virtual const char* asString(int) const;
    virtual void setString(int, const char*);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual hkInt64 asInt64(int) const;
    virtual void setInt64(int, hkInt64);
    virtual hkDataObjectImpl* asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl*);
};
class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
};
extern const char DAT_142dc9c78[], DAT_142dc9ca8[];
namespace {
class Reader {
public:
    class ForwardReferences {
    public:
        hkArray<hkDataArray_Value> m_arrayValues;
        hkArray<hkDataObject_Value> m_objectValues;
        ~ForwardReferences();
        static __forceinline void operator delete(void* memory) {
            hkMemoryRouter::getInstance().heap().blockFree(memory, sizeof(ForwardReferences));
        }
    };

    int m_version;
    hkIArchive m_archive;
    hkDataWorld* m_world;
    int m_headerFlags;
    hkArray<hkDataClassImpl*> m_classes;
    hkArray<char*> m_strings;
    int m_numPreviousStrings;
    hkArray<hkDataObjectImpl*> m_rememberedObjects;
    hkPointerMap<int, ForwardReferences*> m_pending;

    void readBitfield(int, hkLocalArray<hkUint8>&);
    void readBinaryValue(hkDataObject_Value, const hkDataClass_MemberInfo&);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType, const hkDataClassImpl*);

    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        if (negative)
            magnitude = 0u - magnitude;
        return static_cast<int>(magnitude);
    }
};

}

// The pending list and the object arrive as separate pointers, with the list first.
// @f4-second-body 0x1417e5560
void Reader_ForwardReferences_assign(Reader::ForwardReferences* pending, hkDataObject& object) {
    for (int i = 0; i < pending->m_arrayValues.getSize(); ++i) {
        hkDataArray_Value& entry = pending->m_arrayValues[i];
        entry.m_impl->setObject(entry.m_index, object.m_impl);
    }
    for (int i = 0; i < pending->m_objectValues.getSize(); ++i) {
        hkDataObject_Value& entry = pending->m_objectValues[i];
        entry.m_impl->assign(entry.m_handle, object.m_impl);
    }
}

namespace {
// src: PC_PDB_2019 0x1417e6fa0
hkDataObject Reader::readObjectTopLevel(hkBinaryTagfile::TagType objectTag,
                                        const hkDataClassImpl* klassImpl) {
    using namespace hkBinaryTagfile;
    if (!objectTag)
        objectTag = static_cast<TagType>(readInt());
    if (objectTag == TAG_OBJECT_BACKREF)
        return m_rememberedObjects[readInt()];
    if (objectTag == TAG_OBJECT_NULL)
        return hkDataObject();

    if (!klassImpl)
        klassImpl = m_classes[readInt()];
    hkDataClass klass = {klassImpl};
    int numMembers = klassImpl->getNumMembers();
    // The table stores a borrowed reference. The returned object owns the external reference.
    struct ObjectRef { hkDataObjectImpl* m_impl; };
    const ObjectRef created = {m_world->newObject(klass, false)};
    hkDataObject object(created.m_impl);
    switch (objectTag) {
    case TAG_OBJECT:
        break;
    case TAG_OBJECT_REMEMBER: {
        int index = m_rememberedObjects.getSize();
        m_rememberedObjects.pushBack(created.m_impl);
        hkPointerMap<int, ForwardReferences*>::Iterator it = m_pending.findKey(index);
        if (m_pending.isValid(it)) {
            ForwardReferences* pending = m_pending.getValue(it);
            Reader_ForwardReferences_assign(pending, object);
            delete pending;
            m_pending.remove(it);
        }
        break;
    }
    default: {
        char message[512];
        hkErrStream error(message, sizeof(message));
        error << DAT_142dc9ca8;
        if (hkError::messageError(0x484994d5, message, DAT_142dc9c78, 716))
            __debugbreak();
        break;
    }
    }

    hkLocalArray<hkUint8> present(128);
    readBitfield(numMembers, present);
    hkLocalArray<hkDataClass_MemberInfo> members(numMembers);
    members.setSizeUnchecked(numMembers);
    klass.m_impl->getAllMemberInfo(members);
    hkLocalArray<MemberHandle> handles(numMembers);
    handles.setSizeUnchecked(numMembers);
    object.m_impl->getAllMemberHandles(handles);
    for (int i = 0; i < numMembers; ++i) {
        if (present[i])
            readBinaryValue(hkDataObject_Value(object.m_impl, handles[i]), members[i]);
    }
    return object;
}
}
}   // namespace f4m_1417e6fa0
