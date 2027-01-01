#pragma once
#include "bsmenu/bsscaleformtextwidget.h"
#include "bssystem/bsfixedstring.h"

class BSScaleformWidget;
class IBSTextWidget;

class HUDOverlayTextWidget : public BSScaleformTextWidget {
public:
    BSScaleformWidget &QScaleformWidget();
    IBSTextWidget &GetInteface();
};

namespace {

struct HUDOverlayModes {
    HUDOverlayModes(const BSFixedString &arOverlayName, unsigned int aDisplayFlags);
    BSFixedString OverlayName;
    unsigned int DisplayFlags;
};

}  // namespace
