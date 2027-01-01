#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x141b9a660
// BSGeometrySegmentFlagData::SetSegmentBoneName   bsgeometrysegmentdata.cpp:1181
namespace f4m_141b9a670 {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
private:
    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K key) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator
{
    uintptr_t allocationState;
    E* pTable;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef H hasher;
    typedef A allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    struct AlwaysMatchExtractValueFunctor
    {
        value_type* pOut;
    };
    struct NoOpPreviousValueFunctor
    {
    };

    unsigned int tableState;
    unsigned int capacity;
    unsigned int free;
    unsigned int lastFree;
    entry_type* sentinel;

    template <class F>
    bool ConditionalRemoveAt(entry_type* table, unsigned int hash, const key_type& key, F& functor);
    template <class F>
    bool SetAt(entry_type* table, unsigned int hash, const key_type& key, const value_type& value, F& functor);
};

template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::allocator_type
{
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    __forceinline bool Remove(const key_type& key, value_type& out, key_type hashInput)
    {
        typename Traits::hasher hashKey;
        const unsigned int hash = hashKey(hashInput);
        typename kernel_type::AlwaysMatchExtractValueFunctor functor;
        functor.pOut = &out;
        return this->ConditionalRemoveAt(this->pTable, hash, key, functor);
    }
    __forceinline void Insert(const key_type& key, const value_type& value, key_type hashInput)
    {
        typename Traits::hasher hashKey;
        const unsigned int hash = hashKey(hashInput);
        typename kernel_type::NoOpPreviousValueFunctor functor;
        while (!kernel_type::SetAt(this->pTable, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

typedef BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> SegEntry;
typedef BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SegEntry>, 8> SegTraits;

struct SegmentHashMap
{
    uintptr_t mapState;
    BSTScatterTableBase<SegTraits> table;
};

class BSGeometrySegmentFlagData
{
public:
    SegmentHashMap SegmentDeltas;
    BSFixedString BaseBoneName;
    void SetSegmentBoneName(unsigned int aSegmentID, const BSFixedString& arBoneName);
};

// src: PC_PDB_2019 0x141b9a670
void BSGeometrySegmentFlagData::SetSegmentBoneName(unsigned int aSegmentID, const BSFixedString& arBoneName)
{
    const unsigned int hashInput = aSegmentID;
    BSFixedString mappedBoneName;
    if (arBoneName == BaseBoneName)
        SegmentDeltas.table.Remove(aSegmentID, mappedBoneName, hashInput);
    else
        SegmentDeltas.table.Insert(aSegmentID, arBoneName, hashInput);
}
}   // namespace f4m_141b9a670

// @f4 0x141b9a760
// BSGeometrySegmentFlagData::GetSegmentBoneName   bsgeometrysegmentdata.cpp:1197
namespace f4m_141b9a770 {
// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    const char* QString() const;

    const char* pData;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiSeed);
}

// src: PC_PDB_2019 BSTHashMap
template <class TKey, class TValue>
class BSTScatterTable
{
public:
    struct Entry
    {
        TKey key;
        uint32_t pad04;
        TValue value;
        Entry* next;
    };

    const Entry* GetEntryAt(unsigned int auiHash) const
    {
        if (!pEntries) {
            return 0;
        }
        return &pEntries[auiHash & (uiCapacity - 1)];
    }

    const Entry* FindEntry(const TKey& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        const Entry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->next) {
            do {
                if (pEntry->key == arKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != pSentinel);
        }
        return pFound;
    }

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        const Entry* pFound = FindEntry(arKey);
        bool bFound = (pFound != 0);
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

// src: PC_PDB_2019 BSGeometrySegmentFlagData
class BSGeometrySegmentFlagData
{
public:
    const char* GetSegmentBoneName(unsigned int aSegmentID) const;

private:
    BSTScatterTable<unsigned int, BSFixedString> SegmentDeltas;
    BSFixedString BaseBoneName;
};

// src: PC_PDB_2019 0x141b9a770
const char* BSGeometrySegmentFlagData::GetSegmentBoneName(unsigned int aSegmentID) const
{
    const char* pResult = BaseBoneName.QString();
    BSFixedString mappedBoneName;
    if (SegmentDeltas.GetAt(aSegmentID, mappedBoneName)) {
        pResult = mappedBoneName.QString();
    }
    return pResult;
}
}   // namespace f4m_141b9a770

// @f4 0x141b9b3b0
// BSGeometrySegmentSharedData::LoadBinary   bsgeometrysegmentdata.cpp:1602
namespace f4m_141b9b3c0 {
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsValid() const;
  virtual void Seek(int);
  virtual size_t GetPosition() const;
  struct BufferInfo;
  virtual void GetBufferInfo(BufferInfo &);
  virtual size_t DoRead(void *, size_t);
  size_t m_uiAbsoluteCurrentPos;
  void Read(void *dest, size_t bytes) { m_uiAbsoluteCurrentPos += DoRead(dest, bytes); }
};
class NiStream {
public:
  virtual ~NiStream();
  unsigned uiUserVersion;
  char streamState[0x398 - 12];
  NiBinaryStream *m_pkIstr;
  template <class T> void Read(T *dest, unsigned n) { m_pkIstr->Read(dest, n * sizeof(T)); }
  template <class T> void Read(T &dest) { m_pkIstr->Read(&dest, sizeof(T)); }
};
class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
  struct PerSegmentSharedData {
    unsigned uiUserIndex, uiBoneID;
    float fValidCutOffsets[8];
  };
  BSFixedString SSFFileName;
  unsigned uiNumSegments, uiTotalNumSegments;
  unsigned *pSegmentStarts;
  PerSegmentSharedData *pPerSegmentSharedData;
  void LoadBinary(NiStream &);
};

// src: PC_PDB_2019 0x141b9b3c0
void BSGeometrySegmentSharedData::LoadBinary(NiStream &kStream) {
  PerSegmentSharedData *const &segments = pPerSegmentSharedData;
  kStream.Read(uiNumSegments);
  kStream.Read(uiTotalNumSegments);
  if (kStream.uiUserVersion >= 127) {
    kStream.Read(pSegmentStarts, uiNumSegments);
    for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
      unsigned uiuserIndex, uiBoneID;
      kStream.Read(uiuserIndex);
      kStream.Read(uiBoneID);
      segments[i].uiUserIndex = uiuserIndex;
      segments[i].uiBoneID = uiBoneID;
      unsigned numValidCutOffsets;
      kStream.Read(numValidCutOffsets);
      for (unsigned j = 0; j < numValidCutOffsets; ++j) {
        float fcutoffset;
        kStream.Read(fcutoffset);
        segments[i].fValidCutOffsets[j] = fcutoffset;
      }
    }
  } else if (kStream.uiUserVersion >= 116) {
    kStream.Read(pSegmentStarts, uiNumSegments);
    for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
      unsigned uiuserIndex, uiBoneID;
      kStream.Read(uiuserIndex);
      kStream.Read(uiBoneID);
      pPerSegmentSharedData[i].uiUserIndex = uiuserIndex;
      pPerSegmentSharedData[i].uiBoneID = uiBoneID;
      for (unsigned j = 0; j < 8; ++j)
        pPerSegmentSharedData[i].fValidCutOffsets[j] = FLT_MAX;
    }
  } else {
    for (unsigned i = 0; i < uiNumSegments; ++i) {
      float fposX, fposY, fposZ, fdirX, fdirY, fdirZ;
      kStream.Read(pSegmentStarts[i]);
      kStream.Read(fposX);
      kStream.Read(fposY);
      kStream.Read(fposZ);
      kStream.Read(fdirX);
      kStream.Read(fdirY);
      kStream.Read(fdirZ);
    }
    if (kStream.uiUserVersion >= 114) {
      for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
        unsigned uiuserIndex;
        float frangeStart, frangeEnd;
        kStream.Read(uiuserIndex);
        kStream.Read(frangeStart);
        kStream.Read(frangeEnd);
        pPerSegmentSharedData[i].uiUserIndex = uiuserIndex;
        pPerSegmentSharedData[i].uiBoneID = ~0u;
      }
    } else {
      for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
        float frangeStart, frangeEnd;
        kStream.Read(frangeStart);
        kStream.Read(frangeEnd);
      }
      for (unsigned i = 0; i < uiNumSegments; ++i) {
        const unsigned first = pSegmentStarts[i];
        unsigned start = first + 1;
        unsigned end = i < uiNumSegments - 1 ? pSegmentStarts[i + 1] : uiTotalNumSegments;
        pPerSegmentSharedData[first].uiUserIndex = i;
        pPerSegmentSharedData[first].uiBoneID = ~0u;
        for (unsigned j = start; j < end; ++j) {
          pPerSegmentSharedData[j].uiUserIndex = j - start;
          pPerSegmentSharedData[j].uiBoneID = ~0u;
        }
      }
    }
  }
  if (kStream.uiUserVersion >= 130) {
    unsigned short nameLength = 0;
    kStream.Read(nameLength);
    if (nameLength) {
      MemoryManager::AutoScrapBuffer buf(nameLength + 1, 8);
      char *name = static_cast<char *>(buf.pPtr);
      kStream.Read(name, nameLength);
      name[nameLength] = 0;
      SSFFileName << name;
    }
  }
}
}   // namespace f4m_141b9b3c0

