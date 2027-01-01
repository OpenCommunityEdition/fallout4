#include "f4_common.h"
#include <stddef.h>

// @f4 0x1421460b0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInter   render_shaderhal.h:109
namespace f4m_1421460c0 {
// src: PC_PDB_2019 0x1421460c0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,
// Scaleform::Render::D3D1x::ShaderInterface>::ShaderHAL(ThreadCommandQueue*)

extern "C" {
extern char DAT_142ebbc70[];
void Render_HAL_ctor(void* self, void* queue);
void D3D1x_ShaderManager_ctor(void* self, void* owner);
}

namespace Scaleform {
namespace Render {
class ThreadCommandQueue {};
namespace D3D1x {
struct PoolOwner {};
struct VertexFormat {};
struct ShaderPair { uint64_t words[5]; };
}
}
}

typedef uint64_t U64;

// src: PC_PDB_2019 0x1421460c0
void* Render_ShaderHAL_ctor(void* self, Scaleform::Render::ThreadCommandQueue* commandQueue)
{
    char* const base = (char*)self;
    Render_HAL_ctor(self, commandQueue);
    *(void**)base = (void*)DAT_142ebbc70;

    Scaleform::Render::D3D1x::ShaderPair* const shader =
        (Scaleform::Render::D3D1x::ShaderPair*)(base + 0x330);
    shader->words[0] = 0;
    shader->words[1] = 0;
    shader->words[2] = 0;
    shader->words[3] = 0;
    shader->words[4] = 0;

    D3D1x_ShaderManager_ctor(base + 0x358, base + 0x30);

    unsigned char* const pb = (unsigned char*)(base + 0x38608);
    *pb = 0;
    memset(base + 0x385e8, *pb, 32);
    memset(base + 0x385c8, 0, 24);
    *(unsigned char*)(base + 0x385e0) = 0;

    *(void**)(base + 0x38610) = self;
    *(U64*)(base + 0x38618) = 0;
    *(U64*)(base + 0x38620) = 0;
    *(U64*)(base + 0x38628) = 0;
    *(U64*)(base + 0x38630) = 0;
    *(U64*)(base + 0x38638) = 0;
    *(U64*)(base + 0x38640) = 0;
    *(U64*)(base + 0x38648) = 0;
    *(U64*)(base + 0x38650) = 0;

    memset(base + 0x38658, 0, 48);
    return self;
}
}   // namespace f4m_1421460c0

// @f4 0x142146300
// Scaleform::Render::BlurFilterState::BlurFilterState   render_filtersle.h:38
namespace f4m_142146310 {
extern "C" void* Render_Color_ctor(void*);
extern "C" void vector_constructor_iterator(void*, size_t, int, void* (*)(void*));

namespace Scaleform { namespace Render {
template<class T> struct Point { T x, y; Point() : x(0), y(0) {} };
struct Color {
    unsigned char Blue, Green, Red, Alpha;
    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        Red = r; Green = g; Blue = b; Alpha = a;
    }
};
struct BlurFilterParams {
    unsigned int Mode, Passes;
    float BlurX, BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];
    BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(), Strength(1.0f) {
        vector_constructor_iterator(Colors, sizeof(Color), 2, Render_Color_ctor);
        Colors[0].SetRGBA(0,0,0,255);
        Colors[1].SetRGBA(0,0,0,0);
    }
};
struct BlurFilterState {
    int MaxTexOps, Passes;
    bool Prims, UsesOriginal;
    BlurFilterParams PassParams[3];
    float SizeX, SizeY;
    int Samples, Quads, SamplesPerQuad;
    const BlurFilterParams* CurPass;
    int BoxTCs, BaseTCs, TotalTCs, VertexAttrs;
    BlurFilterState(int maxTex);
};

// src: PC_PDB_2019 0x142146310
BlurFilterState::BlurFilterState(int maxTex)
    : MaxTexOps(maxTex), Passes(0), Prims(false), UsesOriginal(false) {}
}}
}   // namespace f4m_142146310

