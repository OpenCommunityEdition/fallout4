#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1422e5890
// BSScaleformImageLoader::~BSScaleformImageLoader   bsscaleformimageloader.cpp:70
namespace f4m_1422e58a0 {
extern void* DAT_142ee8420;
extern void* DAT_142eb8ff8;

void BSTScatterTableBase_dtor(void* subobject);
void* Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void* object);

struct SubObject_1422e58a0 {
    uint64_t unk00;              
};

struct ImageLoaderState_1422e58a0 {
    void* vftable;               
    uint8_t unk08[0x10];         
    void* unk18;                 
    uint8_t unk20[0x08];         
    SubObject_1422e58a0 unk28;   
};

void BSScaleformImageLoader_dtor(ImageLoaderState_1422e58a0* object)
{
    object->vftable = &DAT_142ee8420;
    BSTScatterTableBase_dtor(&object->unk28);
    if (object->unk18 != 0)
        Scaleform_RefCountImpl_Release(object->unk18);
    object->vftable = &DAT_142eb8ff8;
    return Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace f4m_1422e58a0
