#pragma once
#include "bscore/bsstring.h"
#include "bsmenu/bsscaleformwidget.h"
#include "bsmenu/ibstextwidget.h"

class BSScaleformTextWidget;

class BSScaleformTextWidget : public IBSTextWidget {
public:
    BSScaleformTextWidget();
    virtual ~BSScaleformTextWidget() {}
protected:
    virtual void UpdateVisible(bool abVisible);
    virtual void SetSize(unsigned int auiWidth, unsigned int auiHeight);
    virtual void SetText(const char *apText, bool abHTML);
    virtual void SetFont(IBSTextWidget::Font aeFont);
    virtual void SetFontSize(unsigned int auiSize);
    virtual void SetColor(unsigned int auiColor);
    virtual void SetAlignment(IBSTextWidget::TextAlignment aeAlignment);
    virtual void GetTextExtents(float &arWidth, float &arHeight);
    virtual void SetWordWrap(bool aWordWrap);
    virtual void SetMultiline(bool aMultiline);
private:
    BSScaleformTextWidget *GetThis() { return this; }
protected:
    BSScaleformWidget ScaleformWidget;
    BSStringT<char, -1, DynamicMemoryManagementPol> Text;
    unsigned int uiSize;
    unsigned int uiColor;
    IBSTextWidget::TextAlignment eAlignment;
    IBSTextWidget::Font eFont;
    bool WordWrap;
    bool Multiline;
};
