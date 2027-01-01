#pragma once
#include <memory>
#include "bscore/bseventflags.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bstextureindex.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "sdk/zlib/zlib127/zlib.h"

class BSEventFlag;
class NiTexture;
struct BSTObjectArenaHeapAlloc;
template <class T, class U, class V> class BSTIntrusiveRBTree;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSGraphics { struct TextureHeader; }
namespace BSResource { class Stream; struct ID; struct NameFoundEvent; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BSResource { namespace Archive2 { class RegisteredEvent; struct ClearRegistryEvent; }}
namespace BSTextureDB { struct DBTraits; }
namespace BSTextureStreamer { class LocalHeap; class Manager; class Pager; class StreamDetailI; struct ChunkDesc; struct PreloadState; struct ReadState; struct Stream; struct TextureEscalateRequest; struct TextureRequest; template <class T> struct NativeDesc; }

namespace BSTextureStreamer {

struct PreloadState {
    bool ReadMipsToTexture(BSTextureStreamer::Stream & arStream, char * apDest);
    bool BeginMipIteration(BSTextureStreamer::Stream & arStream);
    bool ReadNextMip(BSTextureStreamer::Stream & arStream, void * apDest, unsigned __int64 auiDestSize);
    bool SkipBytes(BSTextureStreamer::Stream & arStream, unsigned __int64 aSkipCount);
    void * pInputBuffer;  // 0x0
    char * pInputPos;  // 0x8
    char * pShadowPos;  // 0x10
    void * pShadowBuffer;  // 0x18
};

struct ReadState {
    bool ReadMipsToTexture(BSTextureStreamer::Stream & arStream, char * apDest);
    bool BeginMipIteration(BSTextureStreamer::Stream & arStream);
    bool ReadNextMip(BSTextureStreamer::Stream & arStream, void * apDest, unsigned __int64 auiDestSize);
    bool SkipBytes(BSTextureStreamer::Stream & arStream, unsigned __int64 aSkipCount);
    void StartNextFetch(BSTextureStreamer::Stream & arStream);
    void Wait(BSTextureStreamer::Stream & arStream);
    void * pBuffers[2];  // 0x0
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x10
    char * pCurrentOut;  // 0x18
    unsigned __int64 uiPos;  // 0x20
    volatile unsigned int uiTags[2];  // 0x28
    unsigned int uiTagVals[2];  // 0x30
    unsigned int uiBufferSize;  // 0x38
    unsigned int uiRemainFetch;  // 0x3c
    unsigned int uiRemainIn;  // 0x40
    unsigned int uiUncompSize;  // 0x44
    unsigned int uiWhichFetch;  // 0x48
    unsigned int uiWhichWait;  // 0x4c
    unsigned int uiToFetch;  // 0x50
    unsigned int uiChunkRemain;  // 0x54
    unsigned int uiChunkToFetch;  // 0x58
    unsigned int uiFetchingChunk;  // 0x5c
    unsigned int uiPriority;  // 0x60
};

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void SetAllocators(void * (*)(void *, unsigned int, unsigned int), void (*)(void *, void *)) = 0;
    virtual void SetTotalOut(unsigned int) = 0;
    virtual void SetAvailableIn(unsigned int) = 0;
    virtual void SetAvailableOut(unsigned int) = 0;
    virtual bool InputAvailable() const = 0;
    virtual void SetInputBuffer(void *) = 0;
    virtual bool InitStream() = 0;
    virtual void Uninitialize() = 0;
    virtual bool Reset() = 0;
    virtual unsigned __int64 GetTotalOut() const = 0;
    virtual void SetOutputBuffer(void *) = 0;
    virtual bool Inflate() = 0;
    StreamDetailI(bool software);
    bool IsSoftwareStream() const;
private:
    bool isSoftware;  // 0x8
};

class zlibStreamDetail : public BSTextureStreamer::StreamDetailI {
public:
    zlibStreamDetail();
    virtual void SetAllocators(void * (*alloc)(void *, unsigned int, unsigned int), void (*dealloc)(void *, void *));
    virtual void SetTotalOut(unsigned int aSize);
    virtual void SetAvailableIn(unsigned int aSize);
    virtual void SetAvailableOut(unsigned int aSize);
    virtual bool InputAvailable() const;
    virtual void SetInputBuffer(void * apBuffer);
    virtual bool InitStream();
    virtual void Uninitialize();
    virtual bool Reset();
    virtual unsigned __int64 GetTotalOut() const;
    virtual void SetOutputBuffer(void * apBuffer);
    virtual bool Inflate();
private:
    z_stream_s zlibStream;  // 0x10
};

struct Stream {
    Stream(BSEventFlag * apEventFlag);
    bool IsSoftware();
    bool Inflate();
    void SetStreamDetail(BSTextureStreamer::StreamDetailI * apDetail);
    void Uninitialize();
    bool Reset();
    void SetAllocators(void * (*alloc)(void *, unsigned int, unsigned int), void (*dealloc)(void *, void *));
    bool InitStream();
    bool InputAvailable() const;
    unsigned __int64 GetTotalOut() const;
    void SetInputBuffer(void * apBuffer);
    void SetOutputBuffer(void * apBuffer);
    void SetTotalOut(unsigned int aSize);
    void SetAvailableIn(unsigned int aSize);
    void SetAvailableOut(unsigned int aSize);
    unsigned int GetMaxCompressedChunkSize() const;
    unsigned int GetMaxUncompressedChunkSize() const;
private:
    BSTextureStreamer::StreamDetailI * pStreamDetail;  // 0x0
public:
    const BSTextureStreamer::ChunkDesc * pChunkA;  // 0x8
    const unsigned int * puiUncompressedSizesA;  // 0x10
    BSTextureStreamer::PreloadState * pPreload;  // 0x18
    BSTextureStreamer::ReadState * pRead;  // 0x20
    BSEventFlag * pEventFlag;  // 0x28
    void * pShadowBuffer;  // 0x30
    unsigned int uiShadowBufferSize;  // 0x38
    unsigned int uiShadowAvail;  // 0x3c
    unsigned int uiChunkCount;  // 0x40
    unsigned int uiCurrentChunk;  // 0x44
    unsigned int uiCurrentMip;  // 0x48
    unsigned int uiFirstAvailChunk;  // 0x4c
    unsigned int uiLastAvailChunk;  // 0x50
};

class Pager : public BSBTreeFile::MemoryPager {
public:
    Pager(unsigned int auiPageCount);
    ~Pager();
};

class LocalHeap {
public:
    struct Block {
        unsigned __int64 uiSizeFlags;  // 0x0
        BSTextureStreamer::LocalHeap::Block * pPrev;  // 0x8
    };
    struct FreeBlock : public BSTextureStreamer::LocalHeap::Block {
        BSTextureStreamer::LocalHeap::FreeBlock * pLeft;  // 0x10
        BSTextureStreamer::LocalHeap::FreeBlock * pRight;  // 0x18
        BSTextureStreamer::LocalHeap::FreeBlock ** ppRoot;  // 0x20
        BSTextureStreamer::LocalHeap::FreeBlock * pLeftSibling;  // 0x28
        BSTextureStreamer::LocalHeap::FreeBlock * pRightSibling;  // 0x30
        unsigned __int64 uiParentAndBlack;  // 0x38
    };
    struct FreeBlockAccess {
        static bool IsBlack(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static bool IsRed(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static void SetBlack(BSTextureStreamer::LocalHeap::FreeBlock * apBlock, bool abBlack);
        static void SetRed(BSTextureStreamer::LocalHeap::FreeBlock * apBlock, bool abRed);
        static BSTextureStreamer::LocalHeap::FreeBlock * QParent(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static void SetParent(BSTextureStreamer::LocalHeap::FreeBlock * apBlock, BSTextureStreamer::LocalHeap::FreeBlock * apParent);
        static BSTextureStreamer::LocalHeap::FreeBlock * QLeftChild(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static BSTextureStreamer::LocalHeap::FreeBlock * QRightChild(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static void SetLeftChild(BSTextureStreamer::LocalHeap::FreeBlock * apBlock, BSTextureStreamer::LocalHeap::FreeBlock * apChild);
        static void SetRightChild(BSTextureStreamer::LocalHeap::FreeBlock * apBlock, BSTextureStreamer::LocalHeap::FreeBlock * apChild);
        static BSTextureStreamer::LocalHeap::FreeBlock ** QRootPtr(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static void SetRootPtr(BSTextureStreamer::LocalHeap::FreeBlock * apBlock, BSTextureStreamer::LocalHeap::FreeBlock ** appRoot);
        static unsigned __int64 QMaxKeyValue();
        static const unsigned __int64 QKey(const BSTextureStreamer::LocalHeap::FreeBlock * apBlock);
        static const unsigned __int64 uiBlackBitMaskC;
    };
    typedef BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock, unsigned __int64, BSTextureStreamer::LocalHeap::FreeBlockAccess> FreeBlockTree;
private:
    void InsertFreeBlock(BSTextureStreamer::LocalHeap::FreeBlock * apFreeBlock);
    void RemoveFreeBlock(BSTextureStreamer::LocalHeap::FreeBlock * apFreeBlock);
    BSTextureStreamer::LocalHeap::Block * GetSuccessor(BSTextureStreamer::LocalHeap::Block * apBlock) const;
    static BSTextureStreamer::LocalHeap::Block * GetPredecessor(const BSTextureStreamer::LocalHeap::Block * apBlock);
public:
    LocalHeap();
    ~LocalHeap();
    static unsigned int QLargestSupportedBlockSize();
    void * Allocate(unsigned int auiSize);
    void Deallocate(void * apBuffer);
private:
    static const unsigned int uiMinSizeAlignOffsetC;
    static const unsigned int uiMinSizeAlignMaskC;
    char * pMemoryBase;  // 0x0
    BSTextureStreamer::LocalHeap::FreeBlock * pFreeList;  // 0x8
    unsigned int uiFreeBlocks;  // 0x10
    unsigned int uiAllocatedBlocks;  // 0x14
};

enum TextureRequestType {
    TRT_MODIFY,
    TRT_ARRAY_LOAD,
    TRT_FULL_LOAD,
    TRT_UPGRADE_LOAD,
    TRT_TOTAL,
};

struct TextureRequest {
    TextureRequest(bool abQueueAllocated);
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> Desc;  // 0x0
    unsigned int uiUncompressedSizesA[4];  // 0x80
    unsigned __int64 uiParentAndBlack;  // 0x90
    BSTextureStreamer::TextureRequest * pLeft;  // 0x98
    BSTextureStreamer::TextureRequest * pRight;  // 0xa0
    BSTextureStreamer::TextureRequest ** ppRoot;  // 0xa8
    BSTextureStreamer::TextureRequest * pNext;  // 0xb0
    BSTextureStreamer::TextureRequest * pAuxBatchLink;  // 0xb8
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;  // 0xc0
    NiPointer<NiTexture> spTexture;  // 0xc8
    BSFixedString Name;  // 0xd0
    volatile unsigned int * puiUserTag;  // 0xd8
    void * pInputBuffer;  // 0xe0
    unsigned int uiMinLODOrSlice;  // 0xe8
    unsigned int uiPriority;  // 0xec
    unsigned int uiReqID;  // 0xf0
    unsigned int uiTotalLoadSize;  // 0xf4
    volatile unsigned int uiIoTag;  // 0xf8
    unsigned int uiIoTagValue;  // 0xfc
    unsigned short usFirstDesiredChunk;  // 0x100
    unsigned short usLastDesiredChunk;  // 0x102
    BSTextureStreamer::TextureRequestType eType;  // 0x104
    bool bForceSRGB;  // 0x108
    bool bAllowDegrade;  // 0x109
    bool bEscalated;  // 0x10a
    bool bQueueAllocated;  // 0x10b
    bool bNeedTagSignal;  // 0x10c
    bool bDegradeInProgress;  // 0x10d
};

struct TextureRequestAccess {
    static bool IsBlack(const BSTextureStreamer::TextureRequest * apReq);
    static bool IsRed(const BSTextureStreamer::TextureRequest * apReq);
    static void SetBlack(BSTextureStreamer::TextureRequest * apReq, bool abBlack);
    static void SetRed(BSTextureStreamer::TextureRequest * apReq, bool abRed);
    static BSTextureStreamer::TextureRequest * QParent(const BSTextureStreamer::TextureRequest * apReq);
    static void SetParent(BSTextureStreamer::TextureRequest * apReq, BSTextureStreamer::TextureRequest * apParent);
    static BSTextureStreamer::TextureRequest * QLeftChild(const BSTextureStreamer::TextureRequest * apReq);
    static BSTextureStreamer::TextureRequest * QRightChild(const BSTextureStreamer::TextureRequest * apReq);
    static void SetLeftChild(BSTextureStreamer::TextureRequest * apReq, BSTextureStreamer::TextureRequest * apChild);
    static void SetRightChild(BSTextureStreamer::TextureRequest * apReq, BSTextureStreamer::TextureRequest * apChild);
    static BSTextureStreamer::TextureRequest ** QRootPtr(const BSTextureStreamer::TextureRequest * apReq);
    static void SetRootPtr(BSTextureStreamer::TextureRequest * apReq, BSTextureStreamer::TextureRequest ** appRoot);
    static unsigned __int64 QMaxKeyValue();
    static unsigned __int64 QKey(const BSTextureStreamer::TextureRequest * apReq);
    static const unsigned __int64 uiBlackBitMaskC;
};

struct TextureEscalateRequest {
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;  // 0x0
};

class Manager : public BSThread, public BSTEventSink<BSResource::NameFoundEvent>, public BSTEventSink<BSResource::Archive2::RegisteredEvent>, public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>, public BSTSingletonSDM<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct UpdateContext {
        UpdateContext();
        ~UpdateContext();
        BSTextureStreamer::LocalHeap Heap;  // 0x0
        BSTextureStreamer::TextureModifyBatch WaitQueue;  // 0x18
        BSTextureStreamer::TextureModifyBatch RescheduleQueue;  // 0x30
    };
    typedef BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> IndexType;
    typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> EntryType;
    static void * zscrapAllocate(void * apHeap, unsigned int auiNumItems, unsigned int auiSize);
    static void zscrapDeallocate(void * apHeap, void * apPtr);
    void Schedule(BSTextureStreamer::TextureRequest * apReq);
    void Unschedule(BSTextureStreamer::TextureRequest * apReq);
    void ReleaseRequest(BSTextureStreamer::TextureRequest *& apReq);
    void PushBatch(BSTextureStreamer::TextureModifyBatch & arBatch, BSTextureStreamer::TextureRequest * apReq);
    void ResetBatch(BSTextureStreamer::TextureModifyBatch & arBatch);
    void ScheduleList(BSTextureStreamer::TextureRequest ** appList);
    void ConsumeRescheduleRequests(BSTextureStreamer::Manager::UpdateContext & arCtx);
    void ConsumeToSchedule(BSTextureStreamer::Manager::UpdateContext & arCtx);
    static bool UseHardwareDecompress(const BSTextureStreamer::TextureRequest *);
    void DecompressStreamedLoad(BSTextureStreamer::TextureRequest * apReq);
    static unsigned int CalculateTotalSrcSize(BSTextureStreamer::TextureRequest * apReq);
    void StartStreamingChunks(BSTextureStreamer::TextureRequest * apReq);
    Manager();
    virtual ~Manager();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &, BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &, BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent &, BSTEventSource<BSResource::NameFoundEvent> *);
    void Refresh();
    bool GetDesc(const BSResource::ID & arID, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arDesc);
    bool ExistsIn(const BSResource::ID & arID);
    BSResource::ErrorCode LoadChunks(BSTextureStreamer::TextureRequest * apReq);
    BSResource::ErrorCode LoadChunks(NiTexture * apTexure, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arDesc, const unsigned int * apuiUncompressedSizesA, unsigned int auiChunkCount, unsigned int auiDataFileIndex, unsigned int auiFirstChunk, unsigned int auiLastChunk, bool abArray, unsigned int auiSlice);
    bool RequestPrefetch(const BSResource::ID & arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
    bool RequestPrefetch(const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
    void SignalWork();
    bool Request(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > & arHandle, const char * apName, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arDesc, bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);
    bool RequestLoadForArraySlice(NiTexture * apTexture, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arDesc, unsigned int auiSlice, unsigned int auiPriority, volatile unsigned int * apTag);
    void PostLoadChunks(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > & arHandle, NiTexture * apTexture, BSResource::ErrorCode aeResult);
    bool Demand(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > & arHandle, const char * apName, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> & arDesc, bool abForceSRGB, unsigned int auiMinLOD, bool aAllowDegrade);
    bool EscalateHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > & arHandle);
    BSResource::ErrorCode WaitForStreamedHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > & arHandle);
    void HandleLoadRequest(BSTextureStreamer::TextureModifyBatch & arWaitQueue, BSTextureStreamer::LocalHeap & arHeap, BSTextureStreamer::TextureRequest * apReq);
    void HandleModifyRequest(BSTextureStreamer::TextureModifyBatch & arWaitQueue, BSTextureStreamer::TextureModifyBatch & arRescheduleQueue, BSTextureStreamer::LocalHeap & arHeap, BSTextureStreamer::TextureRequest * apReq);
    void HandleUpgradeLoadRequest(BSTextureStreamer::TextureModifyBatch & arWaitQueue, BSTextureStreamer::LocalHeap & arHeap, BSTextureStreamer::TextureRequest * apReq);
    void HandleLoadToArraySliceRequest(BSTextureStreamer::TextureModifyBatch & arWaitQueue, BSTextureStreamer::LocalHeap & arHeap, BSTextureStreamer::TextureRequest * apReq);
    virtual unsigned int ThreadProc();
    bool TryAddToBatch(BSTextureStreamer::TextureModifyBatch & arBatch, NiTexture * apTexture, volatile unsigned int * apTag, unsigned int aPriorityOffset);
    bool SubmitBatch(BSTextureStreamer::TextureModifyBatch & arBatch);
    void ReleaseBatch(BSTextureStreamer::TextureModifyBatch & arBatch);
    BSTextureStreamer::TextureRequest * RequestQueueAlloc();
private:
    BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureRequest, 2048, 0> RequestQueue;  // 0x80
    BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 32, 0> EscalateQueue;  // 0x98480
    std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI> > pThreadZStream;  // 0x98d80
    void * pThreadShadowBuffer;  // 0x98d88
    BSTextureStreamer::TextureRequest * pRootRequest;  // 0x98d90
    BSTextureStreamer::TextureRequest * pLowestRequest;  // 0x98d98
    BSEventFlag HasWork;  // 0x98da0
    BSEventFlag AnyTextureComplete;  // 0x98da8
    BSReadWriteLock StreamArrayLock;  // 0x98db0
    BSTextureStreamer::Pager Pg;  // 0x98db8
    BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> Tr;  // 0x98dc0
    BSTSet<BSResource::ID, BSTScatterTableDefaultHashPolicy> LooseTexturesToRemove;  // 0x99a20
    bool bRun;  // 0x99a50
    volatile bool bThreadActive;  // 0x99a51
};

struct TextureModifyBatchNoLimit : public BSTextureStreamer::TextureModifyBatch {
    TextureModifyBatchNoLimit();
private:
    virtual BSTextureStreamer::TextureRequest * AllocRequest();
    virtual void Cleanup();
    BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512> TextureRequestArena;  // 0x18
    BSTextureStreamer::TextureRequest * pAvailRequests;  // 0x50
    BSTextureStreamer::TextureRequest * pPendingDegradeRequests;  // 0x58
    bool bCleanupPassPending;  // 0x60
};

}  // namespace BSTextureStreamer
