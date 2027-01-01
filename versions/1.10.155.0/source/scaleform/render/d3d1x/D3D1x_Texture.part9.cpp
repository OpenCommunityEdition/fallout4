#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x142142660
// Scaleform::Render::D3D1x::DepthStencilSurface::DepthStencilSurface   d3d1x_texture.cpp:437
namespace f4m_142142670 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14]; // +0xc
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    uint8_t pad34[0x4]; // +0x34
    void* m38; // +0x38
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

extern "C" unsigned char DAT_142d274a0[];
extern "C" unsigned char DAT_142ebb728[];
extern "C" unsigned char DAT_142ebb840[];
extern "C" void Scaleform_RefCountImpl_AddRef(void*, void*);

Object* D3D1x_DepthStencilSurface_ctor(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->m0 = DAT_142d274a0;
    apArg1->m0 = DAT_142ebb728;
    apArg1->m8 = 1;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    apArg1->m20 = apArg2;
    apArg1->m28 = 0;
    int value = apArg3->m4;
    apArg1->m2c = apArg3->m0;
    (&apArg1->m30)[0] = value;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m0 = DAT_142ebb840;
    return apArg1;
}
}   // namespace f4m_142142670

// @f4 0x142142790
// Scaleform::Render::D3D1x::Texture::Texture   d3d1x_texture.cpp:48
namespace f4m_1421427a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    unsigned char m40;
    uint8_t pad41[0x17];
    Object4* m58;
    uint8_t m60;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    int m0;
    int m4;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
};

struct Object5
{
    int m0;
    int m4;
};

extern "C" unsigned char DAT_142ebb790[];
extern "C" char DAT_142ebb970[];
extern "C" void Render_Texture_BGS_OnTextureConstructed(void*, const char*);
extern "C" void Render_Texture_ctor(void*, void*, void*, uint32_t, unsigned short, void*, __int64);

void* D3D1x_Texture_ctor(Object* apArg1, void* __restrict apArg2, Object2* apArg3, Object5* apArg4, void* apArg5)
{
    Render_Texture_ctor(apArg1, apArg2, apArg4, 0, 0, apArg5, 0);
    apArg1->m0 = DAT_142ebb790;
    Render_Texture_BGS_OnTextureConstructed(apArg1, DAT_142ebb970);
    apArg1->m40 |= 4;
    apArg3->vf1();
    unsigned char* hoist0;
    hoist0 = &apArg1->m60;
    apArg1->m58 = (Object4*)hoist0;
    Object3* sub;
    sub = (Object3*)hoist0;
    (&sub->m8)[0] = apArg3;
    apArg1->m58->m10 = 0;
    auto t1 = apArg1->m58;
    int value3 = apArg4->m4;
    apArg1->m58->m0 = apArg4->m0;
    (t1)->m4 = value3;
    (&apArg1->m58->m18)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1421427a0

// @f4 0x142142d90
// Scaleform::Render::D3D1x::DepthStencilSurface::~DepthStencilSurface   d3d1x_texture.cpp:441
namespace f4m_142142da0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
    Object3* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ebb840[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void D3D1x_DepthStencilSurface_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb840;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf2();
    }
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf2();
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142142da0

// @f4 0x142142e10
// Scaleform::Render::D3D1x::Texture::~Texture   d3d1x_texture.cpp:63
namespace f4m_142142e20 {
extern const void* const DAT_142ebb790[];   // Scaleform::Render::D3D1x::Texture vtable
extern const void* const DAT_142ebb670[];   // Scaleform::Render::Texture vtable

namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap, reduced to Free)
    class MemoryHeap
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Free(void* ptr);   // slot 12
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

void Scaleform_RefCountImplCore_dtor(void* apObject) throw();    // Scaleform::RefCountImplCore::~RefCountImplCore (src: Scaleform SDK)
void Scaleform_RefCountImpl_Release(void* apObject) throw();    // Scaleform::RefCountImpl::Release (src: Scaleform SDK)

namespace Scaleform
{
    // src: Scaleform SDK (Mutex)
    class Mutex
    {
    public:
        void DoLock() throw();
        void Unlock() throw();

        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };
    };

    // src: Scaleform SDK (RefCountImplCore, reduced; its destructor is called by address)
    class __declspec(novtable) RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore() throw() { Scaleform_RefCountImplCore_dtor(this); }

        int RefCount;           // 08
    };

    // src: Scaleform SDK (ListNode)
    template <class T>
    struct ListNode
    {
        union
        {
            T* pPrev;
            void* pVoidPrev;
        };
        union
        {
            T* pNext;
            void* pVoidNext;
        };

        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(size_t)-1;
            pNext = (T*)(size_t)-1;
        }
    };

