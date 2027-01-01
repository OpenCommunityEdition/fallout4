#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_atomic.h"

namespace Scaleform { namespace GFx {

long Resource::GetRefCount() const {
    return RefCount.Value;
}

ResourceKey::ResourceKey(ResourceKey::KeyInterface *apKeyInterface, void *apBuffer) {
    if (apKeyInterface)
        apKeyInterface->AddRef(apBuffer);
    hKeyData = apBuffer;
    pKeyInterface = apKeyInterface;
}

ResourceKey::ResourceKey(const ResourceKey &arResourceKey) {
    if (arResourceKey.pKeyInterface)
        arResourceKey.pKeyInterface->AddRef(arResourceKey.hKeyData);
    pKeyInterface = arResourceKey.pKeyInterface;
    hKeyData = arResourceKey.hKeyData;
}

ResourceKey &ResourceKey::operator=(const ResourceKey &arResourceKey) {
    if (arResourceKey.pKeyInterface)
        arResourceKey.pKeyInterface->AddRef(arResourceKey.hKeyData);
    if (pKeyInterface)
        pKeyInterface->Release(hKeyData);
    pKeyInterface = arResourceKey.pKeyInterface;
    hKeyData = arResourceKey.hKeyData;
    return *this;
}

}}  // namespace Scaleform::GFx
