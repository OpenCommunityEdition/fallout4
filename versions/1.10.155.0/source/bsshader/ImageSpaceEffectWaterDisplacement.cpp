#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x14288ee40
// ImageSpaceEffectWaterDisplacement::~ImageSpaceEffectWaterDisplacement   imagespaceeffectwaterdisplacement.cpp:85
namespace f4m_14288ee50 {
// An effect parameter; its deleting destructor lives in virtual slot 0.
// src: PDB 1.10.155
struct ImageSpaceEffectParam {
    virtual void dtr_ImageSpaceEffectParam(int flags) = 0;
};

// Reference-counted shape; slot 1 releases the object when the count reaches zero.
// src: PDB 1.10.155
struct BSTriShape {
    virtual void dtr_BSTriShape() = 0;
    virtual void DeleteThis() = 0;
    volatile long m_uiRefCount;
};

struct EffectParamArray {
    void* vftable;
    ImageSpaceEffectParam** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

struct ImageSpaceEffectWaterDisplacement {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad0[6];
    EffectParamArray pEffectList;
    EffectParamArray pEffectParamList;
    char pad1[0x70];
    BSTriShape* spPartialScreenTriShape;

    ~ImageSpaceEffectWaterDisplacement();  // src: PDB 1.10.155
};

extern "C" unsigned char DAT_143099ed8[];
extern "C" void ImageSpaceEffect_dtor(void* thisPtr);

ImageSpaceEffectWaterDisplacement::~ImageSpaceEffectWaterDisplacement()
{
    vftable = DAT_143099ed8;

    for (unsigned int i = 0; i < 9; ++i) {
        ImageSpaceEffectParam* param = pEffectParamList.m_pBase[i];
        if (param != nullptr) {
            param->dtr_ImageSpaceEffectParam(1);
            if (i >= pEffectParamList.m_usSize) {
                pEffectParamList.m_usSize = static_cast<uint16_t>(i + 1);
            } else {
                if (pEffectParamList.m_pBase[i] != nullptr) {
                    --pEffectParamList.m_usESize;
                }
            }
            pEffectParamList.m_pBase[i] = nullptr;
        }
    }

    BSTriShape* shape = spPartialScreenTriShape;
    if (shape != nullptr) {
        uint32_t newRefCount = _InterlockedDecrement(&shape->m_uiRefCount);
        if (newRefCount == 0) {
            shape->DeleteThis();
        }
    }

    ImageSpaceEffect_dtor(this);
}
}   // namespace f4m_14288ee50

// @f4 0x14288ef00
// ImageSpaceEffectWaterDisplacement::Setup   imagespaceeffectwaterdisplacement.cpp:98
namespace f4m_14288ef10 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass { char passState[0xc]; bool useRenderTarget; };
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceEffect_SetEffectCount(ImageEffect*, unsigned passCount);
void NiTArray_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectWaterDisplacement_Setup(ImageEffect* effect, ImageManager* manager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_SetSize(&effect->targets, 2);
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[141]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffect(effect, 0, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[142]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffect(effect, 1, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[143]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[144]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[145]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        ImageSpaceEffect_SetEffect(effect, 4, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[146]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        ImageSpaceEffect_SetEffect(effect, 5, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[147]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(6, pass);
        ImageSpaceEffect_SetEffect(effect, 6, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[148]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(7, pass);
        ImageSpaceEffect_SetEffect(effect, 7, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[149]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(8, pass);
        ImageSpaceEffect_SetEffect(effect, 8, *shader, pass, 0);
    }
}
}   // namespace f4m_14288ef10

// @f4 0x14288ff50
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::BSTArray<NiPoint2,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_14288ff60 {
// A 2D point of the image-space effect.  src: PDB 1.10.155
struct NiPoint2 {
    float x;  // 0x00
    float y;  // 0x04
};

// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<NiPoint2, BSTArrayHeapAllocator>: the allocator's block first, the element count at 0x10.
// src: PDB 1.10.155
struct BSTArrayNiPoint2 {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char DAT_142c4a948[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
// src: PDB 1.10.155
BSTArrayNiPoint2* BSTArray_ctor(BSTArrayNiPoint2* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = DAT_142c4a948;
    functor.allocator = &array->allocator;
    BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace f4m_14288ff60

// @f4 0x14288ffb0
// ImageSpaceEffectWaterDisplacement::`scalar deleting destructor'
namespace f4m_14288ffc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectWaterDisplacement_dtor(void*, int);

void* ImageSpaceEffectWaterDisplacement_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectWaterDisplacement_dtor(apArg1, apArg2);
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
}   // namespace f4m_14288ffc0

// @f4 0x142890020
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142890030 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_142890030

// @f4 0x142890060
// ImageSpaceEffectWaterDisplacement::IsActive   imagespaceeffectwaterdisplacement.h:76
namespace f4m_142890070 {
class ImageSpaceEffectWaterDisplacement;

bool ImageSpaceEffectWaterDisplacement_IsActive(const ImageSpaceEffectWaterDisplacement*)
{
    return true;
}
}   // namespace f4m_142890070

// @f4 0x142890070
// ImageSpaceEffectWaterDisplacement::Shutdown   imagespaceeffectwaterdisplacement.h:73
namespace f4m_142890080 {
class ImageSpaceEffectWaterDisplacement {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectWaterDisplacement::Shutdown()
{
}
}   // namespace f4m_142890080

// @f4 0x142b4e3f0
// `dynamic initializer for 'ImageSpaceEffectWaterDisplacement::TransMatrixRowOne''   imagespaceeffectwaterdisplacement.cpp:48
namespace f4m_142b4e400 {
extern int NiColorA_BLACK;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne;
extern int DAT_146732dc4;
extern int DAT_146732dc8;
extern int DAT_146732dcc;

int init_TransMatrixRowOne()
{
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne = NiColorA_BLACK;
    DAT_146732dc4 = DAT_143848cb4;
    DAT_146732dc8 = DAT_143848cb8;
    DAT_146732dcc = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142b4e400

// @f4 0x142b4e430
// `dynamic initializer for 'ImageSpaceEffectWaterDisplacement::TransMatrixRowTwo''   imagespaceeffectwaterdisplacement.cpp:49
namespace f4m_142b4e440 {
extern int NiColorA_BLACK;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo;
extern int DAT_146732dd4;
extern int DAT_146732dd8;
extern int DAT_146732ddc;

int init_TransMatrixRowTwo()
{
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo = NiColorA_BLACK;
    DAT_146732dd4 = DAT_143848cb4;
    DAT_146732dd8 = DAT_143848cb8;
    DAT_146732ddc = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142b4e440

// @f4 0x142b4e470
// `dynamic initializer for 'ImageSpaceEffectWaterDisplacement::fDisplaceOffset''   imagespaceeffectwaterdisplacement.cpp:40
namespace f4m_142b4e480 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fDisplaceOffset[];
extern unsigned char DAT_146732da0[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_fDisplaceOffset();

void init_fDisplaceOffset()
{
    BSTArrayHeapAllocator_ctor(ImageSpaceEffectWaterDisplacement_fDisplaceOffset);
    BSTArrayBase_ctor(DAT_146732da0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
        BSTArrayBase_InitialReserve(DAT_146732da0, &tmp, 8 + 0x18, 8);
    }
    atexit_f(destroy_fDisplaceOffset);
}
}   // namespace f4m_142b4e480

// @f4 0x142b4e4d0
// `dynamic initializer for 'ImageSpaceEffectWaterDisplacement::fLastDisplaceOffset''   imagespaceeffectwaterdisplacement.cpp:41
namespace f4m_142b4e4e0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset[];
extern unsigned char DAT_146732db8[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_fLastDisplaceOffset();

void init_fLastDisplaceOffset()
{
    BSTArrayHeapAllocator_ctor(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset);
    BSTArrayBase_ctor(DAT_146732db8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;
        BSTArrayBase_InitialReserve(DAT_146732db8, &tmp, 8 + 0x18, 8);
    }
    atexit_f(destroy_fLastDisplaceOffset);
}
}   // namespace f4m_142b4e4e0

// @f4 0x142c0aef0
// `dynamic atexit destructor for 'ImageSpaceEffectWaterDisplacement::fDisplaceOffset''
namespace f4m_142c0af00 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;
};

extern ManagedArray ImageSpaceEffectWaterDisplacement_fDisplaceOffset;

void BSTArray_DestructItems(ManagedArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void destroy_fDisplaceOffset()
{
    if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage.entries)
    {
        BSTArray_DestructItems(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset, 0, ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count);
        BSTArrayHeapAllocator_Deallocate(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage);
        ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count = 0;
    }
    BSTArrayBase_dtor(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count);
    return BSTArrayHeapAllocator_dtor(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage);
}
}   // namespace f4m_142c0af00

// @f4 0x142c0af50
// `dynamic atexit destructor for 'ImageSpaceEffectWaterDisplacement::fLastDisplaceOffset''
namespace f4m_142c0af60 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_142c0af60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void BSTArray_DestructItems(uint32_t first, uint32_t count) throw();

    ~BSTArray_142c0af60() throw()
    {
        if (data)
        {
            BSTArray_DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

extern BSTArray_142c0af60<void*> ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;

void destroy_fLastDisplaceOffset()
{
    ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.~BSTArray_142c0af60();
}
}   // namespace f4m_142c0af60
