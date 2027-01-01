#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bsmain/iomanager.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiCamera;
class NiPoint3;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSJobs { class JobList; }
namespace BSPreCulledObjects { struct ObjectRecord; }
namespace BSPrecomputedVisibility { class CellVisibilityData; class MultiCellVisibilityData; class TomeCollection; struct BackgroundQuery; struct BackgroundShadowQuery; struct CellVisibilityDataRecord; }
namespace Umbra { class OcclusionBuffer; class ShadowCullerExt; class Tome; class TomeCollection; class Vector3; }

class BitBuffer {
public:
    BitBuffer() : pBuffer(0), CurrentBufferSize(0) {}
    ~BitBuffer();
    void SetSize(const int aSize);
    void Clear() {
        if (pBuffer)
            memset(pBuffer, 0, CurrentBufferSize);
    }
    bool TestBit(const int aBitIndex) { return pBuffer ? (pBuffer[aBitIndex >> 5] & (1 << (aBitIndex & 31))) != 0 : false; }
    void SetBit(const int aBitIndex) {
        if (pBuffer)
            pBuffer[aBitIndex >> 5] |= 1 << (aBitIndex & 31);
    }
private:
    unsigned int * pBuffer;  // 0x0
    int CurrentBufferSize;  // 0x8
};

namespace BSPrecomputedVisibility {

class CellVisibilityData : public BSIntrusiveRefCounted {
    CellVisibilityData(const BSPrecomputedVisibility::CellVisibilityData & apUmbraTome);
public:
    CellVisibilityData(const Umbra::Tome * apUmbraTome);
    CellVisibilityData();
    ~CellVisibilityData();
    void ClearData();
    const Umbra::Tome * GetUmbraTome() { return pUmbraTome; }
    bool SetUmbraTome(unsigned char * apBuffer);
    void Save(const char * apFilename);
    bool CheckPointInTome(const NiPoint3 & arPoint) const;
private:
    BSPrecomputedVisibility::CellVisibilityData & operator=(const BSPrecomputedVisibility::CellVisibilityData &);
    const Umbra::Tome * pUmbraTome;  // 0x8
};

struct CellVisibilityDataRecord {
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> spVisData;  // 0x0
    unsigned int CellID;  // 0x8
};

class TomeCollection : public BSIntrusiveRefCounted {
public:
    TomeCollection();
    ~TomeCollection();
    Umbra::TomeCollection * Get() const { return pUmbraTomeCollection; }
    void SetCellVisibilityData(const BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator> & arCellVisibilityDataA);
    bool UsesCellVisibilityData(const unsigned int aCellID) const;
    bool Build(BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection);
    bool IsValid() const;
private:
    Umbra::TomeCollection * pUmbraTomeCollection;  // 0x8
    BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;  // 0x10
    unsigned int eBuildResult;  // 0x28
};

class MultiCellVisibilityData : public BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer> {
public:
    enum QueryMode {
        QM_NONE,
        QM_SINGLECELL,
        QM_MULTICELL,
    };
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> spObj;  // 0x0
        bool bIsRemoval;  // 0x8
    };
    class TomeCollectionBuildTask : public IOTask {
        TomeCollectionBuildTask(const BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask &);
    public:
        TomeCollectionBuildTask() : IOTask(IO_TASK_PRIORITY_MID, false) {}
        virtual void Run();
        virtual void Finish();
        virtual void GenerateKey();
    private:
        BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask & operator=(const BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask &);
    public:
        BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> spTomeCollection;  // 0x40
        BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> spPreviousTomeCollection;  // 0x48
        BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;  // 0x50
    };
    typedef NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask> TomeCollectionBuildTaskPtr;
private:
    MultiCellVisibilityData(const BSPrecomputedVisibility::MultiCellVisibilityData &);
public:
    MultiCellVisibilityData();
    ~MultiCellVisibilityData();
    void ClearCurrentVisibilityData();
    void ClearAllData();
    bool IsPointInBounds(const NiPoint3 & arPosition, const float aBuffer) const;
    bool GetQueryLaunched() const;
    void LaunchQuery(NiCamera * apCamera);
    bool DoQuery(NiCamera * apCamera, BSTArray<unsigned int, BSTArrayHeapAllocator> & arOUTVisibleIDs, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTVisibleObjects, bool abDirectionalShadow, const NiPoint3 & aLightDirection, float afShadowFarPlane, BSTArray<unsigned int, BSTArrayHeapAllocator> & arOUTShadowVisibleIDs, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTShadowVisibleObjects, bool abDirectionalRain, const NiPoint3 & aRainDirection, float afRainFarPlane, BSTArray<unsigned int, BSTArrayHeapAllocator> & arOUTRainVisibleIDs, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTRainVisibleObjects);
    void TrySwapTomes();
    void AddCellVisibilityData(const unsigned int aCellID, const BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> & arspCellVisData);
    void RemoveCellVisibilityData(const unsigned int aCellID);
    bool IsDynamicObject(NiAVObject * ap3D) const;
    void RegisterDynamicObject(NiAVObject * ap3D);
    void UnregisterDynamicObject(NiAVObject * ap3D);
    void Update(bool abImmediate);
    void Pause();
    void Resume();
    bool QPaused() const { return bIsPaused; }
    bool IsCellVisibilityActive(const unsigned int aCellID) const;
    bool ExecuteDynamicObjectQuery(NiAVObject * ap3D, const NiCamera * apCamera, const Umbra::ShadowCullerExt * apUmbraObject, const bool abUpdateFadeNodes, const bool aUpdateTrackVisibility, BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> * apOUTVisibleObjects, BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> * const apOUTDynamicObjectBoundsA);
    bool ExecuteDynamicObjectQuery(NiAVObject * ap3D, const NiCamera * apCamera, const Umbra::ShadowCullerExt * apUmbraObject, const bool abUpdateFadeNodes, const bool aUpdateTrackVisibility, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTVisibleObjects, BSScrapArray<Umbra::Vector3> * const apOUTDynamicObjectBoundsA);
    bool ExecuteDynamicObjectQuery(NiAVObject * ap3D, const NiCamera * apCamera, const Umbra::OcclusionBuffer * apUmbraObject, const bool abUpdateFadeNodes, const bool aUpdateTrackVisibility, BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> * apOUTVisibleObjects, BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> * const apOUTDynamicObjectBoundsA);
    bool ExecuteDynamicObjectQuery(NiAVObject * ap3D, const NiCamera * apCamera, const Umbra::OcclusionBuffer * apUmbraObject, const bool abUpdateFadeNodes, const bool aUpdateTrackVisibility, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTVisibleObjects, BSScrapArray<Umbra::Vector3> * const apOUTDynamicObjectBoundsA);
private:
    void DoDynamicObjectQuery_OcclusionBuffer(const NiCamera * apCamera, const Umbra::OcclusionBuffer * apUmbraObject, const bool abUpdateFadeNodes, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTVisibleObjects, BSScrapArray<Umbra::Vector3> * const apOUTDynamicObjectBoundsA);
    void DoDynamicObjectQuery_ShadowCullerExt(const NiCamera * apCamera, const Umbra::ShadowCullerExt * apUmbraObject, const bool abUpdateFadeNodes, BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> * apOUTVisibleObjects, BSScrapArray<Umbra::Vector3> * const apOUTDynamicObjectBoundsA);
    static void LaunchQueryFn(void * apData);
    static void LaunchShadowQueryFn(void * apData);
    BSPrecomputedVisibility::MultiCellVisibilityData & operator=(const BSPrecomputedVisibility::MultiCellVisibilityData &);
    void SubmitTomeCollectionBuildJob(const bool aBuildImmediately);
    void StageTomeBuildJobResult();
    BSCriticalSection kUpdateAllLock;  // 0x8
    BSSpinLock kUpdateTomeLock;  // 0x30
    BSNonReentrantSpinLock kUpdateDynamicLock;  // 0x38
    BSEventFlag QueryDoneEvent;  // 0x40
    BSJobs::JobList * pQueryJobList;  // 0x48
    BSEventFlag ShadowQueryDoneEvent;  // 0x50
    BSJobs::JobList * pShadowQueryJobList;  // 0x58
    BitBuffer DuplicateMask;  // 0x60
    BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;  // 0x70
    BSTSet<NiAVObject *, BSTScatterTableDefaultHashPolicy> DynamicObjectsA;  // 0x88
    BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator> PendingDynamicObjectUpdatesA;  // 0xb8
    NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask> spTomeCollectionBuildTask;  // 0xd0
    const Umbra::Tome * pSingleCellUmbraTome;  // 0xd8
    BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> spUmbraTomeCollection;  // 0xe0
    BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> spPendingUmbraTomeCollection;  // 0xe8
    Umbra::ShadowCullerExt * pShadowCuller;  // 0xf0
    Umbra::ShadowCullerExt * pRainCuller;  // 0xf8
    BSPrecomputedVisibility::MultiCellVisibilityData::QueryMode CurrentQueryMode;  // 0x100
    bool bIsPaused;  // 0x104
    bool bNeedsBuild;  // 0x105
    BSPrecomputedVisibility::BackgroundQuery * pBackgroundQueriesA;  // 0x108
    BSPrecomputedVisibility::BackgroundShadowQuery * pBackgroundShadowQueriesA;  // 0x110
    Umbra::OcclusionBuffer * pUmbraOcclusionBuffer;  // 0x118
};

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsshader\\visibility\\BSPrecomputedVisibility.h"
// Combined objects have no form: their IDs are those of an unused file, with the cell and the number of the object in it.
inline unsigned int GetCombinedInstanceID(int aiCellX, int aiCellY, unsigned int auiCombinedObjectIndex) {
    BSASSERT(345, auiCombinedObjectIndex < 0x4000,
             "ERROR: too many precombined meshes in this cell to index properly in the precomputed visibilty data.");
    unsigned int uiinstanceIndex = (auiCombinedObjectIndex & 0x3fff) | 0xfd000000;
    int ishiftedCellX = aiCellX % 32;
    int ishiftedCellY = aiCellY % 32;
    if (ishiftedCellX < 0)
        ishiftedCellX += 32;
    if (ishiftedCellY < 0)
        ishiftedCellY += 32;
    return (((ishiftedCellX << 5) | ishiftedCellY) << 14) | uiinstanceIndex;
}

}  // namespace BSPrecomputedVisibility
