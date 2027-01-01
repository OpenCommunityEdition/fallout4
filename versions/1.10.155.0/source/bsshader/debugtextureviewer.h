#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSTriShape;

class DebugTextureViewer {
public:
    enum ColorWriteMode {
        COLORWRITE_RED = 1,
        COLORWRITE_GREEN,
        COLORWRITE_BLUE = 4,
        COLORWRITE_ALL = 7,
    };
    virtual ~DebugTextureViewer();
    DebugTextureViewer();
    void RenderEffect(int eDstBuffer);
    void SetTextureToRender(int aiRenderTarget);
    static DebugTextureViewer::ColorWriteMode eColorWriteMode;
    static bool bGreyScaleMode;
private:
    static const unsigned int MAX_NUM_TILE_COLUMNS;
    static const unsigned int MAX_NUM_TILE_ROWS;
    static const unsigned int MAX_NUM_DEBUG_TEXTURES;
    NiPointer<BSTriShape> spScreenTriShape[24];
    int iTexture[24];
    unsigned int uiNumTextures;
};
