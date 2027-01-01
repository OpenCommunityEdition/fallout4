#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_loaderimpl.local.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_wstring.h"

namespace Scaleform { unsigned __int64 SFwcslen(const wchar_t *); }
namespace Scaleform { wchar_t *SFwcsncpy(wchar_t *, unsigned __int64, const wchar_t *, unsigned __int64); }

namespace Scaleform { namespace GFx {

LoaderTask::~LoaderTask() {
    pLoadStates->pLoaderImpl->UnRegisterLoadProcess(this);
}

LoaderImpl::~LoaderImpl() {
    CancelLoading();
}

void MovieImageLoadTask::OnAbandon(bool abValue) {}

bool MovieImageLoadTask::LoadingSucceeded() const {
    return pImageRes != 0;
}

void Translator::TranslateInfo::SetResult(const wchar_t *apValue, unsigned __int64 aiValue) {
    if (apValue) {
        unsigned __int64 uiValue = aiValue == 0xFFFFFFFFFFFFFFFF ? SFwcslen(apValue) : aiValue;
        pResult->Resize(uiValue + 1);
        SFwcsncpy(&(*pResult)[0], uiValue + 1, apValue, uiValue);
        Flags |= 1;
    }
}

}}  // namespace Scaleform::GFx
