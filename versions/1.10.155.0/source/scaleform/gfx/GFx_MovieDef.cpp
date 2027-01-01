#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_moviedef.local.h"
#include "scaleform/gfx/gfx_resource.h"

namespace Scaleform { namespace GFx {

DataAllocator::DataAllocator(MemoryHeap *apMemoryHeap) {
    pHeap = apMemoryHeap;
    pAllocations = 0;
    pCurrent = 0;
    BytesLeft = 0;
}

void GFxMovieDataDefFileKeyInterface::AddRef(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->AddRef();
}

void GFxMovieDataDefFileKeyInterface::Release(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->Release();
}

ResourceKey::KeyType GFxMovieDataDefFileKeyInterface::GetKeyType(void *apBuffer) const {
    return ResourceKey::Key_File;
}

bool MovieDefBindStates::operator==(MovieDefBindStates &arMovieDefBindStates) const {
    return pFileOpener == arMovieDefBindStates.pFileOpener && pURLBulider == arMovieDefBindStates.pURLBulider &&
        pImageCreator == arMovieDefBindStates.pImageCreator && pImportVisitor == arMovieDefBindStates.pImportVisitor &&
        pFontPackParams == arMovieDefBindStates.pFontPackParams && pFontCompactorParams == arMovieDefBindStates.pFontCompactorParams &&
        pImagePackParams == arMovieDefBindStates.pImagePackParams;
}

bool GFxMovieDefImplKey::operator==(GFxMovieDefImplKey &arGFxMovieDefImplKey) const {
    return pDataDef == arGFxMovieDefImplKey.pDataDef && pBindStates->pFileOpener == arGFxMovieDefImplKey.pBindStates->pFileOpener &&
        pBindStates->pURLBulider == arGFxMovieDefImplKey.pBindStates->pURLBulider &&
        pBindStates->pImageCreator == arGFxMovieDefImplKey.pBindStates->pImageCreator &&
        pBindStates->pImportVisitor == arGFxMovieDefImplKey.pBindStates->pImportVisitor &&
        pBindStates->pFontPackParams == arGFxMovieDefImplKey.pBindStates->pFontPackParams &&
        pBindStates->pFontCompactorParams == arGFxMovieDefImplKey.pBindStates->pFontCompactorParams &&
        pBindStates->pImagePackParams == arGFxMovieDefImplKey.pBindStates->pImagePackParams;
}

void GFxMovieDefImplKeyInterface::AddRef(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->AddRef();
}

void GFxMovieDefImplKeyInterface::Release(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->Release();
}

ResourceKey::KeyType GFxMovieDefImplKeyInterface::GetKeyType(void *apBuffer) const {
    return ResourceKey::Key_Unique;
}

}}  // namespace Scaleform::GFx
