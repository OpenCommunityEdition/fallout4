#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx {

MemoryHeap *Sprite::GetMovieHeap() const {
    return pASRoot->GetMovieImpl()->pHeap;
}

void Sprite::SetLoadedSeparately(bool abValue) {
    Flags = static_cast<unsigned char>(abValue ? Flags | 0x10 : Flags & ~0x10);
    if (abValue)
        AssignRootNode(false);
}

void Sprite::SetDirtyFlag() {}

void Sprite::SetRootNodeLoadingStat(unsigned int auiValue, unsigned int auiValue2) {
    if (pRootNode) {
        pRootNode->BytesLoaded = auiValue;
        pRootNode->LoadingFrame = pRootNode->ImportFlag ? 0 : auiValue2;
    }
}

void Sprite::SetIMECandidateListFont(FontHandle *apFontHandle) {
    if (apFontHandle)
        pRootNode->pFontManager->SetIMECandidateFont(apFontHandle);
}

unsigned long Sprite::GetBytesLoaded() const {
    MovieDefRootNode *pRootNode2 = FindRootNode();
    if (pRootNode2)
        return pRootNode2->BytesLoaded;
    return 0;
}

unsigned int Sprite::GetLoadingFrame() const {
    if (pRootNode && !pRootNode->ImportFlag)
        return pRootNode->LoadingFrame;
    return pDef->GetFrameCount();
}

void Sprite::OnIntervalTimer(void *apBuffer) {}

Render::Rect<float> Sprite::GetRectBounds(const Render::Matrix2x4<float> &arMatrix2x4) const {
    return mDisplayList.GetRectBounds(arMatrix2x4);
}

void Sprite::SetPause(bool abValue) {}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Sprite::IncrementFrameAndCheckForLoop() {
    ++CurrentFrame;
    unsigned int loopFrame = GetLoadingFrame();
    unsigned int frameCount = (*pDef).GetFrameCount();
    if (loopFrame < frameCount && CurrentFrame >= loopFrame) {
        CurrentFrame = loopFrame ? loopFrame - 1 : 0;
        return;
    }
    if (CurrentFrame >= frameCount) {
        Flags |= 2;
        CurrentFrame = 0;
        if (frameCount > 1)
            mDisplayList.MarkAllEntriesForRemoval(this, 0);
        else
            SetPlayState(State_Stopped);
    }
}

namespace Scaleform { namespace GFx {

bool Sprite::GotoLabeledFrame(const char *apString, int aiValue) {
    unsigned int uiValue = 0xFFFFFFFF;
    if (pDef->GetLabeledFrame(apString, &uiValue, false)) {
        GotoFrame(uiValue + aiValue);
        return true;
    }
    LogWarning("MovieImpl::GotoLabeledFrame('%s') unknown label", apString);
    return false;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Sprite::CloneInternalData(const Scaleform::GFx::InteractiveObject *src) {
    InteractiveObject::CloneInternalData(src);
    if (HasAvmObject())
        const_cast<AvmSpriteBase *>(GetAvmSprite())->CloneInternalData(src);
}

int Scaleform::GFx::Sprite::CheckAdvanceStatus(bool playingNow) {
    int rv = 0;
    bool advanceDisabled = IsAdvanceDisabled() || !CanAdvanceChar();
    if (!advanceDisabled && !GetPlayState()) {
        rv = !playingNow;
    } else if (playingNow) {
        if (advanceDisabled || !AvmObjOffset || !const_cast<AvmDisplayObjBase *>(GetAvmObjImpl())->ToAvmSpriteBase()->MustBeInPlaylist())
            rv = -1;
    } else if (!advanceDisabled && AvmObjOffset && const_cast<AvmDisplayObjBase *>(GetAvmObjImpl())->ToAvmSpriteBase()->MustBeInPlaylist())
        rv = 1;
    return rv;
}

namespace Scaleform { namespace GFx {

void Sprite::CreateAndReplaceDisplayObject(const CharPosInfo &arCharPosInfo, const ASString &arASString,
                                           DisplayObjectBase **apDisplayObjectBase) {
    if (apDisplayObjectBase)
        *apDisplayObjectBase = 0;
    DisplayObjContainer::CreateAndReplaceDisplayObject(arCharPosInfo, arASString, apDisplayObjectBase);
    if (apDisplayObjectBase && *apDisplayObjectBase)
        (*apDisplayObjectBase)->SetCreateFrame(CurrentFrame);
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::Sprite::OnEvent(const Scaleform::GFx::EventId &id) {
    if (HasAvmObject())
        return const_cast<AvmSpriteBase *>(GetAvmSprite())->OnEvent(id);
    return false;
}

namespace Scaleform { namespace GFx {

void Sprite::OnEventIntervalTimer() {}

Sprite *Sprite::GetHitArea() const {
    if (pHitAreaHandle) {
        DisplayObject *pResolveCharacter = pHitAreaHandle->ResolveCharacter(pASRoot->GetMovieImpl());
        if (pResolveCharacter)
            return static_cast<Sprite *>(pResolveCharacter->IsSprite() ? pResolveCharacter : 0);
        return 0;
    }
    return 0;
}

void Sprite::SetName(const ASString &arASString) {
    DisplayObject::SetName(arASString);
    mDisplayList.ResetCachedCharacter();
}

}}  // namespace Scaleform::GFx
