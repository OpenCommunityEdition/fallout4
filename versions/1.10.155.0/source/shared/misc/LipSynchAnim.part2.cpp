#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401d55f0
// LipSynchAnim::LoadFromStream   lipsynchanim.cpp:959
namespace f4m_1401d5600 {
// src: PC_PDB_2019 MemoryManager. All used allocation methods have canonical bindings.
class IMemoryHeap; class BSSmallBlockAllocator;
namespace CompactingStore { class Store; }
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager
{
public:
    struct ThreadScrapHeap;
    struct AutoScrapBuffer
    {
        AutoScrapBuffer(size_t,size_t=8);
        ~AutoScrapBuffer();
        void* pPtr;
    };
    static MemoryManager& GetSingleton()
    {
        if(DAT_1438cce00!=2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);
        return DAT_1438cc980;
    }
    void* Allocate(size_t,unsigned int,bool);
    bool bInitialized;
    unsigned short iNumHeaps,iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    BSSmallBlockAllocator* pSmallBlockAllocator;
    CompactingStore::Store* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps,bAllowPoolUse;
    unsigned int iSysAllocBytes,iMallocBytes,iAlignmentForPools,iMainThreadMemoryProblemPassSignal;
    unsigned __int64 iFailedAllocationSize;
    unsigned int iNumMemoryProblemPassesRun;
    unsigned __int64 iTimeOfLastMemoryProblemPass;
    IMemoryHeap* pDefaultHeap;
protected:
    static void UpdateInitState(char*,unsigned int*);
};
inline void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size,0,false); }
inline void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size,0,false); }

enum MEM_CONTEXT : int {};
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 AutoMemContext; body reconstructed from the scoped TLS accesses.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS) { etMemContextS=context; }
    ~AutoMemContext() { etMemContextS=iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool { class Entry; }
class BSFixedString { public: BSStringPool::Entry* pData; };
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer { public: T* pPtr; };
namespace BSResource
{
    enum SeekMode : int {};
    // Only the virtual destructor surface is needed here; the vtable is never dispatched.
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        unsigned int uiTotalSize,uiFlags;
    };
    class Stream : public StreamBase {};
}
struct BSIOStreamTraits
{
    unsigned int Read(void*,unsigned int);
    unsigned int Seek(int,BSResource::SeekMode);
    unsigned int GetSize() const { return spStream.pPtr ? spStream.pPtr->uiTotalSize : 0; }
    BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    BSFixedString FileName;
};
namespace BSTIOStream
{
    template<class Traits> class TIStream : public Traits { public: virtual ~TIStream(); };
}
class BSIStream : public BSTIOStream::TIStream<BSIOStreamTraits> {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};
namespace BSExternalAudioIO
{
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        ExternalLoad() : uiBufferSize(0),uiSourceSize(0),uiStreamOffset(0),pBuffer(0) {}
        unsigned int uiBufferSize,uiSourceSize,uiStreamOffset;
        void* pBuffer;
    };
}
// The two 12-byte wire-header names/field names are inferred, not claimed as PDB type names.
struct LipContainerHeader { unsigned int magic,version,lipSize; };
struct LipDataHeader { unsigned int version,size,flags; };
class LipSynchAnim
{
public:
    LipSynchAnim() : uiNumPhonemeTargets(43),pPhonemes(0),bHasGestures(false)
    { iNumFrames=0;iStartingFrame=0;ppPhonemes=0;ppModifiers=0; }
    LipSynchAnim(unsigned int frames,int first,unsigned int targets,float* phonemes)
        : iNumFrames(frames),iStartingFrame(first),uiNumPhonemeTargets(targets),
          ppPhonemes(0),ppModifiers(0),pPhonemes(phonemes),bHasGestures(false),uiVersionNumber(0) {}
    static LipSynchAnim* LoadFromStream(BSIStream& arStream);
    unsigned int iNumFrames;
    int iStartingFrame;
    unsigned int uiNumPhonemeTargets;
    float** ppPhonemes;
    float** ppModifiers;
    float* pPhonemes;
    bool bHasGestures;
    unsigned int uiVersionNumber;
    BSExternalAudioIO::ExternalLoad VoiceData;
private:
    static LipSynchAnim* Scatter(const char*,unsigned int,bool,bool);
    static bool Decompress(BSIStream&,char*,unsigned int,unsigned int);
};