// @f4 0x141b9b9c0
// BSGeometrySegmentSharedData::LoadSSF   bsgeometrysegmentdata.cpp:1514
namespace f4m_141b9b9d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}


namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    template <class T> struct char_traits {};

    template <class T>
    class allocator
    {
    public:
        void deallocate(T* ptr, size_t) { ::operator delete(ptr); }
        void destroy(T* ptr) { ptr->~T(); }
    };

    template <class Elem, class Traits = char_traits<Elem>, class Alloc = allocator<Elem> >
    class basic_string : public _Container_base0
    {
    public:
        union _Bxty { Elem _Buf[16 / sizeof(Elem)]; Elem* _Ptr; } _Bx;
        size_t _Mysize;
        size_t _Myres;

        const Elem* c_str() const { return (_Myres >= 16) ? _Bx._Ptr : _Bx._Buf; }

        void _Tidy(bool built = false)
        {
            if (built && _Myres >= 16)
            {
                Alloc al;
                al.deallocate(_Bx._Ptr, _Myres + 1);
            }
            _Myres = 15;
            _Mysize = 0;
            _Bx._Buf[0] = 0;
        }

        ~basic_string() { _Tidy(true); }
    };

    typedef basic_string<char, char_traits<char>, allocator<char> > string;

    template <class T>
    class _Vector_val : public _Container_base0
    {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };

    template <class T, class Alloc>
    class _Vector_alloc : public _Vector_val<T>
    {
    public:
        Alloc _Getal() const { return Alloc(); }
    };

    template <class T, class Alloc = allocator<T> >
    class vector : public _Vector_alloc<T, Alloc>
    {
    public:
        struct iterator { T* _Ptr; iterator(T* p) : _Ptr(p) {} T& operator*() const { return *_Ptr; } T* operator->() const { return _Ptr; } iterator& operator++() { ++_Ptr; return *this; } bool operator!=(const iterator& o) const { return _Ptr != o._Ptr; } };
        typedef iterator const_iterator;

        iterator begin() { return this->_Myfirst; }
        iterator end() { return this->_Mylast; }
        const_iterator begin() const { return this->_Myfirst; }
        const_iterator end() const { return this->_Mylast; }

        void _Destroy(T* first, T* last)
        {
            Alloc al = this->_Getal();
            for (; first != last; ++first)
                al.destroy(first);
        }

        void _Tidy()
        {
            if (this->_Myfirst != 0)
            {
                this->_Orphan_all();
                _Destroy(this->_Myfirst, this->_Mylast);
                this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
                this->_Myfirst = 0;
                this->_Mylast = 0;
                this->_Myend = 0;
            }
        }

        ~vector() { _Tidy(); }
    };
}


