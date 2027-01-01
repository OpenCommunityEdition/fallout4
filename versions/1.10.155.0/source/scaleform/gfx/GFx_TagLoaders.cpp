#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_stream.h"

namespace Scaleform { namespace GFx { extern void (*SWF_TagLoaderTable[92])(LoadProcess *, const TagInfo &); } }

namespace Scaleform { namespace GFx {

bool RegisterTagLoader(unsigned int auiValue, void (*apValue)(LoadProcess *, const TagInfo &)) {
    if (auiValue >= 92)
        return false;
    SWF_TagLoaderTable[auiValue] = apValue;
    return true;
}

void GFx_NullLoader(LoadProcess *apLoadProcess, const TagInfo &arTagInfo) {}

void GFx_EndLoader(LoadProcess *apLoadProcess, const TagInfo &arTagInfo) {}

void GFx_ExporterInfoLoader(LoadProcess *apLoadProcess, const TagInfo &arTagInfo) {}

void GFx_DefineGradientMapLoader(LoadProcess *apLoadProcess, const TagInfo &arTagInfo) {
    apLoadProcess->LogWarning("Deprecated tag 1004 - DefineGradientMapLoader encountered, ignored");
}

}}  // namespace Scaleform::GFx
