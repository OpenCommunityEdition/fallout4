#include "bsmain/xinisetting.h"
#include "bsshader/bsresourcereloadmanager.h"
#include "bsshader/bsresourcereloadmanager.local.h"

SettingT<INISettingCollection> bAllowResourceReloading("bAllowResourceReloading:General", true);

namespace {

MaterialNameContext::~MaterialNameContext() {}

}  // namespace

void BSResourceReloadManager::Initialize() {}
