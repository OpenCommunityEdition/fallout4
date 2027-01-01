#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstexturewidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/texturesoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/consolelog.h"
#include "game/misc/main.h"
#include "game/misc/scenegraph.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/misc/bgstextureusemap.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSOverlayInput { const BSFixedString &B(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F12(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
namespace BSOverlayInput { const BSFixedString &Y(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
extern const char *pNameA[4];
extern unsigned int uiColWidthA[4];
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSOverlayInput { const BSFixedString &B(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &F1(); }
namespace BSOverlayInput { const BSFixedString &F12(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &X(); }
namespace BSOverlayInput { const BSFixedString &Y(); }
// tesscriptfunctions_console.cpp
void SetDebugData(BSShaderManager::etRenderMode aeMode);
unsigned int TextureInfo::uiSizeA[] = {40, 16, 12, 8, 4, 6};
int (*TextureInfo::pInsertFuncS[])(const NiTexture *, const NiTexture *) = {
    &InsertSortName, &InsertSortFormat, &InsertSortDims, &InsertSortSize, &InsertSortLevel, &InsertSortRefs,
};
const unsigned int TexturesOverlay::uiMAXDISPLAYTEXTURES = 24;
const unsigned int TexturesOverlay::uiNUMPAGES = 12;
const unsigned int TexturesOverlay::uiREGWIDTH = 410;
const unsigned int TexturesOverlay::uiEXPWIDTH = 800;
const unsigned int TexturesOverlay::uiREGHEIGHT = 430;
const unsigned int TexturesOverlay::uiMINHEIGHT = 40;
const unsigned int TexturesOverlay::uiLEFTX = 2;
const unsigned int TexturesOverlay::uiPADDING = 4;
unsigned int TexturesOverlay::uiColWidthA[] = {180, 60, 70, 45, 25, 28};
const char *TexturesOverlay::pNameA[] = {"Name", "Format", "Dims", "Size", "Lvl", "Refs"};
void (*TexturesOverlay::CallbackA[])(const IBSButtonBar::PressResult &) = {
    &TexturesOverlay::NameButtonCallback, &TexturesOverlay::FormatButtonCallback, &TexturesOverlay::DimsButtonCallback,
    &TexturesOverlay::SizeButtonCallback, &TexturesOverlay::LevelButtonCallback,  &TexturesOverlay::RefsButtonCallback,
};

SettingT<DPageSettingCollection> TextureInfo::iSortMethod("iSortMethod:TEXTURES", 2);

SettingT<DPageSettingCollection> TextureInfo::bSortBackwards("bSortBackwards:TEXTURES", false);

TextureInfo::TextureInfo(unsigned int auiMaxTextures, unsigned int auiMaxDisplay)
    : pTextureItemsA(auiMaxTextures + 1), uiMaxDisplay(auiMaxDisplay), bFillList(false) {
    if (iSortMethod.UInt() >= TR_COUNT)
        iSortMethod.IntR() = TR_SIZE;

    for (unsigned int I = 0; I < TR_COUNT; ++I) {
        unsigned int uitotal = uiSizeA[I] * uiMaxDisplay + 1;
        StringA[I] = new char[uitotal];
    }
    ClearCounts();
}

// The last level has the sum of the others.
void TextureInfo::AddMemoryTotals(NiTexture *apTexture) {
    unsigned int uimemory = apTexture->GetMemorySize();
    unsigned int uilevel = BSGraphics::gRenderer.GetTextureDegradeLevel(apTexture->QRendererTexture());
    AddMemory(4, uimemory);
    AddMemory(uilevel, uimemory);
    IncCount(uilevel);
}

namespace {

int InsertSortName(const NiTexture *apSource, const NiTexture *apDest) {
    const BSFixedString &rsourceName = apSource->GetName();
    const BSFixedString &rdestName = apDest->GetName();
    int ires = 0;
    if (rsourceName.QLength() && rdestName.QLength()) {
        NiFilename srcSplitName(rsourceName);
        NiFilename destSplitName(rdestName);
        ires = BSstricmp(srcSplitName.GetFilename(), destSplitName.GetFilename());
        if (TextureInfo::QSortBack())
            ires = -ires;
    }
    return ires;
}

int InsertSortFormat(const NiTexture *apSource, const NiTexture *apDest) {
    int ires = 0;
    if (apSource && apDest) {
        const char *psrcFMT = apSource->GetFormatString();
        const char *pdestFMT = apDest->GetFormatString();
        if (psrcFMT && pdestFMT)
            ires = BSstrcmp(psrcFMT, pdestFMT);
    }
    if (TextureInfo::QSortBack())
        ires = -ires;
    return ires;
}

int InsertSortDims(const NiTexture *apSource, const NiTexture *apDest) {
    int ires = 0;
    if (apSource && apDest && NiIsExactKindOf(NiTexture, apSource) && NiIsExactKindOf(NiTexture, apDest)) {
        unsigned int uisrcWidth = 0;
        unsigned int uisrcHeight = 0;
        unsigned int uidestWidth = 0;
        unsigned int uidestHeight = 0;
        BSGraphics::gRenderer.GetTextureDimensions(apSource->QRendererTexture(), uisrcWidth, uisrcHeight);
        BSGraphics::gRenderer.GetTextureDimensions(apDest->QRendererTexture(), uidestWidth, uidestHeight);
        if (uidestWidth > uisrcWidth)
            ires = 1;
        else if (uidestWidth < uisrcWidth)
            ires = -1;
        else if (uidestHeight > uisrcHeight)
            ires = 1;
        else if (uidestHeight < uisrcHeight)
            ires = -1;
        if (TextureInfo::QSortBack())
            ires = -ires;
    }
    return ires;
}

int InsertSortSize(const NiTexture *apSource, const NiTexture *apDest) {
    int ires = 0;
    if (apSource && apDest) {
        if (apDest->GetMemorySize() > apSource->GetMemorySize())
            ires = 1;
        else if (apDest->GetMemorySize() < apSource->GetMemorySize())
            ires = -1;
    }
    if (TextureInfo::QSortBack())
        ires = -ires;
    return ires;
}

int InsertSortLevel(const NiTexture *apSource, const NiTexture *apDest) {
    int ires = 0;
    if (apSource && apDest) {
        unsigned int uisrcLevel = BSGraphics::gRenderer.GetTextureDegradeLevel(apSource->QRendererTexture());
        unsigned int uidestLevel = BSGraphics::gRenderer.GetTextureDegradeLevel(apDest->QRendererTexture());
        if (uidestLevel > uisrcLevel)
            ires = 1;
        else if (uidestLevel < uisrcLevel)
            ires = -1;
    }
    if (TextureInfo::QSortBack())
        ires = -ires;
    return ires;
}

int InsertSortRefs(const NiTexture *apSource, const NiTexture *apDest) {
    int ires = 0;
    if (apDest->GetRefCount() > apSource->GetRefCount())
        ires = 1;
    else if (apDest->GetRefCount() < apSource->GetRefCount())
        ires = -1;
    if (TextureInfo::QSortBack())
        ires = -ires;
    return ires;
}

}  // namespace

void TextureInfo::ProcessTexture(NiTexture *apTexture) {
    if (apTexture && NiIsExactKindOf(NiTexture, apTexture) && apTexture->QRendererTexture()) {
        IncCount(4);
        AddMemoryTotals(apTexture);
        if (bFillList) {
            int (*pinsertFunc)(const NiTexture *, const NiTexture *) = pInsertFuncS[iSortMethod.Int()];
            SortedInsert(pTextureItemsA, apTexture, pinsertFunc);
            if (pTextureItemsA.QSize() == pTextureItemsA.QAllocSize())
                pTextureItemsA.RemoveLast();
        }
    }
}

RefTextureMap::RefTextureMap(TESObjectREFR *apRef) : BSTHashMap<void *, NiTexture *>(64) {
    NiAVObject *p3D = apRef->Get3D(false);
    BSVisit::TraverseScenegraphGeometries(p3D, *this);
    NiAVObject *p3D2 = apRef->Get3D(true);
    if (p3D2 != p3D)
        BSVisit::TraverseScenegraphGeometries(p3D2, *this);
}

int RefTextureMap::operator()(NiTexture *apTexture) {
    if (apTexture)
        SetAt(apTexture, apTexture);
    return 1;
}

BSVisit::BSVisitControl RefTextureMap::operator()(BSGeometry *apGeom) {
    BSShaderProperty *psp = apGeom->QShaderProperty();
    if (psp)
        psp->ForEachTexture(*this);
    return BSVisit::Continue;
}

BSContainer::ForEachResult TextureInfo::operator()(void *, NiTexture *apTexture) {
    if (apTexture)
        ProcessTexture(apTexture);
    return BSContainer::Continue;
}

// The textures of the reference that is selected in the console, or all of them.
void TextureInfo::Update(bool abFillList) {
    ClearCounts();
    bFillList = abFillList;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(Console::GetTargetREFR());
    if (spref) {
        RefTextureMap texMap(spref);
        texMap.ForEach(*this);
    } else {
        for (NiTexture *ptex = NiTexture::GetListHead(); ptex; ptex = ptex->GetListNext())
            ProcessTexture(ptex);
    }
}

void AddString(char **appDest, TEXTURE_COLS aeCol, const char *apString) {
    unsigned __int64 uiStrlen = strlen(apString);
    strcat_s(appDest[aeCol], static_cast<int>(static_cast<unsigned int>(uiStrlen) + 1), apString);
    appDest[aeCol] += static_cast<int>(static_cast<unsigned int>(uiStrlen));
    *appDest[aeCol] = 10;
    ++appDest[aeCol];
    *appDest[aeCol] = 0;
}

SettingT<DPageSettingCollection> TexturesOverlay::iStartPosX("iX:TEXTURES", 30);

SettingT<DPageSettingCollection> TexturesOverlay::iStartPosY("iY:TEXTURES", 30);

SettingT<DPageSettingCollection> TexturesOverlay::bMinimizedINI("bMinimized:TEXTURES", true);

SettingT<DPageSettingCollection> TexturesOverlay::bExtraVisible("bExtraVisible:TEXTURES", false);

SettingT<INISettingCollection> TexturesOverlay::iTextureBudget("iTexture:MEMBUDGETS", 1536);

SettingT<INISettingCollection> TexturesOverlay::iTextureRedZone("iTextureRedZone:MEMBUDGETS", 512);

const BSFixedString TexturesOverlay::NameS("Textures");

BasicOverlay::CInfo TexturesOverlay::CreateInfo(TexturesOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<TexturesOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerTexturesOverlay(TexturesOverlay::NameS);

TexturesOverlay::~TexturesOverlay() {
}

void TexturesOverlay::MakeString(IBSTextWidget *apDest, unsigned int auiLevel) {
    char memstringA[40];
    float fmem = (MyTextureInfo.QMemory(auiLevel) + 1023) * (1.0f / (1024.0f * 1024.0f));
    BSsprintf(memstringA, sizeof(memstringA), "%u / %.2f", MyTextureInfo.QCount(auiLevel), fmem);
    apDest->SetText(memstringA, false);
}

// Green, yellow, and red when the budget is exceeded
void TexturesOverlay::SetColor(IBSTextWidget *apDest, unsigned int auiLevel) {
    int iredZone = iTextureRedZone.Int() * 1024 * 1024;
    int ibudget = iTextureBudget.Int() * 1024 * 1024;
    int imem = MyTextureInfo.QMemory(auiLevel);
    imem = imem - ibudget + iredZone;
    float fper = 0.0f;
    if (imem > 0) {
        fper = static_cast<float>(imem) / static_cast<float>(iredZone / 2);
        if (fper > 2.0f)
            fper = 2.0f;
    }
    float fred = fper * 255.0f;
    float fgreen = 255.0f;
    if (fred > 255.0f) {
        fgreen -= fred - 255.0f;
        fred = 255.0f;
    }
    unsigned int uicolor = 0xFF000000 | (((static_cast<int>(fred) << 8) | static_cast<int>(fgreen)) << 8);
    apDest->SetColor(uicolor);
}

void TexturesOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        bool bshowList = !QMinimized();
        MyTextureInfo.Update(bshowList);
        for (unsigned int I = 0; I < 5; ++I)
            MakeString(pTexWidgetA[I], I);
        SetColor(pTexWidgetA[4], 4);

        if (bshowList) {
            InfoStrings myStrings;
            myStrings.uiPage = uiPage;
            myStrings.uiSelect = uiSelectIndex;
            MyTextureInfo.FillNameStrings(myStrings);
            pTextureList->SetText(myStrings.pStringA, 0, 0);
        }
    }
}

void TexturesOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void TexturesOverlay::SetSort(TEXTURE_COLS aeSort) {
    if (TextureInfo::QSortType() == aeSort) {
        TextureInfo::ToggleSortBack();
    } else {
        TextureInfo::SetSortBack(false);
        TextureInfo::SetSortType(aeSort);
    }
}

void TexturesOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = QSize();
    if (QMinimized())
        arSize[1] = uiMINHEIGHT;
    else if (bExtraVisible.Bool())
        arSize[0] = uiEXPWIDTH;
}

void TexturesOverlay::ToggleExtra() {
    bExtraVisible.BoolR() = !bExtraVisible.Bool();
    unsigned int uiindex = ResizeButtons.QSize() - 1;
    ResizeButtons[uiindex].pButtonName = bExtraVisible.Bool() ? " <<<" : " >>>";
    SetSize();
}

void TexturesOverlay::NameButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<TexturesOverlay *>(arResult.pOverlay)->SetSort(TR_NAME);
}

void TexturesOverlay::FormatButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<TexturesOverlay *>(arResult.pOverlay)->SetSort(TR_FORMAT);
}

