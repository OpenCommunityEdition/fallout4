#include <d3d11.h>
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
#include "sdk/binksdk/bink.h"

BINKTEXTURESET *Open_RAD_3D_image_pow2(unsigned int width, unsigned int height, unsigned int pixel_size, unsigned int maximum_texture_size, float afScale, float fXOffset, float fYOffset);
extern MoviePlayer *pMoviePlayer;
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }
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

int Lock_RAD_3D_image_pow2(BINKTEXTURESET *rad_image, void *out_pixel_buffer, unsigned int *out_buffer_pitch, unsigned int *src_x,
    unsigned int *src_y, unsigned int *src_w, unsigned int *src_h) {
    if (rad_image->texture_count < rad_image->total_textures) {
        BSGraphics::TextureAccess textureAccess;
        if (BSGraphics::gRenderer.MapTexture(rad_image->d3d_textures[rad_image->texture_count], BSGraphics::MAP_WRITE_DISCARD,
            textureAccess)) {
            if (out_pixel_buffer)
                *static_cast<void **>(out_pixel_buffer) = textureAccess.MappedResource.pData;
            if (out_buffer_pitch)
                *out_buffer_pitch = textureAccess.MappedResource.RowPitch;
            unsigned int acc = rad_image->texture_count;
            unsigned int y = (rad_image->remnant_width != 0) + rad_image->textures_across;
            unsigned int x = acc / y;
            unsigned int col = acc - x * y;
            if (src_x)
                *src_x = col * rad_image->maximum_texture_size;
            if (src_y)
                *src_y = x * rad_image->maximum_texture_size;
            if (src_w)
                *src_w = col >= rad_image->textures_across ? rad_image->remnant_width : rad_image->maximum_texture_size;
            if (src_h) {
                if (x >= rad_image->textures_down)
                    *src_h = rad_image->remnant_height;
                else
                    *src_h = rad_image->maximum_texture_size;
            }
            ++rad_image->texture_count;
            return 1;
        }
    }
    rad_image->texture_count = 0;
    return 0;
}

void Unlock_RAD_3D_image_pow2(BINKTEXTURESET *rad_image) {
    BSGraphics::gRenderer.UnmapTexture(rad_image->d3d_textures[rad_image->texture_count + -1]);
}

void Draw_lines_RAD_3D_image_pow2(BINKTEXTURESET *rad_image, float x_offset, float y_offset, float x_scale, float y_scale) {}

bool Movie::LoadBink(const Movie::PlaybackSettings &arSettings) {
    if (!pBink) {
        if (!OpenBink(arSettings))
            return false;
    }
    fScale = pMoviePlayer->CalculateScale(pBink->Width, pBink->Height, arSettings.hasOptions(8));
    fXCoordOffset = pMoviePlayer->CalculateXOffset(fScale, pBink->Width, arSettings.hasOptions(8));
    fYCoordOffset = pMoviePlayer->CalculateYOffset(fScale, pBink->Height, arSettings.hasOptions(8));
    pTextureSet = Open_RAD_3D_image_pow2(pBink->Width, pBink->Height, 4, 256, fScale, fXCoordOffset, fYCoordOffset);
    if (!pTextureSet) {
        ePlayingState = MOVIE_NOT_PLAYING;
        return false;
    }
    return true;
}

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

void MoviePlayer::SetSequenceThreadPriority(int aiPriority) {
    int ithreadPriority;
    switch (aiPriority) {
    case 0:
        ithreadPriority = -2;
        break;
    case 1:
        ithreadPriority = -1;
        break;
    case 2:
        ithreadPriority = 0;
        break;
    case 3:
        ithreadPriority = 1;
        break;
    case 4:
        ithreadPriority = 2;
        break;
    case 5:
        ithreadPriority = 15;
        break;
    default:
        ithreadPriority = 0;
        break;
    }
    iCurrentSequenceThreadPriority = aiPriority;
    SetThreadPriority(hSequenceThreadHandle, ithreadPriority);
}

void MoviePlayer::WaitForMovieLoadingThreadToFinish() {
    if (hMovieLoadingThreadHandle)
        WaitForSingleObject(hMovieLoadingThreadHandle, 0xFFFFFFFF);
}
