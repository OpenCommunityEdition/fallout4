#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectMap : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_LOCAL_MAP,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectMap();
    virtual ~ImageSpaceEffectMap();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectMap"; }
#endif
    static unsigned int GetLocalMapTextureSize();
private:
    static const unsigned int LOCAL_MAP_TEXTURE_SIZE;
    static const unsigned int LOCAL_MAP_TEXTURE_SIZE_DISK;
public:
    static bool bSaveMode;
};
