#pragma once
#include "bsmenu/bsscaleformexternaltexture.h"
#include "bsmenu/bsscaleformwidget.h"
#include "bsmenu/ibstexturewidget.h"

class BSScaleformTextureWidget;
class NiTexture;

class BSScaleformTextureWidget : public IBSTextureWidget {
public:
    BSScaleformTextureWidget();
    virtual ~BSScaleformTextureWidget();
protected:
    virtual void UpdateVisible(bool abVisible);
    virtual void SetTexture(NiTexture *apTexture);
private:
    BSScaleformTextureWidget *GetThis();
protected:
    BSScaleformWidget ScaleformWidget;
    BSScaleformExternalTexture Texture;
};
