#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x142833a30
// ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget   imagespaceeffectvatstarget.cpp:32
namespace f4m_142833a40 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* DAT_143096ff8[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectVatsTarget_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_143096ff8;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace f4m_142833a40

// @f4 0x142833a70
// ImageSpaceEffectVatsTarget::~ImageSpaceEffectVatsTarget   imagespaceeffectvatstarget.cpp:38
namespace f4m_142833a80 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Owned_142833a80
{
    virtual ~Owned_142833a80();
};

// src: Gamebryo (NiTArray)
struct ObjectArray_142833a80
{
    void SetAt(uint16_t index, Owned_142833a80* element)
    {
        if (index >= highWater)
        {
            highWater = index + 1;
            if (element)
            {
                ++count;
            }
        }
        else if (element)
        {
            if (!items[index])
            {
                ++count;
            }
        }
        else if (items[index])
        {
            --count;
        }
        items[index] = element;
    }

    void*             vtable;    // 0x00
    Owned_142833a80** items;     // 0x08
    uint16_t          capacity;  // 0x10
    uint16_t          highWater; // 0x12
    uint16_t          count;     // 0x14
    uint16_t          growBy;    // 0x16
};

// src: RTTI
struct ImageSpaceEffectVatsTarget
{
    // Only installs the vtable: the base class is constructed and destroyed by address.
    ImageSpaceEffectVatsTarget() {}
    virtual void unk00();

    void ImageSpaceEffect_dtor(); // base class destructor
    void ImageSpaceEffectVatsTarget_dtor();

    uint8_t               unk08[0x20];
    ObjectArray_142833a80 effects;  // 0x28
    uint8_t               unk40[0x70];
    NiRefObject*          texture0; // 0xB0
    NiRefObject*          texture1; // 0xB8
};

inline void Release_142833a80(NiRefObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
        {
            object->DeleteThis();
        }
    }
}

// Destructor, written out by hand: deletes the first effect, releases the two textures, then destroys
// the base class.
void ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget_dtor()
{
    this->ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget();
    if (effects.items[0])
    {
        delete effects.items[0];
        effects.SetAt(0, NULL);
    }
    Release_142833a80(texture1);
    Release_142833a80(texture0);
    ImageSpaceEffect_dtor();
}
}   // namespace f4m_142833a80

// @f4 0x142833ef0
// ImageSpaceEffectVatsTarget::UpdateParams   imagespaceeffectvatstarget.cpp:101
namespace f4m_142833f00 {
struct ModeEntry {
    uint32_t width;
    uint32_t height;
    char pad[24];
};

struct Vec3f {
    float x, y, z;
};

struct RenderTarget;
struct RenderSource {
    char pad[8];
    void* unused;
};
struct ViewHolder {
    void* mode;
    RenderSource* source;
};

extern ModeEntry BSGraphics_gRenderTargetManager[];
extern float DAT_142c48d60;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern float ImageSpaceEffectVatsTarget_fVScanState;
extern float ImageSpaceEffectVatsTarget_fBrightness;
extern float DAT_1438c8350;
extern Vec3f ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;
extern Vec3f ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern bool ImageSpaceEffectVatsTarget_UseOverrideColor;

void ImageSpaceTexture_SetFilterMode(RenderSource* source, int flag);
int ImageSpaceTexture_GetRenderTarget(void* mode);
void ImageSpaceShaderParam_SetPixelConstant(void* stage, int slot, float a, float b, float c, float d);

struct ViewSetup {
    char pad0[0x30];
    void** stagePtr;
    char pad1[0x10];
    ViewHolder* holder;

    bool ImageSpaceEffectVatsTarget_UpdateParams();
};

bool ViewSetup::ImageSpaceEffectVatsTarget_UpdateParams() {
    ImageSpaceTexture_SetFilterMode(holder->source, 1);
    void* stage = *stagePtr;
    int index = ImageSpaceTexture_GetRenderTarget(holder->mode);
    float one = DAT_142c48d60;
    uint32_t h = (uint32_t)((float)BSGraphics_gRenderTargetManager[index].height * DAT_143850cbc);
    uint32_t w = (uint32_t)((float)BSGraphics_gRenderTargetManager[index].width * DAT_143850cb8);
    float invH = one / (float)h;
    float invW = one / (float)w;
    ImageSpaceShaderParam_SetPixelConstant(stage, 0, invW, invH, 0.0f, 0.0f);
    const Vec3f* color = ImageSpaceEffectVatsTarget_UseOverrideColor ? &ImageSpaceEffectVatsTarget_OverrideColor_Linearized : &ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;
    void* stage2 = *stagePtr;
    ImageSpaceShaderParam_SetPixelConstant(stage2, 1, ImageSpaceEffectVatsTarget_fBurstAmount, ImageSpaceEffectVatsTarget_fVScanState, ImageSpaceEffectVatsTarget_fBrightness, DAT_1438c8350);
    ImageSpaceShaderParam_SetPixelConstant(stage2, 2, color->x, color->y, color->z, one);
    return true;
}
}   // namespace f4m_142833f00

