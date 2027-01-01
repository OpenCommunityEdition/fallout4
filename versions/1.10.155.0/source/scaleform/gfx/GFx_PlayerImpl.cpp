#include "bsmovie/movieplayer.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_ampinterface.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"

namespace Scaleform { namespace GFx {

void ASUserData::SetLastObjectValue(Value::ObjectInterface *apObjectInterface, void *apBuffer, bool abValue) {
    pLastObjectInterface = apObjectInterface;
    pLastData = apBuffer;
    IsLastDispObj = abValue;
}

bool ASUserData::GetLastObjectValue(Value *apValue) const {
    if (pLastObjectInterface && pLastData && apValue)
        return pLastObjectInterface->CreateObjectValue(apValue, pLastData, IsLastDispObj);
    return false;
}

Movie::Movie() {
    pASMovieRoot = 0;
}

Movie::~Movie() {}

int Movie::GetAVMVersion() const {
    return pASMovieRoot->GetAVMVersion();
}

bool Movie::GetVariable(Value *apValue, const char *apString) const {
    return pASMovieRoot->GetVariable(apValue, apString);
}

bool Movie::SetVariable(const char *apString, const Value &arValue, Movie::SetVarType aeSetVarType) {
    return pASMovieRoot->SetVariable(apString, arValue, aeSetVarType);
}

bool Movie::SetVariableArray(Movie::SetArrayType aeSetArrayType, const char *apString, unsigned int auiValue, const void *apBuffer,
                             unsigned int auiValue2, Movie::SetVarType aeSetVarType) {
    return pASMovieRoot->SetVariableArray(aeSetArrayType, apString, auiValue, apBuffer, auiValue2, aeSetVarType);
}

bool Movie::SetVariableArraySize(const char *apString, unsigned int auiValue, Movie::SetVarType aeSetVarType) {
    return pASMovieRoot->SetVariableArraySize(apString, auiValue, aeSetVarType);
}

unsigned int Movie::GetVariableArraySize(const char *apString) {
    return pASMovieRoot->GetVariableArraySize(apString);
}

bool Movie::GetVariableArray(Movie::SetArrayType aeSetArrayType, const char *apString, unsigned int auiValue, void *apBuffer,
                             unsigned int auiValue2) {
    return pASMovieRoot->GetVariableArray(aeSetArrayType, apString, auiValue, apBuffer, auiValue2);
}

bool Movie::Invoke(const char *apString, Value *apValue, const Value *apValue2, unsigned int auiValue) {
    return pASMovieRoot->Invoke(apString, apValue, apValue2, auiValue);
}

bool Movie::InvokeArgs(const char *apString, Value *apValue, const char *apString2, char *apString3) {
    return pASMovieRoot->InvokeArgs(apString, apValue, apString2, apString3);
}

void Movie::CreateString(Value *apValue, const char *apString) {
    pASMovieRoot->CreateString(apValue, apString);
}

void Movie::CreateStringW(Value *apValue, const wchar_t *apValue2) {
    pASMovieRoot->CreateStringW(apValue, apValue2);
}

void Movie::CreateObject(Value *apValue, const char *apString, const Value *apValue2, unsigned int auiValue) {
    pASMovieRoot->CreateObject(apValue, apString, apValue2, auiValue);
}

void Movie::CreateArray(Value *apValue) {
    pASMovieRoot->CreateArray(apValue);
}

void Movie::CreateFunction(Value *apValue, FunctionHandler *apFunctionHandler, void *apBuffer) {
    pASMovieRoot->CreateFunction(apValue, apFunctionHandler, apBuffer);
}

bool Movie::IsAvailable(const char *apString) const {
    return pASMovieRoot->IsAvailable(apString);
}

void Movie::SetExternalInterfaceRetVal(const Value &arValue) {
    pASMovieRoot->SetExternalInterfaceRetVal(arValue);
}

bool MovieImpl::IsValid() {
    return true;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::MovieImpl::ClearPlayList() {
    InteractiveObject *node = pPlayListHead;
    while (node) {
        InteractiveObject *next = node->pPlayNext;
        node->pPlayPrevOpt = 0;
        node->pPlayNextOpt = 0;
        node->pPlayPrev = 0;
        node->pPlayNext = 0;
        node = next;
    }
    pPlayListOptHead = 0;
    pPlayListHead = 0;
}

namespace Scaleform { namespace GFx {

bool MovieImpl::GetMainMoviePath(String *apString) const {
    if (!pMainMovie) {
        apString->Clear();
        return false;
    }
    *apString = pMainMovieDef->GetFileURL();
    if (!URLBuilder::ExtractFilePath(apString)) {
        apString->Clear();
        return false;
    }
    return true;
}

void MovieImpl::RestoreViewport() {
    ResetViewportMatrix();
    pRenderRoot->SetMatrix(ViewportMatrix);
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::MovieImpl::UpdateViewAndPerspective() {
    if (VisibleFrameRect.x2 == VisibleFrameRect.x1 && VisibleFrameRect.y2 == VisibleFrameRect.y1)
        return;
    for (unsigned int i = 0; i < MovieLevels.GetSize(); ++i) {
        InteractiveObject *child = MovieLevels.GetDataPtr()[i].pSprite;
        if (child)
            child->UpdateViewAndPerspective();
    }
}

namespace Scaleform { namespace GFx {

void MovieImpl::GetViewMatrix3D(Render::Matrix3x4<float> *apMatrix3x4) {
    DisplayObjContainer *pRootMovie = pASMovieRoot->GetRootMovie(0);
    if (pRootMovie)
        pRootMovie->GetViewMatrix3D(apMatrix3x4, false);
}

void MovieImpl::SetViewMatrix3D(const Render::Matrix3x4<float> &arMatrix3x4) {
    DisplayObjContainer *pRootMovie = pASMovieRoot->GetRootMovie(0);
    if (pRootMovie)
        pRootMovie->SetViewMatrix3D(arMatrix3x4);
}

void MovieImpl::GetProjectionMatrix3D(Render::Matrix4x4<float> *apMatrix4x4) {
    DisplayObjContainer *pRootMovie = pASMovieRoot->GetRootMovie(0);
    if (pRootMovie)
        pRootMovie->GetProjectionMatrix3D(apMatrix4x4, false);
}

void MovieImpl::SetProjectionMatrix3D(const Render::Matrix4x4<float> &arMatrix4x4) {
    DisplayObjContainer *pRootMovie = pASMovieRoot->GetRootMovie(0);
    if (pRootMovie)
        pRootMovie->SetProjectionMatrix3D(arMatrix4x4);
}

void MovieImpl::GetViewport(Viewport *apViewport) const {
    apViewport->BufferWidth = mViewport.BufferWidth;
    apViewport->BufferHeight = mViewport.BufferHeight;
    apViewport->Left = mViewport.Left;
    apViewport->Top = mViewport.Top;
    apViewport->Width = mViewport.Width;
    apViewport->Height = mViewport.Height;
    apViewport->ScissorLeft = mViewport.ScissorLeft;
    apViewport->ScissorTop = mViewport.ScissorTop;
    apViewport->ScissorWidth = mViewport.ScissorWidth;
    apViewport->ScissorHeight = mViewport.ScissorHeight;
    apViewport->Flags = mViewport.Flags;
    apViewport->Scale = mViewport.Scale;
    apViewport->AspectRatio = mViewport.AspectRatio;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::MovieImpl::SetDragState(const Scaleform::GFx::MovieImpl::DragState &st) {
    CurrentDragStates[st.MouseIndex] = st;
}

void Scaleform::GFx::MovieImpl::GetDragState(unsigned int mouseIndex, Scaleform::GFx::MovieImpl::DragState *st) {
    *st = CurrentDragStates[mouseIndex];
}

void Scaleform::GFx::MovieImpl::SetDragStateTopmostEntity(unsigned int index, Scaleform::GFx::InteractiveObject *object) {
    CurrentDragStates[index].pTopmostEntity = object;
}

namespace Scaleform { namespace GFx {

void MovieImpl::StopDragCharacter(const InteractiveObject *apInteractiveObject) {
    if (CurrentDragStates[0].pCharacter == apInteractiveObject) {
        CurrentDragStates[0].MouseIndex = 0xFFFFFFFF;
        CurrentDragStates[0].pCharacter = 0;
        CurrentDragStates[0].pTopmostEntity = 0;
    }
}

void MovieImpl::StopAllDrags() {
    CurrentDragStates[0].MouseIndex = 0xFFFFFFFF;
    CurrentDragStates[0].pCharacter = 0;
    CurrentDragStates[0].pTopmostEntity = 0;
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::MovieImpl::IsDragging(unsigned int index) const {
    return CurrentDragStates[index].pCharacter != 0;
}

bool Scaleform::GFx::MovieImpl::IsDraggingMouseIndex(unsigned int index) const {
    return CurrentDragStates[index].MouseIndex == index;
}

void Scaleform::GFx::MovieImpl::NotifyMouseState(float a_x, float a_y, unsigned int a_buttons, unsigned int a_mouseIndex) {
    Scaleform::Render::Point<float> point;
    ViewportMatrix.TransformByInverse(&point, Scaleform::Render::Point<float>(a_x, a_y));
    if (a_mouseIndex >= MouseCursorCount)
        return;
    InputEventsQueue.AddMouseMove(a_mouseIndex, point);
    unsigned int prevButtons = mMouseState[a_mouseIndex].GetButtonsState();
    unsigned int mask = 1;
    for (unsigned int i = 0; i < 16; ++i, mask <<= 1) {
        unsigned int curButton = a_buttons & mask;
        if (curButton && !(prevButtons & mask)) {
            InputEventsQueue.AddMouseButtonEvent(a_mouseIndex, point, curButton, 0);
        } else if (prevButtons & mask && !curButton)
            InputEventsQueue.AddMouseButtonEvent(a_mouseIndex, point, mask & prevButtons, 128);
    }
}

namespace Scaleform { namespace GFx {

void MovieImpl::ClearIntervalTimer(int aiValue) {
    unsigned __int64 uiSize = IntervalTimers.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i) {
        if (IntervalTimers[i] && IntervalTimers[i]->GetId() == aiValue) {
            IntervalTimers[i]->Clear();
            return;
        }
    }
}

void MovieImpl::ShutdownTimersForMovieDef(MovieDefImpl *apMovieDefImpl) {
    unsigned __int64 uiSize = IntervalTimers.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i) {
        if (IntervalTimers[i]->ClearFor(this, apMovieDefImpl)) {
            Ptr<ASIntervalTimerIntf> *pPtr = &IntervalTimers[0];
            pPtr[i] = 0;
        }
    }
}

MovieDef *MovieImpl::GetMovieDef() const {
    return pMainMovieDef;
}

unsigned int MovieImpl::GetCurrentFrame() const {
    if (pMainMovie)
        return pMainMovie->GetCurrentFrame();
    return 0;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::MovieImpl::ResetMouseState() {
    mMouseState[0].ResetState();
}

void Scaleform::GFx::MovieImpl::ResetKeyboardState() {
    KeyboardStates[0].ResetState();
}

namespace Scaleform { namespace GFx {

void MovieImpl::GotoFrame(unsigned int auiValue) {
    if (pMainMovie)
        pMainMovie->GotoFrame(auiValue);
}

void MovieImpl::SetPlayState(PlayState aePlayState) {
    if (pMainMovie)
        pMainMovie->SetPlayState(aePlayState);
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::PlayState Scaleform::GFx::MovieImpl::GetPlayState() const {
    if (!pMainMovie)
        return State_Stopped;
    return pMainMovie->GetPlayState();
}

namespace Scaleform { namespace GFx {

void MovieImpl::SetVisible(bool abValue) {
    if (pMainMovie)
        pMainMovie->SetVisible(abValue);
}

bool MovieImpl::SetControllerFocusGroup(unsigned int auiValue, unsigned int auiValue2) {
    if (auiValue < 16 && auiValue2 < 16) {
        FocusGroupIndexes[auiValue] = static_cast<unsigned char>(auiValue2);
        if (auiValue2 >= FocusGroupsCnt)
            FocusGroupsCnt = auiValue2 + 1;
        return true;
    }
    return false;
}

unsigned int MovieImpl::GetControllerFocusGroup(unsigned int auiValue) const {
    if (auiValue >= 16)
        return 0;
    return FocusGroupIndexes[auiValue];
}

}}  // namespace Scaleform::GFx

unsigned long Scaleform::GFx::MovieImpl::GetControllerMaskByFocusGroup(unsigned int focusGroupIndex) {
    unsigned long mask = 0;
    unsigned long bit = 1;
    for (unsigned int i = 0; i < 16; ++i) {
        if (FocusGroupIndexes[i] == focusGroupIndex)
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}

namespace Scaleform { namespace GFx {

void MovieImpl::ResetInputFocus(unsigned int auiValue) {
    SetFocusTo(0, auiValue, GFx_FocusMovedByAS);
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::MovieImpl::GetDirtyFlag(bool doReset) {
    bool dirtyBit = (Flags & 0x400) != 0;
    bool dirty = dirtyBit || RenderContext.HasChanges();
    if (doReset)
        Flags &= ~0x400;
    return dirty;
}

namespace Scaleform { namespace GFx {

Render::Text::Allocator *MovieImpl::GetTextAllocator() {
    return pASMovieRoot->GetTextAllocator();
}

void MovieImpl::GetStats(StatBag *apStatBag, bool abValue) {
    if (AdvanceStats)
        AdvanceStats->GetStats(apStatBag, abValue);
}

void MovieImpl::ForceCollectGarbage(unsigned int auiValue) {
    pASMovieRoot->ForceCollect(auiValue);
}

void MovieImpl::SuspendGC(bool abValue) {
    pASMovieRoot->SuspendGC(abValue);
}

void MovieImpl::ScheduleGC(unsigned int auiValue) {
    pASMovieRoot->ScheduleGC(auiValue);
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::MovieImpl::ReadBinaryData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *target,
    Scaleform::File *source, int *result) {
    int initial = source->GetLength();
    *result = initial;
    if (!initial)
        return false;
    target->Resize(initial);
    return source->Read(target->GetDataPtr(), *result) == *result;
}

namespace Scaleform { namespace GFx {

void MovieImpl::ProcessUnloadQueue() {
    if (pUnloadListHead) {
        InteractiveObject *pUnloadListHead2 = pUnloadListHead;
        do {
            InteractiveObject *pPlayNextOpt = pUnloadListHead2->pPlayNextOpt;
            pUnloadListHead2->pPlayNextOpt = 0;
            pUnloadListHead2->OnEventUnload();
            if (pUnloadListHead2->GetParent())
                pUnloadListHead2->GetParent()->RemoveDisplayObject(pUnloadListHead2);
            pUnloadListHead2->Release();
            pUnloadListHead2 = pPlayNextOpt;
        } while (pUnloadListHead2);
        pUnloadListHead = 0;
    }
}

void MovieImpl::ReleaseUnloadList() {}

MovieImpl::MultitouchInputMode MovieImpl::GetMultitouchInputMode() const {
    return MultitouchMode;
}

void MovieImpl::ForceUpdateImages() {
    RenderContext.ForceUpdateImages();
    ++PreviouslyCaptured;
}

}}  // namespace Scaleform::GFx
