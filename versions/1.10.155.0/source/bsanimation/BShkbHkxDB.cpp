#include <intrin.h>
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bshkbhkxdb.local.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/util/hkloader.h"

#undef BS_FILE
#define BS_FILE "BShkbHkxDB.cpp"
static BSFixedString ProjecthkxDBDataName;
static BSFixedString hkxDBDataName;
namespace UniqueBehaviorServer { void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> &arBehaviorToReturnA); }
extern SettingT<INISettingCollection> sHkxDBNameContextPrefixS;
extern BSFixedString hkxDBDataName;
extern BSFixedString ProjecthkxDBDataName;
bool operator!=(const BSFixedString &, const char *);
extern BSFixedString HkxExtensionSC;
extern BSFixedString HktExtensionSC;
extern BSFixedString TxtExtensionSC;

SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");

namespace {

BSFixedString HkxExtensionSC(".hkx");
BSFixedString HktExtensionSC(".hkt");
BSFixedString TxtExtensionSC(".txt");
BSFixedString hkxDBDataName("hkxDBData");
BSFixedString ProjecthkxDBDataName("ProjecthkxDBData");

}  // namespace

BShkbGlobalTransitionData::~BShkbGlobalTransitionData() {}

BSAnimationDBData::~BSAnimationDBData() {}

namespace BShkbHkxDBUtils {













}  // namespace BShkbHkxDBUtils

BShkbHkxDB::NameContext::NameContext(const char *apNameText) : BSResource::NameContext(apNameText, sHkxDBNameContextPrefixS.uValue.str) {
}

namespace BShkbHkxDB {

hkResult StreamAdaptor::seek(int aiValue, hkSeekableStreamReader::SeekWhence aeSeekWhence) {
    return hkResult(HK_FAILURE);
}

hkBool StreamAdaptor::isOk() const {
    return hkBool(pStream != 0);
}

int StreamAdaptor::sysGetFileSize() {
    return pStream->QTotalSize();
}

hkxDBData::hkxDBData() : pContainer(0) {}

hkxDBData::~hkxDBData() {}

void hkxDBData::ReleaseContainer() {
    pContainer = 0;
}

void hkxDBData::Load(hkStreamReader &arReader) {
    pContainer = load(&arReader);
}



ProjectDBData *hkxDBData::QProjectData() {
    return 0;
}

ProjectDBData::ProjectDBData() : phkbProjectData(0), uiLoadedState(0), bHasUserControlledClipGenerators(false) {}

}  // namespace BShkbHkxDB

BShkbHkxDB::ProjectDBData::~ProjectDBData() {
    if (phkbProjectData)
        phkbProjectData->removeReference();
    UniqueBehaviorServer::ReturnBehaviors(UniqueBehaviorA);
}

void BShkbHkxDB::ProjectDBData::EndPopulateHandles() {
    if (uiLoadedState != 1)
        return;
    _mm_mfence();
    uiLoadedState = 2;
}

void BShkbHkxDB::ProjectDBData::EndInit() {
    if (uiLoadedState != 3)
        return;
    _mm_mfence();
    uiLoadedState = 4;
}

namespace BShkbHkxDB {

ProjectDBData *ProjectDBData::QProjectData() {
    return this;
}



}  // namespace BShkbHkxDB



namespace BShkbHkxDB {

bool DBTraits::IsReleasable(const BSResource::ID &arID, const BSAnimationDBData *apAnimationDBData) {
    return true;
}

void PurgeCache(bool abMemoryPass) {
    BSResource::EntryDB<DBTraits>::QInstance().FlushReleases(abMemoryPass);
}

QueuedHandles::~QueuedHandles() {}

void QueuedHandles::SetCallback(void *apArg, void (*apCallback)(void *)) {
    pArg = apArg;
    pCallback = apCallback;
}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {
    if (bWarnOnError)
        BSWARNING(WARN_ANIMATION, "Could not load animation %s\n", arFixedString != 0 ? arFixedString.QString() : "(null)");
}

void QueuedHandles::DoOnCollectionFinished() {
    if (pCallback)
        pCallback(pArg);
}

}  // namespace BShkbHkxDB
