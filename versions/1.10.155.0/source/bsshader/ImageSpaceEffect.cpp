#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>

// @f4 0x1428ce180
// ImageSpaceEffect::~ImageSpaceEffect   imagespaceeffect.cpp:40
namespace f4m_1428ce190 {
extern unsigned char DAT_143086cb0[];
extern unsigned char DAT_14309dd18[];
extern unsigned char DAT_14309dd38[];
extern unsigned char DAT_14309dd58[];
extern unsigned char DAT_14309dd78[];
extern unsigned char DAT_14309dd98[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void NiFree(__int64);

void ImageSpaceEffect_dtor(__int64 obj)
{
    __int64 value;
    unsigned int index;
    __int64 ptr;
    __int64 value2;
    unsigned int index2;
    __int64 ptr2;
    __int64 value3;
    unsigned int value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    value = (__int64)DAT_14309dd98;
    *(__int64*)obj = value;
    index = 0;
    if (0 < *(unsigned short*)((char*)obj + 0x82)) {
        do {
            ptr = (__int64)index << 3;
            value2 = *(__int64*)((char*)ptr + *(__int64*)((char*)obj + 0x78));
            if (value2 != 0) {
                if (*(int*)DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                }
                MemoryManager_Deallocate((__int64)DAT_1438cc980, value2, 0);
                if (index >= *(unsigned short*)((char*)obj + 0x82)) {
                    *(unsigned short*)((char*)obj + 0x82) = (unsigned short)(index + 1);
                    goto done;
                }
                if (*(__int64*)((char*)ptr + *(__int64*)((char*)obj + 0x78)) != 0) {
                    *(unsigned short*)((char*)obj + 0x84) += (unsigned short)65535;
                }
                done:
                *(__int64*)((char*)ptr + *(__int64*)((char*)obj + 0x78)) = 0;
            }
            value = (unsigned int)*(unsigned short*)((char*)obj + 0x82);
            ++index;
        } while (index < (unsigned int)value);
    }
    index2 = 0;
    if (0 < *(unsigned short*)((char*)obj + 0x9a)) {
        do {
            ptr2 = (__int64)index2 << 3;
            value3 = *(__int64*)((char*)ptr2 + *(__int64*)((char*)obj + 0x90));
            if (value3 != 0) {
                if (*(int*)DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                }
                MemoryManager_Deallocate((__int64)DAT_1438cc980, value3, 0);
                if (index2 >= *(unsigned short*)((char*)obj + 0x9a)) {
                    *(unsigned short*)((char*)obj + 0x9a) = (unsigned short)(index2 + 1);
                    goto done2;
                }
                if (*(__int64*)((char*)ptr2 + *(__int64*)((char*)obj + 0x90)) != 0) {
                    *(unsigned short*)((char*)obj + 0x9c) += (unsigned short)65535;
                }
                done2:
                *(__int64*)((char*)ptr2 + *(__int64*)((char*)obj + 0x90)) = 0;
            }
            value4 = *(unsigned short*)((char*)obj + 0x9a);
            ++index2;
        } while (index2 < value4);
    }
    value5 = *(__int64*)((char*)obj + 0x90);
    *(__int64*)((char*)obj + 0x88) = (__int64)DAT_14309dd78;
    NiFree(value5);
    value6 = *(__int64*)((char*)obj + 0x78);
    *(__int64*)((char*)obj + 0x70) = (__int64)DAT_14309dd58;
    NiFree(value6);
    value7 = *(__int64*)((char*)obj + 0x60);
    *(__int64*)((char*)obj + 0x58) = (__int64)DAT_14309dd38;
    NiFree(value7);
    value8 = *(__int64*)((char*)obj + 0x48);
    *(__int64*)((char*)obj + 0x40) = (__int64)DAT_14309dd38;
    NiFree(value8);
    value9 = *(__int64*)((char*)obj + 0x30);
    *(__int64*)((char*)obj + 0x28) = (__int64)DAT_14309dd18;
    NiFree(value9);
    value10 = *(__int64*)((char*)obj + 0x18);
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_143086cb0;
    NiFree(value10);
}
}   // namespace f4m_1428ce190

// @f4 0x1428ce390
// ImageSpaceEffect::Render   imagespaceeffect.cpp:242
namespace f4m_1428ce3a0 {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // render-pass marker  // src: PDB 1.10.155

struct ImageSpaceEffect;
struct ImageSpaceEffectVtbl;
struct ImageSpaceEffectParam;
struct BSTriShape;

// NiTArray layout  // src: PDB 1.10.155
template <typename T>
struct NiTArray
{
    void* vftable;              // +0
    T** m_pBase;                // +8
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect
{
    ImageSpaceEffectVtbl* vftable;                    // +0
    bool bIsActive;                                   // +8
    bool bParamsChanged;                              // +9
    char pad0[6];                                     // +0xA
    NiTArray<ImageSpaceEffect> pEffectList;           // +0x10
    NiTArray<ImageSpaceEffectParam> pEffectParamList; // +0x28
    NiTArray<void> pTextures;                         // +0x40
    NiTArray<void> pVSTextures;                       // +0x58
    NiTArray<void> pEffectInputs;                     // +0x70
    NiTArray<void> pEffectOutput;                     // +0x88
    bool bIsComputeShader;                            // +0xA0

    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// vtable layout  // src: RTTI
struct ImageSpaceEffectVtbl
{
    void (*destructor)(ImageSpaceEffect*, int);                                     // +0x00
    void (*Render)(ImageSpaceEffect*, BSTriShape*, ImageSpaceEffectParam*);        // +0x08
    void (*Dispatch)(ImageSpaceEffect*, ImageSpaceEffectParam*, bool, int, void*); // +0x10
    void* slot18;                                                                   // +0x18
    void* slot20;                                                                   // +0x20
    void (*BorrowTextures)(ImageSpaceEffect*, ImageSpaceEffectParam*);             // +0x28
    void (*ReturnTextures)(ImageSpaceEffect*);                                     // +0x30
    void* slot38;                                                                   // +0x38
    void* slot40;                                                                   // +0x40
    void (*UpdateParams)(ImageSpaceEffect*, ImageSpaceEffectParam*);               // +0x48
    void (*SetRenderStates)(ImageSpaceEffect*, ImageSpaceEffectParam*);            // +0x50
    void (*RestoreRenderStates)(ImageSpaceEffect*, ImageSpaceEffectParam*);        // +0x58
};

extern void ImageSpaceEffect_AcquireRenderTargets(ImageSpaceEffect* apEffect);                         // AcquireRenderTargets  // src: PDB 1.10.155
extern void ImageSpaceEffect_ReleaseRenderTargets(ImageSpaceEffect* apEffect);                         // ReleaseRenderTargets  // src: PDB 1.10.155
extern void ImageSpaceEffect_ApplyEffectTextures(ImageSpaceEffect* apEffect, unsigned int auiIndex);  // ApplyEffectTextures  // src: PDB 1.10.155

// Saves and sets the thread-local render marker for the duration of the render.
struct RenderMarkerGuard
{
    int saved;
    RenderMarkerGuard() : saved(etMemContextS) { etMemContextS = 31; }
};

// ImageSpaceEffect::Render  // src: PDB 1.10.155
void ImageSpaceEffect::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    RenderMarkerGuard guard;
    unsigned int i;
    __int64 v9;
    ImageSpaceEffectParam* effectParam;
    ImageSpaceEffect* effect;

    this->vftable->BorrowTextures(this, apParam);
    ImageSpaceEffect_AcquireRenderTargets(this);

    for (i = 0; i < this->pEffectList.m_usSize; ++i)
    {
        ImageSpaceEffect_ApplyEffectTextures(this, i);
        this->vftable->UpdateParams(this, apParam);

        v9 = i;
        effectParam = this->pEffectParamList.m_pBase[v9];
        this->vftable->SetRenderStates(this, effectParam);

        effect = this->pEffectList.m_pBase[v9];
        if (!effect->bIsComputeShader)
            effect->vftable->Render(effect, apGeometry, effectParam);
        else
            effect->vftable->Dispatch(effect, effectParam, false, 0, nullptr);

        this->vftable->RestoreRenderStates(this, effectParam);
    }

    ImageSpaceEffect_ReleaseRenderTargets(this);
    this->vftable->ReturnTextures(this);
    etMemContextS = guard.saved;
}
}   // namespace f4m_1428ce3a0

// @f4 0x1428ce4c0
// ImageSpaceEffect::Dispatch   imagespaceeffect.cpp:290
namespace f4m_1428ce4d0 {
class ImageSpaceEffectVatsTarget;

void ImageSpaceEffect_Dispatch(ImageSpaceEffectVatsTarget*)
{
}
}   // namespace f4m_1428ce4d0

// @f4 0x1428ce4d0
// ImageSpaceEffect::AcquireRenderTargets   imagespaceeffect.cpp:483
namespace f4m_1428ce4e0 {
// An entry tracked by the owner; each entry holds three signed handle slots and a state byte.
struct Entry {
    uint8_t pad00[0x10];
    int32_t handle0;
    int32_t handle1;
    int32_t handle2;
    uint8_t pad1C[8];
    uint8_t state;
};

// The owner: a plain array of entry pointers plus a 16-bit live count.
struct Owner {
    uint8_t pad00[0x48];
    Entry** items;
    uint16_t pad50;
    uint16_t count;
};

extern uint8_t BSGraphics_gRenderTargetManager;

bool BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(void* manager, int32_t handle);
void BSGraphics_RenderTargetManager_AcquireRenderTarget(void* manager, int32_t handle);
bool BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(void* manager, int32_t handle);
void BSGraphics_RenderTargetManager_AcquireDepthStencil(void* manager, int32_t handle);

void ImageSpaceEffect_AcquireRenderTargets(Owner* self)
{
    uint32_t count = self->count;
    for (uint32_t i = 2; i < count; ++i) {
        Entry* entry = self->items[i];
        if (entry->handle0 >= 0) {
            bool done = !BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(&BSGraphics_gRenderTargetManager, entry->handle0);
            entry->state = done;
            if (done)
                BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, entry->handle0);
        } else if (entry->handle1 >= 0) {
            bool done = !BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(&BSGraphics_gRenderTargetManager, entry->handle1);
            entry->state = done;
            if (done)
                BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, entry->handle1);
        } else if (entry->handle2 >= 0) {
            bool done = !BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(&BSGraphics_gRenderTargetManager, entry->handle2);
            entry->state = done;
            if (done)
                BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, entry->handle2);
        }
    }
}
}   // namespace f4m_1428ce4e0