// src: PC_PDB_2019 0x1401d5600
LipSynchAnim* LipSynchAnim::LoadFromStream(BSIStream& arStream)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(0x56));
    LipSynchAnim* result=0;
    LipContainerHeader lvHead;
    arStream.Read(&lvHead,sizeof(lvHead));
    unsigned int streamBytes=arStream.GetSize();
    unsigned int lipStart=0;
    if(lvHead.magic==0x455a5546 || lvHead.magic==0x46555a45)
    {
        streamBytes=lvHead.lipSize;
        lipStart=sizeof(lvHead);
    }
    else arStream.Seek(0,static_cast<BSResource::SeekMode>(0));
    if(streamBytes)
    {
        LipDataHeader LHead;
        arStream.Read(&LHead,sizeof(LHead));
        unsigned int version=LHead.version;
        if(version!=0x334d4f54)
        {
            if(!(LHead.flags&8)) LHead.flags|=4;
            if(version!=1)
            {
                --streamBytes;
                arStream.Seek(lipStart+1,static_cast<BSResource::SeekMode>(0));
                MemoryManager::AutoScrapBuffer buffer(streamBytes);
                char* raw=static_cast<char*>(buffer.pPtr);
                if(!raw) raw=new char[streamBytes];
                arStream.Read(raw,streamBytes);
                unsigned int uncompressed=0,index=0;
                const char* end=raw+streamBytes;
                while(raw+index<end)
                {
                    if(raw[index]) { ++uncompressed;++index; }
                    else
                    {
                        ++index;
                        unsigned short run;
                        memcpy(&run,raw+index,2);
                        uncompressed+=run;
                        index+=2;
                    }
                }
                LHead.version=1;
                LHead.size=uncompressed;
                const bool flag4=(LHead.flags&4)!=0;
                LHead.flags=1|(static_cast<unsigned int>(flag4)<<2);
                arStream.Seek(lipStart,static_cast<BSResource::SeekMode>(0));
                if(!buffer.pPtr) delete[] raw;
            }
            else streamBytes-=sizeof(LHead);
            char* data=new char[LHead.size+16];
            bool decoded=true;
            if(LHead.flags&1)
            {
                decoded=Decompress(arStream,data,streamBytes,LHead.size);
                if(!decoded) delete[] data;
            }
            else arStream.Read(data,LHead.size);
            if(decoded && data)
            {
                result=Scatter(data,LHead.size,(LHead.flags&4)!=0,(LHead.flags&8)!=0);
                delete[] data;
            }
        }
        else
        {
            unsigned int uinumframesInStream,uinumphonemeTargets;
            int istartingframe;
            arStream.Read(&uinumframesInStream,4);
            arStream.Read(&istartingframe,4);
            arStream.Read(&uinumphonemeTargets,4);
            const unsigned int frames=uinumframesInStream;
            const unsigned int phonemeBytes=frames*uinumphonemeTargets*4;
            float* phonemes=new float[frames*uinumphonemeTargets];
            arStream.Read(phonemes,phonemeBytes);
            result=new LipSynchAnim(frames,istartingframe,uinumphonemeTargets,phonemes);
        }
        if(result) result->uiVersionNumber=version;
    }
    if(lvHead.magic==0x455a5546 || lvHead.magic==0x46555a45)
    {
        if(!result)
        {
            result=new LipSynchAnim();
            if(!result) return 0;
        }
        result->VoiceData.uiStreamOffset=lvHead.lipSize+lipStart;
        result->VoiceData.uiBufferSize=arStream.GetSize()-result->VoiceData.uiStreamOffset;
        result->VoiceData.pBuffer=new char[result->VoiceData.uiBufferSize];
        arStream.Seek(result->VoiceData.uiStreamOffset,static_cast<BSResource::SeekMode>(0));
        arStream.Read(result->VoiceData.pBuffer,result->VoiceData.uiBufferSize);
    }
    return result;
}
static_assert(sizeof(MemoryManager)==1152,"memory manager layout");
static_assert(sizeof(MemoryManager::AutoScrapBuffer)==8,"scrap buffer");
static_assert(sizeof(AutoMemContext)==4,"memory context");
static_assert(sizeof(BSResource::Stream)==16,"resource stream");
static_assert(offsetof(BSResource::StreamBase,uiTotalSize)==8,"stream size field");
static_assert(sizeof(BSIOStreamTraits)==24,"stream traits");
static_assert(sizeof(BSIStream)==32,"input stream");
static_assert(sizeof(BSExternalAudioIO::ExternalLoad)==24,"voice data");
static_assert(sizeof(LipSynchAnim)==72,"lip-sync layout");
static_assert(offsetof(LipSynchAnim,VoiceData)==48,"embedded voice data");
}   // namespace f4m_1401d5600

// @f4 0x1401d62f0
// LipSynchAnim::SaveToFile   lipsynchanim.cpp:1360
namespace f4m_1401d6300 {
struct StreamCore_1401d6300 {
    uint64_t unk00;                      
};

struct Stream_1401d6300 {
    uint8_t unk00[8];                    
    StreamCore_1401d6300 core;           
};

struct ScratchBuffer_1401d6300 {
    char* data;                          
};

void MemoryManager_AutoScrapBuffer_ctor(ScratchBuffer_1401d6300* buffer, uint64_t size, uint64_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer_1401d6300* buffer);

struct ScratchGuard_1401d6300 {
    ScratchBuffer_1401d6300 buffer;      

