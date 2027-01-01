#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14282c1f0
// ImageSpaceShaderParam::ImageSpaceShaderParam   imagespaceshaderparam.cpp:34
namespace f4m_14282c200 {
class NiTexture;
template <class T> class NiPointer {
    T* pointer;
};

namespace BSGraphics {
enum TextureFilterMode { UnknownTextureFilterMode };
}

// src: RTTI
template <class T> class NiTObjectArray {
public:
    NiTObjectArray() throw() : capacity(0), length(0), size(0), growth(1) { data = 0; }
    virtual ~NiTObjectArray() throw();

    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
template <class T> class NiTPrimitiveArray {
public:
    NiTPrimitiveArray() throw() : capacity(0), length(0), size(0), growth(1) { data = 0; }
    virtual ~NiTPrimitiveArray() throw();

    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
class ImageSpaceEffectParam {
public:
    ImageSpaceEffectParam() throw();
    virtual ~ImageSpaceEffectParam() throw();

    uint32_t field08;       // 0x08
    uint8_t field0c;        // 0x0c
    void* field10;          // 0x10
    void* field18;          // 0x18
    uint8_t field20;        // 0x20
    uint32_t field24;       // 0x24
    uint32_t field28;       // 0x28
    float field2c;          // 0x2c
    void* field30;          // 0x30
    uint32_t field38;       // 0x38
    void* field40;          // 0x40
    uint32_t field48;       // 0x48
};

// src: RTTI
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    ImageSpaceShaderParam() throw();
    virtual ~ImageSpaceShaderParam() throw();

    NiTObjectArray<NiPointer<NiTexture> > textures;                         // 0x50
    NiTPrimitiveArray<BSGraphics::TextureFilterMode> filters;               // 0x68
    uint32_t field80;
    uint32_t field84;
    uint32_t field88;
};

ImageSpaceEffectParam::ImageSpaceEffectParam() throw()
    : field08(0), field0c(0), field20(0), field24(0), field28(0), field2c(7.0f),
      field30(0), field38(0), field40(0), field48(0)
{
}

ImageSpaceShaderParam::ImageSpaceShaderParam() throw()
    : field80(0), field84(0), field88(0)
{
    field10 = 0;
    field18 = 0;
}
}   // namespace f4m_14282c200

// @f4 0x14282c280
// ImageSpaceShaderParam::~ImageSpaceShaderParam   imagespaceshaderparam.cpp:39
namespace f4m_14282c290 {
uint64_t ImageSpaceShaderParam_ClearConstantGroup();
uint64_t NiFree_f(uint64_t);
uint64_t NiTNewInterface_Deallocate(uint64_t);

extern unsigned char DAT_1430968c0[];
extern unsigned char DAT_1430968a0[];
extern unsigned char DAT_143096880[];
extern unsigned char DAT_143096870[];

uint64_t ImageSpaceShaderParam_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430968c0);
    ImageSpaceShaderParam_ClearConstantGroup();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_1430968a0);
    NiFree_f(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_143096880);
    NiTNewInterface_Deallocate(value6);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143096870);
    return reinterpret_cast<uintptr_t>(DAT_143096870);
}
}   // namespace f4m_14282c290

// @f4 0x14282c2e0
// ImageSpaceShaderParam::ClearConstantGroup   imagespaceshaderparam.cpp:44
namespace f4m_14282c2f0 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void ImageSpaceShaderParam_ClearConstantGroup(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u30 = 0;
	apThis->u38 = 0;
	}
	unsigned __int64 v1 = apThis->u40;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	apThis->u40 = 0;
	apThis->u48 = 0;
	}
}
}   // namespace f4m_14282c2f0

