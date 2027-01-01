#include <windows.h>
#include "bsmain/xinisetting.h"
#include "shared/misc/nitreectrl.h"

SettingT<INISettingCollection> strSSGSaveToLocation("strSSGSaveTolocation:Debug", "c:\\temp");

void NiTreeCtrl::DestroyWindows() {
    DestroyWindow(m_hTreeView);
    DestroyWindow(m_hTreeWnd);
}

void NiTreeCtrl::DestroyTree() {
    SendMessageA(m_hTreeView, 0x1101, 0, -65536);
}

int NiTreeCtrl::Callback(void *pObject, int iFlag, unsigned int uiParam1, unsigned int uiParam2) {
    if (stpCallback)
        return stpCallback(pObject, iFlag, uiParam1, uiParam2);
    return 0;
}
