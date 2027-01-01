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

// @f4 0x14287cd60
// BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>::BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14287cd70 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_14287cd70

// @f4 0x14287cd80
// BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllo   bstarray.inl:43
namespace f4m_14287cd90 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14287cd90

// @f4 0x14287cda0
// BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>::~BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14287cdb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14287cdb0

// @f4 0x14287cde0
// BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::~BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAll   bstarray.inl:155
namespace f4m_14287cdf0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// BSTArray of BSTArrays.
struct NestedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    HeapArray* items() const { return static_cast<HeapArray*>(data); }

    void BSTArray_dtor_2();
};

// Destroys every inner array, then frees the outer block and destroys the outer array.
void NestedArray::BSTArray_dtor_2()
{
    HeapArray* inner = items();
    if (inner)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            inner[i].Destroy();
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14287cdf0

// @f4 0x14287ce80
// BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14287ce90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14287ce90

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

// @f4 0x14287cf60
// BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14287cf70 {
struct ImageSpaceEffectRainSplash_SplashSize;  // ImageSpaceEffectRainSplash::SplashSize

// BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>
struct ImageSpaceEffectRainSplash_SplashSizeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ImageSpaceEffectRainSplash_SplashSizeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14287cf70

// @f4 0x14287cf90
// BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14287cfa0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_Clear(bool freeMemory);
};

// Destroys every inner array, optionally frees the block, and empties the array.
void InnerArrayArray::BSTArray_Clear(bool freeMemory)
{
    InnerArray* items = static_cast<InnerArray*>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].Destroy();
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14287cfa0

// @f4 0x14287d030
// BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14287d040 {
struct ArraySlot24_14287d040 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray_14287d040 { ArraySlot24_14287d040* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_14287d040::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_14287d040* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_14287d040* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace f4m_14287d040

// @f4 0x14287d090
// BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14287d0a0 {
class ImageSpaceEffectRainSplash {
public:
    struct SplashSize;
};

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> SplashSizes;

template <>
// src: PC_PDB_2019 0x14287d0a0
void BSTArray<SplashSizes, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    SplashSizes* next = static_cast<SplashSizes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SplashSizes();
}
}   // namespace f4m_14287d0a0

// @f4 0x14287d100
// BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14287d110 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_14287d110 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_2(PointerArray_14287d110* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_14287d110

// @f4 0x14287d190
// BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14287d1a0 {
namespace ImageSpaceEffectRainSplash { struct SplashSize { float v[2]; }; }

void BSTArrayBase_dtor(BSTArrayBase* a);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> SplashArray;

// src: PC_PDB_2019 0x14287d1a0
template <>
bool BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> Inner;
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            Inner* it = (Inner*)data;
            uint32_t n = size;
            if (n) {
                for (size_t i = n; i; --i, ++it)
                    it->~Inner();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Inner));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(Inner));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_14287d1a0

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
