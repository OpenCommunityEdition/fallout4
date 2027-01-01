#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_sysfile.h"

Scaleform::File *Scaleform::GFx::FileOpener::OpenFile(const char *purl, int flags, int mode) {
    return new SysFile(purl, flags, mode);
}

__int64 Scaleform::GFx::FileOpener::GetFileModifyTime(const char *purl) {
    FileStat fileStat;
    if (SysFile::GetFileStat(&fileStat, purl))
        return fileStat.ModifyTime;
    return -1;
}

namespace Scaleform { namespace GFx {

File *FileOpener::OpenFileEx(const char *apString, Log *apLog, int aiValue, int aiValue2) {
    File *pOpenFile = OpenFile(apString, aiValue, aiValue2);
    if (pOpenFile && pOpenFile->GetErrorCode() == 0)
        return pOpenFile;
    if (apLog)
        apLog->LogError("Loader failed to open '%s'", apString);
    if (pOpenFile)
        pOpenFile->Release();
    return 0;
}

}}  // namespace Scaleform::GFx
