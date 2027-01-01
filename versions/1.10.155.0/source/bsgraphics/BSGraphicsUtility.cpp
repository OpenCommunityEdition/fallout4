
namespace BSGraphics { namespace Utility {

void SetViewport(float left, float top, float right, float bottom) {}

void ComputeTileCounts(unsigned int auiTotalX, unsigned int auiTotalY, unsigned int auiTileSizeX, unsigned int auiTileSizeY, unsigned int &auiTileCountX, unsigned int &auiTileCountY) {
    auiTileCountX = auiTotalX / auiTileSizeX;
    if (auiTotalX % auiTileSizeX != 0)
        auiTileCountX = auiTotalX / auiTileSizeX + 1;
    auiTileCountY = auiTotalY / auiTileSizeY;
    if (auiTotalY % auiTileSizeY != 0)
        auiTileCountY = auiTotalY / auiTileSizeY + 1;
}

}}  // namespace BSGraphics::Utility
