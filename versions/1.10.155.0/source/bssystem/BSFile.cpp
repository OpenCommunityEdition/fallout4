#include <windows.h>
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"

bool BSFile::QHasExtraFeatures() const {
    return bReadThroughStreamer || spPageCache != 0;
}

bool BSFile::AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex) {
    return true;
}

void BSFile::RemoveAuxBuffer() {}

BSFile::PageCache::PhysReadType::PhysReadType() : Transferred(0) {}

BSFile::PageCache::PhysReadType::~PhysReadType() {}

unsigned __int64 BSFile::PageCache::PhysReadType::QTransferred() const {
    return Transferred;
}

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
