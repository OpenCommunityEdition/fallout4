#pragma once

enum TGAImageType {
    TGA_NO_IMAGE,
    TGA_COLOR_MAPPED,
    TGA_TRUECOLOR,
    TGA_BLACK_AND_WHITE,
    TGA_COLOR_MAPPED_RLE = 9,
    TGA_TRUECOLOR_RLE,
    TGA_BLACK_AND_WHITE_RLE,
};

enum TGADescriptorFlags {
    TGA_FLAGS_INVERTX = 16,
    TGA_FLAGS_INVERTY = 32,
    TGA_FLAGS_INTERLEAVED_2WAY = 64,
    TGA_FLAGS_INTERLEAVED_4WAY = 128,
};

struct TGA_HEADER {
    unsigned char bIDLength;  // 0x0
    unsigned char bColorMapType;  // 0x1
    unsigned char bImageType;  // 0x2
    unsigned short wColorMapFirst;  // 0x3
    unsigned short wColorMapLength;  // 0x5
    unsigned char bColorMapSize;  // 0x7
    unsigned short wXOrigin;  // 0x8
    unsigned short wYOrigin;  // 0xa
    unsigned short wWidth;  // 0xc
    unsigned short wHeight;  // 0xe
    unsigned char bBitsPerPixel;  // 0x10
    unsigned char bDescriptor;  // 0x11
};

enum CONVERSION_FLAGS {
    CONV_FLAGS_NONE,
    CONV_FLAGS_EXPAND,
    CONV_FLAGS_INVERTX,
    CONV_FLAGS_INVERTY = 4,
    CONV_FLAGS_RLE = 8,
    CONV_FLAGS_SWIZZLE = 0x10000,
    CONV_FLAGS_888 = 0x20000,
};
