#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bshkbhkxdb.local.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/util/hkloader.h"

extern BSFixedString hkxDBDataName;
extern BSFixedString ProjecthkxDBDataName;
bool operator!=(const BSFixedString &, const char *);
extern BSFixedString HkxExtensionSC;
extern BSFixedString HktExtensionSC;
extern BSFixedString TxtExtensionSC;

SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");

BShkbGlobalTransitionData::~BShkbGlobalTransitionData() {}

BSAnimationDBData::~BSAnimationDBData() {}

namespace BShkbHkxDBUtils {

const BSFixedString &QHKXExtension() {
    return HkxExtensionSC;
}

const BSFixedString &QHKTExtension() {
    return HktExtensionSC;
}

const BSFixedString &QTXTExtension() {
    return TxtExtensionSC;
}

const BSFixedString &QhkxDBDataName() {
    return hkxDBDataName;
}

const BSFixedString &QProjecthkxDBDataName() {
    return ProjecthkxDBDataName;
}

bool IsHkxDerivativeDBData(const BSFixedString &arDBData) {
    return arDBData == hkxDBDataName || arDBData == ProjecthkxDBDataName;
}

}  // namespace BShkbHkxDBUtils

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

const BSFixedString &hkxDBData::GetDBDataTypeImpl() const {
    return hkxDBDataName;
}

ProjectDBData *hkxDBData::QProjectData() {
    return 0;
}

ProjectDBData *ProjectDBData::QProjectData() {
    return this;
}

const BSFixedString &ProjectDBData::GetDBDataTypeImpl() const {
    return ProjecthkxDBDataName;
}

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