// @f4 0x1428ce5c0
// ImageSpaceEffect::ReleaseRenderTargets   imagespaceeffect.cpp:495
namespace f4m_1428ce5d0 {
struct HandlePool;
extern HandlePool BSGraphics_gRenderTargetManager;
void BSGraphics_RenderTargetManager_ReleaseRenderTarget(HandlePool* pool, int index);
void BSGraphics_RenderTargetManager_ReleaseDepthStencil(HandlePool* pool, int index);

struct PendingEntry
{
    uint64_t unk00;
    uint64_t unk08;
    int primaryIndex;    // 10
    int secondaryIndex;  // 14
    int fallbackIndex;   // 18
    uint32_t unk1c;
    uint32_t unk20;
    bool pending;        // 24
};

struct PendingOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    PendingEntry** entries;  // 48
    uint16_t capacity;       // 50
    uint16_t count;          // 52

    void ImageSpaceEffect_ReleaseRenderTargets();
};

void PendingOwner::ImageSpaceEffect_ReleaseRenderTargets()
{
    uint32_t total = count;
    for (uint32_t i = 2; i < total; ++i)
    {
        PendingEntry* entry = entries[i];
        if (entry->pending)
        {
            if (entry->primaryIndex >= 0)
                BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, entry->primaryIndex);
            else if (entry->secondaryIndex >= 0)
                BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, entry->secondaryIndex);
            else if (entry->fallbackIndex >= 0)
                BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, entry->fallbackIndex);
        }
        entry->pending = false;
    }
}
}   // namespace f4m_1428ce5d0

