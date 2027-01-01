#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_log.h"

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
