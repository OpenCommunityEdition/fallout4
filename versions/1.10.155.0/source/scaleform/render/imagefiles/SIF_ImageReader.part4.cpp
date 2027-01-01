#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1424227e0
// Scaleform::Render::SIF::SIFFileImageSource::SIFFileImageSource   sif_imagereader.cpp:34
namespace f4m_1424227f0 {
// Base subobject initialized by Render_FileImageSource_ctor (Scaleform RefCountImplCore-style layout).
struct GFxBase {
    void* vtable;          // 0x00
    uint32_t refCount;     // 0x08
    uint32_t flags;        // 0x0c
    uint32_t handleId;     // 0x10
    uint32_t reserved;     // 0x14
    uint32_t localHandle;  // 0x18
    uint32_t state;        // 0x1c
    void* source;          // 0x20
    void* context;         // 0x28
    void* userData;        // 0x30
};

// Derived object: fixed-capacity array with an inline element buffer.
struct GFxArray : GFxBase {
    uint64_t occupied;     // 0x38
    uint32_t capacity;     // 0x40
    uint32_t alignment;    // 0x44
    void* data;            // 0x48
    uint64_t allocator;    // 0x50
    void* inlineItems[4];  // 0x58
};

extern "C" void Render_FileImageSource_ctor(GFxBase* self, void* source, uint32_t handleId, void* userData);
extern "C" char DAT_142f1ac90;

// SIF_SIFFileImageSource_ctor: constructs a GFxArray, chaining to its base constructor.
GFxArray* SIF_SIFFileImageSource_ctor(GFxArray* self, void* source, uint32_t handleId)
{
    Render_FileImageSource_ctor(self, source, handleId, 0);
    uint32_t* capacity = &self->capacity;
    self->vtable = &DAT_142f1ac90;
    self->occupied = 0;
    self->data = self->inlineItems;
    *capacity = 0x10000;
    self->allocator = 0;
    memset(self->inlineItems, 0, sizeof(self->inlineItems));
    return self;
}
}   // namespace f4m_1424227f0

// @f4 0x142422c90
// Scaleform::Render::SIF::SIFFileImageSource::GetMipmapCount   sif_imagereader.cpp:39
namespace f4m_142422ca0 {
// The target object is only accessed at offset 0x8a; the preceding storage is
// represented by named stand-in fields so the access keeps its real offset.
struct TargetState {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint16_t field88;
    uint8_t  count;
};

// Returns the stored count, with a floor of one.
int SIF_SIFFileImageSource_GetMipmapCount(TargetState *a1)
{
    unsigned int value = a1->count;
    return value < 1U ? 1U : value;
}
}   // namespace f4m_142422ca0

// @f4 0x142422ec0
// Scaleform::Render::SIF::FileReader::ReadImageSource   sif_imagereader.cpp:146
namespace f4m_142422ed0 {
struct Source_142422ed0 {
    virtual void v0();
    virtual void v1();
    virtual bool IsValid();
};

struct Params_142422ed0 {
    char pad[0x20];
    uint32_t value;
};

struct Object_142422ed0 {
    virtual void v0();
    virtual void v1();
    virtual void Destroy();
};

struct Allocator_142422ed0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator_142422ed0* Scaleform_Memory_pGlobalHeap;

Object_142422ed0* SIF_SIFFileImageSource_ctor(void* memory, Source_142422ed0* source, uint32_t value);
bool SIF_SIFFileImageSource_ReadHeader(Object_142422ed0* object);

Object_142422ed0* SIF_FileReader_ReadImageSource(void* unused, Source_142422ed0* source, Params_142422ed0* params)
{
    if (source && source->IsValid()) {
        void* memory = Scaleform_Memory_pGlobalHeap->Allocate(0x90, 0);
        Object_142422ed0* object;
        if (memory)
            object = SIF_SIFFileImageSource_ctor(memory, source, params->value);
        else
            object = 0;
        if (object && !SIF_SIFFileImageSource_ReadHeader(object)) {
            object->Destroy();
            return 0;
        }
        return object;
    }
    return 0;
}
}   // namespace f4m_142422ed0

// @f4 0x142b37e30
// `dynamic initializer for 'Scaleform::Render::SIF::FileReader::Instance''   sif_imagereader.cpp:162
namespace f4m_142b37e40 {
void destroy_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance()
{
    atexit_f(destroy_Instance);
}
}   // namespace f4m_142b37e40

// @f4 0x142c01bc0
// `dynamic atexit destructor for 'Scaleform::Render::SIF::FileReader::Instance''
namespace f4m_142c01bd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* SIF_FileReader_Instance;

void destroy_Instance()
{
    SIF_FileReader_Instance = &DAT_142f1a740;
}
}   // namespace f4m_142c01bd0
