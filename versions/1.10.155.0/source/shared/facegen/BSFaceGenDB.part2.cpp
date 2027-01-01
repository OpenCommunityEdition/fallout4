#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string>
#include <vector>
#include "BSTArray.h"
#include <intrin.h>
#include <stdio.h>
#include <new>

// @f4 0x14066b540
// BSFaceGenDB::TRI::DBTraits::Create   bsfacegendb.cpp:102
namespace f4m_14066b550 {
// src: PC_PDB_2019 0x14066b550

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace std {
// The game's std::string (VC2012 layout: 16-byte small buffer, size, capacity); its storage is freed through the
// engine's MemoryManager.
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class Tr, class A>
class basic_string {
public:
    basic_string(const E* apText)
    {
        uiCapacity = 15;
        uiSize = 0;
        kBuffer.cBuf[0] = 0;
        assign(apText, strlen(apText));
    }
    ~basic_string()
    {
        if (uiCapacity >= 16) {
            E* pData = kBuffer.pPtr;
            MemoryManager::Instance().Deallocate(pData, false);
        }
    }
    basic_string& assign(const E* apText, uint64_t auiCount);

    union {
        E cBuf[16];
        E* pPtr;
    } kBuffer;
    uint64_t uiSize;
    uint64_t uiCapacity;
};
typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

namespace BSResource {
class Stream;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

namespace BSFaceGenDB {
namespace TRI {
class TriData;

struct DBTraits {
    struct ArgsType {
        BSFixedString WrinkleMapPath;
        uint32_t uiBaseVertexCount;
        bool bHair;
        bool bOverrideBaseVertexCount;
        bool bHasWrinkleData;
    };

    static void Create(BSTSmartPointer<BSResource::Stream>& arspStream, const char* apNameText, const ArgsType& arArgs,
                       BSTSmartPointer<TriData>& arspTriData);
};
}

// BSFaceGenDB::`anonymous namespace'::CreateTRIData
TRI::TriData* BSFaceGenDB_CreateTRIData(BSTSmartPointer<BSResource::Stream>& arspStream, const char* apNameText,
                            const std::string& arVersion, const TRI::DBTraits::ArgsType& arArgs);
}

void BSFaceGenDB::TRI::DBTraits::Create(BSTSmartPointer<BSResource::Stream>& arspStream, const char* apNameText,
                                        const ArgsType& arArgs, BSTSmartPointer<TriData>& arspTriData)
{
    MemoryContextScope Context(0x4f);
    arspTriData = BSFaceGenDB_CreateTRIData(arspStream, apNameText, std::string("FRTRI003"), arArgs);
}
}   // namespace f4m_14066b550

// @f4 0x14066bf90
// BSFaceGenDB::FG::DBTraits::Create   bsfacegendb.cpp:329
namespace f4m_14066bfa0 {
namespace BSResource { class Stream; }
namespace BSFaceGenDB { namespace FG { class CoordData; } }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Base>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apRhs);

    T* pPtr;
};

// Files the allocations made while it lives under one memory context (reasoned name).
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game's global delete hands the block back to the memory manager.
inline void operator delete(void* apMemory) throw()
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// BSFaceGenDB::`anonymous namespace'::CreateData<CoordData> (name not bound in the symbols).
BSFaceGenDB::FG::CoordData* BSFaceGenDB_CreateData(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, const char* apNameText, std::string& arMagic);

namespace BSFaceGenDB {
namespace FG {
struct DBTraits {
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const* apNameText, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arspCoordData);
};

// src: PC_PDB_2019 0x14066bfa0
void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const* apNameText, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arspCoordData)
{
    MemoryContextScope kContext(0x4f);
    std::string kMagic("FRFG0001");
    arspCoordData = BSFaceGenDB_CreateData(arspStream, apNameText, kMagic);
}
}
}
}   // namespace f4m_14066bfa0

