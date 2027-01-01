#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bsmenu/bsscaleformfileopener.h"
#include "bsmenu/bsscaleformfileopener.local.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/kernel/sf_file.h"

#undef BS_FILE
#define BS_FILE "BSScaleformFileOpener.cpp"
extern MEM_CONTEXT etMemContextS;

namespace ScaleformFile {

FileData::FileData(unsigned int auiFileSize, const BSFixedString &arTextName) : uiFileSize(auiFileSize), TextName(arTextName) {}

FileData::~FileData() {}

}  // namespace ScaleformFile

void *ScaleformFile::FileData::QFileData() { return uiFileSize ? this + 1 : nullptr; }

void *ScaleformFile::FileData::operator new(unsigned __int64 auiObjectSize, unsigned int auiBufferSize) {
    return ourMalloc(auiObjectSize + auiBufferSize);
}

namespace ScaleformFile {

DBTraits::ArgsType::ArgsType() {}

DBTraits::ArgsType::ArgsType(const char *apRealPath) : RealPath(apRealPath) {}

bool DBTraits::IsReleasable(const BSResource::ID &arID, FileData *const &arFileDataconst) {
    return true;
}

MemoryFile::~MemoryFile() {}

BSResource::ID SWFExt(".swf");
BSResource::ID GFXExt(".gfx");

}  // namespace ScaleformFile

BSScaleformFileOpener::~BSScaleformFileOpener() {}

Scaleform::File *BSScaleformFileOpener::OpenFile(const char *purl, int flags, int mode) {
    AutoMemContext memContext(MC_UI_FILE, true, BS_FILE, 153);
    return OpenFileEx(purl, 0, flags, mode);
}

__int64 BSScaleformFileOpener::GetFileModifyTime(const char *apString) {
    return 0;
}

bool BSScaleformFileOpener::ExistsIn(const char *apFilePath) {
    return BSResource::EntryDB<ScaleformFile::DBTraits>::QInstance().ExistsIn(BSResource::ID(apFilePath));
}

void BSScaleformFileOpener::FlushReleases(bool abAllBuckets) {
    AutoMemContext memContext(MC_UI_FILE, true, BS_FILE, 219);
    BSResource::EntryDB<ScaleformFile::DBTraits>::QInstance().FlushReleases(abAllBuckets);
}
