#include <math.h>
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx {

Render::ContextImpl::Context &DisplayObjectBase::GetRenderContext() const {
    return pASRoot->GetMovieImpl()->GetRenderContext();
}

void DisplayObjectBase::ClearViewMatrix3D() {
    GetRenderNode()->ClearViewMatrix3D();
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::DisplayObjectBase::GetProjectionMatrix3D(Scaleform::Render::Matrix4x4<float> *m, bool bInherit) const {
    if (pRenNode && (*pRenNode).GetProjectionMatrix3D(m))
        return true;
    if (!bInherit)
        return false;
    InteractiveObject *parent = pParent;
    if (!parent)
        return false;
    return parent->GetProjectionMatrix3D(m, bInherit);
}

void Scaleform::GFx::DisplayObjectBase::SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &matrix) {
    bool hasProjection = pRenNode && (*pRenNode).HasProjectionMatrix3D();
    if (!pParent || !pParent->Is3D() || pParent->pPerspectiveData || hasProjection) {
        GetRenderNode()->SetProjectionMatrix3D(matrix);
        MovieImpl *movie = GetMovieImpl();
        if (movie && movie->MovieLevels.GetDataPtr()->pSprite == static_cast<InteractiveObject *>(this)) {
            (*movie->pRenderRoot).SetProjectionMatrix3D(matrix);
            (*movie->pTopMostRoot).SetProjectionMatrix3D(matrix);
        }
    }
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

void Scaleform::GFx::DisplayObjectBase::SetCxform(const Scaleform::Render::Cxform &cx) {
    GetRenderNode()->SetCxform(cx);
}

bool Scaleform::GFx::DisplayObjectBase::GetCacheAsBitmap() const {
    if (GetRenderNode()) {
        const Scaleform::Render::FilterState *fs = static_cast<const Scaleform::Render::FilterState *>(GetRenderNode()->GetState(Scaleform::Render::State_Filter));
        if (fs) {
            const Scaleform::Render::FilterSet *filters = fs->GetFilters();
            if (filters)
                return const_cast<Scaleform::Render::FilterSet *>(filters)->GetCacheAsBitmap();
        }
    }
    return false;
}

namespace Scaleform { namespace GFx {

void DisplayObjectBase::SetFilters(const Render::FilterSet *apFilterSet) {
    if (GetRenderNode())
        GetRenderNode()->SetFilters(apFilterSet);
}

}}  // namespace Scaleform::GFx

const Scaleform::Render::FilterSet *Scaleform::GFx::DisplayObjectBase::GetFilters() const {
    if (const_cast<DisplayObjectBase *>(this)->GetRenderNode()) {
        const Scaleform::Render::FilterState *pFilterState = static_cast<const Scaleform::Render::FilterState *>(const_cast<DisplayObjectBase *>(this)->GetRenderNode()->GetState(Scaleform::Render::State_Filter));
        if (pFilterState)
            return pFilterState->GetFilters();
    }
    return 0;
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::DisplayObjectBase::Is3D(bool inherit) const {
    bool is3D = pRenNode.GetPtr() && pRenNode.GetPtr()->Is3D();
    if (inherit) {
        if (is3D)
            return true;
        if (pParent)
            return pParent->Is3D(inherit);
    }
    return is3D;
}

namespace Scaleform { namespace GFx {

Render::Point3<float> DisplayObjectBase::GlobalToLocal3D(const Render::Point<float> &arPoint) const {
    Render::Point<float> kGlobalToLocal = GlobalToLocal(arPoint);
    return Render::Point3<float>(kGlobalToLocal.x, kGlobalToLocal.y, 0.0f);
}

}}  // namespace Scaleform::GFx

Scaleform::Render::BlendMode Scaleform::GFx::DisplayObjectBase::GetActiveBlendMode() const {
    int mode = 0;
    for (const DisplayObjectBase *pobj = this; pobj; pobj = pobj->pParent) {
        mode = const_cast<DisplayObjectBase *>(pobj)->GetBlendMode();
        if (mode > 2)
            return static_cast<Scaleform::Render::BlendMode>(mode);
    }
    return static_cast<Scaleform::Render::BlendMode>(mode);
}

namespace Scaleform { namespace GFx {

unsigned int DisplayObjectBase::GetVersion() const {
    return GetResourceMovieDef()->GetVersion();
}

bool DisplayObjectBase::OnUnloading() {
    return true;
}

void ASCharacter_MatrixScaleAndRotate2x2(Scaleform::Render::Matrix2x4<float> &m, float sx, float sy, float radians) {
    float cosVal = cosf(radians);
    float sinVal = sinf(radians);
    float a = m.M[0][0];
    float b = m.M[0][1];
    float c = m.M[1][0];
    float d = m.M[1][1];
    m.M[0][0] = sx * (a * cosVal - c * sinVal);
    m.M[0][1] = sy * (b * cosVal - d * sinVal);
    m.M[1][0] = sx * (a * sinVal + c * cosVal);
    m.M[1][1] = sy * (b * sinVal + d * cosVal);
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::MovieImpl *Scaleform::GFx::DisplayObjectBase::FindMovieImpl() const {
    for (const DisplayObjectBase *pObject = this; pObject; pObject = pObject->pParent) {
        bool bHasMovie = pObject->Flags & 0x80 ? true : false;
        if (bHasMovie)
            return pObject->pASRoot->GetMovieImpl();
    }
    return 0;
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

void Scaleform::GFx::DisplayObjectBase::SetRendererFloat(float fl) {
    Scaleform::Render::TreeNode *node = GetRenderNode();
    if (node)
        node->AddRef();
    node->SetRendererFloat(fl);
    if (node)
        node->Release();
}

float Scaleform::GFx::DisplayObjectBase::GetRendererFloat() {
    Scaleform::Ptr<Scaleform::Render::TreeNode> node(GetRenderNode());
    return node->GetRendererFloat();
}

Scaleform::GFx::ASString Scaleform::GFx::DisplayObject::GetOriginalName() const {
    CharacterHandle *h;
    if (pNameHandle)
        h = pNameHandle;
    else
        h = CreateCharacterHandle();
    if (h)
        return h->GetOriginalName();
    if (pNameHandle)
        h = pNameHandle;
    else
        h = CreateCharacterHandle();
    if (h)
        return h->GetName();
    return (*pASRoot->GetMovieImpl()->pASMovieRoot).GetStringManager()->CreateEmptyString();
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

const Scaleform::Render::Matrix3x4<float> &Scaleform::GFx::DisplayObject::GetMatrix3D() const {
    if (!pScrollRect) {
        if (pIndXFormData)
            return pIndXFormData->OrigTransformMatrix;
        if (pRenNode)
            return (*pRenNode).GetReadOnlyData()->M3D();
        return Scaleform::Render::Matrix3x4<float>::Identity;
    }
    return pScrollRect->OrigTransformMatrix;
}

namespace Scaleform { namespace GFx {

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