// @f4 0x14066dc70
// BSFaceGenDB::`anonymous namespace'::CreateData<BSFaceGenDB::FG::CoordData>   bsfacegendb.cpp:67
namespace f4m_14066dc80 {
// src: PC_PDB_2019 0x14066dc80
// Shared/FaceGen/BSFaceGenDB.cpp: BSFaceGenDB::`anonymous namespace'::CreateData<BSFaceGenDB::FG::CoordData>

inline void __cdecl operator delete(void* apMemory) throw() { MemoryManager::Instance().Deallocate(apMemory, false); }

extern __declspec(thread) int etMemContextS;   // current memory context

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};

namespace BSResource
{
	class Stream;
}

template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();

	std::string m_name;    // 08
	char m_pad28[0x38];    // 28
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
	virtual ~BSResourceFaceGenBinaryFile() { close(); }

	bool openForRead(const std::string& arName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
	virtual void close();
};

// 0x140669dd0: constructs a BSResourceFaceGenBinaryFile in place
unsigned char* InitializeBSResourceFaceGenBinaryFile(unsigned char* apFile, const void* apID);

void BSFixedString_ctor(BSFixedString* apString, const char* apText);   // BSFixedString::BSFixedString(const char*)

// BSFixedString member constructed from a C string
struct FixedName
{
	FixedName(const char* apText) { BSFixedString_ctor(&sName, apText); }
	BSFixedString sName;
};

struct FanFgFileDataS
{
	FanFgFileDataS();
	char m_data[0xb8];
};

bool fanReadFgFile(FutBinaryFileC& arFile, FanFgFileDataS& arData);

namespace BSFaceGenDB
{
	namespace FG
	{
		struct CoordData
		{
			__forceinline CoordData(FutBinaryFileC& arFile) : uiVersion(0), sName(arFile.m_name.c_str()) { fanReadFgFile(arFile, kData); }

			static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

			unsigned int uiVersion;   // 00
			FixedName sName;          // 08
			FanFgFileDataS kData;     // 10
		};
	}
}

BSFaceGenDB::FG::CoordData* BSFaceGenDB_CreateData(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream,
	const char* apNameText, const std::string& arID)
{
	AutoMemContext kMemContext(0x4d);
	BSFaceGenDB::FG::CoordData* pData = 0;
	// The local BSResourceFaceGenBinaryFile: constructed in place by 0x140669dd0 (bound in the symbol map as
	// InitializeBSResourceFaceGenBinaryFile) and destroyed with the class's inline destructor.
	union
	{
		unsigned char acBuffer[sizeof(BSResourceFaceGenBinaryFile)];
		void* pAlign;
	} kStorage;
	InitializeBSResourceFaceGenBinaryFile(kStorage.acBuffer, &arID);
	BSResourceFaceGenBinaryFile& kFile = *reinterpret_cast<BSResourceFaceGenBinaryFile*>(kStorage.acBuffer);
	if (kFile.openForRead(std::string(apNameText), arspStream))
	{
		pData = new BSFaceGenDB::FG::CoordData(kFile);
	}
	kFile.BSResourceFaceGenBinaryFile::~BSResourceFaceGenBinaryFile();
	return pData;
}
}   // namespace f4m_14066dc80

// @f4 0x14066f0d0
// FR2MatrixVTC<float>::FR2MatrixVTC<float>   matrixvt.hpp:81
namespace f4m_14066f0e0 {
extern void (*DAT_142c176f8)(void *container);
// src: reasoned — initializes empty vector storage and clears its iterator
// ownership.
struct VectorStateStorage {
  std::vector<void *> values;
  uint64_t state;
  VectorStateStorage();
};
VectorStateStorage::VectorStateStorage() : state(0) {
  DAT_142c176f8(&values);
  values.clear();
}
}   // namespace f4m_14066f0e0

