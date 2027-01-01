#include "scaleform/gfx/gfx_drawtext.local.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/src/gfx/gfx_drawtext.h"

namespace Scaleform { namespace GFx {

void DrawTextManagerImpl::ShutdownRendering(bool abValue) {
    RenderContext.Shutdown(abValue);
}

bool DrawTextManagerImpl::IsShutdownRenderingComplete() const {
    return RenderContext.IsShutdownComplete();
}

String DrawTextImpl::GetText() const {
    return pTextNode->GetText();
}

String DrawTextImpl::GetHtmlText() const {
    return pTextNode->GetHtmlText();
}

void DrawTextImpl::SetColor(Render::Color aColor, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pTextNode->SetColor(aColor, aiValue, aiValue2);
}

void DrawTextImpl::SetFont(const char *apString, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pTextNode->SetFont(apString, aiValue, aiValue2);
}

void DrawTextImpl::SetFontSize(float afValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pTextNode->SetFontSize(afValue, aiValue, aiValue2);
}

void DrawTextImpl::SetLetterSpacing(float afValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pTextNode->SetLetterSpacing(afValue, aiValue, aiValue2);
}

void DrawTextImpl::SetUnderline(bool abValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pTextNode->SetUnderline(abValue, aiValue, aiValue2);
}

void DrawTextImpl::SetMultiline(bool abValue) {
    pTextNode->SetMultiline(abValue);
}

bool DrawTextImpl::IsMultiline() const {
    return pTextNode->IsMultiline();
}

void DrawTextImpl::SetWordWrap(bool abValue) {
    pTextNode->SetWordWrap(abValue);
}

bool DrawTextImpl::IsWordWrap() const {
    return pTextNode->IsWordWrap();
}

void DrawTextImpl::SetBorderColor(const Render::Color &arColor) {
    pTextNode->SetBorderColor(arColor);
}

Render::Color DrawTextImpl::GetBorderColor() const {
    return pTextNode->GetBorderColor();
}

void DrawTextImpl::SetBackgroundColor(const Render::Color &arColor) {
    pTextNode->SetBackgroundColor(arColor);
}

Render::Color DrawTextImpl::GetBackgroundColor() const {
    return pTextNode->GetBackgroundColor();
}

void DrawTextImpl::ClearFilters() {
    pTextNode->ClearFilters();
}

void DrawTextImpl::SetVisible(bool abValue) {
    pTextNode->SetVisible(abValue);
}

Render::Text::DocView *DrawTextImpl::GetDocView() const {
    return pTextNode->GetDocView();
}

void DrawTextManager::SetBeginDisplayInvokedFlag(bool abValue) {
    if (abValue)
        pImpl->RTFlags |= 1;
    else
        pImpl->RTFlags &= ~0x1;
}

bool DrawTextManager::IsBeginDisplayInvokedFlagSet() const {
    return (pImpl->RTFlags & 1) != 0;
}

const DrawTextManager::TextParams &DrawTextManager::GetDefaultTextParams() const {
    return pImpl->DefaultTextParams;
}

Render::Text::Allocator *DrawTextManager::GetTextAllocator() {
    return pImpl->pTextAllocator;
}

void DrawTextManager::Capture(bool abValue) {
    if (!abValue || pImpl->RenderContext.HasChanges())
        pImpl->RenderContext.Capture();
}

const Render::ContextImpl::DisplayHandle<Render::TreeRoot> &DrawTextManager::GetDisplayHandle() const {
    return pImpl->DispHandle;
}

void DrawTextManager::SetCaptureThread(void *apBuffer) {
    pImpl->RenderContext.SetCaptureThreadId(apBuffer);
}

void DrawTextManager::ShutdownRendering(bool abValue) {
    pImpl->RenderContext.Shutdown(abValue);
}

bool DrawTextManager::IsShutdownRenderingComplete() const {
    return pImpl->RenderContext.IsShutdownComplete();
}

}}  // namespace Scaleform::GFx
