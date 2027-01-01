#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x14282faf0
// BSDistantObjectInstanceRenderer::BSDistantObjectInstanceRenderer   bsdistantobjectinstancerenderer.cpp:23
namespace f4m_14282fb00 {
extern "C" uint32_t _tls_index;
extern __declspec(thread) uint32_t etMemContextS;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const __m128 NiMatrix3_IDENTITY;
extern const __m128 DAT_143848820;
extern const __m128 DAT_143848830;
extern const void* const DAT_143084598[];

extern void BSTArrayHeapAllocator_ctor(void* allocator) throw();
extern void BSTArrayBase_ctor(void* arrayBase) throw();
extern void BSDistantObjectInstanceRenderer_CreateRenderPass(void* renderer) throw();
extern void BSLightingShaderMaterialBase_ctor(void* material) throw();
extern void MemoryManager_UpdateInitState(char* pool, uint32_t* initFlag) throw();
extern void* MemoryManager_Allocate(char* pool, uint64_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSDistantObjectInstanceRenderer {
public:
    BSDistantObjectInstanceRenderer();

    unsigned char ObjectTypes[0x18];
    uint32_t uiNextHandle;
    void* pPass;
    void* pMaterial;
    uint32_t uiGeomCount;
    float WorldOffset[3];
    __m128 WorldRotate[3];
    bool bEnabled;
};

// src: PC_PDB_2019 0x14282fb00
BSDistantObjectInstanceRenderer::BSDistantObjectInstanceRenderer()
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor((uint8_t*)this + 0x10);

    uiNextHandle = 0;
    uiGeomCount = 0;
    WorldOffset[0] = NiPoint3_ZERO;
    WorldOffset[1] = DAT_145c08da4;
    WorldOffset[2] = DAT_145c08da8;
    WorldRotate[0] = NiMatrix3_IDENTITY;
    WorldRotate[1] = DAT_143848820;
    WorldRotate[2] = DAT_143848830;
    bEnabled = true;

    ScopedMemoryContext context(0x54);

    BSDistantObjectInstanceRenderer_CreateRenderPass(this);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* material = MemoryManager_Allocate(DAT_1438cc980, 0xc0, 0, false);
    if (material) {
        BSLightingShaderMaterialBase_ctor(material);
        *(const void***)material = (const void **)(DAT_143084598);
    } else {
        material = nullptr;
    }

    pMaterial = material;
}
}   // namespace f4m_14282fb00

// @f4 0x14282fc20
// BSDistantObjectInstanceRenderer::~BSDistantObjectInstanceRenderer   bsdistantobjectinstancerenderer.cpp:30
namespace f4m_14282fc30 {
struct Resource;

struct Listener
{
    void** dispatch;
};

struct ResourceOwner
{
    void* dispatch;
    void* context;
    void* allocator;
    void* owner;
    Resource* resource;
    Listener* listener;
};

void BSRenderPass_dtor(Resource* resource);
void BSRenderPass_op_delete(Resource* resource, size_t size);
void BSTArray_dtor(ResourceOwner* owner);

void BSDistantObjectInstanceRenderer_dtor(ResourceOwner* owner)
{
    const size_t resourceAllocationSize = 0x58;
    Resource* resource = owner->resource;
    if (resource)
    {
        BSRenderPass_dtor(resource);
        BSRenderPass_op_delete(resource, resourceAllocationSize);
    }
    Listener* listener = owner->listener;
    if (listener)
    {
        typedef void (*Destroy)(Listener*, uint32_t);
        reinterpret_cast<Destroy>(listener->dispatch[0])(listener, 1);
    }
    BSTArray_dtor(owner);
}
}   // namespace f4m_14282fc30

// @f4 0x14282fc80
// BSDistantObjectInstanceRenderer::SetTextures   bsdistantobjectinstancerenderer.cpp:36
namespace f4m_14282fc90 {
class BSDistantObjectInstanceRenderer;
class NiTexture;
class BSDistantObjectInstanceRenderer {
public:
    void SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular);
};

extern uint8_t * DAT_146541fa8;
extern uint8_t * DAT_146541ff8;
extern uint8_t * DAT_146542000;

inline uint32_t decref_17(int64_t v1, uint8_t * v2, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v3 + 8))(v3,v1);
    }
    return count;
}

