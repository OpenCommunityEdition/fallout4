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

// @f4 0x142830170
// BSDistantObjectInstanceRenderer::RemoveBlock   bsdistantobjectinstancerenderer.cpp:102
namespace f4m_142830180 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSGraphics
{
    class StructuredBuffer;

    // src: PC_PDB_2019 (class name)
    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d0e940
        void DecRef(StructuredBuffer* buffer);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    T& operator*() const { return *ptr; }

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size) {
            if (this->data) {
                for (uint32_t i = 0; i < size; ++i) {
                    (*this)[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                (*this)[index + i].~T();
            }
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

class BSTriShape;

// Draws many copies of distant object meshes with one instanced pass per mesh.  src: PC_PDB_2019 (class name)
class BSDistantObjectInstanceRenderer
{
public:
    // One block of instances of a mesh.  src: PC_PDB_2019 (class name)
    struct InstanceBlock
    {
        uint32_t handle;
        uint32_t unk04;
        uint64_t unk08;
        BSGraphics::StructuredBuffer* instanceBuffer;    // src: reasoned name
        BSGraphics::StructuredBuffer* visibilityBuffer;  // src: reasoned name
        void* visibilityData;                            // src: reasoned name
        uint64_t unk28;
    };

    // One mesh and its instance blocks.  src: PC_PDB_2019 (class name)
    struct InstancedGeom
    {
        BSTriShape* geometry;  // src: reasoned name
        uint64_t unk08;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> blocks;
    };

    void RemoveBlock(uint32_t auiHandle);

    BSTArray<InstancedGeom, BSTArrayHeapAllocator> geoms;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t blockCount;  // src: reasoned name
};

// Releases the block with the given handle and removes it from its mesh.
// src: PC_PDB_2019 0x142830180
void BSDistantObjectInstanceRenderer::RemoveBlock(uint32_t auiHandle)
{
    for (auto& geom : geoms) {
        int32_t index = -1;
        for (uint32_t i = 0; i < geom.blocks.size; ++i) {
            if (geom.blocks[i].handle == auiHandle) {
                index = i;
            }
        }
        if (index != -1) {
            BSGraphics_gRenderer.DecRef(geom.blocks[index].instanceBuffer);
            BSGraphics_gRenderer.DecRef(geom.blocks[index].visibilityBuffer);
            void* visibilityData = geom.blocks[index].visibilityData;
            MemoryManager::GetSingleton().Deallocate(visibilityData, false);
            geom.blocks.Remove(index, 1);
            --blockCount;
            return;
        }
    }
}
}   // namespace f4m_142830180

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

// @f4 0x1428305b0
// BSDistantObjectInstanceRenderer::UnCullBlock   bsdistantobjectinstancerenderer.cpp:143
namespace f4m_1428305c0 {
struct BlockInstance {
    unsigned int uiHandle;
    unsigned int pad04;
    unsigned int uiCount;
    unsigned int pad0c[7];
    unsigned int uiVisible;
    unsigned int pad2c;
};

struct InstancedGeom {
    void* pGeom;
    void* pad08;
    BlockInstance* pBlocks;
    unsigned int uiCapacity;
    unsigned int pad1c;
    unsigned int uiBlocks;
    unsigned int pad24;
};

struct GeomArray {
    InstancedGeom* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
    struct iterator { InstancedGeom* p; iterator(InstancedGeom* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } InstancedGeom& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : data; }
    iterator end() { return !size ? 0 : data + size; }
};

class BSDistantObjectInstanceRenderer {
public:
    void UnCullBlock(unsigned int auiHandle);
    GeomArray ObjectTypes;
};

// src: PC_PDB_2019 0x1428305c0
void BSDistantObjectInstanceRenderer::UnCullBlock(unsigned int auiHandle)
{
    for (InstancedGeom& g : ObjectTypes) { InstancedGeom* it = &g;
        for (unsigned int i = 0; i < it->uiBlocks; ++i) {
            if (it->pBlocks[i].uiHandle == auiHandle) {
                BlockInstance* p = &it->pBlocks[i];
                if (p) {
                    p->uiVisible = 0;
                    p->uiCount = 0;
                }
                return;
            }
        }
    }
}
}   // namespace f4m_1428305c0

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

// @f4 0x1428306b0
// BSDistantObjectInstanceRenderer::Render   bsdistantobjectinstancerenderer.cpp:197
namespace f4m_1428306c0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() const { return !size ? 0 : static_cast<T *>(data); }
  T *end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class BSShaderProperty;
class BSLightingShaderMaterial;
namespace BSGraphics {
class TriShape;
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
class BSGeometry {
public:
  char objectAndLocalTransform[0x70];
  NiTransform m_kWorld;
  char boundAndSceneData[0x80];
  BSShaderProperty *spProperties[2];
  void *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  char geometryState[8];
  unsigned __int64 GetVertexDesc() const;
};
class BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount, VertexCount;
};
class BSRenderPass {
public:
  void *pCommandBuffer, *pShader;
  BSShaderProperty *pShaderProperty;
  BSGeometry *pGeometry;
  char passState[0x28];
  unsigned uiPassEnum;
};
class BSShader {
public:
  virtual ~BSShader();
  virtual void DeleteThis();
  virtual bool SetupTechnique(unsigned);
  virtual void RestoreTechnique(unsigned);
  virtual void SetupMaterial(BSLightingShaderMaterial *);
  virtual void RestoreMaterial(BSLightingShaderMaterial *);
  virtual void SetupMaterialSecondary(BSLightingShaderMaterial *);
  virtual void SetupGeometry(BSRenderPass *);
};
extern BSShader *BSShaderManager_GetShader(int);
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_VSSetStructuredBufferSR(void *, unsigned, void *);
extern void BSGraphics_Renderer_DrawInstancedTriShape(void *, void *, unsigned, unsigned, unsigned,
                          unsigned __int64, void *);
class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned __int64 handle;
    unsigned instanceCount;
    BSGraphics::StructuredBuffer *transforms, *parameters;
    void *data;
    unsigned state;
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
  void Render();
};
// src: PC_PDB_2019 0x1428306c0
void BSDistantObjectInstanceRenderer::Render() {
  if (!bEnabled)
    return;
  BSShader *shader = BSShaderManager_GetShader(4);
  if (!shader->SetupTechnique(pPass->uiPassEnum))
    return;
  shader->SetupMaterial(pMaterial);
  for (InstancedGeom &object : ObjectTypes) {
    BSTriShape *geom = object.spGeom;
    geom->m_kWorld.translate = WorldOffset;
    geom->m_kWorld.rotate = WorldRotate;
    pPass->pGeometry = geom;
    pPass->pShaderProperty = object.spGeom->spProperties[1];
    shader->SetupGeometry(pPass);
    for (InstanceBlock &block : object.Blocks) {
      if (block.instanceCount > 0 && block.state != 2) {
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, 6, block.transforms);
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, 7, block.parameters);
        unsigned triangles = object.spGeom->TriangleCount;
        BSGraphics::TriShape *data = object.spGeom->pRendererData;
        BSGraphics_Renderer_DrawInstancedTriShape(&BSGraphics_gRenderer, data, 0, triangles, block.instanceCount,
                      object.spGeom->GetVertexDesc(), 0);
      }
    }
  }
}
}   // namespace f4m_1428306c0

