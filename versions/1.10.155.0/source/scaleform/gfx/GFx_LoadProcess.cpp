#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/gfx/gfx_taskmanager.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"

namespace Scaleform { namespace GFx {

LoadStates::LoadStates() : ThreadedLoading(false) {}

LoadStates::~LoadStates() {}

}}  // namespace Scaleform::GFx

Scaleform::GFx::ImageCreator *Scaleform::GFx::LoadStates::GetLoadTimeImageCreator(unsigned int loadConstants) const {
    ImageCreator *creator = 0;
    if (!(loadConstants & 0x80)) {
        ImageCreator *bound = pBindStates.GetPtr()->pImageCreator.GetPtr();
        if (bound)
            creator = bound;
    }
    return creator;
}

namespace Scaleform { namespace GFx {

ImageCreator *LoadStates::GetImageCreator() const {
    return pBindStates->pImageCreator;
}

void LoadStates::BuildURL(String *apString, const URLBuilder::LocationInfo &arLocationInfo) const {
    if (!pBindStates->pURLBulider)
        URLBuilder::DefaultBuildURL(apString, arLocationInfo);
    else
        pBindStates->pURLBulider->BuildURL(apString, arLocationInfo);
}

bool LoadProcess::BeginSWFLoading(File *apFile) {
    if (!ProcessInfo.Initialize(apFile, pLoadStates->pLog, pLoadStates->pZlibSupport, pLoadStates->pParseControl, true))
        return false;
    pLoadData->FileAttributes = ProcessInfo.FileAttributes;
    pLoadData->BeginSWFLoading(ProcessInfo.Header);
    return true;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::LoadProcess::ReadRgbaTag(Scaleform::Render::Color *pc, Scaleform::GFx::TagType tagType) {
    if (tagType <= Tag_DefineShape2)
        GetStream()->ReadRgb(pc);
    else
        GetStream()->ReadRgba(pc);
}

namespace Scaleform { namespace GFx {

void LoadProcess::AddImportData(ImportData *apImportData) {
    apImportData->ImportIndex = ImportIndex;
    ++ImportIndex;
    if (!pImportData)
        pImportData = apImportData;
    MovieDataDef::LoadTaskData *pLoadData2 = pLoadData;
    if (!pLoadData2->BindData.pImports)
        pLoadData2->BindData.pImports = apImportData;
    else
        pLoadData2->BindData.pImportsLast->pNext = apImportData;
    pLoadData2->BindData.pImportsLast = apImportData;
    ++ImportDataCount;
}

}}  // namespace Scaleform::GFx