// @f4 0x14282c3d0
// ImageSpaceShaderParam::SetVertexConstant   imagespaceshaderparam.cpp:66
namespace f4m_14282c3e0 {
struct FUN_14282c3e0_Object
{
    uint8_t unknown000[0x30];
    float* values;
};

void ImageSpaceShaderParam_SetVertexConstant(FUN_14282c3e0_Object* object, int index, float first, float second, float third, float fourth)
{
    float* slot = &object->values[index * 4];
    slot[0] = first;
    slot[1] = second;
    slot[2] = third;
    slot[3] = fourth;
}
}   // namespace f4m_14282c3e0

// @f4 0x14282c410
// ImageSpaceShaderParam::SetPixelConstant   imagespaceshaderparam.cpp:76
namespace f4m_14282c420 {
struct Record { uint32_t tag; float x; float y; float z; };
struct Container { char header[0x40]; uint32_t* data; };
void ImageSpaceShaderParam_SetPixelConstant(Container* container, int index, const Record* source)
{
 uint32_t* base = container->data;
 float fx=source->x; float fy=source->y; float fz=source->z; uint32_t tag=source->tag; index=index*4;
 Record* dst=(Record*)&base[index];
 dst->tag=tag; dst->x=fx; dst->y=fy; dst->z=fz;
}
}   // namespace f4m_14282c420

// @f4 0x14282c450
// ImageSpaceShaderParam::SetPixelConstant   imagespaceshaderparam.cpp:81
namespace f4m_14282c460 {
struct FUN_14282c460_Object
{
    uint8_t unknown000[0x40];
    float* values;
};

void ImageSpaceShaderParam_SetPixelConstant_2(FUN_14282c460_Object* object, int index, float first, float second, float third, float fourth)
{
    int64_t offset = index * 4;
    float* values = object->values;
    values[offset] = first;
    values[offset + 1] = second;
    values[offset + 2] = third;
    values[offset + 3] = fourth;
}
}   // namespace f4m_14282c460

// @f4 0x14282c490
// ImageSpaceShaderParam::SetPixelConstant   imagespaceshaderparam.cpp:111
namespace f4m_14282c4a0 {
struct Object_14282c4a0 {
    char pad00[0x40];
    uint32_t* data;  // 40
};

// Copies size bytes into the data at row index (4 values per row).
void ImageSpaceShaderParam_SetPixelConstant_3(Object_14282c4a0* object, int32_t row, const void* source, int32_t size)
{
    memcpy(&object->data[row * 4], source, size);
}
}   // namespace f4m_14282c4a0

// @f4 0x14282c4c0
// ImageSpaceShaderParam::SetBlurClearMode   imagespaceshaderparam.cpp:91
namespace f4m_14282c4d0 {
extern bool BSShaderManager_bSLIMode;
struct Object_14282c4d0 {
    char pad00[0xc];
    bool enabled;  // 0C
};

// Copies the global flag at 0x146721acb into the object's flag at +0xc.
void ImageSpaceShaderParam_SetBlurClearMode(Object_14282c4d0* object)
{
    object->enabled = BSShaderManager_bSLIMode != 0;
}
}   // namespace f4m_14282c4d0

// @f4 0x14282c4d0
// NiTArray<NiPointer<NiTexture>,NiTNewInterface<NiPointer<NiTexture> > >::NiTArray<NiPointer<NiTexture>,NiTNewInterface<NiPointer<NiTexture> > >   nitarray.inl:19
namespace f4m_14282c4e0 {
// The allocator used by NiTArray<T, NiTNewInterface<T> >: returns a pointer to
// an array of 8-byte element slots (a count header followed by the elements).
extern "C" {
extern char DAT_143096880;                  // vftable of NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >
void* NiTNewInterface_Allocate(unsigned int count);
}

#pragma pack(push, 2)
typedef struct {
    void* vftable;            // 0x00
    void* items;              // 0x08
    uint16_t size;            // 0x10
    uint32_t allocatedSize;   // 0x12
    uint16_t growBy;          // 0x16
} NiTArrayNiTexture;
#pragma pack(pop)

// src: RTTI (the vftable symbol names NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >)
NiTArrayNiTexture* ConstructNiTArrayNiTexture(NiTArrayNiTexture* self, uint16_t size, uint16_t growBy) {
    self->size = size;
    self->vftable = &DAT_143096880;
    self->growBy = growBy;
    self->allocatedSize = 0;
    self->items = size ? NiTNewInterface_Allocate(size) : nullptr;
    return self;
}
}   // namespace f4m_14282c4e0

