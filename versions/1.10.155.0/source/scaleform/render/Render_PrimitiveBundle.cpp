#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_primitivebundle.h"
#include "scaleform/render/render_primitivebundle.local.h"
#include "scaleform/render/renderer2dimpl.h"

namespace Scaleform { namespace Render {

HAL *DrawableBundle::GetHAL() const {
    return pRenderer2D->GetHAL();
}

PrimitiveBundle::PrimitiveBundle(TreeCacheRoot *apTreeCacheRoot, const SortKey &arSortKey, Renderer2DImpl *apRenderer2DImpl) :
                                 DrawableBundle(apTreeCacheRoot, apRenderer2DImpl),
                                 Prim(pRenderer2D->GetHAL(), static_cast<PrimitiveFill *>(arSortKey.GetData())) {}

void PrimitiveBundle::RemoveEntries(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Prim.Remove(static_cast<unsigned int>(aiValue), static_cast<unsigned int>(aiValue2));
    Bundle::RemoveEntries(aiValue, aiValue2);
}

void ComplexPrimitiveBundle::RemoveEntries(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Instances.RemoveMultipleAt(aiValue, aiValue2);
    Bundle::RemoveEntries(aiValue, aiValue2);
}

void MaskBundle::RemoveEntries(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Prim.Remove(static_cast<unsigned int>(aiValue), static_cast<unsigned int>(aiValue2));
    Bundle::RemoveEntries(aiValue, aiValue2);
}

void FilterBundle::RemoveEntries(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Prim.Remove(static_cast<unsigned int>(aiValue), static_cast<unsigned int>(aiValue2));
    Bundle::RemoveEntries(aiValue, aiValue2);
}

void BlendModeBundle::RemoveEntries(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Prim.Remove(static_cast<unsigned int>(aiValue), static_cast<unsigned int>(aiValue2));
    Bundle::RemoveEntries(aiValue, aiValue2);
}

SKI_Primitive::SKI_Primitive() : SortKeyInterface_RefCountImpl(SortKey_PrimitiveFill, 0x6000) {}

SKI_ComplexPrimitive::SKI_ComplexPrimitive() : SortKeyInterface(SortKey_MeshProvider, 0x2000) {}

SKI_MaskStart::SKI_MaskStart(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface(aeSortKeyType, auiValue) {}

SKI_MaskEnd::SKI_MaskEnd(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface(aeSortKeyType, auiValue) {}

void SKI_MaskEnd::DrawBundleEntry(void *apBuffer, BundleEntry *apBundleEntry, Renderer2DImpl *apRenderer2DImpl) {
    RenderQueueItem kRenderQueueItem(&RQII_Instance, apBuffer);
    apRenderer2DImpl->GetHAL()->Draw(kRenderQueueItem);
}

SKI_BlendMode::SKI_BlendMode(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface(aeSortKeyType, auiValue) {}

SKI_Filter::SKI_Filter(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface_RefCountImpl(aeSortKeyType, auiValue) {}

SKI_ViewMatrix3D::SKI_ViewMatrix3D(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface(aeSortKeyType, auiValue) {}

SKI_ProjectionMatrix3D::SKI_ProjectionMatrix3D(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface(aeSortKeyType,
                                               auiValue) {}

SKI_UserData::SKI_UserData(SortKeyType aeSortKeyType, unsigned int auiValue) : SortKeyInterface_RefCountImpl(aeSortKeyType, auiValue) {}

}}  // namespace Scaleform::Render