// @f4 0x142834050
// ImageSpaceEffectVatsTarget::ReturnTextures   imagespaceeffectvatstarget.cpp:155
namespace f4m_142834060 {
class ImageSpaceEffectVatsTarget {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::ReturnTextures()
{
}
}   // namespace f4m_142834060

// @f4 0x142834060
// ImageSpaceEffectVatsTarget::SetVatsEffectColor   imagespaceeffectvatstarget.cpp:126
namespace f4m_142834070 {
extern "C" float powf(float, float);

class NiColor {
public:
    float r, g, b;
};

class ImageSpaceEffectVatsTarget {
public:
    static void SetVatsEffectColor(const NiColor& arColor);
};

extern NiColor ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;

// src: PC_PDB_2019 0x142834070
void ImageSpaceEffectVatsTarget::SetVatsEffectColor(const NiColor& arColor) {
    const NiColor linear = { powf(arColor.r, 2.2f), powf(arColor.g, 2.2f), powf(arColor.b, 2.2f) };
    ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized = linear;
}
}   // namespace f4m_142834070

// @f4 0x1428340e0
// ImageSpaceEffectVatsTarget::SetOverrideColor   imagespaceeffectvatstarget.cpp:137
namespace f4m_1428340f0 {
extern "C" float powf_f(float x, float y);
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern "C" float DAT_1467230dc;
extern "C" float DAT_1467230e0;
extern "C" uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

extern "C" void ImageSpaceEffectVatsTarget_SetOverrideColor(float a, float b, float c)
{
    float p0 = powf_f(a, 2.2f);
    float p1 = powf_f(b, 2.2f);
    float p2 = powf_f(c, 2.2f);
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized = p0;
    DAT_1467230dc = p1;
    ImageSpaceEffectVatsTarget_UseOverrideColor = 1;
    DAT_1467230e0 = p2;
}
}   // namespace f4m_1428340f0

// @f4 0x142834170
// ImageSpaceEffectVatsTarget::ClearOverrideColor   imagespaceeffectvatstarget.cpp:146
namespace f4m_142834180 {
extern uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

void ImageSpaceEffectVatsTarget_ClearOverrideColor()
{
    ImageSpaceEffectVatsTarget_UseOverrideColor = 0;
}
}   // namespace f4m_142834180

// @f4 0x142834180
// <lambda_fdfb7d9b2f6606d54535cc3b60f3a3ee>::<lambda_fdfb7d9b2f6606d54535cc3b60f3a3ee>   bsqueuedresourcecollection.h:216
namespace f4m_142834190 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_fdfb7d9b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142834190

// @f4 0x142834190
// <lambda_fdfb7d9b2f6606d54535cc3b60f3a3ee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428341a0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fdfb7d9b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428341a0

// @f4 0x142834220
// <lambda_2c0e1d388e2d08d0bbede3d241226c37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142834230 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2c0e1d38_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142834230

// @f4 0x142834240
// <lambda_2c0e1d388e2d08d0bbede3d241226c37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142834250 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_2c0e1d38(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142834250

// @f4 0x142834270
// ImageSpaceEffectVatsTarget::`scalar deleting destructor'
namespace f4m_142834280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectVatsTarget_dtor(void*, int);

void* ImageSpaceEffectVatsTarget_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectVatsTarget_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142834280

// @f4 0x1428343a0
// ImageSpaceEffect::Shutdown   imagespaceeffect.h:58
namespace f4m_1428343b0 {
class ImageSpaceEffectVatsTarget {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::Shutdown()
{
}
}   // namespace f4m_1428343b0

// @f4 0x142b4bcd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bce0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bce0

// @f4 0x142c09410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c09420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c09420
