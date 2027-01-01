#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bspackedcombinedgeomdataextra.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

extern IOManager *pIOManager;
namespace BSResource { bool EnableSignalOnPrefetch(bool); }
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace BSMaterialDB {
extern const BSResource::ID MaterialIDBGSM;
}
namespace BSMaterialDB {
extern const BSResource::ID MaterialIDBGEM;
}
namespace BSModelDB {
extern const BSResource::ID NifExt;
}
namespace BSStaticTriShapeDB {
extern const BSResource::ID ExtC;
}
namespace BGSCombinedCellGeometryDB {
bool CDXInfoKey::operator<(const CDXInfoKey &aRhs) const {
    return (HighBits < aRhs.HighBits) | ((HighBits == aRhs.HighBits) & (LowBits < aRhs.LowBits));
}
}
namespace BGSCombinedCellGeometryDB {
bool CDXInfoKey::operator<=(const CDXInfoKey &aRhs) const {
    return !(*this > aRhs);
}
}

namespace BGSCombinedCellGeometryDB {

SettingT<INISettingCollection> bWarnFinishedCombinationNoCell("bWarnFinishedCombinationNoCell:General", false);

CDXHeader::CDXHeader() : Magic(0), Count(0) {}

CDXInfoKey::ResourceType CDXInfoKey::ExtToType(unsigned int aExt) {
    ResourceType etype = RT_NONE;
    if (aExt == BSTextureDB::TextureIDs::QInstance().DDSID.QExt())
        etype = RT_TEXTURE;
    else if (aExt == BSMaterialDB::MaterialIDBGSM.QExt())
        etype = RT_LIGHTING_MATERIAL;
    else if (aExt == BSMaterialDB::MaterialIDBGEM.QExt())
        etype = RT_EFFECT_MATERIAL;
    else if (aExt == BSModelDB::NifExt.QExt())
        etype = RT_MODEL;
    else if (aExt == BSStaticTriShapeDB::ExtC.QExt())
        etype = RT_STATIC_GEOM;
    else if (aExt == BSPrecomputedVisibility::BSVisDB::VisID.QExt())
        etype = RT_VISIBILITY;
    return etype;
}

unsigned int CDXInfoKey::TypeToExt(unsigned int aType) {
    unsigned int uiext = 0;
    switch (aType) {
    case RT_TEXTURE:
    case RT_TEXTURE_SRGB:
        uiext = BSTextureDB::TextureIDs::QInstance().DDSID.QExt();
        break;
    case RT_LIGHTING_MATERIAL:
        uiext = BSMaterialDB::MaterialIDBGSM.QExt();
        break;
    case RT_EFFECT_MATERIAL:
        uiext = BSMaterialDB::MaterialIDBGEM.QExt();
        break;
    case RT_MODEL:
        uiext = BSModelDB::NifExt.QExt();
        break;
    case RT_STATIC_GEOM:
        uiext = BSStaticTriShapeDB::ExtC.QExt();
        break;
    case RT_VISIBILITY:
        uiext = BSPrecomputedVisibility::BSVisDB::VisID.QExt();
        break;
    }
    return uiext;
}

CDXInfoKey::CDXInfoKey() : HighBits(0), LowBits(0) {}

CDXInfoKey::CDXInfoKey(unsigned int aFormID, int aCellX, int aCellY, bool abInterior) :
    HighBits((static_cast<unsigned __int64>(aFormID) << FormIDShiftC) | ((aCellX &CellCoordMaskC) << CellXShiftC) |
             ((aCellY &CellCoordMaskC) << CellYShiftC) | (static_cast<unsigned __int64>(abInterior) << InteriorShiftC)),
    LowBits(0) {}

CDXInfoKey::CDXInfoKey(const CDXInfoKey &aCellKey, const BSResource::ID &aResourceID) {
    HighBits = ExtToType(aResourceID.QExt()) | (aCellKey.HighBits & ~0x7F);
    LowBits = static_cast<unsigned __int64>(aResourceID.QDir()) << 32 | aResourceID.QFile();
}

CDXInfoKey::CDXInfoKey(const CDXInfoKey &aCellKey, CDXInfoKey::ResourceType aeType, unsigned int aDir, unsigned int aFile) :
                       HighBits((aCellKey.HighBits & ~0x7F) | aeType), LowBits(static_cast<unsigned __int64>(aDir) << 32 | aFile) {}

CDXInfoKey::CDXInfoKey(const CDXInfoKey &aRhs) : HighBits(aRhs.HighBits), LowBits(aRhs.LowBits) {}

const CDXInfoKey &CDXInfoKey::operator=(const CDXInfoKey &aRhs) {
    HighBits = aRhs.HighBits;
    LowBits = aRhs.LowBits;
    return *this;
}

bool CDXInfoKey::operator==(const CDXInfoKey &aRhs) const {
    return LowBits == aRhs.LowBits & HighBits == aRhs.HighBits;
}

bool CDXInfoKey::operator>(const CDXInfoKey &aRhs) const {
    return (HighBits > aRhs.HighBits) | ((HighBits == aRhs.HighBits) & (LowBits > aRhs.LowBits));
}

const CDXInfoKey &CDXInfoKey::QKey() const {
    return *this;
}

unsigned int CDXInfoKey::QFormID() const {
    return HighBits >> 32;
}

unsigned int CDXInfoKey::QCellXYInterior() const {
    return HighBits & 0xFFFFFF80;
}

bool CDXInfoKey::QCellMatch(const CDXInfoKey &aRhs) const {
    return ((aRhs.HighBits ^ HighBits) & ~0x7F) == 0;
}

void CDXInfoKey::GetResourceID(BSResource::ID &aOutResourceID) {
    const unsigned int uiext = TypeToExt(HighBits & ResourceTypeMaskC);
    aOutResourceID = BSResource::ID(QDir(), QFile(), uiext);
}

bool CDXInfoKey::QHighMatch(const CDXInfoKey &aRhs) const {
    return HighBits == aRhs.HighBits;
}

// Keys without a file keep their form ID as it is.
void CDXInfoKey::SetTESFileIndex(unsigned __int64 aTESFileIndex) {
    if (HighBits & TESFileMaskC) {
        HighBits &= ~TESFileMaskC;
        HighBits |= aTESFileIndex;
    }
}

unsigned int CDXInfoKey::QFile() const {
    return static_cast<unsigned int>(LowBits);
}

unsigned int CDXInfoKey::QDir() const {
    return LowBits >> 32;
}

CDX::Pager::Pager(unsigned int aPageCount) : BSBTreeFile::MemoryPager(aPageCount, 0x1000) {}

CDX::Pager::~Pager() {}

CDX::PsgBatchIter::~PsgBatchIter() {
    BSResource::EnableSignalOnPrefetch(bRestore);
}

CDX::~CDX() {}

bool CDX::GetHasDataForCell(const CDXInfoKey &aCellKey, CDX::CursorType &aCursor) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
    CDXInfoKey key;
    Tr.CursorGoto(aCursor, aCellKey);
    return Tr.CursorGetAt(aCursor, key) && aCellKey.QCellMatch(key);
}

