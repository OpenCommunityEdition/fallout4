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
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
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
    bool ReadMipsToTexture(BSTextureStreamer::Stream &arStream, char *apDest);
    bool BeginMipIteration(BSTextureStreamer::Stream &arStream);
    bool ReadNextMip(BSTextureStreamer::Stream &arStream, void *apDest, unsigned __int64 auiDestSize);
    bool SkipBytes(BSTextureStreamer::Stream &arStream, unsigned __int64 aSkipCount);
    void *pInputBuffer;
    char *pInputPos;
    char *pShadowPos;
    void *pShadowBuffer;
};

struct ReadState {
    bool ReadMipsToTexture(BSTextureStreamer::Stream &arStream, char *apDest);
    bool BeginMipIteration(BSTextureStreamer::Stream &arStream);
    bool ReadNextMip(BSTextureStreamer::Stream &arStream, void *apDest, unsigned __int64 auiDestSize);
    bool SkipBytes(BSTextureStreamer::Stream &arStream, unsigned __int64 aSkipCount);
    void StartNextFetch(BSTextureStreamer::Stream &arStream);
    void Wait(BSTextureStreamer::Stream &arStream);
    void *pBuffers[2];
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    char *pCurrentOut;
    unsigned __int64 uiPos;
    volatile unsigned int uiTags[2];
    unsigned int uiTagVals[2];
    unsigned int uiBufferSize;
    unsigned int uiRemainFetch;
    unsigned int uiRemainIn;
    unsigned int uiUncompSize;
    unsigned int uiWhichFetch;
    unsigned int uiWhichWait;
    unsigned int uiToFetch;
    unsigned int uiChunkRemain;
    unsigned int uiChunkToFetch;
    unsigned int uiFetchingChunk;
    unsigned int uiPriority;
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
    bool isSoftware;
};

class zlibStreamDetail : public BSTextureStreamer::StreamDetailI {
public:
    zlibStreamDetail();
    virtual void SetAllocators(void *(*alloc)(void *, unsigned int, unsigned int), void (*dealloc)(void *, void *));
    virtual void SetTotalOut(unsigned int aSize);
    virtual void SetAvailableIn(unsigned int aSize);
    virtual void SetAvailableOut(unsigned int aSize);
    virtual bool InputAvailable() const;
    virtual void SetInputBuffer(void *apBuffer);
    virtual bool InitStream();
    virtual void Uninitialize();
    virtual bool Reset();
    virtual unsigned __int64 GetTotalOut() const;
    virtual void SetOutputBuffer(void *apBuffer);
    virtual bool Inflate();
private:
    z_stream_s zlibStream;
};

struct Stream {
    Stream(BSEventFlag *apEventFlag);
    bool IsSoftware();
    bool Inflate();
    void SetStreamDetail(BSTextureStreamer::StreamDetailI *apDetail);
    void Uninitialize();
    bool Reset();
    void SetAllocators(void *(*alloc)(void *, unsigned int, unsigned int), void (*dealloc)(void *, void *));
    bool InitStream();
    bool InputAvailable() const;
    unsigned __int64 GetTotalOut() const;
    void SetInputBuffer(void *apBuffer);
    void SetOutputBuffer(void *apBuffer);
    void SetTotalOut(unsigned int aSize);
    void SetAvailableIn(unsigned int aSize);
    void SetAvailableOut(unsigned int aSize);
    unsigned int GetMaxCompressedChunkSize() const;
    unsigned int GetMaxUncompressedChunkSize() const;
private:
    BSTextureStreamer::StreamDetailI *pStreamDetail;
public:
    const BSTextureStreamer::ChunkDesc *pChunkA;
    const unsigned int *puiUncompressedSizesA;
    BSTextureStreamer::PreloadState *pPreload;
    BSTextureStreamer::ReadState *pRead;
    BSEventFlag *pEventFlag;
    void *pShadowBuffer;
    unsigned int uiShadowBufferSize;
    unsigned int uiShadowAvail;
    unsigned int uiChunkCount;
    unsigned int uiCurrentChunk;
    unsigned int uiCurrentMip;
    unsigned int uiFirstAvailChunk;
    unsigned int uiLastAvailChunk;
};

class Pager : public BSBTreeFile::MemoryPager {
public:
    Pager(unsigned int auiPageCount);
    ~Pager();
};

