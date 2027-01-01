#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsscaleformtextwidget.h"
#include "bsmenu/ibstextwidget.h"

#undef BS_FILE
#define BS_FILE "BSScaleformTextWidget.cpp"

void BSScaleformTextWidget::UpdateVisible(bool abVisible) {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 45);
    if (abVisible) {
        if (ScaleformWidget.Show("TextWidget")) {
            SetSize(QInfo().Dimensions.x, QInfo().Dimensions.y);
            SetText(Text.QString(), false);
            SetFontSize(uiSize);
            SetColor(uiColor);
            SetAlignment(eAlignment);
            SetFont(eFont);
            SetWordWrap(WordWrap);
            SetMultiline(Multiline);
        }
    } else {
        ScaleformWidget.Hide();
    }
}