// @f4 0x142830930
// BSDistantObjectInstanceRenderer::CreateTransformBuffer   bsdistantobjectinstancerenderer.cpp:232
namespace f4m_142830940 {
extern char BSGraphics_gRenderer[];
struct Item_142830940 {
    char pad00[0x10];
    void* data;     // 10
    char pad18[8];
    uint32_t size;  // 20
};
void BSGraphics_Renderer_CreateStructuredBuffer(void* table, uint32_t kind, uint32_t size, bool a, bool b, void* data, bool c, bool d);

// Registers the item's data (kind 0x20) with the table at 0x1461e0900.
void BSDistantObjectInstanceRenderer_CreateTransformBuffer(void* self, Item_142830940* item)
{
    BSGraphics_Renderer_CreateStructuredBuffer(BSGraphics_gRenderer, 0x20, item->size, true, false, item->data, false, false);
}
}   // namespace f4m_142830940

// @f4 0x142830970
// BSDistantObjectInstanceRenderer::CreateVisibilityBuffer   bsdistantobjectinstancerenderer.cpp:239
namespace f4m_142830980 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* memory);
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(unsigned stride, unsigned count,
                                              bool unorderedAccess, bool readBack,
                                              const void* data, bool cpuWrite, bool reserved);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDistantObjectInstanceDataBlock {
public:
    unsigned char objectData[0x20];
    unsigned instanceCount;
};

class BSDistantObjectInstanceRenderer {
    BSGraphics::StructuredBuffer* CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock* block);
};

// src: PC_PDB_2019 0x142830980
BSGraphics::StructuredBuffer* BSDistantObjectInstanceRenderer::CreateVisibilityBuffer(
    BSDistantObjectInstanceDataBlock* block) {
    const unsigned count = block->instanceCount;
    MemoryManager* memory = MemoryManager::GetSingleton();
    const size_t bytes = static_cast<size_t>(count) * sizeof(unsigned);
    unsigned* indices = static_cast<unsigned*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned index = 0; index < block->instanceCount; ++index)
        indices[index] = index;

    BSGraphics::StructuredBuffer* buffer = BSGraphics_gRenderer.CreateStructuredBuffer(
        sizeof(unsigned), block->instanceCount, true, true, indices, false, false);
    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(indices);
    return buffer;
}
}   // namespace f4m_142830980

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