namespace Render
{
    // src: Scaleform SDK (TextureManagerLocks, reduced)
    class TextureManagerLocks
    {
    public:
        char unk00[0x40];
        Mutex TextureMutex;     // 40
    };

    // src: Scaleform SDK (Ptr<TextureManagerLocks>)
    class TextureManagerLocksPtr
    {
    public:
        ~TextureManagerLocksPtr()
        {
            if (pObject)
                Scaleform_RefCountImpl_Release(pObject);
        }

        TextureManagerLocks* operator->() const { return pObject; }

        TextureManagerLocks* pObject;
    };

    // src: Scaleform SDK (Render::Texture, reduced)
    class __declspec(novtable) Texture : public RefCountImplCore, public ListNode<Texture>
    {
    public:
        enum CreateState
        {
            State_InitPending = 0,
            State_InitFailed = 1,
            State_Valid = 2,
            State_Lost = 3,
            State_Dead = 4
        };

        // The class's vtable is not named in the symbol map: it is stored by address.
        virtual ~Texture() throw() { *reinterpret_cast<const void* const**>(this) = DAT_142ebb670; }

        TextureManagerLocksPtr pManagerLocks;   // 20
        char unk28[0x10];
        CreateState State;                      // 38
        char unk3c[0x58 - 0x3c];
    };

namespace D3D1x
{
    // src: Scaleform SDK (D3D1x::Texture, reduced)
    class __declspec(novtable) Texture : public Render::Texture
    {
    public:
        struct HWTextureDesc
        {
            char data[0x20];
        };

        virtual ~Texture() throw();
        virtual void ReleaseHWTextures(bool staging = true);

        HWTextureDesc* pTextures;   // 58
        HWTextureDesc Texture0;     // 60
    };
}
}
}

void Render_Texture_BGS_OnTextureDestructed(Scaleform::Render::D3D1x::Texture* apTexture) throw();   // empty

// src: PC_PDB_2019 0x142142e20 (Scaleform SDK)
Scaleform::Render::D3D1x::Texture::~Texture() throw()
{
    *reinterpret_cast<const void* const**>(this) = DAT_142ebb790;
    Render_Texture_BGS_OnTextureDestructed(this);
    Mutex::Locker lock(&pManagerLocks->TextureMutex);

    if (State == State_Valid || State == State_Lost)
    {
        // Texture still in a list, remove it.
        RemoveNode();
        pPrev = 0;
        pNext = 0;
        ReleaseHWTextures();
    }

    if (pTextures != &Texture0 && pTextures)
        Scaleform_Memory_pGlobalHeap->Free(pTextures);
}
}   // namespace f4m_142142e20

// @f4 0x142142f20
// Scaleform::Render::D3D1x::TextureManager::~TextureManager   d3d1x_texture.cpp:659
namespace f4m_142142f30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x30];
    Object2* m48;
    uint8_t pad50[0x70];
    void* mc0;
    uint8_t padc8[0x10];
    unsigned char md8;
    uint8_t padd9[0x17];
    Object4* mf0;
    uint8_t padf8[0xa0];
    void* m198;
    uint8_t pad1a0[0x10];
    void* m1b0;

    void D3D1x_TextureManager_dtor();
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x28];
    unsigned char m40;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object4
{
    int m0;
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eaed10[];
extern unsigned char DAT_142ebb860[];
extern unsigned char DAT_142ebb938[];
void Scaleform_Mutex_DoLock(void*);
void Scaleform_Mutex_Unlock(void*);
void Render_TextureManager_dtor(Object*);
void Render_ImageData_freePlanes(void*);
void D3D1x_TextureManager_Reset(Object*);

void Object::D3D1x_TextureManager_dtor()
{
    m0 = DAT_142ebb860;
    m10 = DAT_142ebb938;
    Object2* value = m48;
    Scaleform_Mutex_DoLock(&value->m40);
    D3D1x_TextureManager_Reset(this);
    m48->m10 = 0;
    Scaleform_Mutex_Unlock(&value->m40);
    Scaleform_Memory_pGlobalHeap->vf12(m1b0);
    Scaleform_Memory_pGlobalHeap->vf12(m198);
    mc0 = DAT_142eaed10;
    Render_ImageData_freePlanes(&md8);
    if (mf0 != 0)
    {
        void* value8 = mf0;
        if (_InterlockedDecrement((long*)&mf0->m0) == 0)
        {
            Scaleform_Memory_pGlobalHeap->vf12(value8);
        }
    }
    Render_TextureManager_dtor(this);
}
}   // namespace f4m_142142f30

