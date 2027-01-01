#pragma once
#include "scaleform/kernel/heapmh/heapmh_freebin.h"

namespace Scaleform { namespace HeapMH { struct MagicHeadersInfo; struct PageMH; }}

namespace Scaleform {

namespace HeapMH {

class AllocBitSet2MH {
public:
    AllocBitSet2MH();
    void Reset();
    void InitPage(Scaleform::HeapMH::PageMH *, unsigned long);
    void ReleasePage(unsigned char *);
    void * Alloc(unsigned __int64, unsigned __int64, Scaleform::HeapMH::MagicHeadersInfo *);
    void * Alloc(unsigned __int64, Scaleform::HeapMH::MagicHeadersInfo *);
    void * ReallocInPlace(Scaleform::HeapMH::PageMH *, void *, unsigned __int64, unsigned __int64 *, Scaleform::HeapMH::MagicHeadersInfo *);
    void Free(Scaleform::HeapMH::PageMH *, void *, Scaleform::HeapMH::MagicHeadersInfo *, unsigned __int64 *);
    unsigned __int64 GetUsableSize(const Scaleform::HeapMH::PageMH *, const void *) const;
private:
    Scaleform::HeapMH::ListBinMH Bin;  // 0x0
};

}  // namespace HeapMH

}  // namespace Scaleform
