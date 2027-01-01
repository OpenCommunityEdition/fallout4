#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssemaphore.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstmessagequeue.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"

class BSFadeNode;
class BSGeometry;
class BSTArrayHeapAllocator;
class BSTriShape;
class ExtraCombinedRefs;
class NiNode;
class QueuedFile;
class TESObjectCELL;
class TESWorldSpace;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSCombinedCellGeometryDB { class CDX; class CDXInfoKey; class Data; class LoadTask; class Unpacker; struct DBTraits; }
namespace BSBTreeFile { template <class T, class U, int V> struct PGFSEDL; }
namespace BSPrecomputedVisibility { class CellVisibilityData; }
namespace BSPrecomputedVisibility { namespace BSVisDB { struct DBTraits; }}
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSResource { namespace Archive2 { struct ClearRegistryEvent; }}

namespace BGSCombinedCellGeometryDB {

struct CDXHeader {
    CDXHeader(unsigned int);
    CDXHeader();
    unsigned int Magic;  // 0x0
    unsigned int Count;  // 0x4
};

class CDXInfoKey {
public:
    enum ResourceType {
        RT_STATIC_GEOM,
        RT_LIGHTING_MATERIAL,
        RT_EFFECT_MATERIAL,
        RT_TEXTURE,
        RT_TEXTURE_SRGB,
        RT_MODEL,
        RT_REF_KEY,
        RT_VISIBILITY,
        RT_NONE,
    };
    static BGSCombinedCellGeometryDB::CDXInfoKey::ResourceType ExtToType(unsigned int aExt);
    static unsigned int TypeToExt(unsigned int aType);
    CDXInfoKey(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs);
    CDXInfoKey(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BGSCombinedCellGeometryDB::CDXInfoKey::ResourceType aeType, unsigned int aDir, unsigned int aFile);
    CDXInfoKey(const TESObjectCELL & aRhs);
    CDXInfoKey(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, const BSResource::ID & aResourceID);
    CDXInfoKey(unsigned int, int, int, bool, const BSResource::ID &);
    CDXInfoKey(unsigned int aCellKey, int aeType, int aDir, bool aFile);
    CDXInfoKey();
    const BGSCombinedCellGeometryDB::CDXInfoKey & operator=(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs);
    bool operator==(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs) const;
    bool operator>(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs) const;
    bool operator<(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs) const;
    bool operator!=(const BGSCombinedCellGeometryDB::CDXInfoKey &) const;
    bool operator<=(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs) const;
    bool operator>=(const BGSCombinedCellGeometryDB::CDXInfoKey &) const;
    const BGSCombinedCellGeometryDB::CDXInfoKey & QKey() const;
    unsigned int QFormID() const;
    unsigned int QCellXYInterior() const;
    BGSCombinedCellGeometryDB::CDXInfoKey::ResourceType QResourceType() const;
    bool QCellMatch(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs) const;
    void GetResourceID(BSResource::ID & aOutResourceID);
    bool QHighMatch(const BGSCombinedCellGeometryDB::CDXInfoKey & aRhs) const;
    void SetDirAndFile(const BSResource::ID &);
    void SetResource(const BSResource::ID &);
    void SetTESFileIndex(unsigned __int64 aTESFileIndex);
    unsigned int QFile() const;
    unsigned int QDir() const;
    static const unsigned __int64 FormIDShiftC;
    static const unsigned __int64 TESFileIndexShiftC;
    static const unsigned __int64 TESFileMaskC;
    static const unsigned __int64 CellXShiftC;
    static const unsigned __int64 CellYShiftC;
    static const unsigned __int64 InteriorShiftC;
    static const unsigned __int64 CellCoordMaskC;
    static const unsigned __int64 ResourceTypeMaskC;
    static const unsigned __int64 FileIDMaskC;
    static const unsigned __int64 DirIDShiftC;
private:
    unsigned __int64 HighBits;  // 0x0
    unsigned __int64 LowBits;  // 0x8
};

class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>, public BSTSingletonSDM<BGSCombinedCellGeometryDB::CDX, BSTSingletonSDMOpStaticBuffer> {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    public:
        Pager(unsigned int aPageCount);
        ~Pager();
    };
    class PsgBatchIter : public BSStaticTriShapeDB::IBatchRequestIter {
        PsgBatchIter(const BGSCombinedCellGeometryDB::CDX::PsgBatchIter &);
    public:
        PsgBatchIter(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> * apTr, BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor * apCursor);
        ~PsgBatchIter();
        bool QAvail() const;
        virtual bool Next(BSResource::ID & aOutID);
    private:
        BGSCombinedCellGeometryDB::CDX::PsgBatchIter & operator=(const BGSCombinedCellGeometryDB::CDX::PsgBatchIter &);
        const BGSCombinedCellGeometryDB::CDXInfoKey StartKey;  // 0x8
        BGSCombinedCellGeometryDB::CDXInfoKey WorkingKey;  // 0x18
        BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> * pTr;  // 0x28
        BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor * pCursor;  // 0x30
        bool bRestore;  // 0x38
    };
    typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> TreeType;
    typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor CursorType;
private:
    void QueueMaterials(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor & aCursor, const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void QueueTextures(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor & aCursor, const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, unsigned int aLoadLevel, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void GetRefrKeys(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor & aCursor, const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BGSCombinedCellGeometryDB::LoadTask * apTask);
    void QueueVisibility(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor & aCursor, const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BGSCombinedCellGeometryDB::LoadTask * apLoadTask);
public:
    CDX();
    virtual ~CDX();
    void Register(const char * apNameText, unsigned __int64 aTESFileIndex);
    bool BatchRequest(unsigned int, int, int, bool, IO_TASK_PRIORITY, BGSCombinedCellGeometryDB::LoadTask *);
    bool BatchRequest(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, IO_TASK_PRIORITY aePriority, BGSCombinedCellGeometryDB::LoadTask * apLoadTask);
    bool GetHasDataForCell(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey);
    bool GetHasDataForCell(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor & aCursor);
    void PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace * apWorldSpace, IO_TASK_PRIORITY aePriority);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &, BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
private:
    static const unsigned short PageBitsC;
    static const unsigned short PageSizeC;
    BSReadWriteLock RWLock;  // 0xc
    BGSCombinedCellGeometryDB::CDX::Pager Pg;  // 0x14
    BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> Tr;  // 0x18
};

class LoadTask : public BGSCombinedCellGeometryDB::ModelDB::QueuedHandles {
    bool GetDataReady() const;
public:
    LoadTask(BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > && amHandle, unsigned int aCellID, IO_TASK_PRIORITY aePriority);
    LoadTask(BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > && amHandle, unsigned int aCellID, const ExtraCombinedRefs * apExtra, IO_TASK_PRIORITY aePriority);
    virtual ~LoadTask();
    virtual void PostProcess();
    BSVisit::BSVisitControl UnpackVisit(BSGeometry * apGeom);
    void UnpackGeometry(const NiPointer<NiNode> & arspNode);
    void OnUnpackTaskAdd();
protected:
    virtual void DoRequestHandles();
    virtual void DoClearHandles();
    virtual void DoOnCollectionFinished();
    virtual void DoOnCanceled();
public:
    void OnUnpackComplete();
private:
    BGSCombinedCellGeometryDB::Data * CreateData();
    void StoreClone(BSGeometry * apGeom, const NiPointer<BSFadeNode> & arspClone);
public:
    void ProcessTriShape(BSTriShape * apTriShape);
private:
    bool TryFinish();
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
    BSTHashMap<BSGeometry *, NiPointer<BSFadeNode>, BSTDefaultScatterTable> CloneMap;  // 0xd0
    BSTArray<unsigned int, BSTArrayHeapAllocator> KeyA;  // 0x100
    BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > hData;  // 0x118
    BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > hVis;  // 0x120
    BSNonReentrantSpinLock CloneMapLock;  // 0x128
    BSTAtomicValue<unsigned int> QueuedTasks;  // 0x12c
    BSTAtomicValue<unsigned int> CompletedTasks;  // 0x130
    unsigned int CellID;  // 0x134
    unsigned int PhysicsHandleIndex;  // 0x138
};

class PreloadTask : public IOSystemTask {
public:
    struct PreloadRequest {
        PreloadRequest(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BGSCombinedCellGeometryDB::LoadTask * apLoadTask);
        PreloadRequest();
        BGSCombinedCellGeometryDB::CDXInfoKey CellKey;  // 0x0
        NiPointer<BGSCombinedCellGeometryDB::LoadTask> spLoadTask;  // 0x10
    };
    PreloadTask();
    virtual ~PreloadTask();
    virtual bool Run();
    void AddRequest(const BGSCombinedCellGeometryDB::CDXInfoKey & aCellKey, BGSCombinedCellGeometryDB::LoadTask * apLoadTask);
private:
    static const unsigned int PreloadQueueSize;
    BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest, 1024> Queue;  // 0x80
};

class Unpacker : public BSTSingletonSDM<BGSCombinedCellGeometryDB::Unpacker, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ThreadData {
        ThreadData();
        BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, 8192> Queue;  // 0x0
        BSSemaphore TaskSema;  // 0x60500
        BSSemaphore AvailSema;  // 0x60508
        BSEventFlag InternalWorkersPaused;  // 0x60510
        BSEventFlag InternalWorkersResumed;  // 0x60518
        BSCriticalSection PauseProt;  // 0x60520
        BSTAtomicValue<volatile unsigned int> ActiveCount;  // 0x60548
        BSTAtomicValue<volatile unsigned int> WorkingCount;  // 0x6054c
        BSTAtomicValue<volatile unsigned int> ExternalWorkersActive;  // 0x60550
        volatile bool bPauseSignal;  // 0x60554
        volatile bool bExit;  // 0x60555
    };
    class Thread : public BSThread {
    public:
        Thread();
        void Start(BGSCombinedCellGeometryDB::Unpacker::ThreadData * apData);
        virtual unsigned int ThreadProc();
    private:
        BGSCombinedCellGeometryDB::Unpacker::ThreadData * pData;  // 0x50
    };
    typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType UnpackDataType;
    Unpacker();
    ~Unpacker();
    void AddTask(const BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType & arStorage);
    void AcquireUpdate();
    void Update(unsigned int aTimeoutMS);
    void ReleaseUpdate();
    void SetThreadAffinityEnabled(bool aEnabled);
private:
    static const unsigned int UnpackDataQueueSize;
    static const unsigned int ThreadCountC;
    BGSCombinedCellGeometryDB::Unpacker::Thread Threads[1];  // 0x8
    BGSCombinedCellGeometryDB::Unpacker::ThreadData Data;  // 0x80
};

}  // namespace BGSCombinedCellGeometryDB