// @f4 0x1421430c0
// Scaleform::Render::D3D1x::DepthStencilSurface::`scalar deleting destructor'
namespace f4m_1421430d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
    Object3* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ebb840[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void* D3D1x_DepthStencilSurface_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb840;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf2(apArg2);
    }
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf2();
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421430d0

// @f4 0x1421432b0
// Scaleform::Render::D3D1x::TextureManager::`scalar deleting destructor'
namespace f4m_1421432c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void D3D1x_TextureManager_dtor(void*, int);

void* D3D1x_TextureManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    D3D1x_TextureManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421432c0

// @f4 0x1421432f0
// Scaleform::Render::D3D1x::Texture::ApplyTexture   d3d1x_texture.cpp:389
namespace f4m_142143300 {
namespace Scaleform {
namespace Render {

struct ImageFillMode
{
    unsigned char Fill;
};

class Texture
{
public:
    virtual void ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm);
};

namespace D3D1x {

class DeviceContext
{
public:
    void* vtable;
};

class TextureManagerContext
{
public:
    void* pad00[0x17];
    DeviceContext* pDeviceContext;
    void* padB8[0x21];
    void* SamplerStates[4];
    void* CurrentSamplers[4];
    void* CurrentTextures[4];

    void SetSamplerState(unsigned int stage, unsigned int viewCount, void** views, void* state);
};

class TextureManagerLocks
{
public:
    void* pad00[2];
    TextureManagerContext* pManager;
};

class DeviceContextVTable
{
public:
    void* pad00[8];
    void (*PSSetShaderResources)(void*, unsigned int, unsigned int, void**);
    void* pad48[1];
    void (*PSSetSamplers)(void*, unsigned int, unsigned int, void**);
};

class Texture : public Render::Texture
{
public:
    virtual void ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm);

private:
    struct HWTextureDesc
    {
        void* pad00[2];
        void* pView;
        void* pad18[1];
    };

    unsigned char pad20[0x18];
    TextureManagerLocks* pManagerLocks;
    unsigned char pad28[0x15];
    unsigned char TextureCount;
    unsigned char pad3e[0x1a];
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;

    TextureManagerContext* GetManager() const { return pManagerLocks->pManager; }
};

inline void TextureManagerContext::SetSamplerState(unsigned int stage, unsigned int viewCount, void** views, void* state)
{
    bool loadSamplers = false;
    bool loadTextures = false;
    void* states[16];
    for (unsigned int i = 0; i < viewCount; ++i)
    {
        states[i] = state;
        if (CurrentSamplers[i + stage] != state)
            loadSamplers = true;
        if (CurrentTextures[i + stage] != views[i])
            loadTextures = true;
    }
    if (loadSamplers)
    {
        void* dc = pDeviceContext;
        DeviceContextVTable* vtable = *(DeviceContextVTable**)dc;
        vtable->PSSetSamplers(dc, stage, viewCount, states);
        memcpy(CurrentSamplers + stage, states, viewCount * sizeof(void*));
    }
    if (loadTextures)
    {
        void* dc = pDeviceContext;
        DeviceContextVTable* vtable = *(DeviceContextVTable**)dc;
        vtable->PSSetShaderResources(dc, stage, viewCount, views);
        memcpy(CurrentTextures + stage, views, viewCount * sizeof(void*));
    }
}

// src: PC_PDB_2019 0x142143300
void Texture::ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm)
{
    Render::Texture::ApplyTexture(stageIndex, fm);

    TextureManagerContext* pmanager = GetManager();
    void* sampler = pmanager->SamplerStates[fm.Fill];
    void* views[4];
    for (unsigned int view = 0; view < TextureCount; ++view)
        views[view] = pTextures[view].pView;

    pmanager->SetSamplerState(stageIndex, TextureCount, views, sampler);
}

}
}
}
}   // namespace f4m_142143300