// @f4 0x1428ce660
// ImageSpaceEffect::ApplyEffectTextures   imagespaceeffect.cpp:212
namespace f4m_1428ce670 {
// Fills one node's child array from two per-node index tables: entries from
// the node's first index up to its max size come from (object, arg) pairs,
// then the entries before the first index come from a plain index list.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ChildLink
{
    uint32_t object;
    int32_t arg;
};

struct Node
{
    uint8_t pad0[0x40];
    PtrArray children;  // +0x40
    uint8_t pad58[0x4c];
    uint32_t first;     // +0xa4
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray nodes;     // +0x10
    uint8_t pad28[0x18];
    PtrArray objects;   // +0x40
    uint8_t pad58[0x18];
    PtrArray links;     // +0x70
    PtrArray indices;   // +0x88
};

void ImageSpaceTexture_SetFilterMode(void* object, int32_t arg);

void ImageSpaceEffect_ApplyEffectTextures(Owner* owner, uint32_t index)
{
    Node* node = (Node*)owner->nodes.base[index];
    ChildLink* links = (ChildLink*)owner->links.base[index];
    uint32_t* indices = (uint32_t*)owner->indices.base[index];
    uint32_t first = node->first;
    int32_t count = node->children.maxSize;
    for (int32_t i = first; i < count; ++i)
    {
        ChildLink* link = &links[i - first];
        if ((int32_t)link->object >= 0)
        {
            int32_t arg = link->arg;
            void* object = owner->objects.base[link->object];
            node->children.SetAt(i, object);
            if (object)
                ImageSpaceTexture_SetFilterMode(object, arg);
        }
    }
    for (uint32_t i = 0; i < first; ++i)
    {
        void* object = owner->objects.base[indices[i]];
        node->children.SetAt(i, object);
        if (object)
            ImageSpaceTexture_SetFilterMode(object, 0);
    }
}
}   // namespace f4m_1428ce670

// @f4 0x1428ce7d0
// ImageSpaceEffect::SetEffectCount   imagespaceeffect.cpp:302
namespace f4m_1428ce7e0 {
struct ImageSpaceEffect;
struct ImageSpaceEffectParam;
struct ImageSpaceTexture;
struct EffectInput;

// Fixed-size array of pointers the engine manages itself.  src: PDB 1.10.155
template <class T>
struct NiTPrimitiveArray {
    void* vftable;
    T* data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t elementSize;
    uint16_t pad;
};

// One image-space post process pass and the render targets it feeds.  src: PDB 1.10.155
struct ImageSpaceEffect {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad[6];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;

    void SetEffectCount(unsigned int aiCount);  // src: PDB 1.10.155
};

void NiTArray_SetSize(NiTPrimitiveArray<ImageSpaceEffect*>* pList, unsigned int aiCount);
void NiTArray_SetSize_2(NiTPrimitiveArray<ImageSpaceEffectParam*>* pList, unsigned int aiCount);
void NiTArray_SetSize_3(NiTPrimitiveArray<EffectInput*>* pList, unsigned int aiCount);
void NiTArray_SetSize_4(NiTPrimitiveArray<int*>* pList, unsigned int aiCount);

// Resizes every per-pass array of this effect to the new pass count.
void ImageSpaceEffect::SetEffectCount(unsigned int aiCount)
{
    NiTArray_SetSize(&pEffectList, aiCount);
    NiTArray_SetSize_2(&pEffectParamList, aiCount);
    NiTArray_SetSize_3(&pEffectInputs, aiCount);
    NiTArray_SetSize_4(&pEffectOutput, aiCount);
}
}   // namespace f4m_1428ce7e0

// @f4 0x1428ce820
// ImageSpaceEffect::SetEffect   imagespaceeffect.cpp:319
namespace f4m_1428ce830 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding an int.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect(Owner* owner, uint32_t index, Target* a, void* b, int value)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    }
    *rec = value;
    owner->third.SetAt(index, rec);
    a->dirty = 1;
}
}   // namespace f4m_1428ce830

// @f4 0x1428ce980
// ImageSpaceEffect::SetEffect   imagespaceeffect.cpp:344
namespace f4m_1428ce990 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 2 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect_2(Owner* owner, uint32_t index, Target* a, void* b, int v0, int v1)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    }
    rec[0] = v0;
    rec[1] = v1;
    owner->third.SetAt(index, rec);
    a->dirty = 2;
}
}   // namespace f4m_1428ce990

// @f4 0x1428ceae0
// ImageSpaceEffect::SetEffect   imagespaceeffect.cpp:371
namespace f4m_1428ceaf0 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 3 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect_3(Owner* owner, uint32_t index, Target* a, void* b, int v0, int v1, int v2)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    }
    rec[0] = v0;
    rec[1] = v1;
    rec[2] = v2;
    owner->third.SetAt(index, rec);
    a->dirty = 3;
}
}   // namespace f4m_1428ceaf0

// @f4 0x1428cec50
// ImageSpaceEffect::SetEffect   imagespaceeffect.cpp:400
namespace f4m_1428cec60 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 4 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void ImageSpaceEffect_SetEffect_4(Owner* owner, uint32_t index, Target* a, void* b, int v0, int v1, int v2, int v3)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    }
    rec[0] = v0;
    rec[1] = v1;
    rec[2] = v2;
    rec[3] = v3;
    owner->third.SetAt(index, rec);
    a->dirty = 4;
}
}   // namespace f4m_1428cec60

// @f4 0x1428cedc0
// ImageSpaceEffect::SetEffectInputs   imagespaceeffect.cpp:69
namespace f4m_1428cedd0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1428cedd0 {
    uint8_t unk00[0x78];
    void** data;
    uint8_t unk80[2];
    uint16_t unk82;
    uint16_t unk84;
};

