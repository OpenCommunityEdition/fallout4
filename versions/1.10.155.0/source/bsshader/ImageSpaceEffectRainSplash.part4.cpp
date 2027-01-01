#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x14287c8f0
// ImageSpaceEffectRainSplash::Setup   imagespaceeffectrainsplash.cpp:81
namespace f4m_14287c900 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);

struct ImageSpaceEffectParam {};
struct ImageSpaceShaderParam : ImageSpaceEffectParam {};
ImageSpaceShaderParam* ImageSpaceShaderParam_ctor(void*);
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam*, int, int);

inline ImageSpaceShaderParam* CreateShaderParam() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x90, 0, false);
    return memory ? ImageSpaceShaderParam_ctor(memory) : 0;
}

template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    unsigned short capacity, size, used, growBy;

    void SetAt(unsigned short index, T value) {
        if (index >= size) {
            size = index + 1;
            if (value)
                ++used;
        } else if (value) {
            if (!data[index])
                ++used;
        } else if (data[index]) {
            --used;
        }
        data[index] = value;
    }
};

struct ImageSpaceManager;
class ImageSpaceEffect {
public:
    void SetEffectCount(unsigned);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    bool bIsActive, bParamsChanged;
    EffectArray<ImageSpaceEffect*> pEffectList;
    EffectArray<ImageSpaceEffectParam*> pEffectParamList;
    char textureAndOutputState[112];
};
struct ImageSpaceEffectOption : ImageSpaceEffect {
    EffectArray<bool> pEffectOn;
};
struct ShaderBase { virtual void Bind(); char shaderState[0x110]; };
struct RainShader : ShaderBase, ImageSpaceEffect {
    char constantGroupState[0x1f0 - 0x118 - 176];
    int vertexConstants;
    char pixelGroupState[0x14];
    int pixelConstants;
};
struct ImageSpaceManager {
    int ScissorRect[4];
    EffectArray<ImageSpaceEffect*> pEffectList;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
struct SplashArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetSize(unsigned count) {
        if (!count) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool resized;
            if (!capacity)
                resized = BSTArrayHeapAllocator_Allocate(this, count, 8);
            else
                resized = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, 8);
            if (!resized)
                return;
        }
        size = count;
    }
};
struct SplashArrayList : BSTArrayHeapAllocator, BSTArrayBase {};
void BSTArray_SetSize(SplashArrayList*, unsigned);
extern unsigned DAT_1438c9f98, DAT_1438c9f80;

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
    SplashArrayList SplashSizes;
    __m128 RainDir;
    unsigned NextSlot;
};
void ImageSpaceEffect_SetEffect(ImageSpaceEffect*, unsigned, ImageSpaceEffect*, ImageSpaceShaderParam*, unsigned);

// src: PC_PDB_2019 0x14287c900
void ImageSpaceEffectRainSplash::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    SetEffectCount(3);
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[200]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(0, param);
        ImageSpaceEffect_SetEffect(this, 0, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[201]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(1, param);
        ImageSpaceEffect_SetEffect(this, 1, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[202]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(2, param);
        ImageSpaceEffect_SetEffect(this, 2, shader, param, 0);
    }
    NextSlot = 0;
    unsigned slots = DAT_1438c9f98;
    unsigned count = DAT_1438c9f80;
    BSTArray_SetSize(&SplashSizes, slots);
    for (unsigned i = 0; i < slots; ++i)
        static_cast<SplashArray*>(SplashSizes.data)[i].SetSize(count);
}
}   // namespace f4m_14287c900

// @f4 0x14287cc60
// ImageSpaceEffectRainSplash::Render   imagespaceeffectrainsplash.cpp:123
namespace f4m_14287cc70 {
class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectRainSplash {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters);
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectRainSplash::Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters)
{
}
}   // namespace f4m_14287cc70

// @f4 0x14287cc70
// <lambda_5141b553dd6421d0d8f004aa22455bc1>::<lambda_5141b553dd6421d0d8f004aa22455bc1>   bsqueuedresourcecollection.h:216
namespace f4m_14287cc80 {
// A 32-bit handle value.
struct Handle32
{
    uint32_t value;

    Handle32& lambda_5141b553_ctor(const Handle32& other);
};

// Copy assignment.
Handle32& Handle32::lambda_5141b553_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14287cc80

// @f4 0x14287cc80
// <lambda_5141b553dd6421d0d8f004aa22455bc1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14287cc90 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5141b553_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14287cc90

// @f4 0x14287cd10
// <lambda_3938c51ddb918ace6d0a41affe43d765>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14287cd20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3938c51d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14287cd20

// @f4 0x14287cd30
// <lambda_3938c51ddb918ace6d0a41affe43d765>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14287cd40 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_3938c51d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14287cd40

// @f4 0x14287cf00
// ImageSpaceEffectRainSplash::`scalar deleting destructor'
namespace f4m_14287cf10 {
struct FUN_14287cf10_Object;

void ImageSpaceEffectRainSplash_dtor(FUN_14287cf10_Object* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: runs the destructor body and releases the object on request.
FUN_14287cf10_Object* ImageSpaceEffectRainSplash_scalar_deleting_destructor(FUN_14287cf10_Object* object, uint32_t flags)
{
    ImageSpaceEffectRainSplash_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14287cf10

// @f4 0x142b4df10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4df20 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_f(void (*callback)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4df20

// @f4 0x142c0ac10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0ac20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c0ac20