bool CDX::GetHasDataForCell(const CDXInfoKey &aCellKey) {
    CDX::CursorType cursor;
    bool bhasData = GetHasDataForCell(aCellKey, cursor);
    Tr.CursorRelease(cursor);
    return bhasData;
}

Data::~Data() {}

void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer, const char *apString,
                      const DBTraits::ArgsType &arArgsType, Data *&arValue) {}

bool DBTraits::IsReleasable(const BSResource::ID &arID, Data *const &arDataconst) {
    return true;
}

}  // namespace BGSCombinedCellGeometryDB

namespace BGSCombinedCellGeometryDB { namespace ModelDB {

QueuedHandles::~QueuedHandles() {}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<DBTraits::StorageType,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {}

}}  // namespace BGSCombinedCellGeometryDB::ModelDB

bool BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "Queued %u NIFs for combination.", QRequestedHandles().QSize());
    return true;
}

namespace BGSCombinedCellGeometryDB {

bool LoadTask::GetDataReady() const {
    return QueuedTasks.Get() == 0;
}

void LoadTask::PostProcess() {
    if (!TryFinish())
        pIOManager->AddPostProcessTask(this);
}

}  // namespace BGSCombinedCellGeometryDB

BSVisit::BSVisitControl BGSCombinedCellGeometryDB::LoadTask::UnpackVisit(BSGeometry *apGeom) {
    BSVisit::BSVisitControl eresult = BSVisit::Continue;
    if (eState != BS_TASK_STATE_CANCELED) {
        BSTriShape *ptri = apGeom->IsTriShape();
        if (ptri)
            ProcessTriShape(ptri);
    }
    if (eState == BS_TASK_STATE_CANCELED)
        eresult = BSVisit::Stop;
    return eresult;
}

