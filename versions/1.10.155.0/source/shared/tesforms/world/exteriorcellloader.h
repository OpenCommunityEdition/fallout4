#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class CellLoaderTask;
class ExteriorCellLoader;
class QueuedFile;
class TESObjectCELL;
class TESWorldSpace;
struct CELL_LOAD_DATA;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSAutoLock;
template <class T> class NiPointer;
template <class T> struct BSAutoLockReadLockPolicy;

struct CELL_LOAD_DATA {
    CELL_LOAD_DATA(TESObjectCELL * apInterior, bool abFull3D);
    CELL_LOAD_DATA(int aiX, int aiY, TESWorldSpace * apWorld, bool abFull3D, bool abPreload);
    CELL_LOAD_DATA();
    TESWorldSpace * pWorld;  // 0x0
    TESObjectCELL * pCell;  // 0x8
    int iX;  // 0x10
    int iY;  // 0x14
    unsigned int uiState;  // 0x18
    bool bFull3D;  // 0x1c
    bool bInterior;  // 0x1d
    bool bPreload;  // 0x1e
};

class CellLoaderTask : public IOTask {
public:
    CellLoaderTask(ExteriorCellLoader * apLoader, TESObjectCELL * apInterior, bool abFull3D, IO_TASK_PRIORITY aePriority);
    CellLoaderTask(ExteriorCellLoader * apLoader, int aiX, int aiY, TESWorldSpace * apWorld, bool abFull3D, IO_TASK_PRIORITY aePriority, bool abPreload);
    virtual ~CellLoaderTask();
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
    virtual void Cancel(BS_TASK_STATE, void *);
    virtual bool GetDescription(char * apDescription, unsigned int aiBufferSize) const;
    virtual void GenerateKey();
    const CELL_LOAD_DATA & QCellData() const;
    unsigned int GetKey() const;
    bool GetCanCancel();
    bool GetCanAttach();
    void CancelAuxLoad();
private:
    CELL_LOAD_DATA CellData;  // 0x40
    ExteriorCellLoader * pLoader;  // 0x60
    NiPointer<QueuedFile> spAuxLoadTask;  // 0x68
};

class ExteriorCellLoader {
public:
    typedef BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> MapType;
    ExteriorCellLoader();
    ~ExteriorCellLoader();
    static void Initialize();
    static void Release();
    bool CellIsQueued(TESObjectCELL * apInterior) const;
    bool CellIsQueued(short aiCellX, short aiCellY) const;
    void GetQueuedCell(short aiCellX, short aiCellY, NiPointer<CellLoaderTask> & aspTask) const;
    void QueueCellLoad(TESWorldSpace * apWorld, short aiCellX, short aiCellY, bool abFull3D);
    void QueueCellLoad(TESObjectCELL * apInterior, TESWorldSpace * apWorld, short aiCellX, short aiCellY, bool abFull3D, IO_TASK_PRIORITY aePriority, bool abPreload);
    void CancelAllCellLoads();
    unsigned int TryCancelTasks();
    void WaitForTasks();
    void PostProcessCompletedTasks();
    void RemoveCell(unsigned int auiInteriorID);
    void RemoveCell(short aiCellX, short aiCellY);
    void TryCancelInterior(unsigned int auiInteriorID);
    unsigned int QueuedCellCount() const;
    void FinishLoadingAllQueuedCells();
    static void LoadCellData(CELL_LOAD_DATA & arCellData);
    void AttachLoadedCell(TESObjectCELL * apCell, bool abPreload);
    const BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> & QQueuedCells(BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> & arLockAcqire) const;
protected:
    void ClearData();
    BSReadWriteLock MapLock;  // 0x0
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap;  // 0x8
};
