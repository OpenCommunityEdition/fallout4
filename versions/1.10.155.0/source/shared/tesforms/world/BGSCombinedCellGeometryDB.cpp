#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestream.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bspackedcombinedgeomdataextra.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.local.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace BSResource { bool EnableSignalOnPrefetch(bool); }
int BSsprintf(char *, unsigned __int64, const char *, ...);
extern IOManager *pIOManager;

namespace BGSCombinedCellGeometryDB {

SettingT<INISettingCollection> bWarnFinishedCombinationNoCell("bWarnFinishedCombinationNoCell:General", false);

CDXHeader::CDXHeader() : Magic(0), Count(0) {}

CDXInfoKey::CDXInfoKey() : HighBits(0), LowBits(0) {}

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

const CDXInfoKey &CDXInfoKey::QKey() const {
    return *this;
}

unsigned int CDXInfoKey::QFormID() const {
    return HighBits >> 32;
}

bool CDXInfoKey::QCellMatch(const CDXInfoKey &aRhs) const {
    return ((aRhs.HighBits ^ HighBits) & ~0x7F) == 0;
}

bool CDXInfoKey::QHighMatch(const CDXInfoKey &aRhs) const {
    return HighBits == aRhs.HighBits;
}

unsigned int CDXInfoKey::QDir() const {
    return LowBits >> 32;
}

CDX::Pager::Pager(unsigned int aPageCount) : BSBTreeFile::MemoryPager(aPageCount, 0x1000) {}

CDX::Pager::~Pager() {}

CDX::PsgBatchIter::~PsgBatchIter() {
    BSResource::EnableSignalOnPrefetch(bRestore);
}

void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer, const char *apString,
                      const DBTraits::ArgsType &arArgsType, Data *&arValue) {}

void LoadTask::PostProcess() {
    if (!TryFinish())
        pIOManager->AddPostProcessTask(this);
}

bool LoadTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "CombineObjectLoadTask(%08X)-%u NIFs", CellID, KeyA.QSize());
    return true;
}

PreloadTask::~PreloadTask() {}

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

DBTraits::StorageType::StorageType() {}

const DBTraits::StorageType &DBTraits::StorageType::operator=(DBTraits::StorageType &arRhs) {
    spNode = arRhs.spNode;
    spOwner = arRhs.spOwner;
    return *this;
}

void DBTraits::Destroy(DBTraits::StorageType &arStorage) {
    arStorage.spNode = 0;
    arStorage.spOwner = 0;
}

}}  // namespace BGSCombinedCellGeometryDB::ModelDB

namespace BGSCombinedCellGeometryDB {

void SetThreadAffinityEnabled(bool aEnabled) {}

}  // namespace BGSCombinedCellGeometryDB
