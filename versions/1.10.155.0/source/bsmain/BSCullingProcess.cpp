#include "bsmain/bscullingprocess.h"
#include "bsmain/bscullingprocess.local.h"
#include "bsmain/xinisetting.h"

namespace CullingJob {

void BatchCull::BeginBatch() {
    BatchList.Wait();
}

}  // namespace CullingJob

namespace CullingJob { namespace INI {

SettingT<INISettingCollection> bBatchEnabled("bCullingBatch:General", false);

}}  // namespace CullingJob::INI

namespace CullingJob {

void *SubGroupAlloc::Allocate(unsigned int auiSize) {
    return SubGroupScrapHeap::QInstance().Allocate(auiSize);
}

void SubGroupAlloc::Deallocate(void *apBlock) {
    SubGroupScrapHeap::QInstance().Deallocate(apBlock);
}

}  // namespace CullingJob
