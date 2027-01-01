#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render {

void StateData::InitDefaultStates_ForceLink() {}

Scaleform::Render::OrigScale9ParentState::Interface Scaleform::Render::OrigScale9ParentState::InterfaceImpl;
Scaleform::Render::MaskNodeState::Interface Scaleform::Render::MaskNodeState::InterfaceImpl;

const FilterSet *FilterState::GetFilters() const {
    return static_cast<const FilterSet *>(pData);
}

unsigned __int64 FilterState::GetFilterCount() const {
    return static_cast<FilterSet *>(pData)->GetFilterCount();
}

const Filter *FilterState::GetFilter(unsigned __int64 aiValue) const {
    return static_cast<FilterSet *>(pData)->GetFilter(aiValue);
}

}}  // namespace Scaleform::Render
