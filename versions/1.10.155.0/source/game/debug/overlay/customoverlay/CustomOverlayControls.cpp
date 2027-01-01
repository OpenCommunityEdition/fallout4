#include <functional>
#include <memory>
#include "bscore/bsassert.h"
#include "bscore/bssha1.h"
#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.local.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\CustomOverlay\\CustomOverlayControls.cpp"

namespace CustomOverlay { namespace {

const BSFixedString sTopAlignC("Top");

const BSFixedString sCenterAlignC("Center");

const BSFixedString sBottomAlignC("Bottom");

const BSFixedString sLeftAlignC("Left");

const BSFixedString sRightAlignC("Right");

const BSFixedString sStretchAlignC("Stretch");

FactoryMap::FactoryMap() {
}

void FactoryMap::Unregister(const BSFixedString &asName) {
    Factories.Remove(asName);
}

IControlFactory *FactoryMap::GetFactory(const BSFixedString &asName) {
    IControlFactory *pretVal = nullptr;
    Factories.GetAt(asName, pretVal);
    return pretVal;
}

}}  // namespace CustomOverlay

namespace CustomOverlay {

const unsigned int BaseControl::uiInfinityC = UINT_MAX;

BaseControl::BaseControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl)
    : ParentOverlay(aParentOverlay), pParentControl(apParentControl), pContextCache(nullptr), DesiredSize(0, 0), Position(0, 0), Dimensions(0, 0),
      uiHeight(0), uiWidth(0), MarginLeftTop(0, 0), MarginRightBottom(0, 0), eVerticalAlignment(VerticalAlignment::Stretch),
      eHorizontalAlignment(HorizontalAlignment::Stretch) {
}

BaseControl::~BaseControl() {
}

void BaseControl::Update(TESForm *apContext) {
    TESForm *pchildContext = apContext;
    if (sFormString.QLength() > 0) {
        BSFixedString sdataSource;
        BSFixedString sdata;
        if (ParseBindingText(sFormString, sdataSource, sdata)) {
            IFormProvider *pdataSource = GetFormProvider(sdataSource);
            if (pdataSource) {
                if (!pdataSource->GetForm(pchildContext, &ParentOverlay, sdata, pchildContext, OutputErrorImpl))
                    pchildContext = nullptr;
            } else {
                OutputError("Form refers to an unknown data source");
            }
        } else {
            OutputError("Form must be in binding string format");
        }
    }
    pContextCache = pchildContext;
    UpdateImpl(pchildContext);
}

void BaseControl::Show(bool abShow) {
    ShowImpl(abShow);
}

void BaseControl::ExecuteAction(const char *asAction) {
    BSFixedString sprovider;
    BSFixedString sdata;
    if (ParseBindingText(asAction, sprovider, sdata)) {
        IActionProvider *pprovider = GetActionProvider(sprovider);
        if (pprovider)
            pprovider->ExecuteAction(pContextCache, &ParentOverlay, sdata, OutputErrorImpl);
        else
            OutputError("Action refers to unknown action provider");
    } else {
        OutputError("Actions must be in binding string format");
    }
}

// White if neither this control nor one around it has a color
unsigned int BaseControl::GetForegroundColor() {
    unsigned int uiretVal = 0;
    if (!GetForegroundColorImpl(uiretVal)) {
        if (pParentControl)
            uiretVal = pParentControl->GetForegroundColor();
        else
            uiretVal = 0xFFFFFFFF;
    }
    return uiretVal;
}

void BaseControl::OutputError(const char *asErrorMsg) {
    if (OutputErrorImpl)
        OutputErrorImpl(asErrorMsg);
}

bool BaseControl::GetForegroundColorImpl(unsigned int &) {
    return false;
}

void RegisterControlFactory(const BSFixedString &asControlName, IControlFactory *apFactory) {
    FactoryMap::QInstance().Register(asControlName, apFactory);
}

void RemoveControlFactory(const BSFixedString &asControlName) {
    FactoryMap::QInstance().Unregister(asControlName);
}

std::unique_ptr<BaseControl> CreateControl(const Json::Value &aControlRoot, ICustomOverlay &aParentOverlay, BaseControl *apParentControl,
                                           const std::function<void(const char *)> &aOutputError) {
    std::unique_ptr<BaseControl> pretVal;
    BSFixedString scontrolType = GetJsonString(aControlRoot, "Type", BSFixedString::QEmptyString(), aOutputError);
    IControlFactory *pfactory = FactoryMap::QInstance().GetFactory(scontrolType);
    if (pfactory) {
        pretVal = pfactory->Create(aParentOverlay, apParentControl);
        if (pretVal) {
            if (!pretVal->SetUpControl(aControlRoot, aOutputError))
                pretVal = nullptr;
        } else if (aOutputError) {
            BSStaticStringT<1024> serrorMsg;
            serrorMsg.SPrintF("Failed to create control type \"%s\"", scontrolType.QString());
            aOutputError(serrorMsg);
        }
    } else if (aOutputError) {
        BSStaticStringT<1024> serrorMsg;
        serrorMsg.SPrintF("Unknown control type \"%s\"", scontrolType.QString());
        aOutputError(serrorMsg);
    }
    return pretVal;
}

}  // namespace CustomOverlay