    explicit ScratchGuard_1401d6300(uint64_t size, uint64_t alignment)
    {
        MemoryManager_AutoScrapBuffer_ctor(&buffer, size, alignment);
    }

    ~ScratchGuard_1401d6300()
    {
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }
};

struct Header_1401d6300 {
    uint32_t magic;                      
    uint32_t dataSize;                   
    uint32_t flags;                      
};

struct Anim_1401d6300 {
    uint32_t value;
};

bool LipSynchAnim_Gather(const Anim_1401d6300* anim, char* buffer, uint32_t size, bool compress);
bool LipSynchAnim_Compress(const Anim_1401d6300* anim, char* buffer, uint32_t& compressedSize);
uint32_t BSIOStreamTraits_Write(StreamCore_1401d6300* stream, const void* data, uint32_t size);

bool LipSynchAnim_SaveToFile(const Anim_1401d6300* anim, Stream_1401d6300* stream, bool compress,
                   uint32_t extra, bool adjust)
{
    bool result = false;
    if (stream != 0)
    {
        uint32_t scale = extra;
        if (adjust)
            scale += 0x11;
        uint32_t factor = anim->value;
        uint32_t total = 0;
        Header_1401d6300 header;
        (&header.magic)[0] = 1;
        uint32_t bufferSize = factor * scale * 4 + 13;
        uint32_t flags = compress != 0;
        uint32_t compressedSize = bufferSize;
        header.dataSize = bufferSize;
        if (adjust)
            flags |= 4;
        flags |= 8;
        header.flags = flags;
        uint32_t writtenSize = bufferSize;

        ScratchGuard_1401d6300 scratch(bufferSize, 8);
        char* buffer = scratch.buffer.data;
        memset(buffer, 0, bufferSize);

        if (LipSynchAnim_Gather(anim, buffer, bufferSize, compress))
        {
            if (compress)
            {
                if (!LipSynchAnim_Compress(anim, buffer, compressedSize))
                {
                    header.flags &= ~1u;
                    writtenSize = header.dataSize;
                }
                else
                {
                    writtenSize = compressedSize;
                    char* end = buffer + compressedSize;
                    for (uint32_t i = 0; buffer + i < end; )
                    {
                        if (buffer[i] != 0)
                        {
                            ++total;
                            ++i;
                        }
                        else
                        {
                            ++i;
                            total += static_cast<uint16_t>(*(const uint16_t*)(buffer + i));
                            i += 2;
                        }
                    }
                    header.dataSize = total + 16;
                }
            }

            BSIOStreamTraits_Write(&stream->core, &header, 12);
            result = BSIOStreamTraits_Write(&stream->core, buffer, writtenSize) == writtenSize;
        }
    }
    return result;
}
}   // namespace f4m_1401d6300

// @f4 0x1401d6ae0
// LipSynchAnimDB::InitSDM   lipsynchanim.cpp:1916
namespace f4m_1401d6af0 {
// LipSynchAnimDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t etMemContextS;

struct Scope1401d6af0 {
    Scope1401d6af0(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope1401d6af0() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB1401d6af0 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1401d6af0* DAT_1458d0790;
extern uint32_t DAT_1458dbb84;
extern uint32_t DAT_1458dbba4;
extern char DAT_1458dbbb0[];
EntryDB1401d6af0* BSResource_EntryDB_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB1401d6af0* db);

static inline void Help_1()
{
    if (!DAT_1458d0790)
        DAT_1458d0790 = BSResource_EntryDB_ctor(DAT_1458dbbb0);
}

void LipSynchAnimDB_InitSDM()
{
    Scope1401d6af0 scope(0x56);
    void* root = 0;
    Help_1();
    BSResource_GetLocationRoot(&root, false);
    DAT_1458d0790->root = root;
    BSResource_RegisterDBForExtension(DAT_1458dbb84, DAT_1458d0790);
    BSResource_RegisterDBForExtension(DAT_1458dbba4, DAT_1458d0790);
}
}   // namespace f4m_1401d6af0

// @f4 0x1401d7000
// LipSynchAnimDB::Demand   lipsynchanim.cpp:1998
namespace f4m_1401d7010 {
// LipSynchAnimDB::Demand
// src: PC_PDB_2019 0x1401d7010


class LipSynchAnim;

template <class T, class HandlePolicy>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() {
        HandlePolicy::ReleaseReader(ptr);
    }
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kNotExist = 1
};

struct FileID {
    uint32_t file;
    uint32_t ext;
    FileID(uint32_t aFile, uint32_t aExt);
};

struct ID : public FileID {
    uint32_t dir;
    ID(uint32_t aFile, uint32_t aExt, uint32_t aDir)
        : FileID(aFile, aExt), dir(aDir) {}
};

namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy {
    static void ReleaseReader(Cursor* apCursor);
};
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
bool Exists(Cursor& arCursor, const ID& arID);
} // namespace SDirectory2

