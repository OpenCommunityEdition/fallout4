#include "bscore/bscoremath.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer.local.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/setting.h"

namespace BSGraphics {
extern RendererData *pData;
extern ID3D11BlendState *AlphaBlendStateObject[ALPHA_BLEND_MODE_COUNT][ALPHA_BLEND_ALPHA_TO_COVERAGE_COUNT][ALPHA_BLEND_WRITE_MODE_COUNT];
extern ID3D11DepthStencilState *DepthStencilStateObject[DEPTH_STENCIL_DEPTH_MODE_COUNT][DEPTH_STENCIL_STENCIL_MODE_COUNT];
extern ID3D11DepthStencilState *DepthStencilExStateObject[DEPTH_STENCIL_EX_COUNT];
extern ID3D11RasterizerState *RasterStateObject[RASTER_STATE_FILL_MODE_COUNT][RASTER_STATE_CULL_MODE_COUNT][RASTER_STATE_DEPTHBIAS_MODE_COUNT][RASTER_STATE_SCISSOR_MODE_COUNT];
extern ID3D11SamplerState *SamplerStateObject[TEXTURE_ADDRESS_MODE_COUNT][TEXTURE_FILTER_MODE_COUNT][16];
}

namespace BSGraphics {

SettingT<INIPrefSettingCollection> iMaxAnisotropy("iMaxAnisotropy:Display", 16);

void CreateAlphaBlendStateObjects() {
    D3D11_BLEND_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.IndependentBlendEnable = FALSE;
    desc.RenderTarget[0].BlendOpAlpha = desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    for (unsigned int i = 0; i < ALPHA_BLEND_MODE_COUNT; ++i) {
        switch (i) {
        case ALPHA_BLEND_MODE_DISABLED:
            desc.RenderTarget[0].BlendEnable = FALSE;
            desc.RenderTarget[0].SrcBlendAlpha = desc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
            break;
        case ALPHA_BLEND_MODE_SRCALPHA_INVSRCALPHA:
            desc.RenderTarget[0].BlendEnable = TRUE;
            desc.RenderTarget[0].SrcBlendAlpha = desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            break;
        case ALPHA_BLEND_MODE_SRCALPHA_ONE:
            desc.RenderTarget[0].BlendEnable = TRUE;
            desc.RenderTarget[0].SrcBlendAlpha = desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
            break;
        case ALPHA_BLEND_MODE_DEST_ZERO:
            desc.RenderTarget[0].BlendEnable = TRUE;
            desc.RenderTarget[0].SrcBlend = D3D11_BLEND_DEST_COLOR;
            desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
            break;
        case ALPHA_BLEND_MODE_ONE_INVSRCALPHA:
            desc.RenderTarget[0].BlendEnable = TRUE;
            desc.RenderTarget[0].SrcBlendAlpha = desc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            break;
        case ALPHA_BLEND_MODE_ONE_ONE:
            desc.RenderTarget[0].BlendEnable = TRUE;
            desc.RenderTarget[0].SrcBlendAlpha = desc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
            break;
        case ALPHA_BLEND_MODE_WEAPON_BLOOD:
            desc.IndependentBlendEnable = TRUE;
            desc.RenderTarget[0].BlendEnable = TRUE;
            desc.RenderTarget[0].SrcBlend = D3D11_BLEND_DEST_COLOR;
            desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
            desc.RenderTarget[0].DestBlendAlpha = desc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
            for (unsigned int j = 1; j < 8; ++j) {
                desc.RenderTarget[j].BlendEnable = TRUE;
                desc.RenderTarget[j].SrcBlendAlpha = desc.RenderTarget[j].SrcBlend = D3D11_BLEND_SRC_ALPHA;
                desc.RenderTarget[j].DestBlendAlpha = desc.RenderTarget[j].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
                desc.RenderTarget[j].BlendOpAlpha = desc.RenderTarget[j].BlendOp = D3D11_BLEND_OP_ADD;
            }
            break;
        default:
            BSDebugBreak();
        }

        for (unsigned int j = 0; j < ALPHA_BLEND_ALPHA_TO_COVERAGE_COUNT; ++j) {
            switch (j) {
            case ALPHA_BLEND_ALPHA_TO_COVERAGE_ENABLED:
                desc.AlphaToCoverageEnable = TRUE;
                break;
            case ALPHA_BLEND_ALPHA_TO_COVERAGE_DISABLED:
                desc.AlphaToCoverageEnable = FALSE;
                break;
            default:
                BSDebugBreak();
            }

            for (unsigned int k = 0; k < ALPHA_BLEND_WRITE_MODE_COUNT; ++k) {
                switch (k) {
                case ALPHA_BLEND_WRITE_MODE_DISABLED:
                    desc.RenderTarget[0].RenderTargetWriteMask = 0;
                    desc.RenderTarget[1].RenderTargetWriteMask = 0;
                    desc.RenderTarget[2].RenderTargetWriteMask = 0;
                    desc.RenderTarget[3].RenderTargetWriteMask = 0;
                    break;
                case ALPHA_BLEND_WRITE_MODE_RGBA:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
                    break;
                case ALPHA_BLEND_WRITE_MODE_RGB:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    break;
                case ALPHA_BLEND_WRITE_MODE_RG:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN;
                    break;
                case ALPHA_BLEND_WRITE_MODE_BA:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE | D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE | D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE | D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE | D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    break;
                case ALPHA_BLEND_WRITE_MODE_R:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED;
                    break;
                case ALPHA_BLEND_WRITE_MODE_G:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_GREEN;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_GREEN;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_GREEN;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_GREEN;
                    break;
                case ALPHA_BLEND_WRITE_MODE_B:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_BLUE;
                    break;
                case ALPHA_BLEND_WRITE_MODE_A:
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    break;
                case ALPHA_BLEND_WRITE_MODE_A_TARGET0:
                case ALPHA_BLEND_WRITE_MODE_A_TARGET1:
                case ALPHA_BLEND_WRITE_MODE_A_TARGET2:
                case ALPHA_BLEND_WRITE_MODE_A_TARGET3:
                    desc.IndependentBlendEnable = TRUE;
                    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[2].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[3].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
                    desc.RenderTarget[k - ALPHA_BLEND_WRITE_MODE_A_TARGET0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALPHA;
                    break;
                default:
                    BSDebugBreak();
                }
                pData->pDevice->CreateBlendState(&desc, &AlphaBlendStateObject[i][j][k]);
                if (k >= ALPHA_BLEND_WRITE_MODE_A_TARGET0 && k <= ALPHA_BLEND_WRITE_MODE_A_TARGET3)
                    desc.IndependentBlendEnable = FALSE;
            }
        }
        if (i == ALPHA_BLEND_MODE_WEAPON_BLOOD)
            desc.IndependentBlendEnable = FALSE;
    }
}

void CreateDepthStencilStateObjects() {
    D3D11_DEPTH_STENCIL_DESC desc;
    desc.BackFace.StencilFailOp = desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    for (unsigned int i = 0; i < DEPTH_STENCIL_DEPTH_MODE_COUNT; ++i) {
        switch (i) {
        case DEPTH_STENCIL_DEPTH_MODE_DISABLED:
            desc.DepthEnable = FALSE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
            break;
        case DEPTH_STENCIL_DEPTH_MODE_TEST:
            desc.DepthEnable = TRUE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            break;
        case DEPTH_STENCIL_DEPTH_MODE_WRITE:
            desc.DepthEnable = TRUE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
            break;
        case DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE:
            desc.DepthEnable = TRUE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            break;
        case DEPTH_STENCIL_DEPTH_MODE_TESTEQUAL:
            desc.DepthEnable = TRUE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_EQUAL;
            break;
        case DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL:
            desc.DepthEnable = TRUE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
            break;
        case DEPTH_STENCIL_DEPTH_MODE_TESTGREATER:
            desc.DepthEnable = TRUE;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_GREATER;
            break;
        default:
            BSDebugBreak();
        }

        for (unsigned int j = 0; j < DEPTH_STENCIL_STENCIL_MODE_COUNT; ++j) {
            desc.StencilReadMask = 0xFF;
            switch (j) {
            case DEPTH_STENCIL_STENCIL_MODE_DISABLED:
                desc.StencilEnable = FALSE;
                desc.StencilWriteMask = 0x00;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000001:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x01;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000010:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x02;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000100:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x04;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00001000:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x08;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00010000:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x10;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00100000:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x20;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM01000000:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x40;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM10000000:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x80;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_INCREMENT:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_GREATER_KEEP:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_GREATER;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000001:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x01;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000010:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000100:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00001000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00010000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00100000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM01000000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM10000000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00000010:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00000100:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00001000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00010000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00100000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM01000000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM10000000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_NOT_EQUAL_REPLACE_RM00000001:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x01;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000010:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000100:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00001000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00010000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00100000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM01000000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM10000000:
                desc.StencilEnable = TRUE;
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xFF;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_WM00000000:
                desc.StencilEnable = TRUE;
                desc.StencilWriteMask = 0x00;
                desc.BackFace.StencilPassOp = desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilFunc = desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            default:
                BSDebugBreak();
            }
            pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilStateObject[i][j]);
        }
    }

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x7F;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFLIGHT_STEP0]);

    desc.DepthEnable = FALSE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x7F;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFLIGHT_STEP1]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x70;
    desc.StencilWriteMask = 0x0F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFLIGHT_EXCLUSIVE0]);

    desc.DepthEnable = FALSE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x0F;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFLIGHT_EXCLUSIVE1]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x70;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFLIGHT_EXCLUSIVECLEAR]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = FALSE;
    desc.StencilReadMask = 0x7F;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFDIRLIGHT_SINGLE]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x3F;
    desc.StencilWriteMask = 0x3F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFDIRLIGHT_STEPS]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x3F;
    desc.StencilWriteMask = 0x40;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFDIRLIGHT_STEPS_BLEND0]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x40;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFDIRLIGHT_STEPS_BLEND1]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x3F;
    desc.StencilWriteMask = 0x3F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_DFDIRLIGHT_FINAL]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0x80;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_CHARACTER_LIGHT_MASK]);

    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0x80;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_CHARACTER_LIGHT_MASK_DEPTH_TEST_ONLY]);

    desc.DepthEnable = FALSE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0xFF;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_CHARACTER_LIGHT_TEST]);

    desc.DepthEnable = FALSE;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = TRUE;
    desc.StencilReadMask = 0x7F;
    desc.StencilWriteMask = 0x7F;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    pData->pDevice->CreateDepthStencilState(&desc, &DepthStencilExStateObject[DEPTH_STENCIL_EX_CLEAR_01111111]);
}

