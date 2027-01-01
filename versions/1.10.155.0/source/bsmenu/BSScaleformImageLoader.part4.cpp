#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1422e5850
// BSScaleformImageLoader::BSScaleformImageLoader   bsscaleformimageloader.cpp:65
namespace f4m_1422e5860 {
// src: PC_PDB_2019 0x1422e5860 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace Render { class TextureManager; } }

extern char DAT_143871930[];

namespace Scaleform {
namespace GFx {
class ImageCreator
{
public:
    ImageCreator(Scaleform::Render::TextureManager*);
    virtual ~ImageCreator();
    uint8_t pad08[0x18];
};
}
}


struct BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852
{
    BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
public:
    BSScaleformImageLoader(Scaleform::Render::TextureManager*);

    BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852 TextureDataMap;   // 20 BSTHashMap<unsigned int,BSScaleformImageLoader::TextureEntry,BSTDefaultScatterTable>
};

BSScaleformImageLoader::BSScaleformImageLoader(Scaleform::Render::TextureManager* apTextureManager)
    : Scaleform::GFx::ImageCreator(apTextureManager), TextureDataMap((void*)DAT_143871930)
{
}
}   // namespace f4m_1422e5860
