#include <fstream>
#include <functional>
#include "bscore/bsautolock.h"
#include "bscore/bssha1.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bsmain/bsutilities.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlay.local.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

extern const unsigned int uiTitleHeightC;
extern const unsigned int uiInvalidOverlayIDC;

namespace CustomOverlay { namespace {

// The folder of the overlays that come with the game, or of those of the user.
BSFixedString GetOverlayFolder(bool aPersonalPath) {
    char pathRootBuffer[260];
    if (aPersonalPath)
        strcpy_s(pathRootBuffer, sizeof(pathRootBuffer), BSUtilities::GetPersonalPath());
    else
        strcpy_s(pathRootBuffer, sizeof(pathRootBuffer), "./");

    const size_t pathRootLen = strlen(pathRootBuffer);
    const bool needsSlash = pathRootLen > 0 && pathRootBuffer[pathRootLen - 1] != '/' && pathRootBuffer[pathRootLen - 1] != '\\';
    BSStaticStringT<260> overlayFolderAndPath;
    overlayFolderAndPath.SPrintF("%s%sOverlays\\", pathRootBuffer, needsSlash ? "\\" : "");
    return BSFixedString(overlayFolderAndPath);
}

// The user's own layout comes before the one of the game.
bool LoadJSONOverlayLayout(const char *asLayoutFile, Json::Value &aRoot, const std::function<void(const char *)> &aOutputError) {
    bool success = true;
    const bool needsExt = strchr(asLayoutFile, '.') == nullptr;
    BSStaticStringT<260> layoutFileAndPath;
    layoutFileAndPath.SPrintF("%s%s%s", GetOverlayFolder(true).QString(), asLayoutFile, needsExt ? ".overlay" : "");
    std::ifstream fileStream(layoutFileAndPath);
    if (!fileStream) {
        layoutFileAndPath.SPrintF("%s%s%s", GetOverlayFolder(false).QString(), asLayoutFile, needsExt ? ".overlay" : "");
        fileStream = std::ifstream(layoutFileAndPath);
    }

    if (fileStream) {
        Json::Reader jsonReader;
        if (!jsonReader.parse(fileStream, aRoot, false)) {
            if (aOutputError)
                aOutputError(jsonReader.getFormattedErrorMessages().c_str());
            success = false;
        }
    } else {
        if (aOutputError) {
            BSStaticStringT<1024> serrorMsg;
            serrorMsg.SPrintF("Failed to open overlay layout \"%s\"", layoutFileAndPath.QString());
            aOutputError(serrorMsg);
        }
        success = false;
    }
    return success;
}

void CustomOverlayImpl::SetOverlayID(unsigned int auiNewID) {
    uiOverlayID = auiNewID;
}

void CustomOverlayImpl::CloseAndDelete() {
    DoClose();
}

const BSFixedString &CustomOverlayImpl::QValidationString() const {
    return sValidationString;
}

OverlayMap::OverlayMap() : uiNextID(0) {
}

const BSFixedString CustomOverlayImpl::sOverlayTypeC("__Custom");

const BasicOverlay::CInfo CustomOverlayImpl::DefaultOverlayInfoC(CustomOverlayImpl::sOverlayTypeC, CustomOverlayImpl::WindowPosC,
                                                                  CustomOverlayImpl::WindowSizeC);

const float CustomOverlayImpl::fDefaultRefreshRateSeconds = 1.0f;

const unsigned int CustomOverlayImpl::uiWindowTopC = 10;
const unsigned int CustomOverlayImpl::uiWindowLeftC = 10;
const BSTPoint2<unsigned int> CustomOverlayImpl::WindowPosC(CustomOverlayImpl::uiWindowLeftC, CustomOverlayImpl::uiWindowTopC);
const unsigned int CustomOverlayImpl::uiWindowHeightC = 100;
const unsigned int CustomOverlayImpl::uiWindowWidthC = 100;
const BSTPoint2<unsigned int> CustomOverlayImpl::WindowSizeC(CustomOverlayImpl::uiWindowWidthC, CustomOverlayImpl::uiWindowHeightC);

const unsigned int CustomOverlayImpl::uiFontSizeC = 10;
const unsigned int CustomOverlayImpl::uiTitleTopC = 0;
const unsigned int CustomOverlayImpl::uiReloadBtnIDC = 1;
const unsigned int CustomOverlayImpl::uiReloadButtonTopC = 0;
const unsigned int CustomOverlayImpl::uiReloadButtonLeftC = 0;
const BSTPoint2<unsigned int> CustomOverlayImpl::ReloadButtonPosC(CustomOverlayImpl::uiReloadButtonLeftC, CustomOverlayImpl::uiReloadButtonTopC);

const unsigned int CustomOverlayImpl::uiTitleHeightC = BasicOverlay::uiMINHEIGHT;

const unsigned int CustomOverlayImpl::uiReloadButtonHeightC = BasicOverlay::uiBUTTONH;

const unsigned int CustomOverlayImpl::uiReloadButtonWidthC = BasicOverlay::uiTITLEBARBUTTONW;

const BSTPoint2<unsigned int> CustomOverlayImpl::ReloadButtonSizeC(CustomOverlayImpl::uiReloadButtonWidthC, CustomOverlayImpl::uiReloadButtonHeightC);

AutoRegisterCreator<CustomOverlayImpl, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCustomOverlay(CustomOverlayImpl::sOverlayTypeC);

CustomOverlayImpl::~CustomOverlayImpl() {
    OverlayMap::QInstance().RemoveOverlay(this);
}

void CustomOverlayImpl::Initialize(const char *asLayoutFile, std::function<TESForm *()> aGetContext, const Json::Value &aRoot,
                                   std::function<void(const char *)> aOutputError) {
    sLayoutFile << asLayoutFile;
    {
        BSAutoLock<BSSpinLock> autoLock(ContextFuncLock);
        GetRootContextImpl = std::move(aGetContext);
    }
    OutputErrorImpl = std::move(aOutputError);
    LoadLayout(aRoot);
}

unsigned int CustomOverlayImpl::GetOverlayID() const {
    return uiOverlayID;
}

TESForm *CustomOverlayImpl::GetCurrentContext() const {
    return pContextCache;
}

TESForm *CustomOverlayImpl::GetRootContext() const {
    BSAutoLock<BSSpinLock> autoLock(ContextFuncLock);
    return GetRootContextImpl();
}

void CustomOverlayImpl::SetContext(std::function<TESForm *()> aContextFunc) {
    BSAutoLock<BSSpinLock> autoLock(ContextFuncLock);
    GetRootContextImpl = std::move(aContextFunc);
}

void CustomOverlayImpl::OutputError(const char *asError) {
    if (OutputErrorImpl)
        OutputErrorImpl(asError);
}

void CustomOverlayImpl::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        TESForm *pnewContext = GetCurrentContextImpl();
        if (pnewContext != pContextCache) {
            pContextCache = pnewContext;
            bForceRefresh = true;
        }