void CreateRasterStateObjects() {
    D3D11_RASTERIZER_DESC desc;
    desc.MultisampleEnable = FALSE;
    desc.AntialiasedLineEnable = FALSE;
    desc.DepthClipEnable = TRUE;
    desc.FrontCounterClockwise = TRUE;
    desc.DepthBiasClamp = -100.0f;
    desc.SlopeScaledDepthBias = 0.0f;
    for (unsigned int i = 0; i < RASTER_STATE_FILL_MODE_COUNT; ++i) {
        switch (i) {
        case RASTER_STATE_FILL_MODE_SOLID:
            desc.FillMode = D3D11_FILL_SOLID;
            break;
        case RASTER_STATE_FILL_MODE_WIREFRAME:
            desc.FillMode = D3D11_FILL_WIREFRAME;
            break;
        default:
            BSDebugBreak();
        }

        for (unsigned int j = 0; j < RASTER_STATE_CULL_MODE_COUNT; ++j) {
            switch (j) {
            case RASTER_STATE_CULL_MODE_NONE:
                desc.CullMode = D3D11_CULL_NONE;
                break;
            case RASTER_STATE_CULL_MODE_BACK:
                desc.CullMode = D3D11_CULL_BACK;
                break;
            case RASTER_STATE_CULL_MODE_FRONT:
                desc.CullMode = D3D11_CULL_FRONT;
                break;
            default:
                BSDebugBreak();
            }

            for (unsigned int k = 0; k < RASTER_STATE_DEPTHBIAS_MODE_COUNT; ++k) {
                switch (k) {
                case RASTER_STATE_DEPTHBIAS_MODE_NONE:
                    desc.DepthBias = 0;
                    desc.SlopeScaledDepthBias = 0.0f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_ONE:
                    desc.DepthBias = -3;
                    desc.SlopeScaledDepthBias = -0.4f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_TWO:
                    desc.DepthBias = -6;
                    desc.SlopeScaledDepthBias = -0.8f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_THREE:
                    desc.DepthBias = -9;
                    desc.SlopeScaledDepthBias = -1.2f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_AURORA:
                    desc.DepthBias = -9;
                    desc.SlopeScaledDepthBias = -1.2f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_MOON_AND_STARS:
                    desc.DepthBias = -3;
                    desc.SlopeScaledDepthBias = -0.4f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_WIREFRAME_BASE:
                    desc.DepthBias = 3;
                    desc.SlopeScaledDepthBias = 0.4f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_WIREFRAME_DECAL:
                    desc.DepthBias = 6;
                    desc.SlopeScaledDepthBias = 0.8f;
                    break;
                case RASTER_STATE_DEPTHBIAS_MODE_SHADOWMAP:
                    desc.DepthBias = 12;
                    desc.SlopeScaledDepthBias = 6.0f;
                    break;
                default:
                    BSDebugBreak();
                }

                for (unsigned int l = 0; l < RASTER_STATE_SCISSOR_MODE_COUNT; ++l) {
                    switch (l) {
                    case RASTER_STATE_SCISSOR_MODE_DISABLED:
                        desc.ScissorEnable = FALSE;
                        break;
                    case RASTER_STATE_SCISSOR_MODE_ENABLED:
                        desc.ScissorEnable = TRUE;
                        break;
                    default:
                        BSDebugBreak();
                    }
                    pData->pDevice->CreateRasterizerState(&desc, &RasterStateObject[i][j][k][l]);
                }
            }
        }
    }
}

