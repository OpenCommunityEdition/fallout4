#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bstscattertable.h"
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
class BSTriShape;
class ExtraCombinedRefs;
class NiNode;
class QueuedFile;
class TESObjectCELL;
class TESWorldSpace;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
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
    unsigned int Magic;
    unsigned int Count;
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
    CDXInfoKey(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs);
    CDXInfoKey(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, BGSCombinedCellGeometryDB::CDXInfoKey::ResourceType aeType,
               unsigned int aDir, unsigned int aFile);
    CDXInfoKey(const TESObjectCELL &aCell);
    CDXInfoKey(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, const BSResource::ID &aResourceID);
    CDXInfoKey(unsigned int, int, int, bool, const BSResource::ID &);
    CDXInfoKey(unsigned int aFormID, int aCellX, int aCellY, bool abInterior);
    CDXInfoKey();
    const BGSCombinedCellGeometryDB::CDXInfoKey &operator=(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs);
    bool operator==(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs) const;
    bool operator>(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs) const;
    bool operator<(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs) const;
    bool operator!=(const BGSCombinedCellGeometryDB::CDXInfoKey &) const;
    bool operator<=(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs) const;
    bool operator>=(const BGSCombinedCellGeometryDB::CDXInfoKey &) const;
    const BGSCombinedCellGeometryDB::CDXInfoKey &QKey() const;
    unsigned int QFormID() const;
    unsigned int QCellXYInterior() const;
    BGSCombinedCellGeometryDB::CDXInfoKey::ResourceType QResourceType() const;
    bool QCellMatch(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs) const;
    void GetResourceID(BSResource::ID &aOutResourceID);
    bool QHighMatch(const BGSCombinedCellGeometryDB::CDXInfoKey &aRhs) const;
    void SetDirAndFile(const BSResource::ID &);
    void SetResource(const BSResource::ID &);
    void SetTESFileIndex(unsigned __int64 aTESFileIndex);
    unsigned int QFile() const;
    unsigned int QDir() const;
    static const unsigned __int64 FormIDShiftC = 32;
    static const unsigned __int64 TESFileIndexShiftC = 56;
    static const unsigned __int64 TESFileMaskC = 0xFF00000000000000;
    static const unsigned __int64 CellXShiftC = 20;
    static const unsigned __int64 CellYShiftC = 8;
    static const unsigned __int64 InteriorShiftC = 7;
    static const unsigned __int64 CellCoordMaskC = 0xFFF;
    static const unsigned __int64 ResourceTypeMaskC = 0x7F;
    static const unsigned __int64 FileIDMaskC = 0xFFFFFFFF;
    static const unsigned __int64 DirIDShiftC = 32;
private:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;
};

class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<BGSCombinedCellGeometryDB::CDX, BSTSingletonSDMOpStaticBuffer> {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    public:
        Pager(unsigned int aPageCount);
        ~Pager();
    };
    class PsgBatchIter : public BSStaticTriShapeDB::IBatchRequestIter {
        PsgBatchIter(const BGSCombinedCellGeometryDB::CDX::PsgBatchIter &);
    public:
        PsgBatchIter(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,
                BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> *apTr,
                BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
                BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor *apCursor);
        ~PsgBatchIter();
        bool QAvail() const;
        virtual bool Next(BSResource::ID &aOutID);
    private:
        BGSCombinedCellGeometryDB::CDX::PsgBatchIter &operator=(const BGSCombinedCellGeometryDB::CDX::PsgBatchIter &);
        const BGSCombinedCellGeometryDB::CDXInfoKey StartKey;
        BGSCombinedCellGeometryDB::CDXInfoKey WorkingKey;
        BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
                BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> *pTr;
        BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
                BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor *pCursor;
        bool bRestore;
    };
    typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
            BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> TreeType;
    typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
            BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor CursorType;
private:
    void QueueMaterials(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,
            BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor &aCursor,
            const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    void QueueTextures(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,
            BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor &aCursor,
            const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, unsigned int aLoadLevel, IO_TASK_PRIORITY aePriority,
            QueuedFile *apParent);
    void GetRefrKeys(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
            BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor &aCursor, const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey,
            BGSCombinedCellGeometryDB::LoadTask *apTask);
    void QueueVisibility(BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,
            BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor &aCursor,
            const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, BGSCombinedCellGeometryDB::LoadTask *apLoadTask);
public:
    CDX();
    virtual ~CDX();
    void Register(const char *apNameText, unsigned __int64 aTESFileIndex);
    bool BatchRequest(unsigned int, int, int, bool, IO_TASK_PRIORITY, BGSCombinedCellGeometryDB::LoadTask *);
    bool BatchRequest(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, IO_TASK_PRIORITY aePriority,
                      BGSCombinedCellGeometryDB::LoadTask *apLoadTask);
    bool GetHasDataForCell(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey);
    bool GetHasDataForCell(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey,
            BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
            BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::Cursor &aCursor);
    void PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace *apWorldSpace, IO_TASK_PRIORITY aePriority);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &,
                                              BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