// @f4 0x142146580
// Scaleform::Render::D3D1x::HAL::HAL   d3d1x_hal.cpp:55
namespace f4m_142146590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38680];
    void* m38688; // +0x38688
    void* m38690; // +0x38690
    void* m38698; // +0x38698
    void* m386a0; // +0x386a0
    unsigned char m386a8; // +0x386a8
    uint8_t pad386a9[0x21f];
    unsigned char m388c8; // +0x388c8
    uint8_t pad388c9[0xef];
    void* m389b8; // +0x389b8
    int m389c0; // +0x389c0
    uint8_t pad389c4[0x1e4];
    int m38ba8; // +0x38ba8
};

extern unsigned char DAT_142ebbf70[];
extern void* Scaleform_Memory_pGlobalHeap;
void Render_ShaderHAL_ctor(void*, void*, void*);
void D3D1x_RenderSync_ctor(void*);
void D3D1x_MeshCache_ctor(void*, void*, void*);

void* D3D1x_HAL_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    Render_ShaderHAL_ctor(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142ebbf70;
    apArg1->m38688 = 0;
    apArg1->m38690 = 0;
    apArg1->m38698 = 0;
    apArg1->m386a0 = 0;
    D3D1x_MeshCache_ctor(&apArg1->m386a8, Scaleform_Memory_pGlobalHeap, apArg3);
    D3D1x_RenderSync_ctor(&apArg1->m388c8);
    apArg1->m389b8 = 0;
    apArg1->m38ba8 = 0;
    apArg1->m389c0 = 5;
    return apArg1;
}
}   // namespace f4m_142146590

// @f4 0x142146f00
// Scaleform::Render::RenderSync::RenderSync   render_sync.h:184
namespace f4m_142146f10 {
// Scaleform::Render::RenderSync vftable
extern const void* const DAT_142ebba00[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH
    {
    public:
        struct Page;

        ListAllocLH() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH_POD
    {
    public:
        struct Page;

        ListAllocLH_POD() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    namespace Render
    {
        class FenceFrame;
        class FenceImpl;
        class Fence;

        // The game's Render::RenderSync vftable (DAT_142ebba00) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7RenderSync.
        class __declspec(novtable) RenderSync : public RefCountBase<RenderSync, 2>
        {
        public:
            RenderSync();

            List<FenceFrame, FenceFrame> FenceFrames;
            ListAllocLH<FenceFrame, 127, 2> FenceFrameAlloc;
            ListAllocLH_POD<FenceImpl, 127, 2> FenceImplAlloc;
            ListAllocLH<Fence, 127, 2> FenceAlloc;
            unsigned __int64 NextFenceID;
            unsigned int OutstandingFrames;
            bool WithinFrame;
        };

    }

    // The RenderSync vftable is stored by hand right after the base subobject is built,
    // where the compiler would store the real one (before the members are initialized).
    template <>
    inline RefCountBase<Render::RenderSync, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ebba00;
    }

    namespace Render
    {
        // src: PC_PDB_2019 0x142146f10
        RenderSync::RenderSync() : NextFenceID(0), OutstandingFrames(0), WithinFrame(false)
        {
        }
    }
}
}   // namespace f4m_142146f10

// @f4 0x142146f90
// Scaleform::Render::RenderTarget::RenderTarget   render_buffer.h:161
namespace f4m_142146fa0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142146fa0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ebb990[];
extern uint8_t DAT_142ebb9a8[];

struct Vol142146fa0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Render_RenderTarget_ctor(uint8_t* a0, uint64_t a1, uint32_t a2, uint8_t* a3)
{
    uint32_t t0;
    uint32_t t1;
    *(uint32_t*)(a0 + 0x10) = a2;
    *(uint64_t*)(a0 + 0x18) = a1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol142146fa0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ebb990;
    t0 = *(uint32_t*)(a3 + 0x4);
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)(a3);
    ((uint32_t*)(a0 + 0x2c))[0] = t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ebb9a8;
    t1 = *(uint32_t*)(a3 + 0x4);
    ((uint32_t*)(a0 + 0x38))[0] = *(uint32_t*)(a3);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x3c) = t1;
    return (uint64_t)a0;
}
}   // namespace f4m_142146fa0