void CreateSamplerStateObjects() {
    unsigned int maxAniso = iMaxAnisotropy.UInt();
    BSClamp(maxAniso, 1u, 16u);
    D3D11_SAMPLER_DESC desc;
    desc.MipLODBias = 0.0f;
    desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    desc.BorderColor[0] = desc.BorderColor[1] = desc.BorderColor[2] = desc.BorderColor[3] = 0.0f;
    for (unsigned int i = 0; i < 16; ++i) {
        desc.MinLOD = static_cast<float>(i);
        for (unsigned int j = 0; j < TEXTURE_ADDRESS_MODE_COUNT; ++j) {
            switch (j) {
            case TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
                break;
            default:
                BSDebugBreak();
            }

            for (unsigned int k = 0; k < TEXTURE_FILTER_MODE_COUNT; ++k) {
                desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
                switch (k) {
                case TEXTURE_FILTER_MODE_NEAREST:
                    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
                    desc.MaxAnisotropy = 1;
                    desc.MaxLOD = static_cast<float>(i);
                    break;
                case TEXTURE_FILTER_MODE_BILERP:
                    desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
                    desc.MaxAnisotropy = 1;
                    desc.MaxLOD = static_cast<float>(i);
                    break;
                case TEXTURE_FILTER_MODE_TRILERP:
                    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
                    desc.MaxAnisotropy = 1;
                    desc.MaxLOD = D3D11_FLOAT32_MAX;
                    break;
                case TEXTURE_FILTER_MODE_ANISO:
                    desc.Filter = D3D11_FILTER_ANISOTROPIC;
                    desc.MaxAnisotropy = maxAniso;
                    desc.MaxLOD = D3D11_FLOAT32_MAX;
                    break;
                case TEXTURE_FILTER_MODE_COMP_BILERP:
                    desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
                    desc.MaxAnisotropy = maxAniso;
                    desc.MaxLOD = D3D11_FLOAT32_MAX;
                    desc.ComparisonFunc = D3D11_COMPARISON_LESS;
                    break;
                default:
                    BSDebugBreak();
                }
                pData->pDevice->CreateSamplerState(&desc, &SamplerStateObject[j][k][i]);
            }
        }
    }
}