namespace BGSCombinedCellGeometryDB {

void LoadTask::UnpackGeometry(const NiPointer<NiNode> &arspNode) {
    auto traverseFunc = [this](BSGeometry *apGeom) -> BSVisit::BSVisitControl { return UnpackVisit(apGeom); };
    BSVisit::TraverseScenegraphGeometries(arspNode, traverseFunc);
    OnUnpackComplete();
}

void LoadTask::OnUnpackTaskAdd() {
    ++QueuedTasks;
}

}  // namespace BGSCombinedCellGeometryDB

void BGSCombinedCellGeometryDB::LoadTask::DoOnCollectionFinished() {
    if (QRequestedHandles().QSize()) {
        pIOManager->AddPostProcessTask(this);
        return;
    }
    BSResource::EntryDB<DBTraits>::QInstance().Cancel(hData);
}

namespace BGSCombinedCellGeometryDB {

void LoadTask::OnUnpackComplete() {
    _mm_mfence();
    ++CompletedTasks;
    --QueuedTasks;
}

bool LoadTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "CombineObjectLoadTask(%08X)-%u NIFs", CellID, KeyA.QSize());
    return true;
}

void CDX::GetRefrKeys(CDX::CursorType &aCursor, const CDXInfoKey &aCellKey, LoadTask *apTask) {
    if (apTask->KeyA.QEmpty()) {
        const CDXInfoKey startRefrKey(aCellKey, CDXInfoKey::RT_REF_KEY, 0, 0);
        CDXInfoKey workingKey;
        Tr.CursorGoto(aCursor, startRefrKey);
        if (Tr.CursorNext(aCursor, workingKey) && workingKey.QHighMatch(startRefrKey)) {
            // The cell ID of the file, with the index of the file that is loaded now.
            const unsigned int uifileIndex = apTask->CellID & 0xff000000;
            apTask->CellID = workingKey.QDir();
            apTask->CellID &= 0xffffff;
            apTask->CellID |= uifileIndex;
            do {
                apTask->KeyA.Add(workingKey.QFile());
            } while (Tr.CursorNext(aCursor, workingKey) && workingKey.QHighMatch(startRefrKey));
        }
    }
}

void CDX::QueueVisibility(CDX::CursorType &aCursor, const CDXInfoKey &aCellKey, LoadTask *apLoadTask) {
    const CDXInfoKey startVisKey(aCellKey, CDXInfoKey::RT_VISIBILITY, 0, 0);
    CDXInfoKey workingKey;
    Tr.CursorGoto(aCursor, startVisKey);
    if (Tr.CursorGetAt(aCursor, workingKey) && workingKey.QHighMatch(startVisKey)) {
        BSResource::ID id;
        workingKey.GetResourceID(id);
        BSPrecomputedVisibility::BSVisDB::Request(id, apLoadTask->hVis, apLoadTask->GetPriority());
    }
}

BSResource::ErrorCode CheckHandle(const BSResource::EntryDB<DBTraits>::HandleType &arHandle) {
    if (arHandle) {
        unsigned int uistate = arHandle->QCtrl() & BSResource::RS_MASK;
        if (uistate != BSResource::RS_FAILED)
            return uistate == BSResource::RS_AVAILABLE || uistate == BSResource::RS_RELEASING ? BSResource::EC_NONE : BSResource::EC_BUSY;
    }
    return BSResource::EC_NOT_EXIST;
}