namespace Json
{
    enum ValueType { nullValue = 0 };

    class Value
    {
    public:
        typedef std::vector<std::string> Members;

        Value(ValueType type = nullValue);
        ~Value();
        Members getMemberNames() const;
        Value& operator[](const char* key);

    private:
        union ValueHolder
        {
            int64_t int_;
            double real_;
            char* string_;
        } value_;
        unsigned char type_;
        bool allocated_;
        struct CommentInfo;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

namespace BSGraphics
{
    namespace Utility
    {
        bool LoadSSFMetadata(const char* fileName, Json::Value& root);
    }
}

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    unsigned int QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    BSStringPool::Entry* pData;
};

class BSGeometrySegmentFlagData
{
public:
    void ReadFromJson(const Json::Value&);
};

class BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted
{
public:
    void LoadSSF(const BSFixedString& arSSFValueName, const char* apFileName);

private:
    struct PerSegmentSharedData;
    BSFixedString SSFFileName;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int* pSegmentStarts;
    PerSegmentSharedData* pPerSegmentSharedData;
    BSGeometrySegmentFlagData SegmentsEnabledData;
};

// src: PC_PDB_2019 0x141b9b9d0
void BSGeometrySegmentSharedData::LoadSSF(const BSFixedString& arSSFValueName, const char* apFileName)
{
    if (SSFFileName.QLength() == 0)
        return;

    Json::Value root;
    BSGraphics::Utility::LoadSSFMetadata(SSFFileName.QString(), root);
    
    Json::Value::Members members = root.getMemberNames();
    for (const auto& name : members)
    {
        const char* key = name.c_str();
        const Json::Value& segment = root[key];
        BSFixedString geomName(key);
        if (geomName == arSSFValueName)
        {
            SegmentsEnabledData.ReadFromJson(segment);
            break;
        }
    }

}
}   // namespace f4m_141b9b9d0

