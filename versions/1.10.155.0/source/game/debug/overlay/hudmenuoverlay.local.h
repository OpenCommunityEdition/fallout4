#pragma once
#include "bsmenu/bsscaleformtextwidget.h"
#include "bssystem/bsfixedstring.h"

class BSScaleformWidget;
class IBSTextWidget;

class HUDOverlayTextWidget : public BSScaleformTextWidget {
public:
    BSScaleformWidget &QScaleformWidget() { return ScaleformWidget; }
    IBSTextWidget &GetInteface() { return *this; }
};

namespace {

struct HUDOverlayModes {
    HUDOverlayModes(const BSFixedString &arOverlayName, unsigned int aDisplayFlags)
        : OverlayName(arOverlayName), DisplayFlags(aDisplayFlags) {
    }
    BSFixedString OverlayName;
    unsigned int DisplayFlags;
};

}  // namespace
