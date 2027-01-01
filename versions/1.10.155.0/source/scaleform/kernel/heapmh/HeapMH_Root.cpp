#include "scaleform/kernel/heapmh/heapmh_root.h"
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { namespace HeapMH { extern RootMH *GlobalRootMH; } }
namespace Scaleform { namespace HeapMH { extern PageTableMH GlobalPageTableMH; } }
namespace Scaleform { namespace HeapMH { extern PageMH GlobalEmptyPageMH; } }

namespace Scaleform { namespace HeapMH {

RootMH::~RootMH() {
    FreeTables();
    GlobalRootMH = 0;
}

void RootMH::FreeTables() {
    for (unsigned int i = 0; i < 128; ++i) {
        if (GlobalPageTableMH.Entries[i].FirstPage != &GlobalEmptyPageMH)
            pSysAlloc->Free(GlobalPageTableMH.Entries[i].FirstPage, GlobalPageTableMH.Entries[i].SizeMask + 1 << 5, 8);
        GlobalPageTableMH.Entries[i].FirstPage = &GlobalEmptyPageMH;
        GlobalPageTableMH.Entries[i].SizeMask = 0;
    }
}

}}  // namespace Scaleform::HeapMH
