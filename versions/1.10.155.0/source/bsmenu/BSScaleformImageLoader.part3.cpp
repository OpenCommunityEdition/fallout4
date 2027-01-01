#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1422e5ac0
// BSScaleformImageLoader::AddTexture   bsscaleformimageloader.cpp:115
namespace f4m_1422e5ad0 {
class NiObjectNET : public NiObject
{
public:
    BSFixedString name; // src: modding community
    void* controllers; // src: modding community
    void* extraData; // src: modding community
    unsigned short extraDataCount; // src: modding community
    unsigned short extraDataCapacity; // src: modding community
};

namespace BSGraphics
{
class Texture;

class Renderer
{
public:
    ID3D11Texture2D* GetScaleformTextureType(Texture* texture);
    ID3D11Texture2D* BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget(int target);
    void GetTextureDimensions(Texture* texture, unsigned int& width, unsigned int& height);
};

// src: reasoned names for the depth-stencil target description
struct DepthStencilTargetProperties
{
    unsigned int width;
    unsigned int height;
    unsigned int arraySize;
    unsigned int sampleCount;
    unsigned int format;
    unsigned int flags;
    void* resource;
};

class RenderTargetManager
{
public:
    int BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(unsigned int target);

    DepthStencilTargetProperties depthStencilTargets[1];
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class NiTexture : public NiObjectNET
{
public:
    BSFixedString fileName; // src: modding community
    BSGraphics::Texture* rendererTexture; // src: modding community
};

template <class T>
class NiPointer
{
public:
    T* object; // src: modding community
};

class BSScaleformExternalTexture
{
public:
    NiTexture* QGamebryoTexture() const;
    const char* GetTextureName() const;

    // src: PC_PDB_2019 0x1422e5ad0
    NiPointer<NiTexture> spGamebryoTexture;
    unsigned int uiRenderTarget;
    BSFixedString TexturePath;
};

namespace BSCRC32
{
// src: reasoned name for the case conversion mode used for texture paths
enum ForceCaseMode
{
    PreserveCase,
    ForceLowerCase
};

unsigned int GenerateCRC(unsigned int& crc, const char* __restrict data, ForceCaseMode forceCase, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace Scaleform
{
class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

namespace Render
{
class Texture : public RefCountVImpl
{
};

class Image;
class ImageBase;
class ImageSource;
class ImageUpdate;
class ImageSwizzler;
class MappedTextureBase;
class DepthStencilSurface;
class MemoryManager;
struct TextureFormat;
enum ImageFormat : int;

template <class T>
class Size
{
public:
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& other) : Width(other.Width), Height(other.Height) {}

    T Width;
    T Height;
};

// src: PC_PDB_2019 0x142143800
class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void ProcessQueues();
    virtual bool CanCreateTextureCurrentThread() const;
    virtual ImageFormat GetDrawableImageFormat() const;
    virtual bool IsDrawableImageFormat(ImageFormat format) const;
    virtual ImageSwizzler& GetImageSwizzler() const;
    virtual void UpdateImage(Image* image);
    virtual void UpdateImage(ImageUpdate* update);
    virtual MappedTextureBase* mapTexture(Texture* texture);
    virtual MappedTextureBase* mapTexture(Texture* texture, unsigned int level, unsigned int count);
    virtual void unmapTexture(Texture* texture, bool applyUpdate);
    virtual MappedTextureBase* createMappedTexture();
    virtual MappedTextureBase& getDefaultMappedTexture();
    virtual bool isScanlineCompatible(const TextureFormat* format);
    virtual const TextureFormat* getTextureFormat(ImageFormat format) const;
    virtual void processInitTextures();
    virtual void processTextureKillList();
    virtual unsigned int GetTextureUseCaps(ImageFormat format);
    virtual DepthStencilSurface* CreateDepthStencilSurface(const Size<unsigned long>& size, MemoryManager* memory);
    virtual Texture* CreateTexture(ImageFormat format, unsigned int levels, const Size<unsigned long>& size,
                                   unsigned int use, ImageBase* image, MemoryManager* memory);
};

namespace D3D1x
{
class TextureManager : public Render::TextureManager
{
public:
    virtual DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* surface);
    virtual Texture* CreateTexture(ID3D11Texture2D* surface, Size<unsigned long> size, ImageBase* image);
};
}
}

namespace GFx
{
// src: PC_PDB_2019 0x1422e5860
class ImageCreator
{
public:
    virtual ~ImageCreator();

protected:
    unsigned int refCount;
    void* heap;
    Render::TextureManager* pTextureManager;
};
}
}

struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy;
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

// src: PC_PDB_2019 0x1422e6240
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

protected:
    const Entry* FindEntry(const Entry* entries, unsigned int hash, Key key) const
    {
        const Entry* match = 0;
        if (entries)
        {
            const Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

    // src: reasoned names for the scatter table state
    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* endOfChain;
    const Entry* freeEntry;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = this->FindEntry(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value.AcquireFrom(entry->value);
        return found;
    }

    void SetAt(const Key& key, const Value& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const unsigned int keyHash = hash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, keyHash, key, value, previousValue))
            Rehash();
    }

protected:
    Entry* entries;

private:
    void Rehash();
};

template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >, 8> >
{
};

template <class Key, class Value, template <class, class> class ScatterTable>
class BSTHashMap : public ScatterTable<Key, Value>
{
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
public:
    bool AddTexture(BSScaleformExternalTexture& arTexture);

