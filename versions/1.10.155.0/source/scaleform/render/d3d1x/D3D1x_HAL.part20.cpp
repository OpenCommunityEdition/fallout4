#include "f4_common.h"
#include <intrin.h>

// @f4 0x14214e400
// Scaleform::Render::D3D1x::HAL::PopRenderTarget   d3d1x_hal.cpp:878
namespace f4m_14214e410 {
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

struct ID3D11DepthStencilView
{
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11DeviceContext
{
    virtual void pad00() = 0;
    virtual void pad01() = 0;
    virtual void pad02() = 0;
    virtual void pad03() = 0;
    virtual void pad04() = 0;
    virtual void pad05() = 0;
    virtual void pad06() = 0;
    virtual void pad07() = 0;
    virtual void pad08() = 0;
    virtual void pad09() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual void pad12() = 0;
    virtual void pad13() = 0;
    virtual void pad14() = 0;
    virtual void pad15() = 0;
    virtual void pad16() = 0;
    virtual void pad17() = 0;
    virtual void pad18() = 0;
    virtual void pad19() = 0;
    virtual void pad20() = 0;
    virtual void pad21() = 0;
    virtual void pad22() = 0;
    virtual void pad23() = 0;
    virtual void pad24() = 0;
    virtual void pad25() = 0;
    virtual void pad26() = 0;
    virtual void pad27() = 0;
    virtual void pad28() = 0;
    virtual void pad29() = 0;
    virtual void pad30() = 0;
    virtual void pad31() = 0;
    virtual void pad32() = 0;
    virtual void OMSetRenderTargets(unsigned int NumViews, ID3D11RenderTargetView* const* ppRenderTargetViews, ID3D11DepthStencilView* pDepthStencilView) = 0;
};

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void pad00() = 0;
        virtual void pad01() = 0;
        virtual void pad02() = 0;
        virtual void pad03() = 0;
        virtual void pad04() = 0;
        virtual void pad05() = 0;
        virtual void pad06() = 0;
        virtual void pad07() = 0;
        virtual void pad08() = 0;
        virtual void pad09() = 0;
        virtual void pad10() = 0;
        virtual void pad11() = 0;
        virtual void Free(void* ptr) = 0;
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            DataDesc* pdesc = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
            if (_InterlockedDecrement(&pdesc->RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(pdesc);
            }
        }
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        const Ptr<C>& operator=(C* psrc)
        {
            if (psrc) psrc->AddRef();
            if (pObject) pObject->Release();
            pObject = psrc;
            return *this;
        }
    };

    template <class T, int SID = 2>
    struct AllocatorLH
    {
    };