extern "C" void ImageSpaceEffect_SetEffectInputs(Cls_1428cedd0* self, uint32_t edx, uint32_t r8d, uint32_t r9d)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* rax = MemoryManager_Allocate(&DAT_1438cc980, 8, 0, false);
    void* rdx = rax;
    *reinterpret_cast<uint32_t*>(rax) = r8d;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 4) = r9d;
    uint16_t cx = self->unk82;
    if (edx >= cx) {
        self->unk82 = static_cast<uint16_t>(edx + 1);
    } else {
        void** arr = self->data;
        if (arr[edx] != nullptr) {
            goto store;
        }
    }
    ++self->unk84;
store:
    self->data[edx] = rdx;
}
}   // namespace f4m_1428cedd0

// @f4 0x1428cee70
// ImageSpaceEffect::SetEffectInputs   imagespaceeffect.cpp:87
namespace f4m_1428cee80 {
extern "C" {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
}

// A slot record built by the index table on first use.
struct TableEntry
{
    uint32_t unk00;     // +0x00
    uint32_t unk04;     // +0x04
    uint32_t unk08;     // +0x08
    uint32_t unk0c;     // +0x0c
};

// The index table: a heap block of slot pointers, its high-water mark and
// the number of occupied slots.
struct IndexTable
{
    uint64_t unk00[15];         // +0x00 .. +0x77
    TableEntry** entries;       // +0x78
    uint16_t unk80;             // +0x80
    uint16_t capacity;          // +0x82
    uint16_t used;              // +0x84
};

void ImageSpaceEffect_SetEffectInputs_2(IndexTable* self, uint32_t index, uint32_t value1,
                   uint32_t value2, uint32_t value3, uint32_t value4)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    TableEntry* entry = (TableEntry*)DAT_1438cc980.Allocate(sizeof(TableEntry), 0, false);
    entry->unk04 = value3;
    entry->unk00 = value1;
    entry->unk08 = value2;
    entry->unk0c = value4;

    if (index >= self->capacity)
    {
        self->capacity = (uint16_t)(index + 1);
        ++self->used;
    }
    else if (self->entries[index] == nullptr)
    {
        ++self->used;
    }

    self->entries[index] = entry;
}
}   // namespace f4m_1428cee80

// @f4 0x1428cef30
// ImageSpaceEffect::SetEffectInputs   imagespaceeffect.cpp:108
namespace f4m_1428cef40 {
struct MemoryManager_1428cef40;
extern MemoryManager_1428cef40 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_1428cef40* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager_1428cef40* manager, size_t size, uint32_t alignment, bool aligned);

struct SlotTable_1428cef40 {
    uint8_t unk00[0x78];
    void** slots;              
    uint8_t unk80[2];
    uint16_t capacity;         
    uint16_t count;            
};

struct Entry_1428cef40 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

void ImageSpaceEffect_SetEffectInputs_3(SlotTable_1428cef40* table, uint32_t index, uint32_t a, uint32_t b, uint32_t c,
                   uint32_t d, uint32_t e, uint32_t f)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Entry_1428cef40* entry = (Entry_1428cef40*)MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
    entry->unk04 = d;
    entry->unk00 = a;
    entry->unk0c = e;
    entry->unk08 = b;
    entry->unk10 = c;
    entry->unk14 = f;

    uint16_t capacity = table->capacity;
    if (index >= capacity) {
        table->capacity = (uint16_t)(index + 1);
    } else {
        if (table->slots[index] != 0)
            goto store;
    }
    ++table->count;

store:
    table->slots[index] = entry;
}
}   // namespace f4m_1428cef40

// @f4 0x1428cf000
// ImageSpaceEffect::SetEffectInputs   imagespaceeffect.cpp:133
namespace f4m_1428cf010 {
// src: PC_PDB_2019 0x1428cf010

namespace BSGraphics
{
    // How the renderer samples a texture bound to an effect input slot.
    enum TextureFilterMode : int
    {
        TF_Nearest = 0,
        TF_Linear = 1
    };
}

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class MemoryManager;

// The allocator singleton and the state its pools publish, at their fixed addresses: the initialisation buffer it
// writes to starts at the singleton's own address.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// The engine's allocator.  src: PC_PDB_2019 (callee names)
class MemoryManager
{
public:
    // A block of uninitialised memory; the first request brings the pools up.
    void* AllocateObject(unsigned __int64 auiSize)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        }
        return Allocate(auiSize, 0, false);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitState);
};

// A growable array of pointers that also tracks how far it has been filled in.
template <class T>
class NiTPrimitiveArray
{
public:
    void* m_pVtbl;                    // +0x00
    T* m_pBase;                       // +0x08
    unsigned short m_usMaxSize;       // +0x10
    unsigned short m_usSize;          // +0x12
    unsigned short m_usESize;         // +0x14
    unsigned short m_usGrowBy;        // +0x16
};

// An image-space effect: the inputs it reads and the textures it binds.
class ImageSpaceEffect
{
public:
    // One input slot pair: the shader input and the filter mode it is sampled with.
    struct EffectInput
    {
        int iInput1;                                  // +0x00
        BSGraphics::TextureFilterMode eFilterMode1;   // +0x04
        int iInput2;                                  // +0x08
        BSGraphics::TextureFilterMode eFilterMode2;   // +0x0c
        int iInput3;                                  // +0x10
        BSGraphics::TextureFilterMode eFilterMode3;   // +0x14
        int iInput4;                                  // +0x18
        BSGraphics::TextureFilterMode eFilterMode4;   // +0x1c
    };

    virtual void Update();   // the class is polymorphic

    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                         BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2,
                         BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4);

    bool bIsActive;                                              // +0x08
    bool bParamsChanged;                                         // +0x09
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;            // +0x10
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;  // +0x28
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;             // +0x40
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;           // +0x58
    NiTPrimitiveArray<EffectInput*> pEffectInputs;               // +0x70
    NiTPrimitiveArray<int*> pEffectOutput;                       // +0x88
    bool bIsComputeShader;                                       // +0xa0
    unsigned int iNbOutput;                                      // +0xa4
    bool bUseDynamicResolution;                                  // +0xa8
};

