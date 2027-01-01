#pragma once
#include "bsmenu/bsguiwidget.h"

class NiTexture;

class IBSTextureWidget : public BSGUIWidget {
public:
    virtual void SetTexture(NiTexture *) = 0;
};
