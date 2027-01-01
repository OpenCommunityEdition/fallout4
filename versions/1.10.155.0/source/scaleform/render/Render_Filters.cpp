#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_filterparams.h"
#include "scaleform/render/render_filters.h"

extern float ColorMatrix_Identity[20];

namespace Scaleform { namespace Render {

bool BlurFilterImpl::CanCacheAcrossTransform(bool abValue, bool abValue2, bool abValue3) const {
    return !abValue3;
}

bool ShadowFilter::IsContributing() const {
    return Params.Colors[0].Channels.Alpha > 0 && Params.Passes > 0;
}

bool ShadowFilter::CanCacheAcrossTransform(bool abValue, bool abValue2, bool abValue3) const {
    return !abValue2 && !abValue3;
}

bool GlowFilter::IsContributing() const {
    return Params.Colors[0].Channels.Alpha > 0 && Params.Passes > 0;
}

bool BevelFilter::CanCacheAcrossTransform(bool abValue, bool abValue2, bool abValue3) const {
    return !abValue2 && !abValue3;
}

ColorMatrixFilter::~ColorMatrixFilter() {}

bool ColorMatrixFilter::IsContributing() const {
    return memcmp(MatrixData, ColorMatrix_Identity, 80) != 0;
}

FilterSet::~FilterSet() {}

void FilterSet::Freeze() {
    if (!Frozen) {
        for (unsigned __int64 i = 0; i < Filters.GetSize(); ++i)
            Filters[i]->Freeze();
        Frozen = true;
    }
}

const Filter *FilterSet::GetFilter(unsigned __int64 aiValue) const {
    return Filters[aiValue];
}

void FilterSet::SetFilter(unsigned __int64 aiValue, Filter *apFilter) {
    Ptr<Filter> *pPtr = &Filters[0];
    pPtr[aiValue] = apFilter;
}

bool FilterSet::GetCacheAsBitmap() const {
    return CacheAsBitmap;
}

}}  // namespace Scaleform::Render
