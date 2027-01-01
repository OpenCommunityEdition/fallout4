#pragma once

namespace hkTgaDecoderImpl {

struct TargaHeader {
    unsigned char IDLength;  // 0x0
    unsigned char ColormapType;  // 0x1
    unsigned char ImageType;  // 0x2
    unsigned char ColormapSpecification[5];  // 0x3
    unsigned short XOrigin;  // 0x8
    unsigned short YOrigin;  // 0xa
    unsigned short ImageWidth;  // 0xc
    unsigned short ImageHeight;  // 0xe
    unsigned char PixelDepth;  // 0x10
    unsigned char ImageDescriptor;  // 0x11
};

}  // namespace hkTgaDecoderImpl