template <class EntryT>
struct CursorInitializer {
    BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>& reader;
    explicit CursorInitializer(BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>& arReader)
        : reader(arReader) {}
};

template <class DataT, class CArgsT>
class Entry;

template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    RHandleType& operator=(EntryT* apEntry);
};

template <class TraitsT>
class EntryDB;

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {};
};

} // namespace BSResource

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {};
};

typedef BSResource::EntryDB<DBTraits> EntryDBType;
typedef BSResource::EntryDBTraits<DBTraits, EntryDBType> TraitsType;
typedef BSResource::Entry<LipSynchAnim*, TraitsType::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, EntryDBType> HandleType;

} // namespace LipSynchAnimDB

extern "C" {
extern uint8_t DAT_1436da0d8;
extern uint32_t DAT_1458dbb84;
extern uint32_t DAT_1458dbba4;
extern LipSynchAnimDB::EntryDBType* DAT_1458d0790;

LipSynchAnimDB::EntryType* BSResource_REntryCache_AcquireIfExist(void* apCache, const BSResource::ID& arID);
void SDirectory2_HandlePolicy_ReleaseReader(BSResource::SDirectory2::Cursor* apCursor);
bool LipSynchAnimDB_WavEquivExists(const BSResource::ID& arID);

// Cache primitives for the out-of-line REntryCache::Acquire template instantiation.
void EntryCache_Lock(void* apCache);
void EntryCache_Unlock(void* apCache);
LipSynchAnimDB::EntryType* EntryCache_FindBucket(void* apCache, const BSResource::ID& arID, uint32_t aBucket);
LipSynchAnimDB::EntryType* EntryCache_Allocate(void* apCache, const BSResource::ID& arID);
bool EntryCache_TryEvict(void* apCache, uint32_t aBucket);
void EntryCache_InitFromCursor(LipSynchAnimDB::EntryType* apEntry, BSResource::SDirectory2::Cursor* apCursor);
void EntryCache_Insert(void* apCache, LipSynchAnimDB::EntryType* apEntry, uint32_t aBucket);
void EntryCache_AddRef(LipSynchAnimDB::EntryType* apEntry);
void EntryCache_Rehash(void* apCache, uint32_t aNewSize);

// REntryCache::Acquire<CursorInitializer<Entry>> is a header-defined template whose
// out-of-line body lets the compiler prove arInit does not escape into the returned Entry*.
LipSynchAnimDB::EntryType* BSResource_REntryCache_Acquire(
    void* apCache,
    const BSResource::ID& arID,
    const BSResource::CursorInitializer<LipSynchAnimDB::EntryType>& arInit)
{
    BSResource::SDirectory2::Cursor* pCursor = arInit.reader.ptr;
    uint32_t hash = arID.file ^ arID.ext ^ arID.dir;
    uint32_t bucket = hash & 0x3Fu;
    EntryCache_Lock(apCache);
    LipSynchAnimDB::EntryType* pEntry = EntryCache_FindBucket(apCache, arID, bucket);
    if (pEntry) {
        EntryCache_AddRef(pEntry);
        EntryCache_Unlock(apCache);
        return pEntry;
    }
    for (uint32_t probe = 0; probe < 64; ++probe) {
        uint32_t idx = (bucket + probe) & 0x3Fu;
        pEntry = EntryCache_FindBucket(apCache, arID, idx);
        if (pEntry) {
            EntryCache_AddRef(pEntry);
            EntryCache_Unlock(apCache);
            return pEntry;
        }
        if (EntryCache_TryEvict(apCache, idx)) {
            pEntry = EntryCache_Allocate(apCache, arID);
            if (pEntry) {
                EntryCache_InitFromCursor(pEntry, pCursor);
                EntryCache_Insert(apCache, pEntry, idx);
                EntryCache_AddRef(pEntry);
                EntryCache_Unlock(apCache);
                return pEntry;
            }
        }
    }
    EntryCache_Rehash(apCache, 128);
    pEntry = EntryCache_Allocate(apCache, arID);
    if (pEntry) {
        EntryCache_InitFromCursor(pEntry, pCursor);
        EntryCache_Insert(apCache, pEntry, bucket);
        EntryCache_AddRef(pEntry);
    }
    EntryCache_Unlock(apCache);
    return pEntry;
}
}