        if (bForceRefresh || RefreshTimer.Check()) {
            RefreshTimer.Reset(fRefreshRateMS);
            UpdateTitle();
            if (!QMinimized() && pChildControl) {
                pChildControl->Update(pContextCache);
                RefreshSizeFromChild(false);
            }
            bForceRefresh = false;
        }
    }
}

void CustomOverlayImpl::ShowHide() {
    if (pChildControl) {
        bool bshown = !QMinimized();
        pChildControl->Show(bshown);
        bForceRefresh = bForceRefresh || bshown;
    }
}

void CustomOverlayImpl::DoClose() {
    OverlayMap::QInstance().RemoveOverlay(this);
    BSTSmartPointer<BSGUIOverlay> pthisSmartPtr(this);
    BSOverlayManager::QInstance().RemoveOverlay(pthisSmartPtr);
}

void CustomOverlayImpl::DoSetDimensions() {
    BasicOverlay::DoSetDimensions();
    pTitle->SetDimensions(BSTPoint2<unsigned int>(GetTitleBarWidth(), uiTitleHeightC));
    if (pChildControl)
        pChildControl->Arrange(BSTPoint2<unsigned int>(0, uiTitleHeightC), BSTPoint2<unsigned int>(QSize().x, QSize().y - uiTitleHeightC));
}

unsigned int CustomOverlayImpl::GetTitleBarWidth() const {
    const unsigned int uititleBarButtonWidthC = ControlButtons.QSize() * uiTITLEBARBUTTONW;
    return QSize().x - uititleBarButtonWidthC - uiReloadButtonWidthC;
}

unsigned int CustomOverlayImpl::GetDesiredMinimumWidth() const {
    const unsigned int uititleBarButtonWidthC = ControlButtons.QSize() * uiTITLEBARBUTTONW;
    return uiTitleTextWidth + uititleBarButtonWidthC + uiReloadButtonWidthC;
}

void CustomOverlayImpl::ReloadLayout() {
    Json::Value root(Json::nullValue);
    if (LoadJSONOverlayLayout(sLayoutFile, root, OutputErrorImpl))
        LoadLayout(root);
}

