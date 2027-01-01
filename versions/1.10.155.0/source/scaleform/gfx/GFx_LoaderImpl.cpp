#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_loaderimpl.local.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_wstring.h"
#include "scaleform/render/imagefiles/render_imagefile.h"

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

MovieDefImpl *LoaderImpl::BindMovieAndWait(MovieDefImpl *apMovieDefImpl, MovieBindProcess *apMovieBindProcess, LoadStates *apLoadStates,
                                           unsigned int auiValue, LoaderImpl::LoadStackItem *apLoadStackItem) {
    if (apMovieBindProcess && ((static_cast<unsigned char>(auiValue) & 1) != 0 || !apLoadStates->SubmitBackgroundTask(apMovieBindProcess)))
        apMovieBindProcess->Execute();
    for (LoaderImpl::LoadStackItem *pLoadStackItem = apLoadStackItem; pLoadStackItem; pLoadStackItem = pLoadStackItem->pNext) {
        if (pLoadStackItem->pDefImpl == apMovieDefImpl) {
            if (pLoadStackItem->pNext) {
                if (apLoadStates->pLog) {
                    StringBuffer kStringBuffer(Memory::pGlobalHeap);
                    LoaderImpl::LoadStackItem *pLoadStackItem2 = apLoadStackItem;
                    do {
                        kStringBuffer.AppendString(pLoadStackItem2->pDefImpl->GetFileURL(), -1);
                        kStringBuffer.AppendChar(10);
                        pLoadStackItem2 = pLoadStackItem2->pNext;
                    } while (pLoadStackItem2);
                    kStringBuffer.AppendString(apMovieDefImpl->GetFileURL(), -1);
                    apLoadStates->pLog->LogError("Recursive import detected. Import stack:\n%s",
                        &kStringBuffer[0] ? &kStringBuffer[0] : "");
                }
                apMovieDefImpl->Release();
                return 0;
            }
            return apMovieDefImpl;
        }
    }
    if ((static_cast<unsigned char>(auiValue) & 1) != 0) {
        if (!apMovieDefImpl->pBindData->WaitForBindStateFlags(512)) {
            apMovieDefImpl->Release();
            return 0;
        }
        return apMovieDefImpl;
    }
    if ((static_cast<unsigned char>(auiValue) & 2) != 0 && !apMovieDefImpl->pBindData->WaitForBindStateFlags(256)) {
        apMovieDefImpl->Release();
        return 0;
    }
    return apMovieDefImpl;
}

}}  // namespace Scaleform::GFx

Scaleform::Render::ImageFileFormat Scaleform::GFx::LoaderImpl::FileFormat2RenderImageFile(Scaleform::GFx::FileTypeConstants::FileFormatType format) {
    switch (format) {
    case File_TGA:
        return Scaleform::Render::ImageFile_TGA;
    case File_DDS:
        return Scaleform::Render::ImageFile_DDS;
    case File_JPEG:
        return Scaleform::Render::ImageFile_JPEG;
    case File_PNG:
        return Scaleform::Render::ImageFile_PNG;
    case File_SIF:
        return Scaleform::Render::ImageFile_SIF;
    case File_GXT:
        return Scaleform::Render::ImageFile_GXT;
    case File_PVR:
        return Scaleform::Render::ImageFile_PVR;
    case File_KTX:
        return Scaleform::Render::ImageFile_KTX;
    case File_GIF:
        return Scaleform::Render::ImageFile_Unknown;
    case File_HDR:
        return Scaleform::Render::ImageFile_Unknown;
    case File_BMP:
        return Scaleform::Render::ImageFile_Unknown;
    case File_DIB:
        return Scaleform::Render::ImageFile_Unknown;
    case File_PFM:
        return Scaleform::Render::ImageFile_Unknown;
    case File_TIFF:
        return Scaleform::Render::ImageFile_Unknown;
    case File_WAVE:
        return Scaleform::Render::ImageFile_Unknown;
    case File_ETC:
        return Scaleform::Render::ImageFile_Unknown;
    case File_GTX:
        return Scaleform::Render::ImageFile_Unknown;
    case File_GNF:
        return Scaleform::Render::ImageFile_Unknown;
    default:
        return Scaleform::Render::ImageFile_Unknown;
    }
}

namespace Scaleform { namespace GFx {

void Translator::TranslateInfo::SetResult(const wchar_t *apValue, unsigned __int64 aiValue) {
    if (apValue) {
        unsigned __int64 uiValue = aiValue == 0xFFFFFFFFFFFFFFFF ? SFwcslen(apValue) : aiValue;
        pResult->Resize(uiValue + 1);
        SFwcsncpy(&(*pResult)[0], uiValue + 1, apValue, uiValue);
        Flags |= 1;
    }
}

}}  // namespace Scaleform::GFx