inline void BSResource::SDirectory2::ReaderHandlePolicy::ReleaseReader(Cursor* apCursor) {
    SDirectory2_HandlePolicy_ReleaseReader(apCursor);
}

namespace BSResource {

template <class TraitsT>
class EntryDBBase {
protected:
    ErrorCode DemandEntry(
        const char* apName,
        LipSynchAnimDB::EntryType* apEntry,
        LipSynchAnimDB::HandleType& arHandle,
        const LipSynchAnimDB::DBTraits::ArgsType& arArgs,
        bool abAsync);

public:
    uint8_t basePad[0x80];
    uint8_t cache[0x80];

    LipSynchAnimDB::EntryType* AcquireEntry(const ID& arID) {
        LipSynchAnimDB::EntryType* pEntry = BSResource_REntryCache_AcquireIfExist(cache, arID);
        if (!pEntry) {
            BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> reader = SDirectory2::GetReader();
            if (SDirectory2::Exists(*reader.ptr, arID)) {
                pEntry = BSResource_REntryCache_Acquire(cache, arID, CursorInitializer<LipSynchAnimDB::EntryType>(reader));
            }
        }
        return pEntry;
    }

    ErrorCode Demand(const ID& arID, LipSynchAnimDB::HandleType& arHandle) {
        ErrorCode err = kNotExist;
        LipSynchAnimDB::EntryType* pEntry = AcquireEntry(arID);
        if (pEntry) {
            if (arHandle.pEntry == pEntry) {
                arHandle = 0;
            }
            LipSynchAnimDB::DBTraits::ArgsType args;
            err = DemandEntry(0, pEntry, arHandle, args, false);
        }
        return err;
    }
};

struct IEntryDB {
    uint8_t pad00[0x100];
};

template <>
class EntryDB<LipSynchAnimDB::DBTraits> : public IEntryDB, public EntryDBBase<LipSynchAnimDB::TraitsType> {
};

} // namespace BSResource

namespace LipSynchAnimDB {

// src: PC_PDB_2019 0x1401d7010
BSResource::ErrorCode Demand(const BSResource::ID& arID, HandleType& arHandle) {
    BSResource::ErrorCode err = BSResource::kNotExist;
    if (DAT_1436da0d8) {
        BSResource::ID id(arID.file, DAT_1458dbb84, arID.dir);
        err = DAT_1458d0790->Demand(id, arHandle);
    }
    bool bTryLip = (err == BSResource::kNotExist) ? !LipSynchAnimDB_WavEquivExists(arID) : false;
    if (bTryLip) {
        BSResource::ID id(arID.file, DAT_1458dbba4, arID.dir);
        return DAT_1458d0790->Demand(id, arHandle);
    }
    return err;
}

} // namespace LipSynchAnimDB
}   // namespace f4m_1401d7010

// @f4 0x1401d7260
// LipSynchAnimDB::LipAudioInterface::Request   lipsynchanim.cpp:2048
namespace f4m_1401d7270 {
class LipSynchAnim;

namespace BSExternalAudioIO {

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;

    uint32_t IncRef() {
        return static_cast<uint32_t>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }
};

struct ExternalLoad : public BSIntrusiveRefCounted {
    uint32_t uiBufferSize;
    uint32_t uiSourceSize;
    uint32_t uiStreamOffset;
    void* pBuffer;
};

class ExternalIOInterface {
public:
    virtual ~ExternalIOInterface();
    virtual int Request(const void* arNameID, ExternalLoad*& apPayload) const = 0;
};

} // namespace BSExternalAudioIO

class LipSynchAnim {
public:
    uint32_t uiNumFrames;
    uint32_t uiSampleRate;
    uint32_t uiDataSize;
    uint32_t uiFlags;
    void* pPhonemeData;
    void* pIntensityData;
    void* pLipData;
    bool bIsDataReady;
    BSExternalAudioIO::ExternalLoad externalLoad;
};

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {
        uint64_t uiUserArgs;
    };
    struct UDBTraits {
        void* pTraitsData[32];
    };
};

} // namespace LipSynchAnimDB

class LipSynchAnimObjQueueBase {
public:
    void* pQueueStorage[896];
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
};

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

struct EntryBase {
    ID nameID;
    volatile uint32_t uiFlags;  // state bits 28-30, changed by the loader threads
    uint64_t stateData[2];

    bool IsLoaded() const {
        uint32_t state = uiFlags & 0x70000000u;
        return state == 0x30000000u || state == 0x40000000u;
    }
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t uiResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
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
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
    typedef typename TraitsT::UDBTraits UDBTraits;
};

template <class EntryT>
class EntryQueue {
public:
    uint32_t uiLock;
    EntryT* pHead;
    EntryT** ppTail;