    // src: PC_PDB_2019 0x1422e5ad0
    class TextureEntry
    {
    public:
        TextureEntry() : pTexture(0), pGamebryoTexture(0), refCount(0) {}

        void AcquireFrom(const TextureEntry& other)
        {
            if (other.pTexture)
                other.pTexture->AddRef();
            NiTexture* gamebryoTexture = other.pGamebryoTexture;
            Scaleform::Render::Texture* scaleformTexture = other.pTexture;
            pGamebryoTexture = gamebryoTexture;
            const unsigned int registrationCount = other.refCount;
            pTexture = scaleformTexture;
            refCount = registrationCount;
        }

        // src: reasoned names for the stored textures and registration count
        Scaleform::Render::Texture* pTexture;
        NiTexture* pGamebryoTexture;
        unsigned int refCount;
    };

private:
    // src: reasoned name for the map's entry limit
    size_t textureDataLimit;
    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
};

// src: PC_PDB_2019 0x1422e5ad0
bool BSScaleformImageLoader::AddTexture(BSScaleformExternalTexture& arTexture)
{
    bool added = false;
    const char* textureName = arTexture.GetTextureName();
    if (textureName && textureName[0])
    {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, textureName, BSCRC32::ForceLowerCase, 0);

        TextureEntry textureData;
        Scaleform::Render::Texture* texture = 0;
        if (TextureDataMap.GetAt(uicrc, textureData))
        {
            added = true;
            ++textureData.refCount;
            texture = textureData.pTexture;
        }
        else
        {
            unsigned int uitexWidth = 2048;
            unsigned int uitexHeight = 2048;
            ID3D11Texture2D* surface = 0;
            if (arTexture.QGamebryoTexture())
            {
                BSGraphics::Texture* rendererTexture = arTexture.QGamebryoTexture()->rendererTexture;
                if (rendererTexture)
                    surface = BSGraphics_gRenderer.GetScaleformTextureType(rendererTexture);
            }
            else if (arTexture.uiRenderTarget)
            {
                surface = BSGraphics_gRenderer.BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget(BSGraphics_gRenderTargetManager.BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(arTexture.uiRenderTarget));
                const BSGraphics::DepthStencilTargetProperties& properties =
                    BSGraphics_gRenderTargetManager.depthStencilTargets[static_cast<int>(arTexture.uiRenderTarget)];
                uitexWidth = properties.width;
                uitexHeight = properties.height;
            }

            if (surface)
            {
                if (arTexture.QGamebryoTexture())
                    BSGraphics_gRenderer.GetTextureDimensions(arTexture.QGamebryoTexture()->rendererTexture, uitexWidth, uitexHeight);

                Scaleform::Render::Size<unsigned long> size(uitexWidth, uitexHeight);
                Scaleform::Render::Texture* createdTexture = static_cast<Scaleform::Render::D3D1x::TextureManager*>(pTextureManager)->CreateTexture(surface, size, 0);
                if (createdTexture)
                    createdTexture->AddRef();
                texture = createdTexture;
                if (createdTexture)
                    createdTexture->Release();
                if (arTexture.QGamebryoTexture())
                    surface->Release();
                if (texture)
                    texture->AddRef();
            }
            textureData.pTexture = texture;
            textureData.pGamebryoTexture = arTexture.QGamebryoTexture();
            textureData.refCount = 1;
            if (texture)
                texture->Release();
        }

        if (texture)
        {
            TextureDataMap.SetAt(uicrc, textureData);
            if (textureData.pTexture)
                textureData.pTexture->Release();
            added = true;
        }
    }
    return added;
}
}   // namespace f4m_1422e5ad0

// @f4 0x1422e5fa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:606
namespace f4m_1422e5fb0 {
extern "C" {
void __fastcall Scaleform_RefCountImpl_Release(void*);
}

struct RmVal {
    void* valPtr;
    uint8_t valTail[16];
    ~RmVal() {
        if (valPtr) {
            Scaleform_RefCountImpl_Release(valPtr);
        }
    }
};
struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    RmVal val;
    RmEntry* next;
    __forceinline void DestroyEntry() {
        next = 0;
        val.~RmVal();
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1422e5fb0
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, void* matchFn);
};

bool RmScatterTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1422e5fb0
