#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx {

long Resource::GetRefCount() const {
    return RefCount.Value;
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::ResourceLib::ResourceSlot::ResourceSlot(Scaleform::GFx::ResourceWeakLib *plib, const Scaleform::GFx::ResourceKey &key) {
    pLib = plib;
    State = Resolve_InProgress;
    pResource = 0;
    Key = key;
}

namespace Scaleform { namespace GFx {

ResourceFileInfo::ResourceFileInfo() {
    Format = FileTypeConstants::File_Unknown;
    pExporterInfo = 0;
}

ResourceFileInfo::ResourceFileInfo(const ResourceFileInfo &arResourceFileInfo) : FileName(arResourceFileInfo.FileName) {
    Format = arResourceFileInfo.Format;
    pExporterInfo = arResourceFileInfo.pExporterInfo;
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