    void Push(EntryT* apEntry);
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint64_t s = static_cast<uint64_t>(uiStep + (BUCKETS - 1U));
        Buckets[s % BUCKETS].Push(apEntry);
    }
};

template <class EntryT, class DBT>
class RHandleType;

typedef Entry<
    LipSynchAnim*,
    EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs
> TargetEntry;

typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs ArgsT;

    ReqT* pTableA[N * 2];
    LipSynchAnimObjQueueBase Queue;
    ArgsT CArgsA[N];
    uint32_t uiSchedProtect;
    uint32_t uiSchedFlags[15];
    ReqT RescheduleSearchRequest;
    volatile uint32_t uiIDGen;
    uint32_t uiReserved;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t uiTableActive;
    void* pStreamerTail[7];
};

template <class TraitsT, class EntryT>
struct REntryCache {
    uint32_t uiCacheSize;
    void* pCacheTable;
    uint64_t uiMask;
    uint32_t uiCount;
    uint32_t uiEntryCount;
    void* pCacheAux[12];
};

struct IEntryDB {
    virtual ~IEntryDB();
    void* pInterfaceState[3];
};

template <class Traits, class EntryT>
struct EntryDBBase : public IEntryDB, public EntryDBBaseUtil, public Traits::UDBTraits {
    void* pBaseReserved[14];
    REntryCache<Traits, EntryT> Cache;
    Streamer<TargetHandle, 64> Stream;
    EntryBucketQueue<EntryT, 2> ReleaseQueue;
};

template <>
class EntryDB<LipSynchAnimDB::DBTraits>
    : public EntryDBBase<
          EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >,
          TargetEntry> {
};

} // namespace BSResource

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {

template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;

    RHandleType() : pEntry(nullptr) {}
    ~RHandleType() {
        if (pEntry) {
            DBT* db = DAT_1458d0790;
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                db->ReleaseQueue.Push(pEntry);
            }
        }
    }

    operator bool() const { return pEntry != nullptr; }
    EntryT* operator->() const { return pEntry; }
};

} // namespace BSResource

namespace LipSynchAnimDB {

BSResource::ErrorCode Request(const BSResource::ID& arNameID, BSResource::TargetHandle& arHandle);

class LipAudioInterface : public BSExternalAudioIO::ExternalIOInterface {
public:
    virtual ~LipAudioInterface();
    virtual BSResource::ErrorCode Request(const BSResource::ID& arNameID, BSExternalAudioIO::ExternalLoad*& apPayload) const;
};

} // namespace LipSynchAnimDB

// src: PC_PDB_2019 0x1401d7270
BSResource::ErrorCode LipSynchAnimDB::LipAudioInterface::Request(
    const BSResource::ID& arNameID,
    BSExternalAudioIO::ExternalLoad*& apPayload) const
{
    BSResource::TargetHandle hlipAnim;
    BSResource::ErrorCode err = LipSynchAnimDB::Request(arNameID, hlipAnim);
    if (err == BSResource::kNone && hlipAnim && hlipAnim->IsLoaded()) {
        BSResource::TargetEntry* pEntry = hlipAnim.pEntry;
        if (pEntry->data) {
            pEntry->data->externalLoad.IncRef();
            apPayload = &pEntry->data->externalLoad;
        }
    }
    return err;
}
}   // namespace f4m_1401d7270

// @f4 0x1401d9d00
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:380
namespace f4m_1401d9d10 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1401d9d10 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1401d9d10 {
    uint8_t pad00[0x18];
    StreamRequest_1401d9d10* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1401d9d10** ppSlot;
    Entry_1401d9d10* pEntry;
};

struct LightLock_1401d9d10 {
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

struct AutoLightLock_1401d9d10 {
    LightLock_1401d9d10* pLock;
    explicit AutoLightLock_1401d9d10(LightLock_1401d9d10& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1401d9d10() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1401d9d10* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_1401d9d10* req);

namespace BSResource {

struct Streamer_1401d9d10 {
    StreamRequest_1401d9d10* aTable[0x80];
    uint8_t padTable[0x1000];
    uint8_t kQueue[0x1000];
    LightLock_1401d9d10 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1401d9d10* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1401d9d10** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1401d9d10
bool Streamer_1401d9d10::ConsumeToSchedule(StreamRequest_1401d9d10** appDeadHead) {
    AutoLightLock_1401d9d10 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1401d9d10* pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
        _mm_mfence();
        Entry_1401d9d10* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7f);
                uint32_t slot = 0x80;
                uint32_t probes = 0x80;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1401d9d10* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7f;
                    --probes;
                } while (slot == 0x80);
                bScheduled = true;
                StreamRequest_1401d9d10** ppSlot = &aTable[slot];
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
}   // namespace f4m_1401d9d10

// @f4 0x1401da1d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_1401da1e0 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class LipSynchAnim;
struct LipSynchAnimDB {
    struct DBTraits {};
};

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs ArgsT;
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

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<LipSynchAnim*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<LipSynchAnimDB::DBTraits>>, 64> streamer;
    uint8_t unk101[0x2600 - 0x101];
    struct Queues {
        EntryQueue<EntryT> q[2];
        volatile uint32_t cur;
        __forceinline EntryQueue<EntryT>& Next() { uint32_t s = cur + 1U; return q[static_cast<size_t>(s) & 1U]; }
    } queues;