// @f4 0x142143450
// Scaleform::Render::D3D1x::TextureManager::BeginScene   d3d1x_texture.cpp:726
namespace f4m_142143460 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void D3D1x_TextureManager_BeginScene(int64_t argument1)
{
  uint64_t frame48[8];

  *(uint64_t *)(argument1 + 0x1e8) = 0;
  *(uint64_t *)(argument1 + 0x1f0) = 0;
  *(uint64_t *)(argument1 + 0x1f8) = 0;
  *(uint64_t *)(argument1 + 0x200) = 0;
  *(uint64_t *)(argument1 + 0x208) = 0;
  *(uint64_t *)(argument1 + 0x210) = 0;
  *(uint64_t *)(argument1 + 0x218) = 0;
  *(uint64_t *)(argument1 + 0x220) = 0;
  frame48[4] = 0;
  frame48[5] = 0;
  frame48[6] = 0;
  frame48[7] = 0;
  frame48[0] = 0;
  frame48[1] = 0;
  frame48[2] = 0;
  frame48[3] = 0;
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0xb8) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0xb8)), (uint64_t)(0), (uint64_t)(4), (uint64_t)(frame48));
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0xb8) + 0x40)))((uint64_t)(*(int64_t **)(argument1 + 0xb8)), (uint64_t)(0), (uint64_t)(4), (uint64_t)(&frame48[4]));
  return;
}
}   // namespace f4m_142143460

// @f4 0x142143650
// Scaleform::Render::D3D1x::TextureManager::CreateDepthStencilSurface   d3d1x_texture.cpp:940
namespace f4m_142143660 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    uint8_t pad50[0x60];
    void* mb0; // +0xb0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10() throw();
    virtual void vf11();
    virtual void vf9();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(Object*, int, void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
int Render_TextureManager_postCreateDepthStencilSurface(Object*, void*);
void* D3D1x_DepthStencilSurface_ctor(void*, void*, void*);

int32_t D3D1x_TextureManager_CreateDepthStencilSurface(Object* apArg1, void* apArg2)
{
    if (apArg1->mb0 == 0)
    {
        return 0;
    }
    void* __restrict result;
    {
        uint32_t tmp;
        tmp = 0x48;
        result = Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0x48, &tmp);
    }
    void* value3;
    value3 = result;
    if (result)
    {
        value3 = (D3D1x_DepthStencilSurface_ctor(result, apArg1->m48, apArg2));
    }
    return Render_TextureManager_postCreateDepthStencilSurface(apArg1, value3);
}
}   // namespace f4m_142143660

// @f4 0x142143890
// Scaleform::Render::D3D1x::TextureManager::CreateTexture   d3d1x_texture.cpp:895
namespace f4m_1421438a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory
{
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
};

namespace Render {

enum ImageFormat { Image_None };

template <class T>
class Size
{
public:
    T Width, Height;
};

class ImageBase;
class MemoryManager;
class TextureManagerLocks;
struct TextureFormat { char data[0x10]; };

class Texture
{
public:
    char data[0x60];
};

class TextureManager
{
public:
    virtual void Dummy0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager);

    char pad08[0x48 - 0x08];
    TextureManagerLocks* pManagerLocks;     // 0x48
    char pad50[0xb0 - 0x50];

protected:
    const TextureFormat* precreateTexture(ImageFormat format, unsigned use, ImageBase* pimage) throw();
    Texture* postCreateTexture(Texture* ptexture, unsigned use);
};

namespace D3D1x {

struct TextureFormat : public Render::TextureFormat {};

class Texture : public Render::Texture
{
public:
    char data2[0x20];
    Texture(TextureManagerLocks* pmanagerLocks, const TextureFormat* pformat, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage) throw();
};

class TextureManager : public Render::TextureManager
{
public:
    virtual Render::Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager);

    void* pDevice;                          // 0xb0
};

// src: PC_PDB_2019 0x1421438a0
Render::Texture* TextureManager::CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager)
{
    if (!pDevice)
        return 0;
    const Render::TextureFormat* pformat = precreateTexture(format, use, pimage);
    if (!pformat)
        return 0;
    void* memory = Memory::AllocAutoHeap(this, sizeof(Texture), AllocInfo(0x48));
    Texture* ptexture = new (memory) Texture(pManagerLocks, (const TextureFormat*)pformat, mipLevels, size, use, pimage);
    return postCreateTexture(ptexture, use);
}

}
}
}
}   // namespace f4m_1421438a0

