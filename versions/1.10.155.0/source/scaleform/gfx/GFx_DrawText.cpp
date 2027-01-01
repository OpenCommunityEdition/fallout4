#include "scaleform/gfx/gfx_drawtext.local.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/src/gfx/gfx_drawtext.h"

namespace Scaleform { namespace GFx {

DrawTextManagerImpl::DrawTextManagerImpl() : RTFlags(0), RenderContext(Memory::pGlobalHeap) {}

}}  // namespace Scaleform::GFx

Scaleform::GFx::DrawTextManagerImpl::~DrawTextManagerImpl() {
    DispHandle.Clear();
    pRootNode.Clear();
    RenderContext.Shutdown(true);
}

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

}}  // namespace Scaleform::GFx

void Scaleform::GFx::DrawTextImpl::SetRect(const Scaleform::Render::Rect<float> &apArg2) {
    Scaleform::Render::Rect<float> kRect;
    Scaleform::Render::TreeText *pTreeText;
    pTreeText = pTextNode;
    kRect.x1 = apArg2.x1 * 20.0f;
    kRect.y1 = apArg2.y1 * 20.0f;
    kRect.x2 = apArg2.x2 * 20.0f;
    kRect.y2 = apArg2.y2 * 20.0f;
    pTreeText->SetBounds(kRect);
}

Scaleform::Render::Rect<float> Scaleform::GFx::DrawTextImpl::GetRect() const {
    Scaleform::Render::Rect<float> *pRect = &(*pTextNode).GetBounds();
    return Scaleform::Render::Rect<float>(pRect->x1 * 0.05f, pRect->y1 * 0.05f, pRect->x2 * 0.05f, pRect->y2 * 0.05f);
}

void Scaleform::GFx::DrawTextImpl::SetMatrix(const Scaleform::Render::Matrix2x4<float> &matrix) {
    Scaleform::Render::Matrix2x4<float> m;
    m.M[0][0] = matrix.M[0][0];
    m.M[0][1] = matrix.M[0][1];
    m.M[0][2] = matrix.M[0][2];
    m.M[0][3] = matrix.M[0][3];
    m.M[1][0] = matrix.M[1][0];
    m.M[1][1] = matrix.M[1][1];
    m.M[1][2] = matrix.M[1][2];
    m.M[1][3] = matrix.M[1][3];
    m.M[0][3] *= 20.0f;
    m.M[1][3] *= 20.0f;
    (*pTextNode).SetMatrix(m);
}

namespace Scaleform { namespace GFx {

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

DrawTextManager::~DrawTextManager() {
    DrawTextManagerImpl *pImpl2 = pImpl;
    if (pImpl2) {
        pImpl2->~DrawTextManagerImpl();
        Memory::pGlobalHeap->Free(pImpl2);
    }
    pHeap->Release();
}

void DrawTextManager::SetBeginDisplayInvokedFlag(bool abValue) {
    if (abValue)
        pImpl->RTFlags |= 1;
    else
        pImpl->RTFlags &= ~0x1;
}

void DrawTextManager::ClearBeginDisplayInvokedFlag() {
    pImpl->RTFlags &= ~0x1;
}

bool DrawTextManager::IsBeginDisplayInvokedFlagSet() const {
    return (pImpl->RTFlags & 1) != 0;
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::DrawTextManager::TextParams::TextParams() {
    TextColor = Scaleform::Render::Color(0, 0, 0, 255);
    HAlignment = DrawText::Align_Left;
    VAlignment = DrawText::VAlign_Top;
    FontStyle = DrawText::Normal;
    FontSize = 12.0f;
    FontName = "Times New Roman";
    Underline = false;
    Multiline = true;
    WordWrap = true;
}

namespace Scaleform { namespace GFx {

void DrawTextManager::SetDefaultTextParams(const DrawTextManager::TextParams &arTextParams) {
    DrawTextManagerImpl *pImpl2 = pImpl;
    pImpl2->DefaultTextParams.TextColor.Raw = arTextParams.TextColor.Raw;
    pImpl2->DefaultTextParams.HAlignment = arTextParams.HAlignment;
    pImpl2->DefaultTextParams.VAlignment = arTextParams.VAlignment;
    pImpl2->DefaultTextParams.FontStyle = arTextParams.FontStyle;
    pImpl2->DefaultTextParams.FontSize = arTextParams.FontSize;
    pImpl2->DefaultTextParams.FontName = arTextParams.FontName;
    pImpl2->DefaultTextParams.Underline = arTextParams.Underline;
    pImpl2->DefaultTextParams.Multiline = arTextParams.Multiline;
    pImpl2->DefaultTextParams.WordWrap = arTextParams.WordWrap;
}

const DrawTextManager::TextParams &DrawTextManager::GetDefaultTextParams() const {
    return pImpl->DefaultTextParams;
}

StateBag *DrawTextManager::GetStateBagImpl() const {
    if (pImpl->pStateBag)
        return pImpl->pStateBag;
    return 0;
}

Render::Text::Allocator *DrawTextManager::GetTextAllocator() {
    return pImpl->pTextAllocator;
}

FontManager *DrawTextManager::GetFontManager() {
    return pImpl->pFontManager;
}

FontManagerStates *DrawTextManager::GetFontManagerStates() {
    return pImpl->pFontStates;
}

void DrawTextManager::Capture(bool abValue) {
    if (!abValue || pImpl->RenderContext.HasChanges())
        pImpl->RenderContext.Capture();
}

Render::ContextImpl::Context &DrawTextManager::GetRenderContext() {
    return pImpl->RenderContext;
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
