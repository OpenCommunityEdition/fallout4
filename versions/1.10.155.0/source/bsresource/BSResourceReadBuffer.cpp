#include "bsresource/bsresourcereadbuffer.local.h"

namespace BSResource { namespace ReadBuffer { void *AllocateAlign(unsigned __int64, unsigned __int64); } }

namespace BSResource { namespace ReadBuffer {

void *Allocate(unsigned __int64 aSize) {
    return AllocateAlign(aSize, 16);
}

bool Contains(void *apPtr) {
    return apPtr >= BufferDesc::QInstance().pBase && apPtr < BufferDesc::QInstance().pEnd;
}

}}  // namespace BSResource::ReadBuffer
