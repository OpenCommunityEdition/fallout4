#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/text/text_docview.h"

namespace Scaleform { namespace GFx {

void TextField::SetTextFilters(const Render::Text::TextFilter &arTextFilter) {
    if (pDocument && pDocument->SetFilters(arTextFilter))
        static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
}

double TextField::GetTextWidth() const {
    return static_cast<double>(pDocument->GetTextWidth() * 0.05f);
}

double TextField::GetTextHeight() const {
    return static_cast<double>(pDocument->GetTextHeight() * 0.05f);
}

TextField::CSSHolderBase *TextField::GetCSSData() const {
    return pCSSData.GetPtr();
}

void TextField::SetDirtyFlag() {
    static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
}

bool TextField::OnLosingKeyboardFocus(InteractiveObject *apInteractiveObject, unsigned int auiValue, FocusMovedType aeFocusMovedType) {
    return true;
}

void TextField::ClearIdImageDescAssoc() {
    StringHashLH<Ptr<Render::Text::ImageDesc>, 2, String::NoCaseHashFunctor,
        StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor>,
        HashsetCachedNodeEntry<StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor>,
        StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor>::NodeHashF> > *pImageDescAssoc2 = pImageDescAssoc;
    if (pImageDescAssoc2) {
        pImageDescAssoc2->~StringHashLH();
        Memory::pGlobalHeap->Free(pImageDescAssoc2);
    }
    pImageDescAssoc = 0;
}

void TextField::SetXScale(double adValue) {
    Flags |= 0x2000;
    static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
    DisplayObjectBase::SetXScale(adValue);
}

void TextField::SetYScale(double adValue) {
    Flags |= 0x2000;
    static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
    DisplayObjectBase::SetYScale(adValue);
}

void TextField::SetRotation(double adValue) {
    Flags |= 0x2000;
    static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
    DisplayObjectBase::SetRotation(adValue);
}

}}  // namespace Scaleform::GFx