// @f4 0x142830b40
// <lambda_e44a435ad8dc786b332bf70e03b5550a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142830b50 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_e44a435a_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142830b50

// @f4 0x142830bd0
// <lambda_f9b34460c03172a71b1ad44c4cbc7233>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142830be0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f9b34460_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142830be0

// @f4 0x142830bf0
// <lambda_f9b34460c03172a71b1ad44c4cbc7233>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142830c00 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f9b34460(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142830c00

// @f4 0x142830c80
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::ConstructItems<BSDistantObjectInstanceRenderer::InstancedGeom const &>   bstarray.inl:1352
namespace f4m_142830c90 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& other);
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
};
class BSGeometry : public NiRefObject {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* incoming = other.ptr;
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        ptr = incoming;
    }
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceData;
    struct InstancedGeom {
        unsigned id;
        NiPointer<BSGeometry> geometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> instances;
    };
};

typedef BSTArray<BSDistantObjectInstanceRenderer::InstanceData, BSTArrayHeapAllocator> InstanceArray;
extern void BSTArray_ctor(InstanceArray*, const InstanceArray&) throw();
template<> inline InstanceArray::BSTArray(const InstanceArray& other) { BSTArray_ctor(this, other); }

typedef BSDistantObjectInstanceRenderer::InstancedGeom Element;

template<> template<>
// src: PC_PDB_2019 0x142830c90
void BSTArray<Element, BSTArrayHeapAllocator>::ConstructItems<const Element&>(
    unsigned aiStartIndex, unsigned aiCount, const Element& aP0)
{
    Element* next = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Element(aP0);
}
}   // namespace f4m_142830c90

// @f4 0x142830cf0
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_142830d00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142830d00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown142830d00Functor& functor, uint32_t count, uint32_t itemSize);

class Unknown142830d00Buffer;

// The state of an instance block.  src: PC_PDB_2019 0x142830d00 (layout)
enum Unknown142830d00BlockState {
    kUnknown142830d00BlockState0 = 0
};

// A block of distant object instances.  src: PC_PDB_2019 0x142830d00 (layout of BSDistantObjectInstanceRenderer::InstanceBlock)
struct Unknown142830d00InstanceBlock {
    uint32_t uiHandle;
    uint32_t uiInstanceCount;
    uint32_t uiActiveInstanceCount;
    Unknown142830d00Buffer* pTransforms;
    Unknown142830d00Buffer* pVisibility;
    uint32_t* pIDs;
    Unknown142830d00BlockState State;
};

// A position in the array.
class Unknown142830d00Iterator {
public:
    explicit Unknown142830d00Iterator(const Unknown142830d00InstanceBlock* item) : item(item) {}
    const Unknown142830d00InstanceBlock& operator*() const { return *item; }
    Unknown142830d00Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown142830d00Iterator& other) const { return item != other.item; }

    const Unknown142830d00InstanceBlock* item;
};

