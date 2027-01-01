#pragma once
#include "bsmenu/bsguiwidget.h"

class IBSTextWidget : public BSGUIWidget {
public:
    enum TextAlignment {
        ALIGNMENT_LEFT,
        ALIGNMENT_CENTER,
        ALIGNMENT_RIGHT,
        ALIGNMENT_COUNT,
    };
    enum Font {
        FONT_DEFAULT,
        FONT_FIXED_WIDTH,
        FONT_COUNT,
    };
    virtual void SetSize(unsigned int, unsigned int) = 0;
    virtual void SetText(const char *, bool) = 0;
    virtual void SetFont(IBSTextWidget::Font) = 0;
    virtual void SetFontSize(unsigned int) = 0;
    virtual void SetColor(unsigned int) = 0;
    virtual void SetAlignment(IBSTextWidget::TextAlignment) = 0;
    virtual void GetTextExtents(float &, float &) = 0;
    virtual void SetWordWrap(bool) = 0;
    virtual void SetMultiline(bool) = 0;
};