    void EmptyLoadQueue_1401da1e0();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::EmptyLoadQueue_1401da1e0() {
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            queues.Next().Push(entry);
        }
    }
}
}   // namespace f4m_1401da1e0

// @f4 0x1401da770
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_1401da780 {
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

class BSIStream {
public:
    BSIStream(const BSTSmartPointer<BSResource::Stream>& aspStream, bool abFlag);
    virtual ~BSIStream();
    uint64_t streamData[3];
};

class LipSynchAnim {
public:
    static LipSynchAnim* LoadFromStream(BSIStream& arStream);
};

namespace LipSynchAnimDB {
struct DBTraits {
    typedef LipSynchAnim* DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char*,
        const ArgsType&,
        DataType& arData) {
        BSIStream kStream(aspStream, true);
        arData = LipSynchAnim::LoadFromStream(kStream);
    }
};
}  // namespace LipSynchAnimDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[1184];
    EntryBucketQueue<EntryType, 2> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1401da780
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs& arArgs,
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
        LipSynchAnimDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_1401da780

// @f4 0x1401daa90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:598
namespace f4m_1401daaa0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1401daaa0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1401daaa0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1401daaa0* pLeft;
    StreamRequest_1401daaa0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1401daaa0** ppSlot;
    Entry_1401daaa0* pEntry;
};

