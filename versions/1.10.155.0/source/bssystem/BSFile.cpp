#include <windows.h>
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"

void BSFile::PageCache::PhysReadType::operator()(BSSystemFile::ErrorCode __formal, unsigned __int64 aTransferred) {
    Transferred = aTransferred;
}

namespace {

void * AllocatePageCachePages(unsigned int aPageCount) {
    unsigned __int64 amount = static_cast<unsigned __int64>(aPageCount) << 16;
    void * paddr = VirtualAlloc(0, amount, 8192, 4);
    if (paddr)
        VirtualAlloc(paddr, amount, 4096, 4);
    return paddr;
}

}  // namespace