    template <int MinCapacity = 0, int Granularity = 8, bool NeverShrink = false>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T>
    struct ConstructorMov
    {
        static void ConstructArray(void* p, size_t count);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
            {
                ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
            }
        }
    };

    namespace Render
    {
        template <class T>
        struct Rect
        {
            T x1;
            T y1;
            T x2;
            T y2;

            void SetRect(T _x1, T _y1, T _x2, T _y2)
            {
                x1 = _x1;
                y1 = _y1;
                x2 = _x2;
                y2 = _y2;
            }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        struct Viewport
        {
            int BufferWidth;
            int BufferHeight;
            int Left;
            int Top;
            int Width;
            int Height;
            int ScissorLeft;
            int ScissorTop;
            int ScissorWidth;
            int ScissorHeight;
            int Flags;
        };

        enum EventType
        {
            Event_RenderTarget = 11
        };

        class RenderEvent
        {
        public:
            virtual void pad0() = 0;
            virtual void pad1() = 0;
            virtual void Begin(String eventName) = 0;
            virtual void End() = 0;
        };

        class ScopedRenderEvent
        {
        public:
            RenderEvent& Event;

            ScopedRenderEvent(RenderEvent& event, String eventName = 0, bool begin = true)
                : Event(event)
            {
                if (begin)
                {
                    Event.Begin(eventName);
                }
            }

            ~ScopedRenderEvent()
            {
                Event.End();
            }
        };

        class DepthStencilBuffer
        {
        public:
            virtual void pad0() = 0;
            virtual void AddRef() = 0;
            virtual void Release() = 0;
        };

        struct RenderTargetData
        {
            uint8_t pad00[0x10];
            Ptr<DepthStencilBuffer> pDepthStencilBuffer;
            uint8_t pad18[0x08];
            ID3D11RenderTargetView* pRenderSurface;
            ID3D11DepthStencilView* pDSSurface;
        };

        enum RenderBufferType
        {
            RBuffer_Temporary = 3
        };

        class RenderTarget
        {
        public:
            uint8_t pad00[0x10];
            RenderBufferType Type;
            uint8_t pad14[0x0c];
            RenderTargetData* pRenderTargetData;

            RenderBufferType GetType() const { return Type; }
            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
        };

        class MatrixState
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4();
            virtual void v5();
            virtual void CopyFrom(MatrixState* state);
            uint8_t data[0x2b8];
        };

        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InRenderTarget = 0x10,
                HS_ViewValid = 0x20
            };

            enum PopRenderTargetFlags
            {
                PRT_NoSet = 0x04
            };

            struct RenderTargetEntry
            {
                Ptr<RenderTarget> pRenderTarget;
                uint8_t pad08[0x08];
                MatrixState OldMatrixState;
                Rect<int> OldViewRect;
                Viewport OldViewport;
                uint32_t pad30c;
            };

            struct Stats
            {
                uint32_t RTChanges;
            };

            typedef ArrayData<RenderTargetEntry, AllocatorLH<RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> > RenderTargetStackData;

            struct RenderTargetStackType
            {
                RenderTargetStackData Data;

                size_t GetSize() const { return Data.Size; }
                RenderTargetEntry& Back() { return Data.Data[Data.Size - 1]; }
                void PopBack() { Data.Resize(Data.Size - 1); }
            };

            virtual void pad00() = 0;
            virtual void pad01() = 0;
            virtual void pad02() = 0;
            virtual void pad03() = 0;
            virtual void pad04() = 0;
            virtual void pad05() = 0;
            virtual void pad06() = 0;
            virtual void pad07() = 0;
            virtual void pad08() = 0;
            virtual void pad09() = 0;
            virtual void pad10() = 0;
            virtual void pad11() = 0;
            virtual void pad12() = 0;
            virtual void pad13() = 0;
            virtual void pad14() = 0;
            virtual void pad15() = 0;
            virtual void pad16() = 0;
            virtual void updateViewport() = 0;
            virtual void pad18() = 0;
            virtual void pad19() = 0;
            virtual void pad20() = 0;
            virtual void pad21() = 0;
            virtual void pad22() = 0;
            virtual void pad23() = 0;
            virtual void pad24() = 0;
            virtual void pad25() = 0;
            virtual void pad26() = 0;
            virtual void pad27() = 0;
            virtual void pad28() = 0;
            virtual void pad29() = 0;
            virtual void pad30() = 0;
            virtual void pad31() = 0;
            virtual void pad32() = 0;
            virtual void pad33() = 0;
            virtual void pad34() = 0;
            virtual void pad35() = 0;
            virtual void pad36() = 0;
            virtual void pad37() = 0;
            virtual void pad38() = 0;
            virtual void pad39() = 0;
            virtual void pad40() = 0;
            virtual void pad41() = 0;
            virtual void pad42() = 0;
            virtual void pad43() = 0;
            virtual void pad44() = 0;
            virtual void pad45() = 0;
            virtual void pad46() = 0;
            virtual void pad47() = 0;
            virtual void pad48() = 0;
            virtual void pad49() = 0;
            virtual void pad50() = 0;
            virtual void pad51() = 0;
            virtual void pad52() = 0;
            virtual void pad53() = 0;
            virtual void pad54() = 0;
            virtual void pad55() = 0;
            virtual void pad56() = 0;
            virtual void pad57() = 0;
            virtual void pad58() = 0;
            virtual void pad59() = 0;
            virtual RenderEvent& GetEvent(EventType eventType) = 0;
            virtual void PopRenderTarget(unsigned int flags) = 0;

            uint8_t _pad08[0x08];
            unsigned int HALState;
            uint8_t _pad14[0x14];
            Ptr<MatrixState> Matrices;
            uint8_t _pad30[0x28];
            Stats AccumulatedStats;
            uint8_t _pad5c[0x21c];
            RenderTargetStackType RenderTargetStack;
            uint8_t _pad290[0x60];
            Viewport VP;
            Rect<int> ViewRect;
        };

        namespace D3D1x
        {
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned int stage, unsigned int viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);
            };

            class HAL : public Render::HAL
            {
            public:
                uint8_t pad330[0x38360];
                ID3D11DeviceContext* pDeviceContext;
                uint8_t pad38698[0x320];
                Ptr<TextureManager> pTextureManager;

                virtual void PopRenderTarget(unsigned int flags);
            };
        }
    }
}

