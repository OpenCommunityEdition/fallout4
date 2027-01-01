#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmovie/movieplayer.h"
#include "bsmovie/win32/movieplayer_win32.local.h"

namespace BSGraphics { extern Renderer gRenderer; }
extern MoviePlayer *pMoviePlayer;
void Close_RAD_3D_image_pow2(BINKTEXTURESET *);
namespace { extern BSGraphics::VertexShader *pVertexShader; }
namespace { extern BSGraphics::PixelShader *pPixelShader; }
#undef BS_FILE
#define BS_FILE "Win32\\MoviePlayer_Win32.cpp"
extern const unsigned char MoviePlayer_v[636];
extern const unsigned char MoviePlayer_p[696];

namespace {

void CreateShaders() {
    BSGraphics::VertexShader *pCreateVertexShaderFromBuffer = BSGraphics::gRenderer.CreateVertexShaderFromBuffer(MoviePlayer_v, 636, 0,
        0xC0300000000FFF, 0, 0);
    pVertexShader = pCreateVertexShaderFromBuffer;
    BSASSERT(92, pCreateVertexShaderFromBuffer != 0, "pVertexShader");
    BSGraphics::PixelShader *pCreatePixelShaderFromBuffer = BSGraphics::gRenderer.CreatePixelShaderFromBuffer(MoviePlayer_p, 696, 0, 0, 0);
    pPixelShader = pCreatePixelShaderFromBuffer;
    BSASSERT(96, pCreatePixelShaderFromBuffer != 0, "pPixelShader");
}

}  // namespace

BSGraphics::Texture *Create_texture(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4) {
    MemoryManager::AutoScrapBuffer kAutoScrapBuffer(auiValue2 * auiValue3 * auiValue4, 8);
    memset(kAutoScrapBuffer.QPtr(), 0, auiValue2 * auiValue3 * auiValue4);
    return BSGraphics::gRenderer.CreateTextureFromBuffer(auiValue3, auiValue4, static_cast<char *>(kAutoScrapBuffer.QPtr()), false, false,
        BSGraphics::USAGE_DYNAMIC, BSGraphics::FORMAT_R8G8B8A8_UNORM, false);
}

void Unlock_RAD_3D_image_pow2(BINKTEXTURESET *rad_image) {
    BSGraphics::gRenderer.UnmapTexture(rad_image->d3d_textures[rad_image->texture_count + -1]);
}

void Draw_lines_RAD_3D_image_pow2(BINKTEXTURESET *rad_image, float x_offset, float y_offset, float x_scale, float y_scale) {}

void Movie::HandleDelete(BINKTEXTURESET *apTextureSet) {
    Close_RAD_3D_image_pow2(apTextureSet);
}

void MoviePlayer::Shutdown() {
    if (pVertexShader)
        BSGraphics::gRenderer.DestroyShader(pVertexShader);
    if (pPixelShader)
        BSGraphics::gRenderer.DestroyShader(pPixelShader);
}

unsigned long MoviePlayer::PlaySequenceThread(void *apString) {
    pMoviePlayer->PlaySequence(static_cast<char *>(apString));
    return 0;
}

void MoviePlayer::WaitForSequenceToEnd() {
    if (hSequenceThreadHandle) {
        bWaitingForSequenceToEnd = true;
        WaitForSingleObject(hSequenceThreadHandle, 0xFFFFFFFF);
        hSequenceThreadHandle = 0;
        bWaitingForSequenceToEnd = false;
    }
}

void MoviePlayer::WaitForMovieLoadingThreadToFinish() {
    if (hMovieLoadingThreadHandle)
        WaitForSingleObject(hMovieLoadingThreadHandle, 0xFFFFFFFF);
}