// Points the effect's input slot aiEffectIndex at a new pair of inputs and filter modes.
void ImageSpaceEffect::SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                                       BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2,
                                       BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4)
{
    EffectInput* pInput = (EffectInput*)DAT_1438cc980.AllocateObject(sizeof(EffectInput));

    pInput->iInput1 = aiInput1;
    pInput->eFilterMode1 = aiFilterMode1;
    pInput->iInput2 = aiInput2;
    pInput->eFilterMode2 = aiFilterMode2;
    pInput->iInput3 = aiInput3;
    pInput->eFilterMode3 = aiFilterMode3;
    pInput->iInput4 = aiInput4;
    pInput->eFilterMode4 = aiFilterMode4;

    const unsigned int uiIndex = (unsigned int)aiEffectIndex;

    // A slot past the filled part extends it; a slot that was empty counts as newly used.
    if (uiIndex >= (unsigned int)pEffectInputs.m_usSize)
    {
        pEffectInputs.m_usSize = (unsigned short)(uiIndex + 1);
        ++pEffectInputs.m_usESize;
    }
    else if (pEffectInputs.m_pBase[uiIndex] == 0)
    {
        ++pEffectInputs.m_usESize;
    }

    pEffectInputs.m_pBase[uiIndex] = pInput;
}
}   // namespace f4m_1428cf010

// @f4 0x1428cf0d0
// ImageSpaceEffect::SetEffectInputs   imagespaceeffect.cpp:160
namespace f4m_1428cf0e0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* mgr, void* fence);
void* MemoryManager_Allocate(void* mgr, unsigned int size, void* arg, bool zero);

// ImageSpaceEffect::EffectInput  // src: PDB 1.10.155
struct EffectInput
{
    int iTexIndex;   // +0
    int iFilterMode; // +4
};

// NiTArray<EffectInput*> layout  // src: PDB 1.10.155
struct EffectInputArray
{
    void* vftable;              // +0
    EffectInput** m_pBase;      // +8
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect
{
    void* vftable;                     // +0
    bool bIsActive;                    // +8
    bool bParamsChanged;               // +9
    char pad0[6];                      // +0xA
    EffectInputArray pEffectList;      // +0x10
    EffectInputArray pEffectParamList; // +0x28
    EffectInputArray pTextures;        // +0x40
    EffectInputArray pVSTextures;      // +0x58
    EffectInputArray pEffectInputs;    // +0x70
};

// ImageSpaceEffect::SetEffectInputs  // src: PDB 1.10.155
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffect* effect, unsigned int aiEffectIndex,
                   int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5,
                   int aiFilterMode1, int aiFilterMode2, int aiFilterMode3,
                   int aiFilterMode4, int aiFilterMode5)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    EffectInput* inputs = (EffectInput*)MemoryManager_Allocate(&DAT_1438cc980, 0x28, nullptr, false);
    inputs[0].iFilterMode = aiFilterMode1;
    inputs[1].iFilterMode = aiFilterMode2;
    inputs[0].iTexIndex = aiInput1;
    inputs[2].iTexIndex = aiInput3;
    inputs[1].iTexIndex = aiInput2;
    inputs[2].iFilterMode = aiFilterMode3;
    inputs[3].iTexIndex = aiInput4;
    inputs[3].iFilterMode = aiFilterMode4;
    inputs[4].iTexIndex = aiInput5;
    inputs[4].iFilterMode = aiFilterMode5;

    if (aiEffectIndex >= effect->pEffectInputs.m_usSize)
    {
        effect->pEffectInputs.m_usSize = static_cast<unsigned short>(aiEffectIndex + 1);
        ++effect->pEffectInputs.m_usESize;
    }
    else if (effect->pEffectInputs.m_pBase[aiEffectIndex] == nullptr)
    {
        ++effect->pEffectInputs.m_usESize;
    }
    effect->pEffectInputs.m_pBase[aiEffectIndex] = inputs;
}
}   // namespace f4m_1428cf0e0

// @f4 0x1428cf1c0
// ImageSpaceEffect::SetEffectInputs   imagespaceeffect.cpp:189
namespace f4m_1428cf1d0 {
// src: PC_PDB_2019 0x1428cf1d0

namespace BSGraphics
{
    enum TextureFilterMode
    {
        TF_None,
        TF_Point,
        TF_Linear,
        TF_Anisotropic
    };
}

class ImageSpaceEffectParam;
class ImageSpaceTexture;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAlignUp);

protected:
    static void UpdateInitState(char* apBase, unsigned int* apuiFence);

    friend class ImageSpaceEffect;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// A Gamebryo primitive array: a value array with a 16-bit size.
template <class T>
struct NiTPrimitiveArray
{
    void* m_pVTable;        // 0x00
    T* m_pBase;             // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;      // 0x12
    uint16_t m_usESize;     // 0x14
    uint16_t m_usGrowBy;    // 0x16
};

class ImageSpaceEffect
{
public:
    // One texture input of an image space effect: a texture index and the filter mode it is sampled with.
    struct EffectInput
    {
        int iInput1;
        BSGraphics::TextureFilterMode eFilterMode1;
        int iInput2;
        BSGraphics::TextureFilterMode eFilterMode2;
        int iInput3;
        BSGraphics::TextureFilterMode eFilterMode3;
        int iInput4;
        BSGraphics::TextureFilterMode eFilterMode4;
        int iInput5;
        BSGraphics::TextureFilterMode eFilterMode5;
        int iInput6;
        BSGraphics::TextureFilterMode eFilterMode6;
    };

    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5,
                         int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1,
                         BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3,
                         BSGraphics::TextureFilterMode aiFilterMode4, BSGraphics::TextureFilterMode aiFilterMode5,
                         BSGraphics::TextureFilterMode aiFilterMode6);

    void* m_pVTable;                                                     // 0x00
    bool m_bIsActive;                                                    // 0x08
    bool m_bParamsChanged;                                               // 0x09
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;                   // 0x10
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList;         // 0x28
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;                    // 0x40
    NiTPrimitiveArray<ImageSpaceTexture*> m_VSTextures;                  // 0x58
    NiTPrimitiveArray<EffectInput*> m_EffectInputs;                      // 0x70
};

