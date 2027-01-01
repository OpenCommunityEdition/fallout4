#include "bscore/bssha1.h"
#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlaytextblockcontrol.local.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

namespace CustomOverlay { namespace {

AutoRegisterControlFactory<TextBlockControl> autoRegisterTextBlock("TextBlock");

const BSFixedString TextBlockControl::sTextAlignLeftC("Left");

const BSFixedString TextBlockControl::sTextAlignRightC("Right");

const BSFixedString TextBlockControl::sTextAlignCenterC("Center");

TextBlockControl::TextBlockControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl)
    : BaseControl(aParentOverlay, apParentControl), pTextWidget(nullptr) {
    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(10, 10));
    pTextWidget = static_cast<IBSTextWidget *>(aParentOverlay.AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
}

TextBlockControl::~TextBlockControl() {
    QParentOverlay().RemoveWidget(pTextWidget);
}

bool TextBlockControl::SetUpControlImpl(const Json::Value &aRoot) {
    sJsonText = GetJsonStringCS(aRoot, "Text", BSFixedStringCS::QEmptyString(), QOutputErrorFunc());

    BSFixedString salignment = GetJsonString(aRoot, "TextAlignment", sTextAlignLeftC, QOutputErrorFunc());
    if (salignment == sTextAlignLeftC) {
        pTextWidget->SetAlignment(IBSTextWidget::ALIGNMENT_LEFT);
    } else if (salignment == sTextAlignRightC) {
        pTextWidget->SetAlignment(IBSTextWidget::ALIGNMENT_RIGHT);
    } else if (salignment == sTextAlignCenterC) {
        pTextWidget->SetAlignment(IBSTextWidget::ALIGNMENT_CENTER);
    } else {
        pTextWidget->SetAlignment(IBSTextWidget::ALIGNMENT_LEFT);

        BSStaticStringT<1024> serror;
        serror.SPrintF("Unknown text alignment for text block: \"%s\"", salignment.QString());
        OutputError(serror);
    }
    return true;
}

BSTPoint2<unsigned int> TextBlockControl::MeasureImpl(const BSTPoint2<unsigned int> &) {
    float fwidth = 0.0f;
    float fheight = 0.0f;
    pTextWidget->GetTextExtents(fwidth, fheight);
    return BSTPoint2<unsigned int>(static_cast<unsigned int>(fwidth), static_cast<unsigned int>(fheight));
}

void TextBlockControl::ArrangeImpl(const BSTPoint2<unsigned int> &aPosition, const BSTPoint2<unsigned int> &aDimensions) {
    pTextWidget->SetPosition(aPosition);
    pTextWidget->SetDimensions(aDimensions);
}

// A text that cannot be found is red.
void TextBlockControl::UpdateImpl(TESForm *apContext) {
    BSFixedStringCS sdisplayText;
    if (ConvertDisplayText(sJsonText, apContext, &QParentOverlay(), sdisplayText))
        pTextWidget->SetColor(GetForegroundColor());
    else
        pTextWidget->SetColor(0xFFFF0000);
    pTextWidget->SetText(sdisplayText, false);
}

void TextBlockControl::ShowImpl(bool abShow) {
    pTextWidget->SetVisible(abShow);
}

}}  // namespace CustomOverlay