void CustomOverlayImpl::LoadLayout(const Json::Value &aRoot) {
    sValidationString = GetJsonString(aRoot, "Validation", BSFixedString::QEmptyString(), OutputErrorImpl);
    sContextString = GetJsonString(aRoot, "Form", BSFixedString::QEmptyString(), OutputErrorImpl);
    sTitleText = GetJsonStringCS(aRoot, "Title", BSFixedStringCS("Custom Overlay"), OutputErrorImpl);
    UpdateTitle();
    fRefreshRateMS = GetJsonFloat(aRoot, "RefreshSeconds", fDefaultRefreshRateSeconds, OutputErrorImpl) * 1000.0f;

    const unsigned int uileft = GetJsonUInt(aRoot, "Left", uiWindowLeftC, OutputErrorImpl);
    const unsigned int uitop = GetJsonUInt(aRoot, "Top", uiWindowTopC, OutputErrorImpl);
    SetPosition(BSTPoint2<unsigned int>(uileft, uitop));

    pChildControl.reset();
    Json::Value controlRoot = aRoot.get("Child", Json::Value(Json::nullValue));
    if (!controlRoot.isNull()) {
        if (controlRoot.isObject()) {
            pChildControl = CreateControl(controlRoot, *this, nullptr, OutputErrorImpl);
            if (pChildControl)
                pChildControl->Update(pContextCache);
        } else {
            OutputError("Overlay child is expected to be a Json object");
        }
    }

    uiJsonWidth = GetJsonUInt(aRoot, "Width", 0, OutputErrorImpl);
    uiJsonHeight = GetJsonUInt(aRoot, "Height", 0, OutputErrorImpl);
    bForceRefresh = true;
    RefreshSizeFromChild(true);
}

// A title that cannot be found is red.
void CustomOverlayImpl::UpdateTitle() {
    BSFixedStringCS sdisplayText;
    if (ConvertDisplayText(sTitleText, pContextCache, this, sdisplayText))
        pTitle->SetColor(0xFFFFFFFF);
    else
        pTitle->SetColor(0xFFFF0000);

    BSStaticStringT<1024> stextWithID;
    stextWithID.SPrintF("%u: %s", uiOverlayID, sdisplayText.QString());
    pTitle->SetText(stextWithID, false);

    float fwidth = 0.0f;
    float fheight = 0.0f;
    pTitle->GetTextExtents(fwidth, fheight);
    uiTitleTextWidth = static_cast<unsigned int>(fwidth);
}

TESForm *CustomOverlayImpl::GetCurrentContextImpl() {
    TESForm *pretVal = nullptr;
    if (sContextString.QLength() == 0) {
        pretVal = GetRootContext();
    } else {
        BSFixedString sdataSource;
        BSFixedString sdata;
        if (ParseBindingText(sContextString, sdataSource, sdata)) {
            IFormProvider *pdataSource = GetFormProvider(sdataSource);
            if (pdataSource) {
                if (!pdataSource->GetForm(GetRootContext(), this, sdata, pretVal, OutputErrorImpl))
                    pretVal = nullptr;
            } else {
                OutputError("Form refers to an unknown data source");
            }
        } else {
            OutputError("Form must be in binding string format");
        }
    }
    return pretVal;
}

void CustomOverlayImpl::CustomTitleBarButtonCallback(const IBSButtonBar::PressResult &arResult) {
    switch (arResult.uiCallbackValue) {
    case 1:
        static_cast<CustomOverlayImpl *>(arResult.pOverlay)->ReloadLayout();
        break;
    }
}

unsigned int OverlayMap::AddOverlay(CustomOverlayImpl *apOverlay) {
    unsigned int uiretVal = uiInvalidOverlayIDC;
    if (apOverlay) {
        BSAutoLock<BSSpinLock> autoLock(DataLock);
        uiretVal = CalculateNextID();
        apOverlay->SetOverlayID(uiretVal);
        OpenOverlaysMap.SetAt(uiretVal, apOverlay);
    }
    return uiretVal;
}

template <class T>
void OverlayMap::RunOnOverlay(unsigned int auiOverlayID, const T &aFunction) {
    if (auiOverlayID != uiInvalidOverlayIDC) {
        BSAutoLock<BSSpinLock> autoLock(DataLock);
        CustomOverlayImpl *poverlay = nullptr;
        if (OpenOverlaysMap.GetAt(auiOverlayID, poverlay) && poverlay)
            aFunction(*poverlay);
    }
}