// @f4 0x142143b40
// Scaleform::Render::D3D1x::Texture::GetManager   d3d1x_texture.h:98
namespace f4m_142143b50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* D3D1x_Texture_GetManager(Object* apArg1)
{
    return apArg1->m20->m10;
}
}   // namespace f4m_142143b50

// @f4 0x142143bb0
// Scaleform::Render::D3D1x::TextureFormat::GetScanlineCopyFn   d3d1x_texture.h:62
namespace f4m_142143bc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* D3D1x_TextureFormat_GetScanlineCopyFn(Object* apArg1)
{
    return apArg1->m8->m10;
}
}   // namespace f4m_142143bc0

// @f4 0x142143bc0
// Scaleform::Render::D3D1x::TextureFormat::GetScanlineUncopyFn   d3d1x_texture.h:63
namespace f4m_142143bd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* D3D1x_TextureFormat_GetScanlineUncopyFn(Object* apArg1)
{
    return apArg1->m8->m18;
}
}   // namespace f4m_142143bd0

// @f4 0x142143c50
// Scaleform::Render::D3D1x::TextureManager::GetTextureUseCaps   d3d1x_texture.cpp:925
namespace f4m_142143c60 {
namespace Scaleform
{
namespace Render
{
    enum ImageFormat { Image_None = 0 };
namespace D3D1x
{
    class TextureManager
    {
    public:
        virtual unsigned int GetTextureUseCaps(ImageFormat format);
    };

    // src: PC_PDB_2019 0x142143c60
    unsigned int TextureManager::GetTextureUseCaps(ImageFormat format)
    {
        const unsigned int baseFormat = static_cast<unsigned int>(format) & 0xfff;
        unsigned int caps = 0x110;
        if (baseFormat < 50 || baseFormat > 65)
            caps = 0x132;
        typedef const void* (*GetFormat)(TextureManager*, ImageFormat);
        const GetFormat* formatMethods = *reinterpret_cast<const GetFormat* const*>(this);
        const void* textureFormat = formatMethods[18](this, format);
        if (!textureFormat)
            return 0;
        typedef bool (*CanMapFormat)(TextureManager*, const void*);
        const CanMapFormat* mappingMethods = *reinterpret_cast<const CanMapFormat* const*>(this);
        if (mappingMethods[19](this, textureFormat))
            caps |= 0x80;
        return caps;
    }
}
}
}
}   // namespace f4m_142143c60

// @f4 0x142143cc0
// Scaleform::Render::D3D1x::Texture::GetUVGenMatrix   d3d1x_texture.cpp:88
namespace f4m_142143cd0 {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
    {
        M[0][1] = v1_ShX;
        M[0][0] = v0_Sx;
        M[0][2] = 0;
        M[0][3] = v2_Tx;
        M[1][0] = v3_Shy;
        M[1][1] = v4_Sy;
        M[1][2] = 0;
        M[1][3] = v5_Ty;
    }
    T M[2][4];
};

struct ImageSize
{
    unsigned Width, Height;
};

class Texture
{
public:
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat) const;
    enum { TF_Rescale = 1 };
    char pad08[0x30 - 8];
    ImageSize ImgSize;          // 0x30
    char pad38[0x40 - 0x38];
    unsigned char TextureFlags; // 0x40
};

namespace D3D1x {

struct HWTextureDesc
{
    ImageSize Size;
};

class Texture : public Render::Texture
{
public:
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat) const;
    char pad48[0x58 - 0x48];
    HWTextureDesc* pTextures;   // 0x58
};

// src: PC_PDB_2019 0x142143cd0
void Texture::GetUVGenMatrix(Matrix2x4<float>* mat) const
{
    const ImageSize& sz = (TextureFlags & TF_Rescale) ? ImgSize : pTextures[0].Size;
    float sx = 1.0f / (float)sz.Width;
    float sy = 1.0f / (float)sz.Height;
    mat->SetMatrix(sx, 0, 0, 0, sy, 0);
}

}}}
}   // namespace f4m_142143cd0
