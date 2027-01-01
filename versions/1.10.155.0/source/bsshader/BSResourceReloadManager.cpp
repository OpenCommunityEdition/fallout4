#include "bsmain/xinisetting.h"
#include "bsshader/bsresourcereloadmanager.h"
#include "bsshader/bsresourcereloadmanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

SettingT<INISettingCollection> bAllowResourceReloading("bAllowResourceReloading:General", true);

namespace {

MaterialNameContext::~MaterialNameContext() {}

}  // namespace

void BSResourceReloadManager::Initialize() {}

void BSResourceReloadManager::Shutdown() {
    TextureDirectoryMonitor.StopMonitoring();
    MaterialDirectoryMonitor.StopMonitoring();
}

void BSResourceReloadManager::Update(NiAVObject *apWorldRoot) {}