// src: PC_PDB_2019 0x14282fc90
void BSDistantObjectInstanceRenderer::SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apDiffuse;
    uint8_t * a2 = (uint8_t *)apNormal;
    uint8_t * a3 = (uint8_t *)apSpecular;
    int64_t v1;
    uint8_t *v2;
    uint8_t *v3;

    v2 = DAT_146542000;
    if (a1 != (uint8_t *)0x0) {
        v2 = a1;
    }
    v1 = *(int64_t *)(self + 0x28);
    v3 = *(uint8_t **)(v1 + 0x48);
    if (v3 != v2) {
        if (v2 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 8));
        }
        *(uint8_t **)(v1 + 0x48) = v2;
        if (v3 != (uint8_t *)0x0) {
            v2 = v3 + 8;
            decref_17(v1, v2, v3);
        }
    }
    v1 = *(int64_t *)(self + 0x28);
    v2 = *(uint8_t **)(v1 + 0x50);
    v3 = DAT_146541ff8;
    if (a2 != (uint8_t *)0x0) {
        v3 = a2;
    }
    if (v2 != v3) {
        if (v3 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 8));
        }
        *(uint8_t **)(v1 + 0x50) = v3;
        if (v2 != (uint8_t *)0x0) {
            v3 = v2 + 8;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v2 + 8))(v2,v1);
            }
        }
    }
    v1 = *(int64_t *)(self + 0x28);
    v2 = *(uint8_t **)(v1 + 0x60);
    v3 = DAT_146541fa8;
    if (a3 != (uint8_t *)0x0) {
        v3 = a3;
    }
    if (v2 != v3) {
        if (v3 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 8));
        }
        *(uint8_t **)(v1 + 0x60) = v3;
        if (v2 != (uint8_t *)0x0) {
            v3 = v2 + 8;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v2 + 8))(v2,v1);
            }
        }
    }
    return;
}
}   // namespace f4m_14282fc90

// @f4 0x1428302c0
// BSDistantObjectInstanceRenderer::UpdateBlockVisibility   bsdistantobjectinstancerenderer.cpp:168
namespace f4m_1428302d0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator {
    T *p;
    iterator(T *ap) : p(ap) {}
    T &operator*() const { return *p; }
    iterator &operator++() { ++p; return *this; }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() const { return iterator(empty() ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
};
class BSTriShape;
class BSRenderPass;
class BSLightingShaderMaterial;
class MemoryManager;
class ScrapHeap;
namespace BSGraphics {
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate(ScrapHeap *self, unsigned __int64 aSize,
                           unsigned __int64 aAlignment);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);
extern void BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics::Renderer *self,
                          BSGraphics::StructuredBuffer *apBuffer,
                          void *apSource, unsigned int auiElementSize,
                          unsigned int auiElementCount);
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSGraphics::Renderer BSGraphics_gRenderer;

static inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned uiHandle;
    unsigned uiInstanceCount;
    unsigned uiVisibleCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibleIndices;
    unsigned *pInstanceIDs;
    unsigned eState;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  InstanceBlock *GetBlock(unsigned auiHandle) {
    for (InstancedGeom &object : ObjectTypes) {
      for (unsigned i = 0; i < object.Blocks.size; ++i) {
        if (object.Blocks[i].uiHandle == auiHandle)
          return &object.Blocks[i];
      }
    }
    return 0;
  }
  void UpdateBlockVisibility(unsigned auiHandle, bool (*aCheckFunc)(unsigned));
};

// src: PC_PDB_2019 0x1428302d0
void BSDistantObjectInstanceRenderer::UpdateBlockVisibility(
    unsigned auiHandle, bool (*aCheckFunc)(unsigned)) {
  InstanceBlock *pBlock = GetBlock(auiHandle);
  if (pBlock && pBlock->eState != 2) {
    unsigned uiCount = pBlock->uiInstanceCount;
    pBlock->eState = 0;
    pBlock->uiVisibleCount = 0;
    unsigned *pVisible = static_cast<unsigned *>(ScrapHeap_Allocate(
        MemoryManager_GetThreadScrapHeap(GetMemoryManager()), uiCount * sizeof(unsigned), 8));
    for (unsigned i = 0; i < uiCount; ++i) {
      unsigned uiID = pBlock->pInstanceIDs[i];
      if (aCheckFunc(uiID)) {
        pVisible[pBlock->uiVisibleCount] = i;
        ++pBlock->uiVisibleCount;
      }
    }
    if (pBlock->uiVisibleCount)
      BSGraphics_Renderer_WriteToStructuredBuffer(&BSGraphics_gRenderer, pBlock->pVisibleIndices, pVisible,
                    sizeof(unsigned), pBlock->uiVisibleCount);
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(GetMemoryManager()), pVisible);
  }
}
}   // namespace f4m_1428302d0

// @f4 0x142830450
// BSDistantObjectInstanceRenderer::ShowAllForBlock   bsdistantobjectinstancerenderer.cpp:126
namespace f4m_142830460 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator {
    T *p;
    iterator(T *ap) : p(ap) {}
    T &operator*() const { return *p; }
    iterator &operator++() { ++p; return *this; }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() const { return iterator(empty() ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
};
class BSTriShape;
class BSRenderPass;
class BSLightingShaderMaterial;
namespace BSGraphics {
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
extern void *ScrapHeap_Allocate(ScrapHeap *self, unsigned __int64 aSize,
                           unsigned __int64 aAlignment);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);
extern void BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics::Renderer *self,
                          BSGraphics::StructuredBuffer *apBuffer,
                          void *apSource, unsigned int auiElementSize,
                          unsigned int auiElementCount);
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned uiHandle;
    unsigned uiInstanceCount;
    unsigned uiVisibleCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibleIndices;
    unsigned *pInstanceIDs;
    unsigned eState;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  InstanceBlock *GetBlock(unsigned auiHandle) {
    for (InstancedGeom &object : ObjectTypes) {
      for (unsigned i = 0; i < object.Blocks.size; ++i) {
        if (object.Blocks[i].uiHandle == auiHandle)
          return &object.Blocks[i];
      }
    }
    return 0;
  }
  void ShowAllForBlock(unsigned auiHandle);
};