// @f4 0x1406708f0
// FanFgFileDataS::~FanFgFileDataS
namespace f4m_140670900 {
class MemoryManager;extern MemoryManager DAT_1438cc980;extern unsigned int DAT_1438cce00;
class MemoryManager{protected:
 static void UpdateInitState(char*,unsigned int*);
public:void Deallocate(void*,bool);static MemoryManager& GetSingleton(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
};
struct FanFgResidualS;
namespace std{
struct _Container_base0{__declspec(dllimport)void _Orphan_all();};
template<class T>class allocator{public:void deallocate(T* p,size_t){MemoryManager::GetSingleton().Deallocate(p,false);}};
template<class T,class A=allocator<T> >class vector:public _Container_base0{
public:T* _Myfirst;T* _Mylast;T* _Myend;
protected:void _Tidy(){if(_Myfirst){_Orphan_all();A alloc;alloc.deallocate(_Myfirst,_Myend-_Myfirst);_Myfirst=0;_Mylast=0;_Myend=0;}}
public:~vector(){_Tidy();}
};
template<>class vector<FanFgResidualS,allocator<FanFgResidualS> >:public _Container_base0{
public:FanFgResidualS* _Myfirst;FanFgResidualS* _Mylast;FanFgResidualS* _Myend;
protected:void _Tidy();
public:~vector(){_Tidy();}
};
}
template<class T>class FR2MatrixVTC{public:std::vector<T> data;unsigned int nrows,ncols;};
struct FanFgFileDataS{unsigned int egmKey,egtKey;FR2MatrixVTC<float> coord[2][2];std::vector<FanFgResidualS> residualCtrls;std::vector<unsigned char> detailTexJpeg;~FanFgFileDataS();};
// src: PC_PDB_2019 0x140670900
FanFgFileDataS::~FanFgFileDataS(){}

}   // namespace f4m_140670900

// @f4 0x140670ac0
// FffTriFileDataS::~FffTriFileDataS   trifileio.hpp:316
namespace f4m_140670ad0 {
// src: PC_PDB_2019 0x140670ad0
// FffTriFileDataS::~FffTriFileDataS() (Shared/FaceGen/BSFaceGenDB.cpp): clears the morph data, then frees the extra
// vertex list and the two morph lists.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (CSArray<T>: a heap BSTArray)
template <class T>
class CSArray : public BSTArray<T, BSTArrayHeapAllocator>
{
};

// src: PC_PDB_2019 (FffTriDiffMorphS / FffTriStatMorphS, reduced)
struct FffTriDiffMorphS
{
    char data[0x20];
};

struct FffTriStatMorphS
{
    char data[0x20];
};

// Defined out of line in the game.
template <>
BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::~BSTArray();
template <>
BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::~BSTArray();

// src: PC_PDB_2019 (FR2Vect3TC<T>)
template <class T>
struct FR2Vect3TC
{
    T x;
    T y;
    T z;
};

// src: PC_PDB_2019 (FffTriFileDataS)
struct FffTriFileDataS
{
    ~FffTriFileDataS();
    void clearAll();