void ReleaseStateObjects() {
    for (unsigned int i = 0; i < ALPHA_BLEND_MODE_COUNT; ++i) {
        for (unsigned int j = 0; j < ALPHA_BLEND_ALPHA_TO_COVERAGE_COUNT; ++j) {
            for (unsigned int k = 0; k < ALPHA_BLEND_WRITE_MODE_COUNT; ++k)
                AlphaBlendStateObject[i][j][k]->Release();
        }
    }

    for (unsigned int i = 0; i < DEPTH_STENCIL_DEPTH_MODE_COUNT; ++i) {
        for (unsigned int j = 0; j < DEPTH_STENCIL_STENCIL_MODE_COUNT; ++j)
            DepthStencilStateObject[i][j]->Release();
    }

    for (unsigned int i = DEPTH_STENCIL_EX_DISABLED + 1; i < DEPTH_STENCIL_EX_COUNT; ++i)
        DepthStencilExStateObject[i]->Release();

    for (unsigned int i = 0; i < RASTER_STATE_FILL_MODE_COUNT; ++i) {
        for (unsigned int j = 0; j < RASTER_STATE_CULL_MODE_COUNT; ++j) {
            for (unsigned int k = 0; k < RASTER_STATE_DEPTHBIAS_MODE_COUNT; ++k) {
                for (unsigned int l = 0; l < RASTER_STATE_SCISSOR_MODE_COUNT; ++l)
                    RasterStateObject[i][j][k][l]->Release();
            }
        }
    }

    for (unsigned int i = 0; i < TEXTURE_ADDRESS_MODE_COUNT; ++i) {
        for (unsigned int j = 0; j < TEXTURE_FILTER_MODE_COUNT; ++j) {
            for (unsigned int k = 0; k < 16; ++k)
                SamplerStateObject[i][j][k]->Release();
        }
    }
}

}  // namespace BSGraphics