struct LightLock_1401daaa0 {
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

struct AutoLightLock_1401daaa0 {
    LightLock_1401daaa0* pLock;
    explicit AutoLightLock_1401daaa0(LightLock_1401daaa0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1401daaa0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1401daaa0 {
    const char* pData;
    BSFixedString_1401daaa0& operator=(const BSFixedString_1401daaa0& rhs);
};

struct CArgs_1401daaa0 {
    uint64_t pad0;
    BSFixedString_1401daaa0 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1401daaa0** appDeadHead);
extern BSResource::StreamRequest_1401daaa0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1401daaa0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1401daaa0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1401daaa0*& arpDeadHead);

inline BSResource::BSFixedString_1401daaa0& BSResource::BSFixedString_1401daaa0::operator=(const BSResource::BSFixedString_1401daaa0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1401daaa0 {
    uint8_t pad00[0x400];
    StreamRequest_1401daaa0 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1401daaa0 aArgs[64];
    LightLock_1401daaa0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1401daaa0* pBestNode;
    StreamRequest_1401daaa0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1401daaa0* PopBestRequest(CArgs_1401daaa0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1401daaa0
Entry_1401daaa0* Streamer_1401daaa0::PopBestRequest(CArgs_1401daaa0* apArgs) {
    Entry_1401daaa0* pResult = 0;
    StreamRequest_1401daaa0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1401daaa0 guard(kLock);
            StreamRequest_1401daaa0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1401daaa0* right = pReq->pRight;
                    StreamRequest_1401daaa0* cur = pReq;
                    StreamRequest_1401daaa0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1401daaa0* parent = (StreamRequest_1401daaa0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1401daaa0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1401daaa0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1401daaa0* oldHead = pDeadHead;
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
}   // namespace f4m_1401daaa0

// @f4 0x1401dad20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:626
namespace f4m_1401dad30 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1401dad30 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1401dad30 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1401dad30* pLeft;
    StreamRequest_1401dad30* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1401dad30** ppSlot;
    Entry_1401dad30* pEntry;
};

struct LightLock_1401dad30 {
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

struct AutoLightLock_1401dad30 {
    LightLock_1401dad30* pLock;
    explicit AutoLightLock_1401dad30(LightLock_1401dad30& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1401dad30() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1401dad30 {
    const char* pData;
    BSFixedString_1401dad30& operator=(const BSFixedString_1401dad30& rhs);
};

struct CArgs_1401dad30 {
    uint64_t pad0;
    BSFixedString_1401dad30 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1401dad30** appDeadHead);
extern BSResource::StreamRequest_1401dad30* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1401dad30** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1401dad30* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1401dad30*& arpDeadHead);

inline BSResource::BSFixedString_1401dad30& BSResource::BSFixedString_1401dad30::operator=(const BSResource::BSFixedString_1401dad30& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1401dad30 {
    uint8_t pad00[0x400];
    StreamRequest_1401dad30 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1401dad30 aArgs[64];
    LightLock_1401dad30 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1401dad30* pBestNode;
    StreamRequest_1401dad30* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1401dad30* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1401dad30* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1401dad30
Entry_1401dad30* Streamer_1401dad30::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1401dad30* apArgs) {
    Entry_1401dad30* pResult = 0;
    StreamRequest_1401dad30* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1401dad30 guard(kLock);
            StreamRequest_1401dad30* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1401dad30* right = pReq->pRight;
                    StreamRequest_1401dad30* cur = pReq;
                    StreamRequest_1401dad30* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1401dad30* parent = (StreamRequest_1401dad30*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1401dad30*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1401dad30** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1401dad30* oldHead = pDeadHead;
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
}   // namespace f4m_1401dad30

// @f4 0x1401db220
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1401db230 {
// A string whose storage is shared and lifetime-managed by the BSFixedString routines.
class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The lip-synch database passes no per-request user arguments: this tag type is empty.
struct LipSynchAnimArgs
{
};

// What a streamer request carries for an entry: the user arguments and the name to look it up by.
struct StreamerArgs
{
    LipSynchAnimArgs UserArgs;
    BSFixedString NameText;

    StreamerArgs(const LipSynchAnimArgs& userArgs, const BSFixedString& nameText)
        : UserArgs(userArgs), NameText(nameText)
    {
    }
};

// A resource name: file, extension and directory hashes.
struct BSResourceID
{
    uint32_t uiFile;  // src: PDB 1.10.155 (BSResource::FileID)
    uint32_t uiExt;   // src: PDB 1.10.155 (BSResource::FileID)
    uint32_t uiDir;   // src: PDB 1.10.155 (BSResource::ID)
};

// The control word states of an entry live in bits 28 to 30 of Ctrl.
const uint32_t kEntryCtrlStateMask = 0x70000000;
const uint32_t kEntryCtrlStreaming = 0x30000000;

// A lip-synch animation database entry.
struct AnimEntry
{
    BSResourceID NameID;  // src: PDB 1.10.155 (BSResource::EntryBase)
    uint32_t Ctrl;        // src: PDB 1.10.155 (BSTAtomicValue<unsigned int>::Value)
    void* pStream;        // src: PDB 1.10.155 (BSResource::EntryBase)
    AnimEntry* pNext;
    void* Data;
    uint32_t UserFlags;
};

// The streamer that owns the queued entries, at 0x100 in the database base.
struct AnimStreamer
{
    void* state[7];
};

// The lip-synch animation database base.
struct AnimDBBase
{
    char cache[0x100];          // REntryCache plus the shared base state
    AnimStreamer EStreamer;     // src: PDB 1.10.155
};

bool BSResource_Streamer_Request(AnimStreamer* streamer, AnimEntry* entry, unsigned int priority, const StreamerArgs& args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(AnimDBBase* self, unsigned int priority, bool sameOrBetter);
void BSResource_EntryDBBase_LoadEntryFromQueue(AnimDBBase* self, AnimEntry* entry, const StreamerArgs& args, bool fromQueue);

int BSResource_EntryDBBase_QueueToStreamer(AnimDBBase* self, const char* apNameText, AnimEntry* apEntry, unsigned int aPriority,
                  const LipSynchAnimArgs& arUserArgs)
{
    StreamerArgs cargs(arUserArgs, BSFixedString(apNameText));

    unsigned int lowerPriority = aPriority ? aPriority - 1 : 0;
    int result = 6;
    if (!BSResource_Streamer_Request(&self->EStreamer, apEntry, aPriority, cargs))
    {
        do
        {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter(self, lowerPriority, true))
            {
                BSResource_EntryDBBase_LoadEntryFromQueue(self, apEntry, cargs, false);
                result = (apEntry->Ctrl & kEntryCtrlStateMask) != kEntryCtrlStreaming;
                break;
            }
        } while (!BSResource_Streamer_Request(&self->EStreamer, apEntry, aPriority, cargs));
    }
    return result;
}
}   // namespace f4m_1401db230

// @f4 0x1401db320
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:289
namespace f4m_1401db330 {
class LipSynchAnim;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace LipSynchAnimDB { struct DBTraits {}; }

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
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
template <>
class EntryDB<LipSynchAnimDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0790;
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
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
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

// src: PC_PDB_2019 0x1401db330
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1401db330

// @f4 0x1401db3d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:298
namespace f4m_1401db3e0 {
class LipSynchAnim;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace LipSynchAnimDB { struct DBTraits {}; }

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
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
template <>
class EntryDB<LipSynchAnimDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0790;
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
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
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

// src: PC_PDB_2019 0x1401db3e0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1401db3e0