// @f4 0x14282c520
// NiTArray<enum BSGraphics::TextureFilterMode,NiTMallocInterface<enum BSGraphics::TextureFilterMode> >::NiTArray<enum BSGraphics::TextureFilterMode,NiTMallocInterface<enum BSGraphics::TextureFilterMode>   nitarray.inl:19
namespace f4m_14282c530 {
// Allocation service used by the array's allocator interface (src: callee at 0x141b3d6c0).
extern "C" void* NiMalloc_f(size_t byteCount);

// Virtual dispatch table of NiTArray<BSGraphics::TextureFilterMode,
// NiTMallocInterface<BSGraphics::TextureFilterMode> > (src: RTTI/vtable name).
extern "C" char DAT_1430968a0;

// Stand-in for the fixed-size portion of the typed array object.
struct TypedArrayHeader {
    void* vtable;      // 0x00
    void* data;        // 0x08
    uint16_t capacity; // 0x10
    uint16_t zero1;    // 0x12
    uint16_t zero2;    // 0x14
    uint16_t growth;   // 0x16
};

// Constructs a typed array with the given initial capacity and growth increment.
TypedArrayHeader* NiTArray_ctor(TypedArrayHeader* self, uint16_t capacity, uint16_t growth)
{
    self->capacity = capacity;
    self->vtable = (void*)&DAT_1430968a0;
    self->growth = growth;
    self->zero1 = 0;
    self->zero2 = 0;
    if (capacity != 0) {
        self->data = NiMalloc_f((size_t)capacity * 4);
    } else {
        self->data = 0;
    }
    return self;
}
}   // namespace f4m_14282c530

// @f4 0x14282c570
// NiTObjectArray<NiPointer<NiTexture> >::NiTObjectArray<NiPointer<NiTexture> >   nitarray.inl:464
namespace f4m_14282c580 {
struct NiTArray_NiTexture_14282c580 { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_143096880[]; extern const void* const DAT_143096890[];
void* NiTNewInterface_Allocate(size_t count);
NiTArray_NiTexture_14282c580* ConstructNiTObjectArray_NiPointer_NiTexture(NiTArray_NiTexture_14282c580* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_143096880; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)NiTNewInterface_Allocate(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_143096890; return a; }
}   // namespace f4m_14282c580

// @f4 0x14282c5d0
// NiTPrimitiveArray<enum BSGraphics::TextureFilterMode>::NiTPrimitiveArray<enum BSGraphics::TextureFilterMode>   nitarray.inl:471
namespace f4m_14282c5e0 {
namespace BSGraphics {
// A texture filtering mode.  src: RTTI (template argument)
enum TextureFilterMode {
    TEXTURE_FILTER_MODE_NEAREST
};
}

void* NiMalloc_f(size_t size);

// Allocates NiTArray storage with NiMalloc.  src: RTTI
template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(uint32_t count) { return static_cast<T*>(NiMalloc_f(count * sizeof(T))); }
};

// The engine's growable array.  src: RTTI
template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(uint16_t maxSize, uint16_t growBy) : maxSize(maxSize), size(0), effectiveSize(0), growBy(growBy) {
        if (maxSize) {
            data = Allocator::Allocate(maxSize);
        } else {
            data = 0;
        }
    }
    virtual ~NiTArray();

    T* data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

// An NiTArray of plain values.  src: RTTI
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(uint16_t maxSize, uint16_t growBy) : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy) {}
    virtual ~NiTPrimitiveArray();
};

template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::NiTPrimitiveArray(uint16_t maxSize, uint16_t growBy);
}   // namespace f4m_14282c5e0