    CSArray<FffTriDiffMorphS> diffMorphList;          // 00
    CSArray<FffTriStatMorphS> statMorphList;          // 18
    CSArray<FR2Vect3TC<float> > AdditionalVertA;      // 30
};

FffTriFileDataS::~FffTriFileDataS()
{
    clearAll();
}
}   // namespace f4m_140670ad0

// @f4 0x140670b80
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry::~HandleEntry   bsqueuedresourcecollection.h:117
namespace f4m_140670b90 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace TRI { struct DBTraits {}; class TriData; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::TRI::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::TRI::DBTraits> {
public:
    uint8_t unk00[0x11700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d08a0;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x140670b90
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry::~HandleEntry() {}
}   // namespace f4m_140670b90

// @f4 0x140671e40
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::Add   bsqueuedresourcecollection.h:150
namespace f4m_140671e50 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace TRI { struct DBTraits {}; class TriData; } }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::TRI::DBTraits> > TargetHandle;

template <>
class EntryDB<BSFaceGenDB::TRI::DBTraits> {
public:
    uint8_t unk00[0x11700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d08a0;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x140671e50
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace f4m_140671e50

// @f4 0x1406725d0
// BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406725e0 {
// A pooled, case-insensitive string handle.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct EntryList : BSTArrayHeapAllocator, BSTArrayBase {
    ~EntryList() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// A named entry with a list of its own.
struct NamedEntry {
    BSFixedString name;
    uint64_t unk08;
    uint64_t unk10;
    EntryList list;
};

struct NamedEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Destroys every entry; frees the array's block too when release is set.
void BSTArray_Clear(NamedEntryArray* array, bool release) {
    NamedEntry* entries = static_cast<NamedEntry*>(array->data);
    if (entries) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i) {
            entries->~NamedEntry();
            ++entries;
        }
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1406725e0

// @f4 0x140672c70
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:380
namespace f4m_140672c80 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140672c80 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140672c80 {
    uint8_t pad00[0x18];
    StreamRequest_140672c80* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140672c80** ppSlot;
    Entry_140672c80* pEntry;
};

struct LightLock_140672c80 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140672c80 {
    LightLock_140672c80* pLock;
    explicit AutoLightLock_140672c80(LightLock_140672c80& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140672c80() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140672c80* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_140672c80* req);

namespace BSResource {

struct Streamer_140672c80 {
    StreamRequest_140672c80* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0x6400];
    LightLock_140672c80 kLock;
    uint8_t padLock[0x94];
    StreamRequest_140672c80* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140672c80** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140672c80
bool Streamer_140672c80::ConsumeToSchedule(StreamRequest_140672c80** appDeadHead) {
    AutoLightLock_140672c80 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140672c80* pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
        _mm_mfence();
        Entry_140672c80* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140672c80* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest_140672c80** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_140672c80

// @f4 0x140672f00
// BSFaceGenDB::`anonymous namespace'::CreateTRIData   bsfacegendb.cpp:83
namespace f4m_140672f10 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

inline void operator delete(void* memory)
{
    MemoryManager::GetSingleton().Deallocate(memory, false);
}

namespace BSResource { class Stream; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager> class BSTSmartPointer;
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSResourceNiBinaryStream;

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    virtual void close();
private:
    // Member names inferred from construction and close.
    std::string fileName;
    std::string fileID;
    FILE* file;
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
    explicit BSResourceFaceGenBinaryFile(const std::string&);
    virtual ~BSResourceFaceGenBinaryFile() { close(); }
    virtual void close();
    bool openForRead(const std::string&, const StreamPtr&);
private:
    BSResourceNiBinaryStream* stream; // name inferred
};

namespace BSFaceGenDB {
namespace TRI {
    struct DBTraits { struct ArgsType; };
    class TriData
    {
    public:
        TriData(BSResourceFaceGenBinaryFile&, const char*, const DBTraits::ArgsType&);
    };
}

namespace {
// src: PC_PDB_2019 0x140672f10
TRI::TriData* CreateTRIData(StreamPtr& arspStream, const char* apNameText,
                            const std::string& arID, const TRI::DBTraits::ArgsType& arArgs)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
    TRI::TriData* result = 0;
    BSResourceFaceGenBinaryFile facegenFile(arID);
    if (facegenFile.openForRead(apNameText, arspStream)) {
        void* memory = MemoryManager::GetSingleton().Allocate(96, 0, false);
        result = new (memory) TRI::TriData(facegenFile, apNameText, arArgs);
    }
    return result;
}
}
}
}   // namespace f4m_140672f10

// @f4 0x1406737f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_140673800 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        bool unk00;
        uint8_t unk01[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(false) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSFaceGenDB::FG::DBTraits>>, 512> streamer;
    uint8_t unk101[67072 - 0x101];
    EntryBucketQueue<EntryT, 32> loadQueue;

    void EmptyLoadQueue_140673800();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>>>::EmptyLoadQueue_140673800() {
    typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_140673800

// @f4 0x1406738a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_1406738b0 {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
  T* pObject;
};

namespace BSFaceGenDB {
  namespace TRI {
    class TriData;
    struct DBTraits {};
  }
}

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x11500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> > {
    struct CArgs {
      CArgs() : strUnk00(), uiUnk08(0), bUnk0C(false), bUnk0D(false), bUnk0E(false), strUnk10() {}
      BSFixedString strUnk00;
      uint32_t uiUnk08;
      bool bUnk0C;
      bool bUnk0D;
      bool bUnk0E;
      BSFixedString strUnk10;
    };
  };
}

typedef BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BSFaceGenDB::TRI::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 512> EStreamer;
    EntryBucketQueue<ThisEntry, 32> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1406738b0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_1406738b0

// @f4 0x140673b90
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:768
namespace f4m_140673ba0 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSFaceGenDB {
    namespace FG {
        class CoordData;
        struct DBTraits {};
    }
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            bool bFlag;
            BSFixedString strName;
            CArgs() : bFlag(false) {}
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > FGTraits;
typedef BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, FGTraits::CArgs> FGEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<FGEntry, EntryDB<BSFaceGenDB::FG::DBTraits> >, 512> {
    public:
        uint8_t unk000[0x10500];
        FGEntry* PopMatchingEntry(const FGEntry* apEntry, FGTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<FGTraits> : public EntryDBBaseUtil {
    public:
        uint8_t unk000[0x80];
        uint8_t ECache[0x80];
        Streamer<RHandleType<FGEntry, EntryDB<BSFaceGenDB::FG::DBTraits> >, 512> EStreamer;
        EntryBucketQueue<FGEntry, 32> ReleaseQueue;
    protected:
        void ForceLoadEntry(FGEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(FGEntry* apEntry, const FGTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x140673ba0
void BSResource::EntryDBBase<FGTraits>::ForceLoadEntry(FGEntry* apEntry, IEntryDB& arIEntryDB) {
    FGTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 31;
        ReleaseQueue.aQueues[ruiPrev & 31].Push(apEntry);
    }
}
}   // namespace f4m_140673ba0

// @f4 0x140674230
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_140674240 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace BSFaceGenDB {
namespace FG {
class CoordData;
struct DBTraits {
    typedef BSTSmartPointer<CoordData> DataType;
    typedef bool ArgsType;
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        bool abArg,
        DataType& arData);
};
}  // namespace FG
}  // namespace BSFaceGenDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[8352];
    EntryBucketQueue<EntryType, 32> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x140674240
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSFaceGenDB::FG::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_140674240

// @f4 0x140674740
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:598
namespace f4m_140674750 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674750 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674750 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674750* pLeft;
    StreamRequest_140674750* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674750** ppSlot;
    Entry_140674750* pEntry;
};

struct LightLock_140674750 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140674750 {
    LightLock_140674750* pLock;
    explicit AutoLightLock_140674750(LightLock_140674750& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674750() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_140674750 {
    const char* pData;
    BSFixedString_140674750& operator=(const BSFixedString_140674750& rhs);
};

struct CArgs_140674750 {
    uint8_t bFlag;
    BSFixedString_140674750 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_140674750** appDeadHead);
extern BSResource::StreamRequest_140674750* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_140674750** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_140674750* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_140674750*& arpDeadHead);

inline BSResource::BSFixedString_140674750& BSResource::BSFixedString_140674750::operator=(const BSResource::BSFixedString_140674750& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_140674750 {
    uint8_t pad00[0x2000];
    StreamRequest_140674750 aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs_140674750 aArgs[512];
    LightLock_140674750 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674750* pBestNode;
    StreamRequest_140674750* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674750* PopBestRequest(CArgs_140674750* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x140674750
Entry_140674750* Streamer_140674750::PopBestRequest(CArgs_140674750* apArgs) {
    Entry_140674750* pResult = 0;
    StreamRequest_140674750* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674750 guard(kLock);
            StreamRequest_140674750* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_140674750* right = pReq->pRight;
                    StreamRequest_140674750* cur = pReq;
                    StreamRequest_140674750* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674750* parent = (StreamRequest_140674750*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_140674750*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_140674750** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674750* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674750

// @f4 0x1406748f0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:598
namespace f4m_140674900 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674900 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674900 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674900* pLeft;
    StreamRequest_140674900* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674900** ppSlot;
    Entry_140674900* pEntry;

    inline StreamRequest_140674900* GetRight() { return pRight; }
    inline StreamRequest_140674900* GetParent() { return (StreamRequest_140674900*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_140674900* GetLeft() { return pLeft; }
};

struct LightLock_140674900 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140674900 {
    LightLock_140674900* pLock;
    explicit AutoLightLock_140674900(LightLock_140674900& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674900() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_140674900 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_2(void* streamer, BSResource::StreamRequest_140674900** appDeadHead) throw();
extern BSResource::StreamRequest_140674900* BSResource_Streamer_PruneHeadProcessed_2(void* streamer, BSResource::StreamRequest_140674900** appDeadHead) throw();
extern BSResource::Entry_140674900* BSResource_Streamer_AcquireEntry(void* streamer, BSResource::StreamRequest_140674900* pReq, BSResource::CArgs_140674900* apArgs);
extern void BSTIntrusiveRBTree_Remove_2(BSResource::StreamRequest_140674900* pReq);
extern void BSResource_Streamer_ReleaseRequestList_2(void* streamer, BSResource::StreamRequest_140674900*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_140674900 {
    uint8_t pad00[0x11400];
    LightLock_140674900 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674900* pBestNode;
    StreamRequest_140674900* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674900* PopBestRequest(CArgs_140674900* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x140674900
Entry_140674900* Streamer_140674900::PopBestRequest(CArgs_140674900* apArgs) {
    Entry_140674900* pResult = 0;
    StreamRequest_140674900* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_2(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674900 guard(kLock);
            StreamRequest_140674900* pReq = BSResource_Streamer_PruneHeadProcessed_2(this, &pDeadHead);
            if (pReq) {
                pResult = BSResource_Streamer_AcquireEntry(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_140674900* cur = pReq;
                    StreamRequest_140674900* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674900* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_2(pReq);
                StreamRequest_140674900** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674900* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_2(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_2(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674900

// @f4 0x140674a80
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_140674a90 {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer;

namespace BSFaceGenDB
{
    namespace FG
    {
        class CoordData;

        struct DBTraits
        {
            typedef BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount> Value_t;
            typedef bool ArgsType;
        };
    }
}

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs
        {
            CArgs() : UserArgs() {}

            typename DBTraitsType::ArgsType UserArgs;
            BSFixedString NameText;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x140674a90
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_140674a90

// @f4 0x140674b60
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_140674b70 {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer;

namespace BSFaceGenDB
{
    namespace TRI
    {
        class TriData;

        struct DBTraits
        {
            typedef BSTSmartPointer<TriData, BSTSmartPointerIntrusiveRefCount> Value_t;

            struct ArgsType
            {
                // src: PC_PDB_2019 0x1400e9a50
                ArgsType() : uiBaseVertexCount(0), bHair(false), bOverrideBaseVertexCount(false), bHasWrinkleData(false) {}

                BSFixedString WrinkleMapPath;
                uint32_t uiBaseVertexCount;
                bool bHair;
                bool bOverrideBaseVertexCount;
                bool bHasWrinkleData;
            };
        };
    }
}

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs
        {
            CArgs() : UserArgs() {}

            typename DBTraitsType::ArgsType UserArgs;
            BSFixedString NameText;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x140674b70
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_140674b70

// @f4 0x140674dc0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:626
namespace f4m_140674dd0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674dd0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674dd0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674dd0* pLeft;
    StreamRequest_140674dd0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674dd0** ppSlot;
    Entry_140674dd0* pEntry;
};

struct LightLock_140674dd0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140674dd0 {
    LightLock_140674dd0* pLock;
    explicit AutoLightLock_140674dd0(LightLock_140674dd0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674dd0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_140674dd0 {
    const char* pData;
    BSFixedString_140674dd0& operator=(const BSFixedString_140674dd0& rhs);
};

struct CArgs_140674dd0 {
    uint8_t bFlag;
    BSFixedString_140674dd0 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_140674dd0** appDeadHead);
extern BSResource::StreamRequest_140674dd0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_140674dd0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_140674dd0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_140674dd0*& arpDeadHead);

inline BSResource::BSFixedString_140674dd0& BSResource::BSFixedString_140674dd0::operator=(const BSResource::BSFixedString_140674dd0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_140674dd0 {
    uint8_t pad00[0x2000];
    StreamRequest_140674dd0 aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs_140674dd0 aArgs[512];
    LightLock_140674dd0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674dd0* pBestNode;
    StreamRequest_140674dd0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674dd0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674dd0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x140674dd0
Entry_140674dd0* Streamer_140674dd0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674dd0* apArgs) {
    Entry_140674dd0* pResult = 0;
    StreamRequest_140674dd0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674dd0 guard(kLock);
            StreamRequest_140674dd0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_140674dd0* right = pReq->pRight;
                    StreamRequest_140674dd0* cur = pReq;
                    StreamRequest_140674dd0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674dd0* parent = (StreamRequest_140674dd0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_140674dd0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_140674dd0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674dd0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674dd0

// @f4 0x140674fa0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:626
namespace f4m_140674fb0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674fb0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674fb0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674fb0* pLeft;
    StreamRequest_140674fb0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674fb0** ppSlot;
    Entry_140674fb0* pEntry;

    inline StreamRequest_140674fb0* GetRight() { return pRight; }
    inline StreamRequest_140674fb0* GetParent() { return (StreamRequest_140674fb0*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_140674fb0* GetLeft() { return pLeft; }
};

struct LightLock_140674fb0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140674fb0 {
    LightLock_140674fb0* pLock;
    explicit AutoLightLock_140674fb0(LightLock_140674fb0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674fb0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_140674fb0 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_2(void* streamer, BSResource::StreamRequest_140674fb0** appDeadHead) throw();
extern BSResource::StreamRequest_140674fb0* BSResource_Streamer_PruneHeadProcessed_2(void* streamer, BSResource::StreamRequest_140674fb0** appDeadHead) throw();
extern BSResource::Entry_140674fb0* BSResource_Streamer_AcquireEntry(void* streamer, BSResource::StreamRequest_140674fb0* pReq, BSResource::CArgs_140674fb0* apArgs);
extern void BSTIntrusiveRBTree_Remove_2(BSResource::StreamRequest_140674fb0* pReq);
extern void BSResource_Streamer_ReleaseRequestList_2(void* streamer, BSResource::StreamRequest_140674fb0*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_140674fb0 {
    uint8_t pad00[0x11400];
    LightLock_140674fb0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674fb0* pBestNode;
    StreamRequest_140674fb0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674fb0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674fb0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x140674fb0
Entry_140674fb0* Streamer_140674fb0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674fb0* apArgs) {
    Entry_140674fb0* pResult = 0;
    StreamRequest_140674fb0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_2(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674fb0 guard(kLock);
            StreamRequest_140674fb0* pReq = BSResource_Streamer_PruneHeadProcessed_2(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = BSResource_Streamer_AcquireEntry(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_140674fb0* cur = pReq;
                    StreamRequest_140674fb0* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674fb0* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_2(pReq);
                StreamRequest_140674fb0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674fb0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_2(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_2(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674fb0

// @f4 0x140675980
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:289
namespace f4m_140675990 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::FG::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::FG::DBTraits> {
public:
    uint8_t unk00[0x10700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1459de828;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x140675990
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_140675990

// @f4 0x140675a30
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:298
namespace f4m_140675a40 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::FG::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::FG::DBTraits> {
public:
    uint8_t unk00[0x10700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1459de828;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x140675a40
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_140675a40

// @f4 0x1406768b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:460
namespace f4m_1406768c0 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSFaceGenDB {
    namespace TRI {
        class TriData;
        struct DBTraits {
            // Field names are guesses; the layout comes from the copy in the request function.
            class ArgsType {
            public:
                BSFixedString FileName;    // meaning unknown
                unsigned int uiUnknown08;  // meaning unknown
                bool bUnknown0C;           // meaning unknown
                bool bUnknown0D;           // meaning unknown
                bool bUnknown0E;           // meaning unknown
            };
        };
    }
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> > TriTraits;

    template<class Value>
    class Entry<Value, TriTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, TriTraits::CArgs>, EntryDB<BSFaceGenDB::TRI::DBTraits> > TriHandle;

    template<>
    class __declspec(align(128)) Streamer<TriHandle, 512> {
    public:
        typedef StreamerTraits<TriHandle, 512>::StreamRequest StreamRequest;
        typedef TriTraits::CArgs CArgs;

        bool Request(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[1024];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 512, 0> Queue;
        CArgs CArgsA[512];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1406768c0
bool BSResource::Streamer<BSResource::TriHandle, 512>::Request(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1406768c0