class LocalHeap {
public:
    struct Block {
        unsigned __int64 uiSizeFlags;
        BSTextureStreamer::LocalHeap::Block *pPrev;
    };
    struct FreeBlock : public BSTextureStreamer::LocalHeap::Block {
        BSTextureStreamer::LocalHeap::FreeBlock *pLeft;
        BSTextureStreamer::LocalHeap::FreeBlock *pRight;
        BSTextureStreamer::LocalHeap::FreeBlock **ppRoot;
        BSTextureStreamer::LocalHeap::FreeBlock *pLeftSibling;
        BSTextureStreamer::LocalHeap::FreeBlock *pRightSibling;
        unsigned __int64 uiParentAndBlack;
    };
    struct FreeBlockAccess {
        static bool IsBlack(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return (apBlock->uiParentAndBlack & uiBlackBitMaskC) != 0;
        }
        static bool IsRed(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return (apBlock->uiParentAndBlack & uiBlackBitMaskC) == 0;
        }
        static void SetBlack(BSTextureStreamer::LocalHeap::FreeBlock *apBlock, bool abBlack) {
            if (abBlack)
                apBlock->uiParentAndBlack |= uiBlackBitMaskC;
            else
                apBlock->uiParentAndBlack &= ~uiBlackBitMaskC;
        }
        static void SetRed(BSTextureStreamer::LocalHeap::FreeBlock *apBlock, bool abRed) { SetBlack(apBlock, !abRed); }
        static BSTextureStreamer::LocalHeap::FreeBlock *QParent(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return reinterpret_cast<BSTextureStreamer::LocalHeap::FreeBlock *>(apBlock->uiParentAndBlack & ~uiBlackBitMaskC);
        }
        static void SetParent(BSTextureStreamer::LocalHeap::FreeBlock *apBlock, BSTextureStreamer::LocalHeap::FreeBlock *apParent) {
            apBlock->uiParentAndBlack &= uiBlackBitMaskC;
            apBlock->uiParentAndBlack |= reinterpret_cast<unsigned __int64>(apParent);
        }
        static BSTextureStreamer::LocalHeap::FreeBlock *QLeftChild(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return apBlock->pLeft;
        }
        static BSTextureStreamer::LocalHeap::FreeBlock *QRightChild(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return apBlock->pRight;
        }
        static void SetLeftChild(BSTextureStreamer::LocalHeap::FreeBlock *apBlock, BSTextureStreamer::LocalHeap::FreeBlock *apChild) {
            apBlock->pLeft = apChild;
        }
        static void SetRightChild(BSTextureStreamer::LocalHeap::FreeBlock *apBlock, BSTextureStreamer::LocalHeap::FreeBlock *apChild) {
            apBlock->pRight = apChild;
        }
        static BSTextureStreamer::LocalHeap::FreeBlock **QRootPtr(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return apBlock->ppRoot;
        }
        static void SetRootPtr(BSTextureStreamer::LocalHeap::FreeBlock *apBlock, BSTextureStreamer::LocalHeap::FreeBlock **appRoot) {
            apBlock->ppRoot = appRoot;
        }
        static unsigned __int64 QMaxKeyValue() { return 0xFFFFFFFFFFFFFFFF; }
        static const unsigned __int64 QKey(const BSTextureStreamer::LocalHeap::FreeBlock *apBlock) {
            return apBlock->uiSizeFlags & 0x3FFFFFFFFFFFFFFF;
        }
        static const unsigned __int64 uiBlackBitMaskC = 1;
    };
    typedef BSTIntrusiveRBTree<BSTextureStreamer::LocalHeap::FreeBlock, unsigned __int64, BSTextureStreamer::LocalHeap::FreeBlockAccess> FreeBlockTree;
private:
    void InsertFreeBlock(BSTextureStreamer::LocalHeap::FreeBlock *apFreeBlock);
    void RemoveFreeBlock(BSTextureStreamer::LocalHeap::FreeBlock *apFreeBlock);
    BSTextureStreamer::LocalHeap::Block *GetSuccessor(BSTextureStreamer::LocalHeap::Block *apBlock) const;
    static BSTextureStreamer::LocalHeap::Block *GetPredecessor(const BSTextureStreamer::LocalHeap::Block *apBlock);
public:
    LocalHeap();
    ~LocalHeap();
    static unsigned int QLargestSupportedBlockSize();
    void *Allocate(unsigned int auiSize);
    void Deallocate(void *apBuffer);
private:
    static const unsigned int uiMinSizeAlignOffsetC;
    static const unsigned int uiMinSizeAlignMaskC;
    char *pMemoryBase;
    BSTextureStreamer::LocalHeap::FreeBlock *pFreeList;
    unsigned int uiFreeBlocks;
    unsigned int uiAllocatedBlocks;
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
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> Desc;
    unsigned int uiUncompressedSizesA[4];
    unsigned __int64 uiParentAndBlack;
    BSTextureStreamer::TextureRequest *pLeft;
    BSTextureStreamer::TextureRequest *pRight;
    BSTextureStreamer::TextureRequest **ppRoot;
    BSTextureStreamer::TextureRequest *pNext;
    BSTextureStreamer::TextureRequest *pAuxBatchLink;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;
    NiPointer<NiTexture> spTexture;
    BSFixedString Name;
    volatile unsigned int *puiUserTag;
    void *pInputBuffer;
    unsigned int uiMinLODOrSlice;
    unsigned int uiPriority;
    unsigned int uiReqID;
    unsigned int uiTotalLoadSize;
    volatile unsigned int uiIoTag;
    unsigned int uiIoTagValue;
    unsigned short usFirstDesiredChunk;
    unsigned short usLastDesiredChunk;
    BSTextureStreamer::TextureRequestType eType;
    bool bForceSRGB;
    bool bAllowDegrade;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
};