void ImageSpaceEffect::SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                                       int aiInput5, int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1,
                                       BSGraphics::TextureFilterMode aiFilterMode2,
                                       BSGraphics::TextureFilterMode aiFilterMode3,
                                       BSGraphics::TextureFilterMode aiFilterMode4,
                                       BSGraphics::TextureFilterMode aiFilterMode5,
                                       BSGraphics::TextureFilterMode aiFilterMode6)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    EffectInput* pInput = (EffectInput*)DAT_1438cc980.Allocate(sizeof(EffectInput), 0, false);

    pInput->iInput1 = aiInput1;
    pInput->eFilterMode1 = aiFilterMode1;
    pInput->iInput2 = aiInput2;
    pInput->eFilterMode2 = aiFilterMode2;
    pInput->iInput3 = aiInput3;
    pInput->eFilterMode3 = aiFilterMode3;
    pInput->iInput4 = aiInput4;
    pInput->eFilterMode4 = aiFilterMode4;
    pInput->iInput5 = aiInput5;
    pInput->eFilterMode5 = aiFilterMode5;
    pInput->iInput6 = aiInput6;
    pInput->eFilterMode6 = aiFilterMode6;

    unsigned int uiIndex = (unsigned int)aiEffectIndex;

    if (uiIndex >= (unsigned int)m_EffectInputs.m_usSize)
    {
        m_EffectInputs.m_usSize = (uint16_t)(uiIndex + 1);
        ++m_EffectInputs.m_usESize;
    }
    else if (m_EffectInputs.m_pBase[uiIndex] == nullptr)
    {
        ++m_EffectInputs.m_usESize;
    }

    m_EffectInputs.m_pBase[uiIndex] = pInput;
}
}   // namespace f4m_1428cf1d0

// @f4 0x1428cf2c0
// ImageSpaceEffect::SetTexture   imagespaceeffect.cpp:426
namespace f4m_1428cf2d0 {
struct SlotTable_1428cf2d0 {
    uint8_t unk00[0x48];
    void** slots;        
    uint16_t unk50;
    uint16_t highWater;  
    uint16_t count;      
};

void ImageSpaceTexture_SetFilterMode(void* object, uint32_t index);

void ImageSpaceEffect_SetTexture(SlotTable_1428cf2d0* table, uint32_t index, void* object, uint32_t arg)
{
    uint16_t highWater = table->highWater;
    if (index >= highWater) {
        table->highWater = (uint16_t)(index + 1);
        if (object != 0)
            ++table->count;
    } else {
        void** slot = &table->slots[index];
        if (object != 0) {
            if (*slot == 0)
                ++table->count;
        } else {
            if (*slot != 0)
                table->count += 0xffff;
        }
    }

    table->slots[index] = object;

    if (object != 0)
        ImageSpaceTexture_SetFilterMode(object, arg);
}
}   // namespace f4m_1428cf2d0

// @f4 0x1428cf330
// ImageSpaceEffect::SetVSTexture   imagespaceeffect.cpp:436
namespace f4m_1428cf340 {
struct IndexedEntry;
void ImageSpaceTexture_SetFilterMode(IndexedEntry* entry, uint32_t ownerIndex);

struct EntryTable
{
    std::aligned_storage<0x60, 8>::type ownerState;
    IndexedEntry** entries;
    uint16_t capacity;
    uint16_t extent;
    uint16_t occupiedCount;

    void ImageSpaceEffect_SetVSTexture(uint32_t slot, IndexedEntry* entry, uint32_t ownerIndex);
};

void EntryTable::ImageSpaceEffect_SetVSTexture(uint32_t slot, IndexedEntry* entry, uint32_t ownerIndex)
{
    if (slot >= extent)
    {
        extent = static_cast<uint16_t>(slot + 1);
        if (entry)
        {
            ++occupiedCount;
        }
    }
    else if (entry)
    {
        if (!entries[slot])
        {
            ++occupiedCount;
        }
    }
    else if (entries[slot])
    {
        occupiedCount += static_cast<uint16_t>(-1);
    }

    entries[slot] = entry;
    if (entry)
    {
        return ImageSpaceTexture_SetFilterMode(entry, ownerIndex);
    }
}
}   // namespace f4m_1428cf340

// @f4 0x1428cf3a0
// ImageSpaceEffectOption::Render   imagespaceeffect.cpp:453
namespace f4m_1428cf3b0 {
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceTexture;
class ImageSpaceManager;
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*, int);

template<class T> struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned i, T value) {
        if (i >= end) {
            end = static_cast<unsigned short>(i + 1);
            if (value)
                ++count;
        } else if (value) {
            if (!data[i])
                ++count;
        } else if (data[i]) {
            --count;
        }
        data[i] = value;
    }
};
class ImageSpaceEffect {
public:
    struct EffectInput { int index, mode; };
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    struct EffectDesc;
    virtual void Dispatch(ImageSpaceEffectParam*, bool, unsigned, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    virtual bool SetRenderStates(ImageSpaceEffectParam*);
    virtual bool RestoreRenderStates(ImageSpaceEffectParam*);

    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures, pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned iNbOutput;
    bool bUseDynamicResolution;
};
class ImageSpaceEffectOption : public ImageSpaceEffect {
    NiTPrimitiveArray<bool> pEffectOn;
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428cf3b0
void ImageSpaceEffectOption::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    BorrowTextures(apParam);
    for (unsigned i = 0; i < pEffectList.end; ++i) {
        if (!pEffectOn.data[i])
            continue;
        ImageSpaceEffect* effect = pEffectList.data[i];
        EffectInput* inputs = pEffectInputs.data[i];
        int* outputs = pEffectOutput.data[i];
        unsigned outputCount = effect->iNbOutput;
        int capacity = effect->pTextures.capacity;
        for (int j = outputCount; j < capacity; ++j) {
            EffectInput& input = inputs[j - outputCount];
            if (input.index >= 0) {
                int mode = input.mode;
                ImageSpaceTexture* texture = pTextures.data[static_cast<unsigned>(input.index)];
                effect->pTextures.SetAt(j, texture);
                if (texture)
                    ImageSpaceTexture_SetFilterMode(texture, mode);
            }
        }
        for (unsigned j = 0; j < outputCount; ++j) {
            ImageSpaceTexture* texture = pTextures.data[static_cast<unsigned>(outputs[j])];
            effect->pTextures.SetAt(j, texture);
            if (texture)
                ImageSpaceTexture_SetFilterMode(texture, 0);
        }
        UpdateParams(apParam);
        ImageSpaceEffectParam* pass = pEffectParamList.data[i];
        SetRenderStates(pass);
        pEffectList.data[i]->Render(apGeometry, pass);
        RestoreRenderStates(pass);
    }
    ReturnTextures();
}
}   // namespace f4m_1428cf3b0

