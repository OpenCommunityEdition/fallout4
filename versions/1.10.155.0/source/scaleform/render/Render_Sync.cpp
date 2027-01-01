#include "scaleform/render/render_sync.h"

namespace Scaleform { namespace Render {

FenceImpl::FenceImpl() : RSContext(0), Parent(0), APIHandle(0), FenceID(0) {}

FenceImpl::FenceImpl(RenderSync *apRenderSync, FenceFrame *apFenceFrame, unsigned __int64 aiValue, unsigned __int64 aiValue2) :
                     RSContext(apRenderSync), Parent(apFenceFrame), APIHandle(aiValue), FenceID(aiValue2) {}

const FenceFrame *FenceImpl::GetFrame() const {
    return Parent;
}

bool FenceImpl::operator>(const FenceImpl &arFenceImpl) const {
    return FenceID > arFenceImpl.FenceID;
}

}}  // namespace Scaleform::Render
