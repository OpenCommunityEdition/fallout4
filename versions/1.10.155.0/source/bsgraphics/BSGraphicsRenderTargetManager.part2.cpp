#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141d30e80
// BSGraphics::RenderTargetManager::CreateRenderTarget   bsgraphicsrendertargetmanager.cpp:193
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d30e90 {
#define BSTARRAY_SPECIAL_MEMBERS

struct lambda_c100f46497076713d9a37b42411e493b;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Adds one item at the end and gives its index (inline here; the game keeps a copy at 0x141d345c0).
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            ::new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        return uiIndex;
    }

    // ForEach<lambda> for CreateRenderTarget's search: the shared map has no decorated name for this instance, so it
    // is declared under its address.
    bool BSTArray_ForEach(lambda_c100f46497076713d9a37b42411e493b& arFunctor);

private:
    // Adds one uninitialised item at the end (the game keeps a copy at 0x141d347d0).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, this->capacity, sizeof(T));
    }
};

namespace BSGraphics
{
enum Format
{
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetProperties, 0x20 bytes)
struct RenderTargetProperties
{
    unsigned int uiWidth;                  // 0x00
    unsigned int uiHeight;                 // 0x04
    Format eFormat;                        // 0x08
    unsigned int uiMultiSample;            // 0x0C
    bool bCopyable;                        // 0x10
    bool bSupportUnorderedAccess;          // 0x11
    bool bAllowMipGeneration;              // 0x12
    bool bForceLinear;                     // 0x13
    int iMipLevel;                         // 0x14
    unsigned int uiTextureTarget;          // 0x18
    bool bEnableFastClear;                 // 0x1C
};

struct DepthStencilTargetProperties
{
    char cData[0x18];
};

struct CubeMapRenderTargetProperties
{
    char cData[0x24];
};

class RenderTargetManager;

class Renderer
{
protected:
    friend class RenderTargetManager;
    unsigned int CreateRenderTarget(int aIndex, const wchar_t* apName, const RenderTargetProperties& arProperties);
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager, 4032 bytes)
class RenderTargetManager
{
public:
    // The game passes it in a byte and switches on it signed.  src: PC_PDB_2019 (enumerator names reasoned)
    enum TARGET_PERSISTENCY : char
    {
        TARGET_PERSISTENCY_POOLED = 0,
        TARGET_PERSISTENCY_ALWAYS = 1,
        TARGET_PERSISTENCY_NONE = 2
    };

    // src: PC_PDB_2019 (struct name; field names reasoned from SetRenderTargetPersistency 0x141d31540)
    struct Persistency
    {
        TARGET_PERSISTENCY eType;
        bool bPersistent;
    };

    struct TargetHandle;

    // A pooled target's properties and its handles.  src: PC_PDB_2019 (template name; layout reasoned, 0x28 bytes)
    template <class T>
    struct TTargetHandles
    {
        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
        static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

        TTargetHandles() : pHandles(0) {}

        T Properties;              // 0x00
        TargetHandle* pHandles;    // 0x20
    };

    void CreateRenderTarget(int aIndex, const RenderTargetProperties& arProperties, TARGET_PERSISTENCY aPersistent);

    RenderTargetProperties pRenderTargetDataA[100];                 // 0x000
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];      // 0xC80
    CubeMapRenderTargetProperties pCubeMapRenderTargetDataA[1];     // 0xDA0
    unsigned int RenderTargetIdA[100];                              // 0xDC4
    unsigned int DepthStencilTargetIdA[12];                         // 0xF54
    unsigned int CubeMapRenderTargetIdA[1];                         // 0xF84
};
}

// The pooled-target search lambda of CreateRenderTarget (the shared map names its type
// lambda_c100f46497076713d9a37b42411e493b): the wanted properties and the handles it finds.
struct lambda_c100f46497076713d9a37b42411e493b
{
    const BSGraphics::RenderTargetProperties& arProperties;
    BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*& rphandles;
};

// src: reasoned names (file statics at these addresses; not in the shared map)
extern bool DAT_14384fd20;                                    // forces every target to be created at once
extern const wchar_t DAT_142e37100[];                         // the name handed to the renderer
extern BSGraphics::Renderer BSGraphics_gRenderer;                    // the renderer
extern BSGraphics::RenderTargetManager::TargetHandle* DAT_146542660[100];
extern BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>* DAT_1465422d0[100];
extern BSGraphics::RenderTargetManager::Persistency DAT_1465429e0[100];
extern BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*> DAT_146542ac8;

