#pragma once
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "shared/formcomponents/testexture.h"

class TESFile;
struct BGSLensFlareSpriteData;
namespace BSStreamer { class ScrapStreamer; }

struct BGSLensFlareSpriteData : public BSLensFlareSpriteData {
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
};

class BGSLensFlareSprite : public BSLensFlareSpriteRenderData {
public:
    enum BGSLensFlareSpriteColums {
        COLUMN_ID,
        COLUMN_TEXTURE,
        COLUMN_POSITION,
        COLUMN_TINT,
        COLUMN_OPACITY,
        COLUMN_SIZE,
    };
    BGSLensFlareSprite();
    BGSLensFlareSpriteData * GetData();
    const BGSLensFlareSpriteData & QData() const;
    TESTexture & QSpriteTexture();
    virtual void StartTextureLoad();
    bool Load(TESFile * apFile);
    static const unsigned int uiTypeID;
private:
    TESTexture SpriteTexture;  // 0x50
};
