#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/bsscaleformfileopener.h"
#include "bsmenu/bsscaleformfileopener.local.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/kernel/sf_file.h"

extern MEM_CONTEXT etMemContextS;

namespace ScaleformFile {

FileData::FileData(unsigned int auiFileSize, const BSFixedString &arTextName) : uiFileSize(auiFileSize), TextName(arTextName) {}

FileData::~FileData() {}

DBTraits::ArgsType::ArgsType() {}

DBTraits::ArgsType::ArgsType(const char *apRealPath) : RealPath(apRealPath) {}

bool DBTraits::IsReleasable(const BSResource::ID &arID, FileData *const &arFileDataconst) {
    return true;
}

MemoryFile::~MemoryFile() {}

}  // namespace ScaleformFile

BSScaleformFileOpener::~BSScaleformFileOpener() {}

Scaleform::File *BSScaleformFileOpener::OpenFile(const char *purl, int flags, int mode) {
    AutoMemContext memContext(MC_UI_FILE, true, __FILE__, __LINE__);
    Scaleform::File *pOpenFileEx = OpenFileEx(purl, 0, flags, mode);
    return pOpenFileEx;
}

__int64 BSScaleformFileOpener::GetFileModifyTime(const char *apString) {
    return 0;
}

void BSScaleformFileOpener::FlushReleases(bool abAllBuckets) {
    AutoMemContext memContext(MC_UI_FILE, true, __FILE__, __LINE__);
    BSResource::EntryDB<ScaleformFile::DBTraits>::QInstance().FlushReleases(abAllBuckets);
}