private:
    static const unsigned short PageBitsC = 12;
    static const unsigned short PageSizeC = 4096;
    BSReadWriteLock RWLock;
    BGSCombinedCellGeometryDB::CDX::Pager Pg;
    BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,
            BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> Tr;
};

class LoadTask : public BGSCombinedCellGeometryDB::ModelDB::QueuedHandles {
    friend class CDX;

    bool GetDataReady() const;
public:
    LoadTask(BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > &&amHandle, unsigned int aCellID, IO_TASK_PRIORITY aePriority);
    LoadTask(BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > &&amHandle, unsigned int aCellID, const ExtraCombinedRefs *apExtra,
            IO_TASK_PRIORITY aePriority);
    virtual ~LoadTask();
    virtual void PostProcess();
    BSVisit::BSVisitControl UnpackVisit(BSGeometry *apGeom);
    void UnpackGeometry(const NiPointer<NiNode> &arspNode);
    void OnUnpackTaskAdd();
protected:
    virtual void DoRequestHandles();
    virtual void DoClearHandles();
    virtual void DoOnCollectionFinished();
    virtual void DoOnCanceled();
public:
    void OnUnpackComplete();
private:
    BGSCombinedCellGeometryDB::Data *CreateData();
    void StoreClone(BSGeometry *apGeom, const NiPointer<BSFadeNode> &arspClone);
public:
    void ProcessTriShape(BSTriShape *apTriShape);
private:
    bool TryFinish();
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
    BSTHashMap<BSGeometry *, NiPointer<BSFadeNode> > CloneMap;
    BSTArray<unsigned int> KeyA;
    BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > hData;
    BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>,
            BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
            BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > hVis;
    BSNonReentrantSpinLock CloneMapLock;
    BSTAtomicValue<unsigned int> QueuedTasks;
    BSTAtomicValue<unsigned int> CompletedTasks;
    unsigned int CellID;
    unsigned int PhysicsHandleIndex;
};

class PreloadTask : public IOSystemTask {
public:
    struct PreloadRequest {
        PreloadRequest(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, BGSCombinedCellGeometryDB::LoadTask *apLoadTask);
        PreloadRequest();
        BGSCombinedCellGeometryDB::CDXInfoKey CellKey;
        NiPointer<BGSCombinedCellGeometryDB::LoadTask> spLoadTask;
    };
    PreloadTask();
    virtual ~PreloadTask();
    virtual bool Run();
    void AddRequest(const BGSCombinedCellGeometryDB::CDXInfoKey &aCellKey, BGSCombinedCellGeometryDB::LoadTask *apLoadTask);
private:
    static const unsigned int PreloadQueueSize = 1024;
    BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest, 1024> Queue;
};

class Unpacker : public BSTSingletonSDM<BGSCombinedCellGeometryDB::Unpacker, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ThreadData {
        ThreadData();
        BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, 8192> Queue;
        BSSemaphore TaskSema;
        BSSemaphore AvailSema;
        BSEventFlag InternalWorkersPaused;
        BSEventFlag InternalWorkersResumed;
        BSCriticalSection PauseProt;
        BSTAtomicValue<volatile unsigned int> ActiveCount;
        BSTAtomicValue<volatile unsigned int> WorkingCount;
        BSTAtomicValue<volatile unsigned int> ExternalWorkersActive;
        volatile bool bPauseSignal;
        volatile bool bExit;
    };
    class Thread : public BSThread {
    public:
        Thread();
        void Start(BGSCombinedCellGeometryDB::Unpacker::ThreadData *apData);
        virtual unsigned int ThreadProc();
    private:
        BGSCombinedCellGeometryDB::Unpacker::ThreadData *pData;
    };
    typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType UnpackDataType;
    Unpacker();
    ~Unpacker();
    void AddTask(const BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType &arStorage);
    void AcquireUpdate();
    void Update(unsigned int aTimeoutMS);
    void ReleaseUpdate();
    void SetThreadAffinityEnabled(bool aEnabled);
private:
    static const unsigned int UnpackDataQueueSize = 8192;
    static const unsigned int ThreadCountC = 1;
    BGSCombinedCellGeometryDB::Unpacker::Thread Threads[1];
    BGSCombinedCellGeometryDB::Unpacker::ThreadData Data;
};

}  // namespace BGSCombinedCellGeometryDB