// A BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x142830d00
class Unknown142830d00Array {
public:
    Unknown142830d00Iterator begin() const
    {
        const Unknown142830d00InstanceBlock* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown142830d00InstanceBlock*>(allocator.data);
        }
        return Unknown142830d00Iterator(first);
    }
    Unknown142830d00Iterator end() const
    {
        const Unknown142830d00InstanceBlock* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown142830d00InstanceBlock*>(allocator.data) + base.size;
        }
        return Unknown142830d00Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown142830d00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown142830d00InstanceBlock));
    }

    void Add(const Unknown142830d00InstanceBlock& item)
    {
        Unknown142830d00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown142830d00InstanceBlock));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown142830d00InstanceBlock*>(allocator.data) + index) Unknown142830d00InstanceBlock(item);
        }
    }

    // The copy constructor.
    Unknown142830d00Array* BSTArray_ctor(const Unknown142830d00Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown142830d00Array* Unknown142830d00Array::BSTArray_ctor(const Unknown142830d00Array& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_142830d00

// @f4 0x142830e00
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142830e10 {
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
RecordArray* BSTArray_ctor_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142830e10

// @f4 0x142830e20
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142830e30 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142830e30

// @f4 0x142830e80
// BSDistantObjectInstanceRenderer::InstancedGeom::InstancedGeom
namespace f4m_142830e90 {
struct Ref_142830e90 {
    char pad00[8];
    volatile long refCount;  // 08
};
struct Object_142830e90 {
    uint32_t id;          // 00
    char pad04[4];
    Ref_142830e90* ref;   // 08
    char member[8];       // 10
};
void BSTArray_ctor(void* member, const void* source);

// Copies the object: its id, a new reference to its object, then the member at +0x10 (BSTArray_ctor).
Object_142830e90* BSDistantObjectInstanceRenderer_InstancedGeom_ctor(Object_142830e90* object, const Object_142830e90* source)
{
    object->id = source->id;
    object->ref = source->ref;
    Ref_142830e90* ref = source->ref;
    if (ref) {
        _InterlockedIncrement(&ref->refCount);
    }
    object->ref = ref;
    BSTArray_ctor(object->member, source->member);
    return object;
}
}   // namespace f4m_142830e90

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

// @f4 0x142830f00
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::~BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142830f10 {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142830f10

// @f4 0x142830f40
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::~BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142830f50 {
// src: PC_PDB_2019 0x142830f50 (declaration types; members are read and written at byte offsets)

void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void BSTArray_dtor(uint8_t* a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(a0);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint32_t*)(a0 + 0x10) != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)*(uint32_t*)(a0 + 0x10);
            do {
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                    BSTArrayHeapAllocator_Deallocate((uint8_t*)v0);
                    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = 0;
                }
                BSTArrayBase_dtor((uint8_t*)(v0 + (uint64_t)0x10));
                BSTArrayHeapAllocator_dtor((uint8_t*)v0);
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 - 0x8);
                if ((t1 != (uint64_t)0)) {
                    r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((r2 == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
                    }
                }
                v0 = (v0 + (uint64_t)0x28);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        BSTArrayHeapAllocator_Deallocate(a0);
        *(uint32_t*)(a0 + 0x10) = 0;
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
    BSTArrayBase_dtor((a0 + 0x10));
    BSTArrayHeapAllocator_dtor(a0);
}
}   // namespace f4m_142830f50

// @f4 0x142831110
// BSDistantObjectInstanceRenderer::InstancedGeom::`scalar deleting destructor'
namespace f4m_142831120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BSDistantObjectInstanceRenderer_InstancedGeom_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    if (apArg1->m8 != 0)
    {
        Object2* value4 = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value4->vf1();
        }
    }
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
}   // namespace f4m_142831120

// @f4 0x1428311b0
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1428311c0 {
// BSDistantObjectInstanceRenderer::InstanceBlock
struct BSDistantObjectInstanceRenderer_InstanceBlock {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
    uint64_t value5;
};

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSDistantObjectInstanceRenderer_InstanceBlock& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSDistantObjectInstanceRenderer_InstanceBlockArray::Add(const BSDistantObjectInstanceRenderer_InstanceBlock& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSDistantObjectInstanceRenderer_InstanceBlock));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSDistantObjectInstanceRenderer_InstanceBlock*>(data)[index]) BSDistantObjectInstanceRenderer_InstanceBlock(item);
    }
    return index;
}
}   // namespace f4m_1428311c0

// @f4 0x1428312e0
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1428312f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace f4m_1428312f0

// @f4 0x142831320
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142831330 {
struct BSDistantObjectInstanceRenderer_InstancedGeom;  // BSDistantObjectInstanceRenderer::InstancedGeom

// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstancedGeomArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDistantObjectInstanceRenderer_InstancedGeomArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSDistantObjectInstanceRenderer::InstancedGeom) */);
}
}   // namespace f4m_142831330

// @f4 0x142831360
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142831370 {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142831370

// @f4 0x142831390
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1428313a0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        NiRefObject* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T, class A>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    void Clear(bool abFreeMemory);
};

namespace BSDistantObjectInstanceRenderer
{
    struct InstancedGeom
    {
        void* pad00;                    // 0x00
        NiPointer<NiRefObject> spRef;   // 0x08
        BSTArray<void*, BSTArrayHeapAllocator> kList;   // 0x10
    };
}

// src: PC_PDB_2019 0x1428313a0
template <>
void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    typedef BSDistantObjectInstanceRenderer::InstancedGeom Elem;
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Elem* e = (Elem*)data;
            uint64_t i = n;
            do
            {
                e->~Elem();
                ++e;
                --i;
            } while (i != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1428313a0

// @f4 0x1428314d0
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1428314e0 {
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
    BSTArrayBase_InitialReserve(&base, functor, count, 48);
}
}   // namespace f4m_1428314e0

// @f4 0x142831510
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142831520 {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(BSDistantObjectInstanceRenderer::InstanceBlock) */);
}
}   // namespace f4m_142831520

// @f4 0x142831580
// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_142831590 {
void BSTArray_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x0) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x0), index, index + count, base->size - index - count, 0x30);
        base->size -= count;
    }
}
}   // namespace f4m_142831590

// @f4 0x142b4bbc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bbd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bbd0

// @f4 0x142c09390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c093a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c093a0
