#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsscaleformbuttonbar.h"
#include "bsmenu/bsscaleformgraphwidget.h"
#include "bsmenu/bsscaleformtexturewidget.h"
#include "bsmenu/bsscaleformtextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bstcreatefactory.h"

namespace BSGUIWidgets {

void RegisterWidgets() {
    static AutoRegisterCreator<BSScaleformTextWidget, BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8> > registerTextWidget(InterfaceStrings::QTextWidget());
    static AutoRegisterCreator<BSScaleformButtonBar, BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8> > registerButtonBarWidget(InterfaceStrings::QButtonBarWidget());
    static AutoRegisterCreator<BSScaleformGraphWidget, BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8> > registerGraphWidget(InterfaceStrings::QGraphWidget());
    static AutoRegisterCreator<BSScaleformTextureWidget, BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8> > registerTextureWidget(InterfaceStrings::QTextureWidget());
}

}  // namespace BSGUIWidgets