// src: PC_PDB_2019 0x141d30e90
void BSGraphics::RenderTargetManager::CreateRenderTarget(int aIndex, const RenderTargetProperties& arProperties,
                                                         TARGET_PERSISTENCY aPersistent)
{
    if (DAT_14384fd20)
        aPersistent = TARGET_PERSISTENCY_ALWAYS;

    pRenderTargetDataA[aIndex] = arProperties;
    if (arProperties.iMipLevel >= 0)
        pRenderTargetDataA[aIndex].uiTextureTarget = RenderTargetIdA[arProperties.uiTextureTarget];

    DAT_1465429e0[aIndex].eType = aPersistent;
    switch (aPersistent)
    {
    case TARGET_PERSISTENCY_POOLED:
        {
            RenderTargetIdA[aIndex] = 0xFFFFFFFF;
            DAT_146542660[aIndex] = 0;
            TTargetHandles<RenderTargetProperties>* phandles = 0;
            {
                // the search lambda lives only for the ForEach call (a temporary in the game's source)
                lambda_c100f46497076713d9a37b42411e493b kFind = { arProperties, phandles };
                DAT_146542ac8.BSTArray_ForEach(kFind);
            }
            if (!phandles)
            {
                phandles = new TTargetHandles<RenderTargetProperties>;
                phandles->Properties = arProperties;
                DAT_146542ac8.Add(phandles);
            }
            DAT_1465422d0[aIndex] = phandles;
        }
        break;
    case TARGET_PERSISTENCY_ALWAYS:
        RenderTargetIdA[aIndex] = BSGraphics_gRenderer.CreateRenderTarget(aIndex, DAT_142e37100, pRenderTargetDataA[aIndex]);
        DAT_146542660[aIndex] = reinterpret_cast<TargetHandle*>(-1);
        break;
    case TARGET_PERSISTENCY_NONE:
        DAT_146542660[aIndex] = 0;
        DAT_1465422d0[aIndex] = 0;
        break;
    }
}
}   // namespace f4m_141d30e90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d310b0
// BSGraphics::RenderTargetManager::CreateDepthStencilTarget   bsgraphicsrendertargetmanager.cpp:267
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d310c0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern bool DAT_14384fd20;
extern const wchar_t DAT_142e37120[];

namespace BSGraphics
{
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        unsigned int uiArraySize;
        unsigned int uiMultiSample;
        unsigned int uiFlags;
        unsigned int uiPad;
    };

    class Renderer
    {
    protected:
        unsigned int CreateDepthStencilTarget(int aiTarget, const wchar_t* apName, const DepthStencilTargetProperties& arProperties);
        friend class RenderTargetManager;
    };

    struct DepthStencilGroup
    {
        DepthStencilGroup() : pFirst(0) {}
        void* operator new(size_t aSize)
        {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }

        DepthStencilTargetProperties kProperties;
        void* pFirst;
    };

    struct DepthStencilPersistencyEntry
    {
        signed char ePersistency;
        signed char cPad;
    };

    template <class T>
    class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        void Add(const T& arItem)
        {
            const unsigned int idx = AddUninitialized(
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                capacity,
                sizeof(T));
            if (idx != static_cast<unsigned int>(-1)) {
                T* pSlot = static_cast<T*>(data) + idx;
                if (pSlot) {
                    new (pSlot) T(arItem);
                }
            }
        }
    };

    struct FindGroupFunctor_141d310c0
    {
        const DepthStencilTargetProperties* pProperties;
        DepthStencilGroup** ppOutGroup;
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::DepthStencilPersistencyEntry DAT_146542aa8[13];
extern unsigned long long DAT_146542980[13];
extern BSGraphics::DepthStencilGroup* DAT_1465425f0[13];
extern BSGraphics::BSTArray<BSGraphics::DepthStencilGroup*> DAT_146542ae0;

extern "C" void BSTArray_ForEach_2(
    BSGraphics::BSTArray<BSGraphics::DepthStencilGroup*>* apArray,
    const BSGraphics::FindGroupFunctor_141d310c0& arFunctor);

namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        enum TARGET_PERSISTENCY : signed char
        {
            TARGET_PERSISTENCY_DYNAMIC = 0,
            TARGET_PERSISTENCY_PERSISTENT = 1,
            TARGET_PERSISTENCY_NONE = 2
        };

        void CreateDepthStencilTarget(int aiTarget, const DepthStencilTargetProperties& arProperties, TARGET_PERSISTENCY aePersistency);

        unsigned char pad00[0xc80];
        DepthStencilTargetProperties kDepthStencilTargetProperties[30];
        unsigned char padF50[0x4];
        unsigned int uiDepthStencilTargetIDs[13];
    };
}

// src: PC_PDB_2019 0x141d310c0
void BSGraphics::RenderTargetManager::CreateDepthStencilTarget(
    int aiTarget,
    const DepthStencilTargetProperties& arProperties,
    TARGET_PERSISTENCY aePersistency)
{
    if (DAT_14384fd20) {
        aePersistency = TARGET_PERSISTENCY_PERSISTENT;
    }

    kDepthStencilTargetProperties[aiTarget] = arProperties;
    DAT_146542aa8[aiTarget].ePersistency = aePersistency;

    switch (aePersistency) {
    case TARGET_PERSISTENCY_DYNAMIC:
    {
        uiDepthStencilTargetIDs[aiTarget] = static_cast<unsigned int>(-1);
        DAT_146542980[aiTarget] = 0;

        DepthStencilGroup* pGroup = 0;
        {
            FindGroupFunctor_141d310c0 functor;
            functor.pProperties = &arProperties;
            functor.ppOutGroup = &pGroup;
            BSTArray_ForEach_2(&DAT_146542ae0, functor);
        }

        if (!pGroup) {
            pGroup = new DepthStencilGroup();
            pGroup->kProperties = arProperties;
            DAT_146542ae0.Add(pGroup);
        }
        DAT_1465425f0[aiTarget] = pGroup;
        break;
    }
    case TARGET_PERSISTENCY_PERSISTENT:
        uiDepthStencilTargetIDs[aiTarget] = BSGraphics_gRenderer.CreateDepthStencilTarget(
            aiTarget, DAT_142e37120, kDepthStencilTargetProperties[aiTarget]);
        DAT_146542980[aiTarget] = static_cast<unsigned long long>(-1);
        break;
    case TARGET_PERSISTENCY_NONE:
        DAT_146542980[aiTarget] = 0;
        DAT_1465425f0[aiTarget] = 0;
        break;
    }
}
}   // namespace f4m_141d310c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
