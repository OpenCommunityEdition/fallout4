#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_styledtext.h"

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

void TextField::ResetBlink(bool abValue, bool abValue2) {
    if (pDocument->GetEditorKit() && !pDocument->GetEditorKit()->IsReadOnly()) {
        static_cast<Text::EditorKit *>(pDocument->GetEditorKit())->ResetBlink(abValue, abValue2);
        static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
    }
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

void TextField::ReleaseCompositionString() {
    if (pDocument->GetEditorKit()) {
        static_cast<Text::EditorKit *>(pDocument->GetEditorKit())->ReleaseCompositionString();
        static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
    }
}

const wchar_t *TextField::GetCompositionString() {
    Render::Text::CompositionStringBase *pCompositionString = pDocument->GetEditorKit()->GetCompositionString();
    if (pCompositionString) {
        pCompositionString->AddRef();
        const wchar_t *pText = pCompositionString->GetText();
        pCompositionString->Release();
        return pText;
    }
    return 0;
}

void TextField::SetCompositionStringText(const wchar_t *apValue, unsigned __int64 aiValue) {
    if (pDocument->GetEditorKit()) {
        Render::Text::CompositionStringBase *pCompositionString = pDocument->GetEditorKit()->GetCompositionString();
        if (pCompositionString) {
            pCompositionString->AddRef();
            static_cast<Text::CompositionString *>(pCompositionString)->SetText(apValue, aiValue);
            static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
            pCompositionString->Release();
        }
    }
}

void TextField::SetCompositionStringPosition(unsigned __int64 aiValue) {
    if (pDocument->GetEditorKit()) {
        Render::Text::CompositionStringBase *pCompositionString = pDocument->GetEditorKit()->GetCompositionString();
        if (pCompositionString) {
            pCompositionString->AddRef();
            static_cast<Text::CompositionString *>(pCompositionString)->SetPosition(aiValue);
            static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
            pCompositionString->Release();
        }
    }
}

void TextField::SetCursorInCompositionString(unsigned __int64 aiValue) {
    if (pDocument->GetEditorKit()) {
        Render::Text::CompositionStringBase *pCompositionString = pDocument->GetEditorKit()->GetCompositionString();
        if (pCompositionString) {
            pCompositionString->AddRef();
            static_cast<Text::CompositionString *>(pCompositionString)->SetCursorPosition(aiValue);
            static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
            pCompositionString->Release();
        }
    }
}

void TextField::HighlightCompositionStringText(unsigned __int64 aiValue, unsigned __int64 aiValue2, Text::IMEStyle::Category aeCategory) {
    if (pDocument->GetEditorKit()) {
        Render::Text::CompositionStringBase *pCompositionString = pDocument->GetEditorKit()->GetCompositionString();
        if (pCompositionString) {
            pCompositionString->AddRef();
            static_cast<Text::CompositionString *>(pCompositionString)->HighlightText(aiValue, aiValue2, aeCategory);
            static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
            pCompositionString->Release();
        }
    }
}

unsigned long TextField::GetSelectedTextColor() const {
    if (pDocument->GetEditorKit())
        return static_cast<Text::EditorKit *>(pDocument->GetEditorKit())->GetActiveSelectionTextColor();
    return 0xFFFFFFFF;
}

unsigned long TextField::GetSelectedBackgroundColor() const {
    if (pDocument->GetEditorKit())
        return static_cast<Text::EditorKit *>(pDocument->GetEditorKit())->GetActiveSelectionBackgroundColor();
    return 0xFF000000;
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

void Scaleform::GFx::TextField::SetBackground(bool enabled) {
    Scaleform::Render::Color color((*pDocument).GetBackgroundColor());
    color.Channels.Alpha = enabled ? 255 : 0;
    (*pDocument).SetBackgroundColor(color.Raw);
    static_cast<Scaleform::Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
    static_cast<Scaleform::Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
}

namespace Scaleform { namespace GFx {

void TextField::SetBackgroundColor(const Render::Color &arColor) {
    pDocument->SetBackgroundColor(arColor.Raw);
    static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
}

void TextField::SetBorderColor(const Render::Color &arColor) {
    pDocument->SetBorderColor(arColor.Raw);
    static_cast<Render::TreeText *>(GetRenderNode())->NotifyLayoutChanged();
}

Render::Color TextField::GetTextColor() const {
    return Render::Color(pDocument->GetStyledText()->GetDefaultTextFormat()->GetColor32());
}

const String *TextField::GetRestrict() const {
    if (pDocument->GetEditorKit())
        return static_cast<Text::EditorKit *>(pDocument->GetEditorKit())->GetRestrict();
    return 0;
}

void TextField::ClearRestrict() {
    if (pDocument->GetEditorKit())
        static_cast<Text::EditorKit *>(pDocument->GetEditorKit())->ClearRestrict();
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::TextField::IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const {
    if (HasAvmObject())
        return GetAvmTextField()->IsFocusEnabled(fmt);
    return false;
}
