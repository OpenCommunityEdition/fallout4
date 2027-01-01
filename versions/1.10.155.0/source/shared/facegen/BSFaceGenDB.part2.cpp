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