void TexturesOverlay::DimsButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<TexturesOverlay *>(arResult.pOverlay)->SetSort(TR_DIM);
}

void TexturesOverlay::SizeButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<TexturesOverlay *>(arResult.pOverlay)->SetSort(TR_SIZE);
}

void TexturesOverlay::LevelButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<TexturesOverlay *>(arResult.pOverlay)->SetSort(TR_LEVEL);
}

void TexturesOverlay::RefsButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<TexturesOverlay *>(arResult.pOverlay)->SetSort(TR_REF);
}

BSContainer::ForEachResult FindRefs::operator()(const BSPointerHandle<TESObjectREFR> &, const BSPointerHandle<TESObjectREFR> &arValue) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arValue);
    if (spref) {
        char detail[512];
        spref->GetFormDetailedString(detail, sizeof(detail));
        ConsoleLog::QInstance().PrintLine(detail);
    }
    return BSContainer::Continue;
}

void TexturesOverlay::ToggleDebugDisplay() {
    bDebugDisplay = !bDebugDisplay;
    SetDebugData(static_cast<BSShaderManager::etRenderMode>(bDebugDisplay ? 7 : 0));
}

void TexturesOverlay::ResizeButtonCallback(const IBSButtonBar::PressResult &arResult) {
    TexturesOverlay *poverlay = static_cast<TexturesOverlay *>(arResult.pOverlay);
    switch (arResult.uiButtonIndex) {
    case 0:
        poverlay->DoFind();
        break;
    case 1:
        poverlay->ToggleDebugDisplay();
        break;
    case 2:
        poverlay->ToggleExtra();
        break;
    }
}

bool TexturesOverlay::PrevPage() {
    bool bres = uiPage > 0;
    if (bres)
        --uiPage;
    return bres;
}

bool TexturesOverlay::NextPage() {
    bool bres = uiPage < uiNUMPAGES - 1;
    if (bres)
        ++uiPage;
    return bres;
}

void TexturesOverlay::SelectionButtonCallback(const IBSButtonBar::PressResult &arResult) {
    int idirection = arResult.uiButtonIndex == 0 ? -1 : 1;
    static_cast<TexturesOverlay *>(arResult.pOverlay)->ChangeSelection(idirection);
}
