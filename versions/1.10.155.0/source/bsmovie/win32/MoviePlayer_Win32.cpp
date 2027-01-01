#include <windows.h>
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmovie/movieplayer.h"
#include "bsmovie/win32/movieplayer_win32.local.h"

namespace BSGraphics { extern Renderer gRenderer; }

void Unlock_RAD_3D_image_pow2(BINKTEXTURESET *rad_image) {
    BSGraphics::gRenderer.UnmapTexture(rad_image->d3d_textures[rad_image->texture_count + -1]);
}

void Draw_lines_RAD_3D_image_pow2(BINKTEXTURESET *rad_image, float x_offset, float y_offset, float x_scale, float y_scale) {}

void MoviePlayer::WaitForMovieLoadingThreadToFinish() {
    if (hMovieLoadingThreadHandle)
        WaitForSingleObject(hMovieLoadingThreadHandle, 0xFFFFFFFF);
}