PreloadTask::PreloadRequest::PreloadRequest() {}

PreloadTask::PreloadRequest::PreloadRequest(const CDXInfoKey &aCellKey, LoadTask *apLoadTask) : CellKey(aCellKey), spLoadTask(apLoadTask) {}

PreloadTask::~PreloadTask() {}

bool PreloadTask::Run() {
    PreloadTask::PreloadRequest kPreloadRequest;
    while (Queue.TryPop(kPreloadRequest)) {
        CDX::QInstance().BatchRequest(kPreloadRequest.CellKey, static_cast<IO_TASK_PRIORITY>(kPreloadRequest.spLoadTask->GetPriority()),
            kPreloadRequest.spLoadTask);
        kPreloadRequest.spLoadTask->QueueMe();
    }
    return false;
}

void PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace *apWorldSpace, IO_TASK_PRIORITY aePriority) {
    CDX::QInstance().PreloadGrid(aFormID, aStartCellX, aStartCellY, apWorldSpace, aePriority);
}

Unpacker::Thread::Thread() : pData(0) {}

void Unpacker::Thread::Start(Unpacker::ThreadData *apData) {
    pData = apData;
    Initialize(BSThread::SS_64K, "UnpackTrishapeThread");
    SetThreadPriority(0);
}

void Unpacker::SetThreadAffinityEnabled(bool aEnabled) {}

void AddUnpackTriShapesTask(const ModelDB::DBTraits::StorageType &arStorage) {
    if (!arStorage.spOwner->GetTaskCanceled()) {
        arStorage.spOwner->OnUnpackTaskAdd();
        Unpacker::QInstance().AddTask(arStorage);
    }
}

void PurgeCache(bool abMemoryPass) {
    if (&BSResource::EntryDB<DBTraits>::QInstance())
        BSResource::EntryDB<DBTraits>::QInstance().FlushReleases(abMemoryPass);
    if (&BSResource::EntryDB<ModelDB::DBTraits>::QInstance())
        BSResource::EntryDB<ModelDB::DBTraits>::QInstance().FlushReleases(abMemoryPass);
}

void AcquireUnpackUpdate() {
    if (&Unpacker::QInstance())
        Unpacker::QInstance().AcquireUpdate();
}

void UnpackUpdate(unsigned int aTimeoutMS) {
    if (&Unpacker::QInstance())
        Unpacker::QInstance().Update(aTimeoutMS);
}

void ReleaseUnpackUpdate() {
    if (&Unpacker::QInstance())
        Unpacker::QInstance().ReleaseUpdate();
}

void PostBuildTriShape(BSTriShape *apShape, BSGeometry *apGeom, BSFadeNode *apFadeNode) {
    NiUpdateData kUpdateData;
    apFadeNode->Update(kUpdateData);
    apShape->UpdateWorldData(0);
    apGeom->RemoveExtraData(BSPackedCombinedGeomDataExtra::Tag());
}

}  // namespace BGSCombinedCellGeometryDB

namespace BGSCombinedCellGeometryDB { namespace ModelDB {

DBTraits::ArgsType::~ArgsType() {}

DBTraits::StorageType::StorageType(const DBTraits::StorageType &arRhs) : spNode(arRhs.spNode), spOwner(arRhs.spOwner) {}

DBTraits::StorageType::~StorageType() {}

DBTraits::StorageType &DBTraits::StorageType::operator=(DBTraits::StorageType &&amRhs) {
    spNode.MoveAssignHelper(std::move(amRhs.spNode));
    spOwner.MoveAssignHelper(std::move(amRhs.spOwner));
    return *this;
}

void DBTraits::Destroy(DBTraits::StorageType &arStorage) {
    arStorage.spNode = 0;
    arStorage.spOwner = 0;
}

bool DBTraits::IsReleasable(const BSResource::ID &arID, const DBTraits::StorageType &arStorageType) {
    return true;
}

}}  // namespace BGSCombinedCellGeometryDB::ModelDB

namespace BGSCombinedCellGeometryDB {

void SetThreadAffinityEnabled(bool aEnabled) {}

}  // namespace BGSCombinedCellGeometryDB
