#include "scaleform/kernel/heapmh/heapmh_allocengine.h"
#include "scaleform/kernel/heapmh/heapmh_root.h"

namespace Scaleform { namespace HeapMH {

AllocEngineMH::~AllocEngineMH() {}

void AllocEngineMH::FreeAll() {}

void AllocEngineMH::GetPageInfoWithSize(PageMH *apPageMH, const void *apBuffer, PageInfoMH *apPageInfoMH) const {
    apPageInfoMH->Page = 0;
    apPageInfoMH->Node = 0;
    apPageInfoMH->UsableSize = 0;
    unsigned __int64 uiUsableSize = Allocator.GetUsableSize(apPageMH, apBuffer);
    apPageInfoMH->Page = apPageMH;
    apPageInfoMH->UsableSize = uiUsableSize;
}

}}  // namespace Scaleform::HeapMH
