#include "bscore/bssimplelist.h"
#include "bsmain/xinisetting.h"
#include "bssystem/filefinder.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/modelloader.local.h"
#include "shared/tesforms/world/tesobjectcell.h"

SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);

QueuedModel::~QueuedModel() {}

namespace {

PriorityUpdater::PriorityUpdater(TESObjectCELL *apCritical) : pCritical(apCritical) {}

}  // namespace

BSSimpleList<const char *> *ModelLoader::BuildFileList(const char *apSearchName, const char *apBaseFilename, BSSimpleList<const char *> *apFileList) {
    return FileFinder::BuildFileList(apSearchName, apBaseFilename, 1, apFileList);
}

void ModelLoader::QueueAttachDistant3DTask(AttachDistant3DTask *apTask) {
    AttachDistant3DTaskQueue.Push(apTask);
}