void OverlayMap::RemoveOverlay(CustomOverlayImpl *apOverlay) {
    if (apOverlay) {
        BSAutoLock<BSSpinLock> autoLock(DataLock);
        OpenOverlaysMap.Remove(apOverlay->GetOverlayID());
    }
}

// A layout can name a condition that its form has to meet.
bool ValidateContext(const BSFixedString &sValidationString, const std::function<TESForm *()> aGetContext, std::function<void(const char *)> aOutputError) {
    bool bisValid = true;
    if (sValidationString.QLength() > 0) {
        BSFixedString sdataSource;
        BSFixedString sdata;
        if (ParseBindingText(sValidationString, sdataSource, sdata)) {
            IBoolProvider *pdataSource = GetBoolProvider(sdataSource);
            if (pdataSource) {
                bool bpassed = false;
                bisValid = pdataSource->Convert(aGetContext ? aGetContext() : nullptr, nullptr, sdata, bpassed, aOutputError) && bpassed;
            } else {
                bisValid = false;
                if (aOutputError)
                    aOutputError("Validation refers to unknown data source");
            }
        } else {
            bisValid = false;
            if (aOutputError)
                aOutputError("Validation must be in binding string format");
        }
    }
    return bisValid;
}

unsigned int CreateOverlayImpl(const char *asLayoutFile, bool abPerformValidation, std::function<TESForm *()> aGetContext,
                               std::function<void(const char *)> aOutputError) {
    unsigned int uiretVal = uiInvalidOverlayIDC;
    Json::Value root(Json::nullValue);
    if (LoadJSONOverlayLayout(asLayoutFile, root, aOutputError)) {
        bool bisValid = true;
        if (abPerformValidation) {
            BSFixedString svalidationString = GetJsonString(root, "Validation", BSFixedString::QEmptyString(), aOutputError);
            bisValid = ValidateContext(svalidationString, aGetContext, aOutputError);
            if (!bisValid && aOutputError) {
                BSStaticStringT<1024> sbuffer;
                sbuffer.SPrintF("Form failed validation against \"%s\", not creating overlay", svalidationString.QString());
                aOutputError(sbuffer);
            }
        }

        if (bisValid) {
            BSTSmartPointer<BSGUIOverlay> spoverlay;
            if (BSOverlayManager::QInstance().AddOverlay(CustomOverlayImpl::sOverlayTypeC, spoverlay) && spoverlay) {
                CustomOverlayImpl *pcustomOverlay = static_cast<CustomOverlayImpl *>(&*spoverlay);
                pcustomOverlay->Initialize(asLayoutFile, std::move(aGetContext), root, std::move(aOutputError));
                uiretVal = OverlayMap::QInstance().AddOverlay(pcustomOverlay);
            } else if (aOutputError) {
                aOutputError("Failed to create custom overlay");
            }
        }
    }
    return uiretVal;
}

}}  // namespace CustomOverlay

namespace CustomOverlay {

ICustomOverlay::ICustomOverlay(const BasicOverlay::CInfo &arInfo) : BasicOverlay(arInfo) {
}

unsigned int CreateOverlay(const char *asLayoutFile, std::function<TESForm *()> aGetContext, std::function<void(const char *)> aOutputError) {
    return CreateOverlayImpl(asLayoutFile, false, std::move(aGetContext), std::move(aOutputError));
}

unsigned int CreateOverlay(const char *asLayoutFile, TESForm *apContext, std::function<void(const char *)> aOutputError) {
    return CreateOverlayImpl(asLayoutFile, true, [apContext]() { return apContext; }, std::move(aOutputError));
}

// A form that the layout does not accept is ignored.
void SetContext(unsigned int auiOverlayID, TESForm *apContext) {
    OverlayMap::QInstance().RunOnOverlay(auiOverlayID, [apContext](CustomOverlayImpl &arOverlay) {
        auto getContext = [apContext]() { return apContext; };
        BSFixedString svalidationString = arOverlay.QValidationString();
        if (ValidateContext(svalidationString, getContext, [&arOverlay](const char *asError) { arOverlay.OutputError(asError); })) {
            arOverlay.SetContext(getContext);
        } else {
            BSStaticStringT<1024> sbuffer;
            sbuffer.SPrintF("Form failed validation against \"%s\", ignoring new form", svalidationString.QString());
            arOverlay.OutputError(sbuffer);
        }
    });
}

void CloseOverlay(unsigned int auiOverlayID) {
    OverlayMap::QInstance().RunOnOverlay(auiOverlayID, [](CustomOverlayImpl &arOverlay) {
        arOverlay.CloseAndDelete();
    });
}

}  // namespace CustomOverlay
