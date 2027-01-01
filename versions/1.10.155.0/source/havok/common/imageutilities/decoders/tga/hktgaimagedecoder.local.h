#pragma once

namespace hkTgaDecoderImpl {

struct TargaHeader {
    unsigned char IDLength;
    unsigned char ColormapType;
    unsigned char ImageType;
    unsigned char ColormapSpecification[5];
    unsigned short XOrigin;
    unsigned short YOrigin;
    unsigned short ImageWidth;
    unsigned short ImageHeight;
    unsigned char PixelDepth;
    unsigned char ImageDescriptor;
};

}  // namespace hkTgaDecoderImpl
