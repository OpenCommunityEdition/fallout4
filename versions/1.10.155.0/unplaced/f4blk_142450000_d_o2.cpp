#include "f4_common.h"


// 1.10.163: 0x14245d0e0
namespace f4m_14245d0e0 {
extern const char DAT_14302a188[];
extern const char DAT_14302a7f8[];

struct PngStruct
{
    char pad0[0x154];
    unsigned int mode;
    unsigned int flags;
    char pad15c[0x428 - 0x15c];
    int mngFeaturesPermitted;
};

struct PngColor8
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char gray;
};

struct PngUnknownChunk
{
    unsigned char name[5];
    char pad5[3];
    const unsigned char* data;
    unsigned __int64 size;
    unsigned char location;
    char pad19[7];
};

struct PngInfo
{
    unsigned int width;
    unsigned int height;
    unsigned int valid;
    char pad0c[0x24 - 0x0c];
    unsigned char bitDepth;
    unsigned char colorType;
    unsigned char compressionType;
    unsigned char filterType;
    unsigned char interlaceType;
    char pad29[0x34 - 0x29];
    unsigned int gamma;
    unsigned char srgbIntent;
    char pad39[0x58 - 0x39];
    PngColor8 sigBit;
    char pad5c[0xa0 - 0x5c];
    unsigned int xWhite;
    unsigned int yWhite;
    unsigned int xRed;
    unsigned int yRed;
    unsigned int xGreen;
    unsigned int yGreen;
    unsigned int xBlue;
    unsigned int yBlue;
    char padc0[0xe8 - 0xc0];
    PngUnknownChunk* unknownChunks;
    int unknownChunksNum;
    char padf4[0xf8 - 0xf4];
    const char* iccpName;
    const unsigned char* iccpProfile;
    unsigned int iccpProfileLen;
};

extern "C" void FUN_14247ec50(PngStruct* png_ptr);
extern "C" void FUN_14245f8e0(PngStruct* png_ptr, const char* message);
extern "C" void FUN_14247f7c0(PngStruct* png_ptr, unsigned int width, unsigned int height,
    int bitDepth, int colorType, int compressionType, int filterType, int interlaceType);
extern "C" void FUN_14247ff40(PngStruct* png_ptr, unsigned int gamma);
extern "C" void FUN_14247fff0(PngStruct* png_ptr, int intent);
extern "C" void FUN_142481e70(PngStruct* png_ptr, const char* name, unsigned int compressionType,
    const unsigned char* profile, int profileLen);
extern "C" void FUN_1424800a0(PngStruct* png_ptr, const PngColor8* sigBit, int colorType);
extern "C" void FUN_142480170(PngStruct* png_ptr, unsigned int xWhite, unsigned int yWhite,
    unsigned int xRed, unsigned int yRed, unsigned int xGreen, unsigned int yGreen,
    unsigned int xBlue, unsigned int yBlue);
extern "C" int FUN_142459480(PngStruct* png_ptr, const unsigned char* name);
extern "C" void FUN_14247ef30(PngStruct* png_ptr, const unsigned char* name,
    const unsigned char* data, unsigned __int64 size);

void FUN_14245d0e0(PngStruct* png_ptr, PngInfo* info_ptr) // png_write_info_before_PLTE // src: PDB 1.10.155
{
    if (png_ptr == nullptr || info_ptr == nullptr)
        return;

    const unsigned int& keepUnsafe = png_ptr->flags;

    if ((png_ptr->mode & 0x400u) == 0)
    {
        FUN_14247ec50(png_ptr);

        if ((png_ptr->mode & 0x1000u) != 0 && png_ptr->mngFeaturesPermitted != 0)
        {
            FUN_14245f8e0(png_ptr, DAT_14302a188);
            png_ptr->mngFeaturesPermitted = 0;
        }

        FUN_14247f7c0(png_ptr, info_ptr->width, info_ptr->height, info_ptr->bitDepth,
            info_ptr->colorType, info_ptr->compressionType, info_ptr->filterType,
            info_ptr->interlaceType);

        if ((info_ptr->valid & 0x1u) != 0)
            FUN_14247ff40(png_ptr, info_ptr->gamma);

        if ((info_ptr->valid & 0x800u) != 0)
            FUN_14247fff0(png_ptr, (int)info_ptr->srgbIntent);

        if ((info_ptr->valid & 0x1000u) != 0)
            FUN_142481e70(png_ptr, info_ptr->iccpName, 0, info_ptr->iccpProfile,
                (int)info_ptr->iccpProfileLen);

        if ((info_ptr->valid & 0x2u) != 0)
            FUN_1424800a0(png_ptr, &info_ptr->sigBit, info_ptr->colorType);

        if ((info_ptr->valid & 0x4u) != 0)
            FUN_142480170(png_ptr, info_ptr->xWhite, info_ptr->yWhite, info_ptr->xRed,
                info_ptr->yRed, info_ptr->xGreen, info_ptr->yGreen, info_ptr->xBlue,
                info_ptr->yBlue);

        if (info_ptr->unknownChunksNum != 0)
        {
            PngUnknownChunk* up;

            for (up = info_ptr->unknownChunks;
                 up < info_ptr->unknownChunks + info_ptr->unknownChunksNum;
                 ++up)
            {
                int keep = FUN_142459480(png_ptr, up->name);

                if (keep != 1 &&
                    up->location != 0 &&
                    (up->location & 0x2u) == 0 &&
                    (up->location & 0x4u) == 0 &&
                    (up->location & 0x8u) == 0 &&
                    ((up->name[3] & 0x20u) != 0 || keep == 3 ||
                     (keepUnsafe & 0x10000u) != 0))
                {
                    if (up->size == 0)
                        FUN_14245f8e0(png_ptr, DAT_14302a7f8);

                    FUN_14247ef30(png_ptr, up->name, up->data, up->size);
                }
            }
        }

        png_ptr->mode |= 0x400u;
    }
}
}   // namespace f4m_14245d0e0

// 1.10.163: 0x14245de80
namespace f4m_14245de80 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x3a8];
    uint8_t m3a8;
    uint8_t m3a8_hi; // +0x3a8
    uint8_t pad3aa[0x6];
    void* m3b0; // +0x3b0
    void* m3b8; // +0x3b8
    void* m3c0; // +0x3c0
};

void FUN_1424796f0(Object*, void*);

void FUN_14245de80(Object* apArg1, Tag)
{
    void* value = apArg1->m3b0;
    apArg1->m3a8 = 0x1; apArg1->m3a8_hi = 0x0;
    if (value != 0)
    {
        apArg1->m3b0 = 0;
        FUN_1424796f0(apArg1, value);
    }
    if (apArg1->m3b8 != 0)
    {
        void* value2 = apArg1->m3b8;
        apArg1->m3b8 = 0;
        FUN_1424796f0(apArg1, value2);
    }
    if (apArg1->m3c0 != 0)
    {
        void* value3 = apArg1->m3c0;
        apArg1->m3c0 = 0;
        FUN_1424796f0(apArg1, value3);
    }
}
}   // namespace f4m_14245de80