// @f4 0x1428cf5f0
// NiTArray<int *,NiTMallocInterface<int *> >::NiTArray<int *,NiTMallocInterface<int *> >   nitarray.inl:19
namespace f4m_1428cf600 {
// NiTArray<int*, NiTMallocInterface<int*>> (Gamebryo array of 8-byte int* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_int {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<int*, NiTMallocInterface<int*>> (src: RTTI)
extern const void* const DAT_14309dd78[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<int*, NiTMallocInterface<int*>>(maxSize, growBy)
NiTArray_int* ConstructNiTArray_int(NiTArray_int* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf600

// @f4 0x1428cf640
// NiTArray<ImageSpaceEffect::EffectInput *,NiTMallocInterface<ImageSpaceEffect::EffectInput *> >::NiTArray<ImageSpaceEffect::EffectInput *,NiTMallocInterface<ImageSpaceEffect::EffectInput *> >   nitarray.inl:19
namespace f4m_1428cf650 {
// NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (Gamebryo array of 8-byte ImageSpaceEffect::EffectInput* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceEffectEffectInput {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (src: RTTI)
extern const void* const DAT_14309dd58[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>>(maxSize, growBy)
NiTArray_ImageSpaceEffectEffectInput* ConstructNiTArray_ImageSpaceEffectEffectInput(NiTArray_ImageSpaceEffectEffectInput* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd58;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf650

// @f4 0x1428cf690
// NiTArray<ImageSpaceEffectParam *,NiTMallocInterface<ImageSpaceEffectParam *> >::NiTArray<ImageSpaceEffectParam *,NiTMallocInterface<ImageSpaceEffectParam *> >   nitarray.inl:19
namespace f4m_1428cf6a0 {
// NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (Gamebryo array of 8-byte ImageSpaceEffectParam* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceEffectParam {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (src: RTTI)
extern const void* const DAT_14309dd18[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>>(maxSize, growBy)
NiTArray_ImageSpaceEffectParam* ConstructNiTArray_ImageSpaceEffectParam(NiTArray_ImageSpaceEffectParam* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd18;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf6a0

// @f4 0x1428cf6e0
// NiTArray<ImageSpaceTexture *,NiTMallocInterface<ImageSpaceTexture *> >::NiTArray<ImageSpaceTexture *,NiTMallocInterface<ImageSpaceTexture *> >   nitarray.inl:19
namespace f4m_1428cf6f0 {
// NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (Gamebryo array of 8-byte ImageSpaceTexture* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceTexture {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (src: RTTI)
extern const void* const DAT_14309dd38[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>>(maxSize, growBy)
NiTArray_ImageSpaceTexture* ConstructNiTArray_ImageSpaceTexture(NiTArray_ImageSpaceTexture* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf6f0

// @f4 0x1428cf730
// NiTPrimitiveArray<int *>::NiTPrimitiveArray<int *>   nitarray.inl:471
namespace f4m_1428cf740 {
// NiTPrimitiveArray<int*>, a NiTArray<int*, NiTMallocInterface<int*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_int {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<int*, NiTMallocInterface<int*>> base and of NiTPrimitiveArray<int*> (src: RTTI)
extern const void* const DAT_14309dd78[];
extern const void* const DAT_14309dd88[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<int*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_int* ConstructNiTPrimitiveArray_int(NiTPrimitiveArray_int* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd88;
    return array;
}
}   // namespace f4m_1428cf740

// @f4 0x1428cf790
// NiTPrimitiveArray<ImageSpaceEffect::EffectInput *>::NiTPrimitiveArray<ImageSpaceEffect::EffectInput *>   nitarray.inl:471
namespace f4m_1428cf7a0 {
// NiTPrimitiveArray<ImageSpaceEffect::EffectInput*>, a NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffectEffectInput {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> base and of NiTPrimitiveArray<ImageSpaceEffect::EffectInput*> (src: RTTI)
extern const void* const DAT_14309dd58[];
extern const void* const DAT_14309dd68[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffect::EffectInput*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffectEffectInput* ConstructNiTPrimitiveArray_ImageSpaceEffectEffectInput(NiTPrimitiveArray_ImageSpaceEffectEffectInput* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd58;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd68;
    return array;
}
}   // namespace f4m_1428cf7a0

// @f4 0x1428cf7f0
// NiTPrimitiveArray<ImageSpaceEffectParam *>::NiTPrimitiveArray<ImageSpaceEffectParam *>   nitarray.inl:471
namespace f4m_1428cf800 {
// NiTPrimitiveArray<ImageSpaceEffectParam*>, a NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffectParam {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> base and of NiTPrimitiveArray<ImageSpaceEffectParam*> (src: RTTI)
extern const void* const DAT_14309dd18[];
extern const void* const DAT_14309dd28[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffectParam*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffectParam* ConstructNiTPrimitiveArray_ImageSpaceEffectParam(NiTPrimitiveArray_ImageSpaceEffectParam* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd18;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd28;
    return array;
}
}   // namespace f4m_1428cf800

// @f4 0x1428cf850
// NiTPrimitiveArray<ImageSpaceTexture *>::NiTPrimitiveArray<ImageSpaceTexture *>   nitarray.inl:471
namespace f4m_1428cf860 {
// NiTPrimitiveArray<ImageSpaceTexture*>, a NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceTexture {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> base and of NiTPrimitiveArray<ImageSpaceTexture*> (src: RTTI)
extern const void* const DAT_14309dd38[];
extern const void* const DAT_14309dd48[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceTexture*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceTexture* ConstructNiTPrimitiveArray_ImageSpaceTexture(NiTPrimitiveArray_ImageSpaceTexture* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd48;
    return array;
}
}   // namespace f4m_1428cf860

// @f4 0x1428cf9b0
// NiTArray<int *,NiTMallocInterface<int *> >::`scalar deleting destructor'
namespace f4m_1428cf9c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd78[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_14309dd78;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cf9c0

// @f4 0x1428cfa20
// NiTArray<ImageSpaceEffect::EffectInput *,NiTMallocInterface<ImageSpaceEffect::EffectInput *> >::`scalar deleting destructor'
namespace f4m_1428cfa30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd58[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[0] = DAT_14309dd58;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfa30

// @f4 0x1428cfa90
// NiTArray<ImageSpaceEffectParam *,NiTMallocInterface<ImageSpaceEffectParam *> >::`scalar deleting destructor'
namespace f4m_1428cfaa0 {
// The engine heap: its manager object and the state word of its one-time setup.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
// The vtable of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>>.
extern void* DAT_14309dd18[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void NiFree(void* memory);

// The parameter array: its vtable and the block it owns.
class NiTArray_ImageSpaceEffectParam {
public:
    void** vftable;
    void* base;
};

// src: RTTI (?$NiTArray@PEAVImageSpaceEffectParam@@V?$NiTMallocInterface@PEAVImageSpaceEffectParam@@@@,
// virtual function slot 0). The array's deleting destructor: rebind the vtable, release the block, then release
// the array itself when the caller asked for it.
void* NiTArray_ImageSpaceEffectParam_Delete(NiTArray_ImageSpaceEffectParam* array, uint32_t flags)
{
    array->vftable = DAT_14309dd18;
    NiFree(array->base);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_1428cfaa0

// @f4 0x1428cfb00
// NiTArray<ImageSpaceTexture *,NiTMallocInterface<ImageSpaceTexture *> >::`scalar deleting destructor'
namespace f4m_1428cfb10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd38[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[0] = DAT_14309dd38;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfb10

// @f4 0x1428cfb70
// NiTPrimitiveArray<int *>::`scalar deleting destructor'
namespace f4m_1428cfb80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_14309dd78[];

void NiFree(void* elements);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

struct NiTPrimitiveIntPointerArray
{
    const void* dispatch;
    int32_t** elements;

    NiTPrimitiveIntPointerArray* NiTPrimitiveArray_scalar_deleting_destructor(uint32_t deleteFlags);
};

NiTPrimitiveIntPointerArray* NiTPrimitiveIntPointerArray::NiTPrimitiveArray_scalar_deleting_destructor(uint32_t deleteFlags)
{
    dispatch = DAT_14309dd78;
    NiFree(elements);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1428cfb80

// @f4 0x1428cfbe0
// NiTPrimitiveArray<ImageSpaceEffect::EffectInput *>::`scalar deleting destructor'
namespace f4m_1428cfbf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd58[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTPrimitiveArray_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[0] = DAT_14309dd58;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfbf0

// @f4 0x1428cfc50
// NiTPrimitiveArray<ImageSpaceEffectParam *>::`scalar deleting destructor'
namespace f4m_1428cfc60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd18[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTPrimitiveArray_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[0] = DAT_14309dd18;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfc60

// @f4 0x1428cfcc0
// NiTPrimitiveArray<ImageSpaceTexture *>::`scalar deleting destructor'
namespace f4m_1428cfcd0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

class ImageSpaceTexture;

void NiFree(void* memory);

// src: RTTI
template <class T>
class NiTMallocInterface {
};

// src: RTTI
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray() { NiFree(m_pBase); }

    T* m_pBase;
};

typedef NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > TextureArray1428cfcd0;

// Deleting destructor of the image-space texture array: frees its storage, then itself when asked to.
TextureArray1428cfcd0* NiTPrimitiveArray_scalar_deleting_destructor_4(TextureArray1428cfcd0* array, uint32_t flags)
{
    array->TextureArray1428cfcd0::~NiTArray();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), array, false);
    return array;
}
}   // namespace f4m_1428cfcd0

// @f4 0x1428cfd30
// ImageSpaceEffect::`scalar deleting destructor'
namespace f4m_1428cfd40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffect_dtor(void*, int);

void* ImageSpaceEffect_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffect_dtor(apArg1, apArg2);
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
}   // namespace f4m_1428cfd40

// @f4 0x1428cff50
// NiTArray<int *,NiTMallocInterface<int *> >::SetSize   nitarray.inl:77
namespace f4m_1428cff60 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize_4(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_1428cff60

// @f4 0x1428d0040
// NiTArray<ImageSpaceEffect::EffectInput *,NiTMallocInterface<ImageSpaceEffect::EffectInput *> >::SetSize   nitarray.inl:77
namespace f4m_1428d0050 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize_3(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_1428d0050

// @f4 0x1428d0130
// NiTArray<ImageSpaceEffect *,NiTMallocInterface<ImageSpaceEffect *> >::SetSize   nitarray.inl:77
namespace f4m_1428d0140 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_1428d0140

// @f4 0x1428d0220
// NiTArray<ImageSpaceEffectParam *,NiTMallocInterface<ImageSpaceEffectParam *> >::SetSize   nitarray.inl:77
namespace f4m_1428d0230 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize_2(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_1428d0230