// src: PC_PDB_2019 0x14214e410
void Scaleform::Render::D3D1x::HAL::PopRenderTarget(unsigned int flags)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_RenderTarget), 0, false);

    RenderTargetEntry& entry = RenderTargetStack.Back();
    if (entry.pRenderTarget->GetType() == RBuffer_Temporary)
    {
        RenderTargetData* prtd = entry.pRenderTarget->GetRenderTargetData();
        if (prtd->pDSSurface)
        {
            prtd->pDSSurface->Release();
            prtd->pDSSurface = 0;
        }
        prtd->pDepthStencilBuffer = 0;
    }

    Matrices->CopyFrom(&entry.OldMatrixState);
    ViewRect = entry.OldViewRect;
    VP = entry.OldViewport;

    RenderTargetStack.PopBack();

    ID3D11DepthStencilView* pds = 0;
    RenderTargetData* prtd = 0;
    if (RenderTargetStack.GetSize() > 0)
    {
        RenderTargetEntry& back = RenderTargetStack.Back();
        prtd = back.pRenderTarget->GetRenderTargetData();
        pds = prtd->pDSSurface;
    }

    if (RenderTargetStack.GetSize() == 1)
    {
        HALState &= ~HS_InRenderTarget;
    }

    ID3D11ShaderResourceView* clearViews[2];
    memset(clearViews, 0, sizeof(clearViews));
    pTextureManager->SetSamplerState(0, 2, clearViews, 0);

    if ((flags & PRT_NoSet) == 0)
    {
        pDeviceContext->OMSetRenderTargets(1, &prtd->pRenderSurface, pds);
        ++AccumulatedStats.RTChanges;
        HALState |= HS_ViewValid;
        updateViewport();
    }
}
}   // namespace f4m_14214e410

// @f4 0x1421544b0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::drawMaskClearRectangles   render_shaderhal.h:1112
namespace f4m_1421544c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h, ShaderHAL::drawMaskClearRectangles (D3D1x instantiation)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Shader.h (ShaderInterfaceBase::BeginPrimitive/SetUniform/SetUniform0), Render_Color.h (GetRGBAFloat)
// src: PC_PDB_2019 0x1421544c0


namespace Scaleform {

typedef size_t UPInt;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0_heap;

struct StringData { UPInt Size; long RefCount; };

class String {
public:
    UPInt HData;
    String(const char* s);
    String(const String& s);
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0_heap->Free(d);
    }
};

namespace Render {

typedef unsigned char UByte;
typedef unsigned int UInt32;

struct Color {
    UByte Blue, Green, Red, Alpha;
    Color(UInt32 c) { *(UInt32*)this = c; }
    Color(const Color& c) { *(UInt32*)this = *(const UInt32*)&c; }
    UByte GetRed() const { return Red; }
    UByte GetGreen() const { return Green; }
    UByte GetBlue() const { return Blue; }
    UByte GetAlpha() const { return Alpha; }
    void GetRGBFloat(float* pr, float* pg, float* pb) const
    {
        *pr = GetRed()   == 0 ? 0 : GetRed()   / float(255);
        *pg = GetGreen() == 0 ? 0 : GetGreen() / float(255);
        *pb = GetBlue()  == 0 ? 0 : GetBlue()  / float(255);
    }
    void GetAlphaFloat(float* pa) const { *pa = GetAlpha() == 0 ? 0 : GetAlpha() / float(255); }
    void GetRGBAFloat(float* pr, float* pg, float* pb, float* pa) const
    {
        GetRGBFloat(pr, pg, pb);
        GetAlphaFloat(pa);
    }
    void GetRGBAFloat(float* prgba) const { GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]); }
};

struct Matrix2F { float M[2][4]; };

class RenderEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual void Begin(String eventName);
    virtual void End();
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName) : EventObj(evt) { EventObj.Begin(eventName); }
    ~ScopedRenderEvent() { EventObj.End(); }
private:
    RenderEvent& EventObj;
};

class ProfileModifier {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual Color GetClearColor(Color c) const;
    unsigned FillFlags;
};

namespace D3D1x {

struct UniformVar {
    short         Location;
    short         ShadowOffset;
    unsigned char ElementSize;
    short         Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

struct BatchVar {
    signed char   Array;
    signed char   Offset;
    unsigned char Size;
};

struct VertexShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct FragShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct VertexFormat;

struct ShaderPair {
    const void*             pVS;
    const VertexShaderDesc* pVDesc;
    const void*             pFS;
    const FragShaderDesc*   pFDesc;
    const VertexFormat*     pVFormat;
    const ShaderPair* operator->() const { return this; }
};

enum { SU_cxmul = 5, SU_mvp = 12, SU_Count = 25, SU_TotalSize = 1088 };

class ShaderInterface {
public:
    float      UniformData[SU_TotalSize];
    bool       UniformSet[SU_Count];
    void*      Textures[4];
    bool       PrimitiveOpen;
    void*      pHal;
    ShaderPair CurShaders;
    void*      pLastVS;
    void*      pLastFS;
    void*      pLastDecl;

    bool D3D1x_ShaderInterface_SetStaticShader(unsigned shader, const VertexFormat* pvf);
    void D3D1x_ShaderInterface_Finish(unsigned meshCount);
    void Render_ShaderInterfaceBase_SetUniform(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }

    void SetUniform0(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
                   sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        if (sd->pFDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
                   sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        UniformSet[var] = 1;
    }

    void SetUniformInline(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pVDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pVDesc->Uniforms[bvar].BatchSize + sd->pVDesc->BatchUniforms[var].Offset + index);
        }
        else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pFDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pFDesc->Uniforms[bvar].BatchSize + sd->pFDesc->BatchUniforms[var].Offset + index);
        }
        else
            SetUniform0(sd, var, v, n, index, batch);
    }
};

class ShaderHAL {
public:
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual RenderEvent& GetEvent(unsigned e);
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void setBatchUnitSquareVertexStream();
    virtual void setBatchUnitSquareVertexStreamPerDraw();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void drawPrimitive(unsigned indexCount, unsigned meshCount);
    char pad0[0x30 - 8];
    ProfileModifier Profiler;
    char pad1[0x374c8 - 0x30 - sizeof(ProfileModifier)];
    ShaderInterface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];

    void drawMaskClearRectangles(const Matrix2F* matrices, UPInt count);
};

void ShaderHAL::drawMaskClearRectangles(const Matrix2F* matrices, UPInt count)
{
    ScopedRenderEvent GPUEvent(GetEvent(8), "HAL::drawMaskClearRectangles");

    ShaderInterface* psi = &ShaderData;
    psi->D3D1x_ShaderInterface_SetStaticShader(0x20002, MappedXY16iAlphaSolid[1]);
    psi->BeginPrimitive();
    const ShaderPair& pso = psi->CurShaders;
    unsigned drawRangeCount = 0;

    setBatchUnitSquareVertexStream();

    for (UPInt i = 0; i < count; i += (UPInt)drawRangeCount)
    {
        drawRangeCount = ((unsigned)count < 24u) ? (unsigned)count : 24u;

        if (i != 0)
            ShaderData.BeginPrimitive();

        for (unsigned j = 0; j < drawRangeCount; j++)
        {
            ShaderData.Render_ShaderInterfaceBase_SetUniform(pso, SU_mvp, &matrices[i + j].M[0][0], 8, 0, j);

            float colorf[4];
            Color c = Profiler.GetClearColor(0xFF00007F);
            c.GetRGBAFloat(colorf);
            ShaderData.SetUniformInline(pso, SU_cxmul, colorf, 4);
        }
        ShaderData.D3D1x_ShaderInterface_Finish(drawRangeCount);
        setBatchUnitSquareVertexStreamPerDraw();
        drawPrimitive(drawRangeCount * 6, drawRangeCount);
    }
}

}}}
}   // namespace f4m_1421544c0