struct TextureRequestAccess {
    static bool IsBlack(const BSTextureStreamer::TextureRequest *apReq);
    static bool IsRed(const BSTextureStreamer::TextureRequest *apReq);
    static void SetBlack(BSTextureStreamer::TextureRequest *apReq, bool abBlack);
    static void SetRed(BSTextureStreamer::TextureRequest *apReq, bool abRed);
    static BSTextureStreamer::TextureRequest *QParent(const BSTextureStreamer::TextureRequest *apReq);
    static void SetParent(BSTextureStreamer::TextureRequest *apReq, BSTextureStreamer::TextureRequest *apParent);
    static BSTextureStreamer::TextureRequest *QLeftChild(const BSTextureStreamer::TextureRequest *apReq);
    static BSTextureStreamer::TextureRequest *QRightChild(const BSTextureStreamer::TextureRequest *apReq);
    static void SetLeftChild(BSTextureStreamer::TextureRequest *apReq, BSTextureStreamer::TextureRequest *apChild);
    static void SetRightChild(BSTextureStreamer::TextureRequest *apReq, BSTextureStreamer::TextureRequest *apChild);
    static BSTextureStreamer::TextureRequest **QRootPtr(const BSTextureStreamer::TextureRequest *apReq);
    static void SetRootPtr(BSTextureStreamer::TextureRequest *apReq, BSTextureStreamer::TextureRequest **appRoot);
    static unsigned __int64 QMaxKeyValue();
    static unsigned __int64 QKey(const BSTextureStreamer::TextureRequest *apReq);
    static const unsigned __int64 uiBlackBitMaskC;
};

struct TextureEscalateRequest {
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;
};