// src: PC_PDB_2019 0x142830460
void BSDistantObjectInstanceRenderer::ShowAllForBlock(unsigned auiHandle) {
  InstanceBlock *pBlock = GetBlock(auiHandle);
  if (pBlock) {
    unsigned uiCount = pBlock->uiInstanceCount;
    unsigned *pVisible = static_cast<unsigned *>(ScrapHeap_Allocate(
        MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
    for (unsigned i = 0; i < uiCount; ++i)
      pVisible[i] = i;
    BSGraphics_Renderer_WriteToStructuredBuffer(&BSGraphics_gRenderer, pBlock->pVisibleIndices, pVisible,
                  sizeof(unsigned), uiCount);
    ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), pVisible);
    pBlock->uiVisibleCount = pBlock->uiInstanceCount;
    pBlock->eState = 1;
  }
}
}   // namespace f4m_142830460

// @f4 0x142830630
// BSDistantObjectInstanceRenderer::CullBlock   bsdistantobjectinstancerenderer.cpp:155
namespace f4m_142830640 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        T& operator*() const { return *pCurrent; }
        T* operator->() const { return pCurrent; }

        T* pCurrent;
    };

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSDistantObjectInstanceRenderer, 128 bytes: ObjectTypes at 0x0, the rest unused here)
class BSDistantObjectInstanceRenderer
{
public:
    // One placed instance (48 bytes; field names assumed).
    struct InstanceData
    {
        unsigned int uiHandle;      // 0x00
        unsigned int uiPad04;
        unsigned int uiCount;       // 0x08
        char cData0C[0x28 - 0x0c];
        unsigned int eState;        // 0x28
        unsigned int uiPad2C;
    };

    // One instanced object type and its instances (40 bytes; field names after 0x10 assumed).
    struct InstancedGeom
    {
        void* pData00;
        void* pData08;
        BSTArray<InstanceData> Instances;   // 0x10

        // Finds the index of the instance with a handle.
        bool FindInstanceIndex(unsigned int auiHandle, unsigned int& aruiIndex) const
        {
            const BSTArray<InstanceData>& rInstances = Instances;
            for (unsigned int i = 0; i < rInstances.GetSize(); ++i)
            {
                if (rInstances[i].uiHandle == auiHandle)
                {
                    aruiIndex = i;
                    return true;
                }
            }
            return false;
        }
    };

    void CullBlock(unsigned int auiHandle);

    BSTArray<InstancedGeom> ObjectTypes;   // 0x00
};

// Marks the instance with a handle culled and empties it.
// src: PC_PDB_2019 0x142830640
void BSDistantObjectInstanceRenderer::CullBlock(unsigned int auiHandle)
{
    for (BSTArray<InstancedGeom>::iterator it = ObjectTypes.begin(), itEnd = ObjectTypes.end(); it != itEnd; ++it)
    {
        unsigned int uiIndex;
        if (it->FindInstanceIndex(auiHandle, uiIndex))
        {
            InstanceData* pInstance = &it->Instances[uiIndex];
            if (pInstance)
            {
                pInstance->eState = 2;
                pInstance->uiCount = 0;
            }
            return;
        }
    }
}
}   // namespace f4m_142830640

// @f4 0x142830a50
// BSDistantObjectInstanceRenderer::CreateRenderPass   bsdistantobjectinstancerenderer.cpp:249
namespace f4m_142830a60 {
extern "C" void* BSRenderPass_op_new(uint32_t size);
extern "C" void* BSRenderPass_ctor(void* ptr);
extern "C" void* DAT_146721d28;
extern "C" void* BSDFPrePassShader_pInstance;

struct Cls_142830a60 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void BSDistantObjectInstanceRenderer_CreateRenderPass(Cls_142830a60* self)
{
    uint32_t edi = 0x91a;
    if (DAT_146721d28 != nullptr) {
        edi = 0x2000091a;
    }
    void* rax = BSRenderPass_op_new(0x58);
    void* rcx;
    if (rax != nullptr) {
        rcx = BSRenderPass_ctor(rax);
    } else {
        rcx = nullptr;
    }
    self->unk20 = rcx;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8) = BSDFPrePassShader_pInstance;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->unk20) + 0x48) = edi;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self->unk20) + 0x4c) = 0;
}
}   // namespace f4m_142830a60

// @f4 0x142830ec0
// BSDistantObjectInstanceRenderer::InstancedGeom::InstancedGeom
namespace f4m_142830ed0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSDistantObjectInstanceRenderer {
// One geometry drawn many times far away.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InstancedGeom {
public:
    InstancedGeom();

    uint64_t unknown00;
    void* geometry;
    BSTArray instances;
};

// src: modding community (Buffout 4 PDB)
InstancedGeom::InstancedGeom() : geometry(0)
{
}
}
}   // namespace f4m_142830ed0
