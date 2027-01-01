#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/iomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/misc/memorylevelmanager.h"

extern SettingT<INISettingCollection> uiMemoryLevelBufferSize;
extern SettingT<INISettingCollection> uiMemoryLevelIdle;
extern SettingT<INISettingCollection> uiMemoryLevelIdleCritical;
extern SettingT<INISettingCollection> uiMemoryLevelLoading;
namespace BSGraphics { extern Renderer gRenderer; }
extern IOManager *pIOManager;

SettingT<INISettingCollection> bShowCheckMemoryOutput("bShowCheckMemoryOutput:General", false);
SettingT<INISettingCollection> uiMemoryLevelLoading("uiMemoryLevelLoading:General", 419430400u);
SettingT<INISettingCollection> uiMemoryLevelIdle("uiMemoryLevelIdle:General", 104857600u);
SettingT<INISettingCollection> uiMemoryLevelIdleCritical("uiMemoryLevelIdleCritical:General", 26214400u);
SettingT<INISettingCollection> uiMemoryLevelBufferSize("uiMemoryLevelBufferSize:General", 10485760u);
SettingT<INISettingCollection> uiMemoryLevelNumPasses("uiMemoryLevelNumPasses:General", 3u);

MemoryLevelManager::MemoryLevelManager() : uiLowMemoryLevelLoading(uiMemoryLevelLoading.uValue.i),
    uiLowMemoryLevelIdle(uiMemoryLevelIdle.uValue.i), uiLowMemoryLevelIdleCritical(uiMemoryLevelIdleCritical.uValue.i),
    uiLowMemoryBufferSize(uiMemoryLevelBufferSize.uValue.i), SubOptimal(false), CloseToLow(false), bBackgroundThreadOOM(false) {
}

void MemoryLevelManager::CheckMemoryLevel(bool abInIdle) {
    bBackgroundThreadOOM = MemoryManager::Instance().QMainThreadMemoryProblemPassSignal() > 0;
    MemoryManager::Instance().ClearMainThreadMemoryProblemPassSignal();
}

void MemoryLevelManager::EndMemoryFree(const MemoryLevelManager::MEM_FREE_DATA &aFreeData) const {
    if (aFreeData.bLockedRenderer)
        BSGraphics::gRenderer.Unlock();
    if (aFreeData.bPausedIOManager)
        pIOManager->Resume();
}
