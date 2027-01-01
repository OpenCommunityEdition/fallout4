#include <windows.h>
#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_moviedef.local.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_font.h"

namespace Scaleform { namespace GFx {

DataAllocator::DataAllocator(MemoryHeap *apMemoryHeap) {
    pHeap = apMemoryHeap;
    pAllocations = 0;
    pCurrent = 0;
    BytesLeft = 0;
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::DataAllocator::~DataAllocator() {
    while (pAllocations) {
        Block *pNext = pAllocations->pNext;
        Memory::pGlobalHeap->Free(pAllocations);
        pAllocations = pNext;
    }
}

namespace Scaleform { namespace GFx {

void MovieDataDef::LoadTaskData::OnMovieDataDefRelease() {
    if (LoadState <= MovieDataDef::LS_LoadingFrames)
        LoadingCanceled = true;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::MovieDataDef::LoadTaskData::InitEmptyMovieDef() {
    PlaylistLock.DoLock();
    Playlist.Resize(Header.FrameCount);
    InitActionList.Resize(Header.FrameCount);
    InitActionsCnt = 0;
    PlaylistLock.Unlock();
    UpdateLoadState(Header.FrameCount, LS_LoadFinished);
}

namespace Scaleform { namespace GFx {

void MovieDataDef::LoadTaskData::BeginSWFLoading(const MovieHeaderData &arMovieHeaderData) {
    Header = arMovieHeaderData;
    UpdateLoadState(LoadingFrame, MovieDataDef::LS_LoadingFrames);
}

Render::Font *MovieDataDef::LoadTaskData::GetFontData(ResourceId aResourceId) {
    for (FontDataUseNode *pFonts = BindData.pFonts; pFonts; pFonts = pFonts->pNext) {
        if (pFonts->Id.GetIdValue() == aResourceId.GetIdValue())
            return pFonts->pFontData;
    }
    return 0;
}

const MovieDataDef::SceneInfo *MovieDataDef::LoadTaskData::GetScene(unsigned __int64 aiValue) const {
    if (Scenes.GetPtr() && aiValue < Scenes.GetPtr()->GetSize())
        return &(*Scenes.GetPtr())[aiValue];
    return 0;
}

const MovieDataDef::SceneInfo *MovieDataDef::LoadTaskData::GetScenes(unsigned __int64 *apValue) const {
    if (Scenes.GetPtr()) {
        *apValue = Scenes.GetPtr()->GetSize();
        return &(*Scenes.GetPtr())[0];
    }
    *apValue = 0;
    return 0;
}

MovieDataDef::SceneInfo *MovieDataDef::LoadTaskData::GetScene(unsigned __int64 aiValue) {
    if (Scenes.GetPtr() && aiValue < Scenes.GetPtr()->GetSize())
        return &(*Scenes.GetPtr())[aiValue];
    return 0;
}

MovieDataDef::SceneInfo *MovieDataDef::LoadTaskData::GetScenes(unsigned __int64 *apValue) {
    if (Scenes.GetPtr()) {
        *apValue = Scenes.GetPtr()->GetSize();
        return &(*Scenes.GetPtr())[0];
    }
    *apValue = 0;
    return 0;
}

GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData(const char *apString, __int64 aiValue, FileOpener *apFileOpener,
                                                       ImageCreator *apImageCreator) {
    FileName = apString;
    ModifyTime = aiValue;
    pFileOpener = apFileOpener;
    pImageCreator = apImageCreator;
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

}}  // namespace Scaleform::GFx

const char *Scaleform::GFx::GFxMovieDataDefFileKeyInterface::GetFileURL(void *hdata) const {
    return reinterpret_cast<const char *>((static_cast<unsigned __int64 *>(hdata)[2] & 0xFFFFFFFFFFFFFFFC) + 12);
}

namespace Scaleform { namespace GFx {

MovieDefImpl::~MovieDefImpl() {
    pBindData->OnMovieDefRelease();
}

void MovieDefImpl::BindTaskData::UpdateBindingFrame(unsigned int auiValue, unsigned long aiValue) {
    BytesLoaded = aiValue;
    BindingFrame = auiValue;
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::MovieDefImpl::BindTaskData::SetResourceBindData(Scaleform::GFx::ResourceId rid,
    Scaleform::GFx::ResourceBindData &bindData, const char *) {
    ResourceHandle rh;
    if ((*GetDataDef()->pData).GetResourceHandle(&rh, rid)) {
        ResourceBinding.SetBindData(rh.GetBindIndex(), bindData);
        return true;
    }
    return false;
}

namespace Scaleform { namespace GFx {

bool MovieDefBindStates::operator==(MovieDefBindStates &arMovieDefBindStates) const {
    return pFileOpener == arMovieDefBindStates.pFileOpener && pURLBulider == arMovieDefBindStates.pURLBulider &&
        pImageCreator == arMovieDefBindStates.pImageCreator && pImportVisitor == arMovieDefBindStates.pImportVisitor &&
        pFontPackParams == arMovieDefBindStates.pFontPackParams && pFontCompactorParams == arMovieDefBindStates.pFontCompactorParams &&
        pImagePackParams == arMovieDefBindStates.pImagePackParams;
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::GFxMovieDefImplKey::GFxMovieDefImplKey(Scaleform::GFx::MovieDataDef *pdataDef,
    Scaleform::GFx::MovieDefBindStates *pbindStates) : pDataDef(pdataDef), pBindStates(pbindStates) {
}

namespace Scaleform { namespace GFx {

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