// @f4 0x14282c6f0
// NiPointer<NiTexture>::`vector deleting destructor'
namespace f4m_14282c700 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_vector_deleting_destructor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_14282c700

// @f4 0x14282c7e0
// NiTArray<NiPointer<NiTexture>,NiTNewInterface<NiPointer<NiTexture> > >::`scalar deleting destructor'
namespace f4m_14282c7f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_143096880;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_143096880;
    NiTNewInterface_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14282c7f0

// @f4 0x14282c850
// NiTArray<enum BSGraphics::TextureFilterMode,NiTMallocInterface<enum BSGraphics::TextureFilterMode> >::`scalar deleting destructor'
namespace f4m_14282c860 {
struct MemoryManager;
enum TextureFilterMode : uint32_t;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_1430968a0[];

void NiFree_f(TextureFilterMode* entries);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct TextureFilterArray
{
    const void* dispatch;
    TextureFilterMode* entries;

    TextureFilterArray* NiTArray_scalar_deleting_destructor_2(uint32_t flags);
};

TextureFilterArray* TextureFilterArray::NiTArray_scalar_deleting_destructor_2(uint32_t flags)
{
    dispatch = DAT_1430968a0;
    NiFree_f(entries);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14282c860

// @f4 0x14282c8c0
// NiTObjectArray<NiPointer<NiTexture> >::`scalar deleting destructor'
namespace f4m_14282c8d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_143096880;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_143096880;
    NiTNewInterface_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14282c8d0

// @f4 0x14282c930
// NiTPrimitiveArray<enum BSGraphics::TextureFilterMode>::`scalar deleting destructor'
namespace f4m_14282c940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_1430968a0;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_f(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_1430968a0;
    NiFree_f(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14282c940

// @f4 0x14282c9a0
// ImageSpaceEffectParam::`scalar deleting destructor'
namespace f4m_14282c9b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ImageSpaceEffectParam, vtable slot 0 is its scalar deleting destructor)
class ImageSpaceEffectParam
{
public:
	virtual ~ImageSpaceEffectParam() {}

	void* ImageSpaceEffectParam_scalar_deleting_destructor(unsigned int flags);
};

void* ImageSpaceEffectParam::ImageSpaceEffectParam_scalar_deleting_destructor(unsigned int flags)
{
	this->ImageSpaceEffectParam::~ImageSpaceEffectParam();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14282c9b0

// @f4 0x14282c9f0
// ImageSpaceShaderParam::`scalar deleting destructor'
namespace f4m_14282ca00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void NiFree(void* memory) throw();

class NiTexture;
template <class T> class NiPointer {
    T* pointer;
};

namespace BSGraphics {
enum TextureFilterMode { UnknownTextureFilterMode };
}

void NiTNewInterface_Deallocate(NiPointer<NiTexture>* textures) throw();

template <class T> class NiTMallocInterface {
public:
    static void Destroy(T* values) throw() {
        NiFree(values);
    }
};

template <class T> class NiTNewInterface {
public:
    static void Destroy(T* values) throw() {
        NiTNewInterface_Deallocate(values);
    }
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray() throw() {
        Allocator::Destroy(data);
    }

private:
    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam() throw() {}

private:
    char reserved[0x48];
};

// src: RTTI
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

    virtual ~ImageSpaceShaderParam() throw() {
        ImageSpaceShaderParam_ClearConstantGroup();
    }

    void* ImageSpaceShaderParam_scalar_deleting_destructor(unsigned int flags);

private:
    void ImageSpaceShaderParam_ClearConstantGroup() throw();

    NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > > textures;
    NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode> > filters;
};

void* ImageSpaceShaderParam::ImageSpaceShaderParam_scalar_deleting_destructor(unsigned int flags) {
    this->ImageSpaceShaderParam::~ImageSpaceShaderParam();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_14282ca00

// @f4 0x14282cb50
// NiTNewInterface<NiPointer<NiTexture> >::Deallocate   nitcollection.h:42
namespace f4m_14282cb60 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_14282cb60
