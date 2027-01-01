#include <stdio.h>
#include <string.h>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/debugtext.local.h"
#include "bsmenu/idebugtextdefs.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/src/gfx/gfx_drawtext.h"

namespace Scaleform { void *GetCurrentThreadId(); }
namespace { extern DebugTextData pDebugTextList[200]; }
#undef BS_FILE
#define BS_FILE "DebugText.cpp"
extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QDebugTextMenu(); }
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
namespace BSGraphics { extern State gState; }
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", MakeRGBA(255, 251, 233, 255));

namespace {

DebugTextData pDebugTextList[200];

}  // namespace

void DebugText::Free() {
    if (pInstance) {
        delete pInstance;
        pInstance = 0;
    }
}

void DebugText::ToggleDebugPages() {
    bDebugPages = !bDebugPages;
    ResetDebugMenu();
}

void DebugText::ToggleFullHelp() {
    bFullHelp = !bFullHelp;
    ResetDebugMenu();
}

void DebugText::ResetDebugMenu() {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 184);
    Instance(true)->DeleteAllDebugText();
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDebugTextMenu(), bFullHelp || bDebugPages ? UIMT_SHOW : UIMT_HIDE);
}

void DebugText::DeleteAllDebugText() {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> textManager;
    BSScaleformManager::QInstance().GetTextManager(textManager);
    textManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
    for (unsigned int i = 0; i < xPrintData.QSize(); ++i) {
        (&xPrintData.GetFirst())[i]->pTextData->pDrawText->Release();
        DebugTextData *pData = (&xPrintData.GetFirst())[i]->pTextData;
        delete pData;
        sPrintData *pPrint = (&xPrintData.GetFirst())[i];
        delete pPrint;
    }
    xPrintData.Clear(true);
}

void DebugText::Reset() {
    float fDebugTextFontHeight = GetDebugTextFontHeight();
    iFontHeight = static_cast<int>(fDebugTextFontHeight);
    iHeight[0] = (bFullHelp ? 4 : 1) * static_cast<int>(fDebugTextFontHeight) + iDebugTextTopBottomOffset.Int();
    iHeight[1] = (bFullHelp ? 4 : 1) * iFontHeight + iDebugTextTopBottomOffset.Int();
    iHeight[2] = (bFullHelp ? 4 : 1) * iFontHeight + iDebugTextTopBottomOffset.Int();
    iXLocation[1] = BSGraphics::gState.uiBackBufferWidth - iDebugTextLeftRightOffset.Int();
    int iValue = iXLocation[1];
    iXLocation[0] = iDebugTextLeftRightOffset.Int();
    iXLocation[2] = (iValue - iDebugTextLeftRightOffset.Int() >> 1) + iDebugTextLeftRightOffset.Int();
}

void DebugText::SkipLine(DEBUGTEXT_LOCATION aeLocation, int aiSkip) {
    iHeight[aeLocation] += iFontHeight * aiSkip;
}

int DebugText::VAPrintLine(DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify, const char *apFormatString, char *aArgs,
    const NiColorA *apColor) {
    char string[256];
    _vsnprintf(string, 256, apFormatString, aArgs);
    int iret = Print(string, iXLocation[aeLocation], iHeight[aeLocation], aeJustify, -1, -1.0f, 0, apColor);
    iHeight[aeLocation] += iFontHeight;
    return iret;
}

int DebugText::GetCurrentLine(DEBUGTEXT_LOCATION aeLocation) {
    return iHeight[aeLocation];
}

int DebugText::GetLineHeight() const {
    return iFontHeight;
}

void DebugText::HandleQueuedPrints() {}

int DebugText::Print(const char *apText, int aiIndex) {
    bool bfoundText = false;
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, false, __FILE__, __LINE__);
    {
        BSAutoLock<BSSpinLock> lock(PrintLock);
        for (unsigned int iprintItemCt = 0; !bfoundText && iprintItemCt < xPrintData.QSize(); ++iprintItemCt) {
            if ((&xPrintData.GetFirst())[iprintItemCt]->iIndex == aiIndex) {
                (&xPrintData.GetFirst())[iprintItemCt]->pTextData->pText.Set(apText, 0);
                bfoundText = true;
                (&xPrintData.GetFirst())[iprintItemCt]->eType = DTPT_BY_INDEX;
            }
        }
        if (!bfoundText) {
            DebugTextData *dtd = new DebugTextData;
            dtd->pText.Set(apText, 0);
            sPrintData *pd = new DebugText::sPrintData;
            pd->iIndex = aiIndex;
            pd->pTextData = dtd;
            pd->eType = DTPT_BY_INDEX;
            xPrintData.Add(pd);
        }
    }
    return aiIndex;
}

NiNode *DebugText::CreateDebugText(const char *apString, float afValue, float afValue2, int aiValue, int aiValue2,
                                   const NiColorA *apColorA) {
    return 0;
}

bool DebugText::GetDebugText(char *apBuf, float afX, float afY, int aiJustify) {
    bool bfoundText = false;
    *apBuf = '\0';
    for (unsigned int iprintItemCt = 0; !bfoundText && iprintItemCt < xPrintData.QSize(); ++iprintItemCt) {
        DebugTextData *pData = xPrintData[iprintItemCt]->pTextData;
        if (pData->fX == afX && pData->fY == afY && pData->iJustify == aiJustify) {
            if (pData->pText.QLength())
                strncpy(apBuf, pData->pText.QString(), 2046);
            bfoundText = true;
        }
    }
    for (int i = 0; !bfoundText && i < 200; ++i) {
        DebugTextData *pDebugTextData = &pDebugTextList[i];
        if (pDebugTextData->fX == afX && pDebugTextData->fY == afY && pDebugTextData->iJustify == aiJustify) {
            if (pDebugTextData->pText.QLength())
                strncpy(apBuf, pDebugTextData->pText.QString(), 2046);
            bfoundText = true;
        }
    }
    return bfoundText;
}

bool DebugText::AddFloatingText(NiNode *apTarget, const char *apString, int aiHeight, float afDie) {
    return false;
}

bool DebugText::AddFloatingText(NiAVObject *apTarget, const char *apString, int aiHeight, float afDie) {
    if (apTarget)
        apTarget->IsNode();
    return false;
}

void DebugText::ClearFloatingText(NiAVObject *apTarget, int aiHeight) {
    if (!apTarget)
        return;
    NiNode *pnode = apTarget->IsNode();
    if (!pnode) {
        pnode = apTarget->GetParent();
        if (!pnode)
            return;
    }
    ClearFloatingText(pnode, aiHeight);
}