class Manager : public BSThread, public BSTEventSink<BSResource::NameFoundEvent>, public BSTEventSink<BSResource::Archive2::RegisteredEvent>, public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>, public BSTSingletonSDM<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct UpdateContext {
        UpdateContext();
        ~UpdateContext();
        BSTextureStreamer::LocalHeap Heap;
        BSTextureStreamer::TextureModifyBatch WaitQueue;
        BSTextureStreamer::TextureModifyBatch RescheduleQueue;
    };
    typedef BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> IndexType;
    typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> EntryType;
    static void *zscrapAllocate(void *apHeap, unsigned int auiNumItems, unsigned int auiSize);
    static void zscrapDeallocate(void *apHeap, void *apPtr);
    void Schedule(BSTextureStreamer::TextureRequest *apReq);
    void Unschedule(BSTextureStreamer::TextureRequest *apReq);
    void ReleaseRequest(BSTextureStreamer::TextureRequest *&apReq);
    void PushBatch(BSTextureStreamer::TextureModifyBatch &arBatch, BSTextureStreamer::TextureRequest *apReq);
    void ResetBatch(BSTextureStreamer::TextureModifyBatch &arBatch);
    void ScheduleList(BSTextureStreamer::TextureRequest **appList);
    void ConsumeRescheduleRequests(BSTextureStreamer::Manager::UpdateContext &arCtx);
    void ConsumeToSchedule(BSTextureStreamer::Manager::UpdateContext &arCtx);
    static bool UseHardwareDecompress(const BSTextureStreamer::TextureRequest *);
    void DecompressStreamedLoad(BSTextureStreamer::TextureRequest *apReq);
    static unsigned int CalculateTotalSrcSize(BSTextureStreamer::TextureRequest *apReq);
    void StartStreamingChunks(BSTextureStreamer::TextureRequest *apReq);
    Manager();
    virtual ~Manager();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &, BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &, BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent &, BSTEventSource<BSResource::NameFoundEvent> *);
    void Refresh();
    bool GetDesc(const BSResource::ID &arID, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc);
    bool ExistsIn(const BSResource::ID &arID);
    BSResource::ErrorCode LoadChunks(BSTextureStreamer::TextureRequest *apReq);
    BSResource::ErrorCode LoadChunks(NiTexture *apTexure, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc, const unsigned int *apuiUncompressedSizesA, unsigned int auiChunkCount, unsigned int auiDataFileIndex, unsigned int auiFirstChunk, unsigned int auiLastChunk, bool abArray, unsigned int auiSlice);
    bool RequestPrefetch(const BSResource::ID &arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
    bool RequestPrefetch(const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
    void SignalWork();
    bool Request(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, const char *apName, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc, bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);
    bool RequestLoadForArraySlice(NiTexture *apTexture, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc, unsigned int auiSlice, unsigned int auiPriority, volatile unsigned int *apTag);
    void PostLoadChunks(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, NiTexture *apTexture, BSResource::ErrorCode aeResult);
    bool Demand(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, const char *apName, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc, bool abForceSRGB, unsigned int auiMinLOD, bool aAllowDegrade);
    bool EscalateHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle);
    BSResource::ErrorCode WaitForStreamedHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle);
    void HandleLoadRequest(BSTextureStreamer::TextureModifyBatch &arWaitQueue, BSTextureStreamer::LocalHeap &arHeap, BSTextureStreamer::TextureRequest *apReq);
    void HandleModifyRequest(BSTextureStreamer::TextureModifyBatch &arWaitQueue, BSTextureStreamer::TextureModifyBatch &arRescheduleQueue, BSTextureStreamer::LocalHeap &arHeap, BSTextureStreamer::TextureRequest *apReq);
    void HandleUpgradeLoadRequest(BSTextureStreamer::TextureModifyBatch &arWaitQueue, BSTextureStreamer::LocalHeap &arHeap, BSTextureStreamer::TextureRequest *apReq);
    void HandleLoadToArraySliceRequest(BSTextureStreamer::TextureModifyBatch &arWaitQueue, BSTextureStreamer::LocalHeap &arHeap, BSTextureStreamer::TextureRequest *apReq);
    virtual unsigned int ThreadProc();
    bool TryAddToBatch(BSTextureStreamer::TextureModifyBatch &arBatch, NiTexture *apTexture, volatile unsigned int *apTag, unsigned int aPriorityOffset);
    bool SubmitBatch(BSTextureStreamer::TextureModifyBatch &arBatch);
    void ReleaseBatch(BSTextureStreamer::TextureModifyBatch &arBatch);
    BSTextureStreamer::TextureRequest *RequestQueueAlloc();
private:
    BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureRequest, 2048, 0> RequestQueue;
    BSTLocklessQueue::ObjMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 32, 0> EscalateQueue;
    std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI> > pThreadZStream;
    void *pThreadShadowBuffer;
    BSTextureStreamer::TextureRequest *pRootRequest;
    BSTextureStreamer::TextureRequest *pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    BSTextureStreamer::Pager Pg;
    BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> Tr;
    BSTSet<BSResource::ID, BSTScatterTableDefaultHashPolicy> LooseTexturesToRemove;
    bool bRun;
    volatile bool bThreadActive;
};

struct TextureModifyBatchNoLimit : public BSTextureStreamer::TextureModifyBatch {
    TextureModifyBatchNoLimit();
private:
    virtual BSTextureStreamer::TextureRequest *AllocRequest();
    virtual void Cleanup();
    BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512> TextureRequestArena;
    BSTextureStreamer::TextureRequest *pAvailRequests;
    BSTextureStreamer::TextureRequest *pPendingDegradeRequests;
    bool bCleanupPassPending;
};

}  // namespace BSTextureStreamer
