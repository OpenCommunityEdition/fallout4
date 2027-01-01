#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_glyphqueue.h"

namespace Scaleform { namespace Render {

void GlyphQueue::PinSlot(GlyphSlot *apGlyphSlot) {
    ++apGlyphSlot->PinCount;
}

GlyphNode *GlyphQueue::evictOldSlot(unsigned int auiValue, unsigned int auiValue2) {
    pEvictNotifier->ApplyInUseList();
    GlyphNode *pEvictOldSlot = evictOldSlot(auiValue, auiValue2, 0);
    if (!pEvictOldSlot) {
        pEvictNotifier->UpdatePinList();
        return evictOldSlot(auiValue, auiValue2, 1);
    }
    return pEvictOldSlot;
}

void GlyphQueue::computeGlyphArea(const GlyphNode *apGlyphNode, unsigned int *apValue) const {
    for (const GlyphNode *pGlyphNode = apGlyphNode; pGlyphNode; pGlyphNode = pGlyphNode->pNex2) {
        if (pGlyphNode->Param.pFont)
            *apValue += pGlyphNode->mRect.h * pGlyphNode->mRect.w;
        computeGlyphArea(pGlyphNode->pNext, apValue);
    }
}

const GlyphNode *GlyphQueue::findFontInSlot(GlyphNode *apGlyphNode, const FontCacheHandle *apFontCacheHandle) {
    for (GlyphNode *pGlyphNode = apGlyphNode; pGlyphNode; pGlyphNode = pGlyphNode->pNex2) {
        if (pGlyphNode->Param.pFont == apFontCacheHandle)
            return pGlyphNode;
        const GlyphNode *pFindFontInSlot = findFontInSlot(pGlyphNode->pNext, apFontCacheHandle);
        if (pFindFontInSlot)
            return pFindFontInSlot;
    }
    return 0;
}

void GlyphQueue::PrintMemStats() {}

}}  // namespace Scaleform::Render
