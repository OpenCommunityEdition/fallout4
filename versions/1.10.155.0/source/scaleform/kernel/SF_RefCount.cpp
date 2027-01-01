#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform {

RefCountImplCore::~RefCountImplCore() {}

RefCountNTSImplCore::~RefCountNTSImplCore() {}

void RefCountNTSImpl::Release() const {
    --RefCount;
    if (RefCount == 0)
        delete this;
}

}  // namespace Scaleform
