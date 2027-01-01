#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx {

Render::ContextImpl::Context &DisplayObjectBase::GetRenderContext() const {
    return pASRoot->GetMovieImpl()->GetRenderContext();
}

void DisplayObjectBase::ClearViewMatrix3D() {
    GetRenderNode()->ClearViewMatrix3D();
}

void DisplayObjectBase::ClearProjectionMatrix3D() {
    GetRenderNode()->ClearProjectionMatrix3D();
}

double DisplayObjectBase::GetFOV() const {
    if (pPerspectiveData)
        return pPerspectiveData->FieldOfView;
    return 0.0;
}

double DisplayObjectBase::GetFocalLength() const {
    if (pPerspectiveData)
        return pPerspectiveData->FocalLength;
    return 0.0;
}

void DisplayObjectBase::SetFilters(const Render::FilterSet *apFilterSet) {
    if (GetRenderNode())
        GetRenderNode()->SetFilters(apFilterSet);
}

void DisplayObjectBase::SetVisibleFlag(bool abValue) {
    if (abValue) {
        Flags |= Mask_Visible;
        if (pRenNode)
            pRenNode->SetVisible(abValue);
    } else {
        Flags &= ~Mask_Visible;
        GetRenderNode()->SetVisible(false);
    }
}

void DisplayObjectBase::GetWorldMatrix(Render::Matrix2x4<float> *apMatrix2x4) const {
    if (pParent) {
        pParent->GetWorldMatrix(apMatrix2x4);
        apMatrix2x4->Prepend(GetMatrix());
    } else {
        const Render::Matrix2x4<float> &kMatrix = GetMatrix();
        apMatrix2x4->M[0][0] = kMatrix.M[0][0];
        apMatrix2x4->M[0][1] = kMatrix.M[0][1];
        apMatrix2x4->M[0][2] = kMatrix.M[0][2];
        apMatrix2x4->M[0][3] = kMatrix.M[0][3];
        apMatrix2x4->M[1][0] = kMatrix.M[1][0];
        apMatrix2x4->M[1][1] = kMatrix.M[1][1];
        apMatrix2x4->M[1][2] = kMatrix.M[1][2];
        apMatrix2x4->M[1][3] = kMatrix.M[1][3];
    }
}

Render::Point3<float> DisplayObjectBase::GlobalToLocal3D(const Render::Point<float> &arPoint) const {
    Render::Point<float> kGlobalToLocal = GlobalToLocal(arPoint);
    return Render::Point3<float>(kGlobalToLocal.x, kGlobalToLocal.y, 0.0f);
}

unsigned int DisplayObjectBase::GetVersion() const {
    return GetResourceMovieDef()->GetVersion();
}

bool DisplayObjectBase::OnUnloading() {
    return true;
}

bool DisplayObjectBase::IsAncestor(DisplayObjectBase *apDisplayObjectBase) const {
    for (InteractiveObject *pParent2 = apDisplayObjectBase->pParent; pParent2; pParent2 = pParent2->pParent) {
        if (pParent2 == this)
            return true;
    }
    return false;
}

void DisplayObjectBase::SetDirtyFlag() {}

void DisplayObjectBase::SetScale9Grid(const Render::Rect<float> &arRect) {
    GetRenderNode()->SetScale9Grid(arRect);
}

Render::Rect<float> DisplayObjectBase::GetScale9Grid() const {
    return GetRenderNode()->GetScale9Grid();
}

DisplayObject *DisplayObject::GetMask() const {
    if (pMaskCharacter && !IsUsedAsMask())
        return pMaskCharacter;
    return 0;
}

void DisplayObject::SetMaskOwner(DisplayObject *apDisplayObject) {
    if (pMaskCharacter && !IsUsedAsMask() && pMaskCharacter)
        SetMask(0);
    pMaskCharacter = apDisplayObject;
    if (apDisplayObject)
        Flags |= 4;
    else
        Flags &= ~0x4;
}

DisplayObject *DisplayObject::GetMaskOwner() const {
    if (pMaskCharacter && IsUsedAsMask())
        return pMaskCharacter;
    return 0;
}

CharacterHandle::~CharacterHandle() {}

void CharacterHandle::ReleaseCharacter() {
    pCharacter = 0;
}

DisplayObject *CharacterHandle::ResolveCharacter(MovieImpl *apMovieImpl) const {
    if (!pCharacter)
        return apMovieImpl->pASMovieRoot->FindTarget(NamePath);
    return pCharacter;
}

DisplayObject *CharacterHandle::ForceResolveCharacter(MovieImpl *apMovieImpl) const {
    return apMovieImpl->pASMovieRoot->FindTarget(NamePath);
}

}}  // namespace Scaleform::GFx
