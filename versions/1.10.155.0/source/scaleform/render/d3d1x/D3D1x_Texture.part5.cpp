#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x1421456f0
// Scaleform::Render::D3D1x::TextureManager::processInitTextures   d3d1x_texture.cpp:866
namespace f4m_142145700 {
namespace Scaleform {
class WaitCondition {
public:
    void NotifyAll();
};

class RefCountImpl {
public:
    virtual ~RefCountImpl();

private:
    int RefCount;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(-1);
        pNext = reinterpret_cast<T*>(-1);
    }
};

template <class T>
class List {
public:
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }
    T* GetFirst() const { return Root.pNext; }

    void PushBack(T* node)
    {
        node->pPrev = Root.pPrev;
        node->pNext = static_cast<T*>(&Root);
        Root.pPrev->pNext = node;
        Root.pPrev = node;
    }

private:
    ListNode<T> Root;
};

namespace Render {
class Texture : public RefCountImpl, public ListNode<Texture> {
public:
    virtual bool Initialize();
};

class DepthStencilSurface : public RefCountImpl, public ListNode<DepthStencilSurface> {
public:
    virtual void GetSize() const;
    virtual void LoseManager();
    virtual bool Initialize();
};

class TextureManagerLocks {
    char lockState[0x68];

public:
    WaitCondition TextureInitWC;
};

class TextureManager : public RefCountImpl {
protected:
    virtual void processInitTextures();

    char managerState[0x38];
    TextureManagerLocks* pLocks;
    char textureState[0x30];
    List<Texture> Textures;
    List<Texture> TextureInitQueue;
    List<DepthStencilSurface> DepthStencilInitQueue;
};

namespace D3D1x {
class TextureManager : public Render::TextureManager {
private:
    virtual void processInitTextures();
};

// src: PC_PDB_2019 0x142145700
void TextureManager::processInitTextures()
{
    if (TextureInitQueue.IsEmpty() && DepthStencilInitQueue.IsEmpty())
        return;

    while (!TextureInitQueue.IsEmpty()) {
        Texture* texture = TextureInitQueue.GetFirst();
        texture->RemoveNode();
        texture->pPrev = texture->pNext = 0;
        if (texture->Initialize())
            Textures.PushBack(texture);
    }

    while (!DepthStencilInitQueue.IsEmpty()) {
        DepthStencilSurface* surface = DepthStencilInitQueue.GetFirst();
        surface->RemoveNode();
        surface->pPrev = surface->pNext = 0;
        surface->Initialize();
    }

    pLocks->TextureInitWC.NotifyAll();
}
} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142145700

// @f4 0x142145840
// Scaleform::Render::D3D1x::TextureManager::processTextureKillList   d3d1x_texture.cpp:856
namespace f4m_142145850 {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    struct AllocInfo { unsigned int StatId; };

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual MemoryHeap* GetAllocHeap(const void* address);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <unsigned Minimum, unsigned Granularity, bool NeverShrink> struct ArrayConstPolicy {
    enum { MinCapacity = Minimum };
    size_t Capacity;
};

template <class T, int Stat, class Policy> class ArrayLH {
public:
    size_t GetSize() const { return Size; }
    T operator[](size_t index) const { return Data[index]; }

    void Clear() {
        if (Size > 0 && PolicyData.Capacity / 2 > 0)
            Reserve(Policy::MinCapacity);
        Size = 0;
    }

private:
    void Reserve(size_t capacity) {
        const size_t bytes = capacity * sizeof(T);
        if (Data) {
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, bytes));
        } else {
            const MemoryHeap::AllocInfo info = {Stat};
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bytes, &info));
        }
        PolicyData.Capacity = capacity;
    }

    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace Render {
namespace D3D1x {
class TextureManager {
    virtual void processTextureKillList();

    typedef ArrayConstPolicy<8, 8, false> KillListPolicy;
    char TextureManagerState[0x190];
    ArrayLH<ID3D11Resource*, 72, KillListPolicy> D3DTextureKillList;
    ArrayLH<ID3D11View*, 72, KillListPolicy> D3DTexViewKillList;
};

// src: PC_PDB_2019 0x142145850
void TextureManager::processTextureKillList() {
    for (unsigned int i = 0; i < D3DTexViewKillList.GetSize(); ++i)
        D3DTexViewKillList[i]->Release();
    for (unsigned int i = 0; i < D3DTextureKillList.GetSize(); ++i)
        D3DTextureKillList[i]->Release();
    D3DTexViewKillList.Clear();
    D3DTextureKillList.Clear();
}
}
}
}
}   // namespace f4m_142145850

// @f4 0x142145970
// Scaleform::Render::Texture::uploadImage   render_image.h:977
namespace f4m_142145980 {
// Empty stub: returns immediately without touching any state.
void Render_Texture_uploadImage() {
}
}   // namespace f4m_142145980