// @f4 0x141b9bcd0
// BSGeometrySegmentData::LoadBinary   bsgeometrysegmentdata.cpp:361
namespace f4m_141b9bce0 {
// src: PC_PDB_2019 0x141b9bce0
class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    template<class T> void Read(T& value)
    {
        absoluteCurrentPos += DoRead(&value, sizeof(value));
    }

    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    unsigned char remaining[0x358];
};


extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t, unsigned int, bool);
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct HeapObject
{
    static void* operator new(size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void* operator new[](size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    static void operator delete[](void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
};
class BSGeometrySegmentSharedData : public HeapObject
{
public:
    BSGeometrySegmentSharedData(unsigned int, unsigned int);
    ~BSGeometrySegmentSharedData();
    void LoadBinary(NiStream&);
    long refCount;
    unsigned char data[20];
    unsigned int* segmentMap;
    unsigned char remaining[72];
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer
{
public:
    void operator=(T* next)
    {
        T* old = ptr;
        if (next != old)
        {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
private:
    T* ptr;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream&);
    void NiObject_LoadBinary(NiStream&);
    unsigned int refCount;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment : public HeapObject
    {
        unsigned int startIndex, numPrimitives, mappingIndex, childCount;
        unsigned char status;
        Segment() : startIndex(0), numPrimitives(0), mappingIndex(~0u), childCount(0), status(0) {}
    };
    struct DrawData : public HeapObject { unsigned int startIndex, numPrimitives; };
    void LoadBinary(NiStream& kStream);
    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
};

static_assert(sizeof(BSGeometrySegmentData) == 64, "segment data layout");
static_assert(sizeof(BSGeometrySegmentSharedData) == 104, "shared data layout");
static_assert(sizeof(BSGeometrySegmentData::Segment) == 20, "segment layout");
static_assert(sizeof(BSGeometrySegmentData::DrawData) == 8, "draw range layout");

void BSGeometrySegmentData::LoadBinary(NiStream& kStream)
{
    delete[] pSegments;
    delete[] pSegmentDrawData;
    pSegments = 0;
    pSegmentDrawData = 0;
    NiObject::NiObject_LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.version >= 111)
    {
        kStream.m_pkIstr->Read(uiTotalNumPrimitives);
        kStream.m_pkIstr->Read(uiNumSegments);
        kStream.m_pkIstr->Read(uiTotalNumSegments);
        pSegments = new Segment[uiTotalNumSegments];
        for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
        {
            Segment& segment = pSegments[i];
            kStream.m_pkIstr->Read(segment.startIndex);
            kStream.m_pkIstr->Read(segment.numPrimitives);
            kStream.m_pkIstr->Read(segment.mappingIndex);
            kStream.m_pkIstr->Read(segment.childCount);
            segment.status = 1;
        }
        if (uiNumSegments != uiTotalNumSegments)
        {
            spSharedData = new BSGeometrySegmentSharedData(uiNumSegments, uiTotalNumSegments);
            spSharedData->LoadBinary(kStream);
        }
    }
    else
    {
        kStream.m_pkIstr->Read(uiTotalNumPrimitives);
        kStream.m_pkIstr->Read(uiNumSegments);
        uiTotalNumSegments = uiNumSegments;
        pSegments = new Segment[uiNumSegments];
        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            bool bjunk;
            kStream.m_pkIstr->Read(bjunk);
            kStream.m_pkIstr->Read(pSegments[i].startIndex);
            kStream.m_pkIstr->Read(pSegments[i].numPrimitives);
            pSegments[i].status = 1;
            pSegments[i].childCount = 0;
            pSegments[i].mappingIndex = ~0u;
            if (!pSegments[i].numPrimitives)
                pSegments[i].startIndex = 0;
        }
    }
    if (uiTotalNumSegments)
    {
        pSegmentDrawData = new DrawData[uiTotalNumSegments];
        memset(pSegmentDrawData, 0, sizeof(DrawData) * uiTotalNumSegments);
        uiNumDraws = 0;
    }
    if (kStream.m_BSStreamHeader.version <= 126)
    {
        uiTotalNumPrimitives = 0;
        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            unsigned int index = spSharedData ? spSharedData->segmentMap[i] : i;
            uiTotalNumPrimitives += pSegments[index].numPrimitives;
        }
    }
    bSegmentsChanged = true;
}
}   // namespace f4m_141b9bce0

// @f4 0x141b9c3d0
// BSGeometrySegmentData::CreateObject   bsgeometrysegmentdata.cpp:20
namespace f4m_141b9c3e0 {
// BSGeometrySegmentData_CreateObject: creates a BSGeometrySegmentData on the default heap under memory
// context 0x3b, then initialises it.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot
{
	explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);

class SegmentDataBase_FUN_141b94ee0
{
public:
	SegmentDataBase_FUN_141b94ee0();
	virtual ~SegmentDataBase_FUN_141b94ee0();

	uint32_t refCount;
};

class BSGeometrySegmentData : public SegmentDataBase_FUN_141b94ee0
{
public:
	BSGeometrySegmentData() : segments(0) {}
	void Reset() { subSegments = 0; extra = 0; count = 0; BSGeometrySegmentData_Init(0, 0); }
	virtual ~BSGeometrySegmentData();

	void BSGeometrySegmentData_Init(uint32_t a, uint32_t b);

	void* segments;
	void* subSegments;
	void* extra;
	uint8_t pad28[0x10];
	uint32_t count;
};

BSGeometrySegmentData* BSGeometrySegmentData_CreateObject()
{
	ContextSlot context(0x3b);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(BSGeometrySegmentData), 0, false);
	if (memory) {
		BSGeometrySegmentData* data = new (memory) BSGeometrySegmentData;
		data->Reset();
		context.Restore();
		return data;
	}
	context.Restore();
	return 0;
}
}   // namespace f4m_141b9c3e0
