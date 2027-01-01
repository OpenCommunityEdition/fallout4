#include "game/misc/appresourcecaching.local.h"

namespace AppResourceCaching { namespace {

CacheESMOp::~CacheESMOp() {}

}}  // namespace AppResourceCaching

namespace AppResourceCaching {

void Flush() {
    Manager::QInstance().FlushTask(0xFFFFFFFF);
}

void FlushAndWaitPriority(unsigned int auiPriority) {
    Manager::QInstance().FlushTask(auiPriority);
}

}  // namespace AppResourceCaching
