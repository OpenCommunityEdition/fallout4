#include "bsmovie/movieplayer.h"
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/gfx/ime/gfx_imemanager.h"
#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx {

IMEManagerBase::IMEManagerBase() : State(State::State_IMEManager) {
    pASIMEManager = 0;
    IMEDisabled = false;
    pMovie = 0;
    pTextField = 0;
    CursorPosition = 0;
}

void IMEManagerBase::ClearComposition() {
    if (pTextField)
        pTextField->ClearCompositionString();
}

void IMEManagerBase::ReleaseComposition() {
    if (pTextField)
        pTextField->ReleaseCompositionString();
}

void IMEManagerBase::SetCompositionText(const wchar_t *apValue, unsigned __int64 aiValue) {
    if (pTextField)
        pTextField->SetCompositionStringText(apValue, aiValue);
}

void IMEManagerBase::SetCompositionPosition() {
    if (pTextField) {
        __int64 iCaretIndex = pTextField->GetCaretIndex();
        pTextField->SetCompositionStringPosition(iCaretIndex);
    }
}

void IMEManagerBase::SetCursorInComposition(unsigned __int64 aiValue) {
    if (pTextField)
        pTextField->SetCursorInCompositionString(aiValue);
}

void IMEManagerBase::SetWideCursor(bool abValue) {
    if (pTextField)
        pTextField->SetWideCursor(abValue);
}

void IMEManagerBase::HighlightText(unsigned __int64 aiValue, unsigned __int64 aiValue2,
                                   IMEManagerBase::TextHighlightStyle aeTextHighlightStyle, bool abValue) {
    if (pTextField) {
        switch (aeTextHighlightStyle) {
        case THS_LowConfSegment:
            pTextField->HighlightCompositionStringText(aiValue, aiValue2, Text::IMEStyle::SC_LowConfSegment);
            break;
        case THS_PhraseLengthAdj:
            pTextField->HighlightCompositionStringText(aiValue, aiValue2, Text::IMEStyle::SC_PhraseLengthAdj);
            break;
        case THS_ConvertedSegment:
            pTextField->HighlightCompositionStringText(aiValue, aiValue2, Text::IMEStyle::SC_ConvertedSegment);
            break;
        case THS_ClauseSegment:
            pTextField->HighlightCompositionStringText(aiValue, aiValue2, Text::IMEStyle::SC_ClauseSegment);
            break;
        case THS_CompositionSegment:
            pTextField->HighlightCompositionStringText(aiValue, aiValue2, Text::IMEStyle::SC_CompositionSegment);
            break;
        default:
            pTextField->HighlightCompositionStringText(aiValue, aiValue2, Text::IMEStyle::SC_CompositionSegment);
            break;
        }
    }
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::IMEManagerBase::ClearActiveMovie() {
    if (pMovie) {
        MovieASIMEManagerHash.mHash.RemoveAlt(*reinterpret_cast<Movie *const *>(&pMovie));
        ASIMEManager *callback = pASIMEManager;
        if (callback)
            callback->ShutDown();
        pTextField.Clear();
        pMovie = 0;
        OnShutdown();
    }
}

namespace Scaleform { namespace GFx {

bool IMEManagerBase::IsMovieActive(Movie *apMovie) const {
    return pMovie == apMovie;
}

Movie *IMEManagerBase::GetActiveMovie() const {
    return pMovie;
}

void IMEManagerBase::OnMouseDown(Movie *apMovie, int aiValue, InteractiveObject *apInteractiveObject) {
    if (IsMovieActive(apMovie) && pTextField && apInteractiveObject == pTextField) {
        OnFinalize();
        pTextField = 0;
    }
}

void IMEManagerBase::OnMouseUp(Movie *apMovie, int aiValue, InteractiveObject *apInteractiveObject) {}

unsigned int IMEManagerBase::HandleIMEEvent(Movie *apMovie, const IMEEvent &arIMEEvent) {
    return 0;
}

void IMEManagerBase::OnCandidateListStyleRequest(IMECandidateListStyle *apIMECandidateListStyle) const {
    if (pMovie)
        static_cast<MovieImpl *>(pMovie)->GetIMECandidateListStyle(apIMECandidateListStyle);
}

bool IMEManagerBase::SetCandidateListStyle(const IMECandidateListStyle &arIMECandidateListStyle) {
    if (pMovie)
        static_cast<MovieImpl *>(pMovie)->SetIMECandidateListStyle(arIMECandidateListStyle);
    if (pASIMEManager && pASIMEManager->IsCandidateListLoaded()) {
        OnCandidateListStyleChanged(arIMECandidateListStyle);
        return true;
    }
    return false;
}

bool IMEManagerBase::GetCandidateListStyle(IMECandidateListStyle *apIMECandidateListStyle) const {
    if (pMovie) {
        static_cast<MovieImpl *>(pMovie)->GetIMECandidateListStyle(apIMECandidateListStyle);
        return true;
    }
    return false;
}

bool IMEManagerBase::GetCandidateListErrorMsg(String *apString) {
    if (apString)
        *apString = pASIMEManager->CandidateSwfErrorMsg;
    return pASIMEManager->CandidateSwfErrorMsg.GetLength() != 0;
}

void IMEManagerBase::DoFinalize() {
    OnFinalize();
    pTextField = 0;
}

void IMEManagerBase::EnableIME(bool abValue) {
    if (IMEDisabled == abValue) {
        IMEDisabled = !IMEDisabled;
        OnEnableIME(abValue);
    }
}

void ASIMEManager::IMEFuncHandler::Call(const FunctionHandler::Params &arParams) {
    pimeManager->ProcessIMEMessage(arParams);
}

}}  // namespace Scaleform::GFx
