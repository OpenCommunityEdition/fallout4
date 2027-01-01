#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1423342c0
// Scaleform::Render::HAL::PushFilters   render_hal.cpp:1247
namespace f4m_1423342d0 {
// src: PC_PDB_2019 0x1423342d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String: the constructor from a C string stays in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class RefCountVImpl: the same count with virtual AddRef and Release at slots 0x008 and 0x010)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference, assigned from a reference it keeps that one)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        Ptr& operator=(T& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct templates ArrayData, ArrayDataBase, ArrayConstPolicy and class template ArrayBase: only what the filter stack needs)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        void PushBack(const ValueType& val)
        {
            Data.ResizeNoConstruct(this, Data.Size + 1);
            new (&Data.Data[Data.Size - 1]) ValueType(val);
        }

        DataT Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the positions of the events)
        enum EventType
        {
            Event_Filter = 12
        };

        // src: PDB 1.10.155 (class RenderEvent: Begin at slot 2, the event name travels as a String)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class template Rect, written after the Scaleform GFx 4.3 source: the corners sit in a data base whose float form is 16-byte aligned)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect(T left, T top, T right, T bottom) { x1 = left; y1 = top; x2 = right; y2 = bottom; }
        };

        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) {}
            template <class OtherT>
            operator Size<OtherT>() const { return Size<OtherT>((OtherT)Width, (OtherT)Height); }

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned; only the scale and translation accessors are used here)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            T& Sx() { return M[0][0]; }
            T& Sy() { return M[1][1]; }
            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }
            const T& Sx() const { return M[0][0]; }
            const T& Sy() const { return M[1][1]; }
            const T& Tx() const { return M[0][3]; }
            const T& Ty() const { return M[1][3]; }
        };

        // src: PDB 1.10.155 (enum BlendMode, the one mode used here)
        enum BlendMode
        {
            Blend_Normal = 1
        };

        // src: PDB 1.10.155 (class Color: the raw value; the copy constructor is user-declared)
        class Color
        {
        public:
            Color() : Raw(0) {}
            Color(unsigned long c) : Raw(c) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (class RenderBuffer: a RefCountVImpl)
        class RenderBuffer : public RefCountVImpl
        {
        public:
            unsigned char unknown010[0x18];
        };

        // src: PDB 1.10.155 (class RenderTarget: a RenderBuffer; the buffer size sits at +0x28)
        class RenderTarget : public RenderBuffer
        {
        public:
            ImageSize BufferSize;
        };

        // src: PDB 1.10.155 (class RenderQueueProcessor: the filter emit mode sits at +0x30)
        class RenderQueueProcessor
        {
        public:
            enum QueueProcessFilter
            {
                QPF_All = 0,
                QPF_CacheableOnly = 1
            };

            void SetQueueEmitFilter(QueueProcessFilter mode) { EmitFilter = mode; }

            unsigned char unknown000[0x30];
            QueueProcessFilter EmitFilter;
        };

        // src: PDB 1.10.155 (class RenderQueueItem::Interface: the polymorphic interface a queued primitive offers; only its vptr matters here)
        class RenderQueueItem
        {
        public:
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        // src: PDB 1.10.155 (class MatrixState: GetFullViewportMatrix is the virtual at slot 1)
        class MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            virtual Matrix2x4<float>& GetFullViewportMatrix(const Size<int>& viewport);
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl::DataHeader, EntryHandle and the element size table: the 2D matrix follows the header at a table offset)
        namespace MatrixPoolImpl
        {
            struct DataHeader
            {
                void* pHandle;
                unsigned long RefCount;
                short DataPageOffset;
                unsigned char UnitSize;
                unsigned char Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            struct ElementsInfo
            {
                unsigned char Offsets[5];
            };

            extern const ElementsInfo DAT_143872fd4[16];

            class HMatrix
            {
            public:
                const Matrix2x4<float>& GetMatrix2D() const
                {
                    const DataHeader* h = pHandle->pHeader;
                    return *(const Matrix2x4<float>*)((const char*)(h + 1) + (DAT_143872fd4[h->Format & 0xf].Offsets[0] << 4));
                }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (class CacheablePrimitive: the cache state, the area matrices and the mask flag)
        class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItem::Interface
        {
        public:
            enum CacheState
            {
                Cache_Uncached,
                Cache_PreTarget,
                Cache_Target
            };

            CacheState GetCacheState() const { return Caching; }
            bool GetMaskPresent() const { return MaskPresent; }
            const MatrixPoolImpl::HMatrix& GetAreaMatrix() const { return PrimitiveArea.Data.Data[0]; }

            CacheState Caching;                         // +0x18
            unsigned char gap01c[0x14];
            ArrayBase<ArrayDataBase<MatrixPoolImpl::HMatrix, AllocatorLH<MatrixPoolImpl::HMatrix, 2>, ArrayConstPolicy<0, 8, false> > > PrimitiveArea;  // +0x30
            bool MaskPresent;                           // +0x48
        };

        // src: PDB 1.10.155 (class FilterPrimitive: the cacheable primitive plus its filter set)
        class FilterPrimitive : public CacheablePrimitive
        {
        public:
            virtual ~FilterPrimitive();

            unsigned char gap049[0x0f];
        };

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x00008,
                HS_DrawingFilter = 0x00080,
                HS_InCachedFilter = 0x00100,
                HS_InCachedTarget = 0x00300
            };

            enum DepthStencilMode
            {
                DepthStencil_Disabled = 1,
                DepthStencil_StencilClear = 2,
                DepthStencil_DepthWrite = 6
            };

            enum RasterModeType
            {
                RasterMode_Solid = 0
            };

            struct FilterStackEntry
            {
                Ptr<FilterPrimitive> pPrimitive;
                Ptr<RenderTarget> pRenderTarget;
            };

            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
            virtual void unknown0b8();
            virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = Color(0)) = 0;
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual RenderQueueProcessor& GetRQProcessor();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual bool shouldRenderFilters(const FilterPrimitive* prim) const;
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void applyDepthStencilMode(DepthStencilMode mode, unsigned stencilRef) = 0;
            virtual bool checkDepthStencilBufferCaps() = 0;
            virtual void drawMaskClearRectangles(const Matrix2x4<float>* matrices, size_t count) = 0;
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void applyRasterModeImpl(RasterModeType mode) = 0;

            void applyBlendMode(BlendMode mode, bool sfmode, bool forceAc);
            void PushFilters(FilterPrimitive* prim);

            unsigned HALState;                          // +0x10
            unsigned char gap014[0x14];
            Ptr<MatrixState> Matrices;                  // +0x28
            unsigned char gap030[0x201];
            bool StencilAvailable;                      // +0x231
            unsigned char gap232;
            bool DepthBufferAvailable;                  // +0x233
            unsigned char gap234[0x3c];
            unsigned MaskStackTop;                      // +0x270
            unsigned char gap274[0x1c];
            ArrayBase<ArrayDataBase<FilterStackEntry, AllocatorLH<FilterStackEntry, 2>, ArrayConstPolicy<0, 8, true> > > FilterStack;   // +0x290
            int CacheableIndex;                         // +0x2a8
        };

        void HAL::PushFilters(FilterPrimitive* prim)
        {
            if (!(HALState & HS_InDisplay))
                return;

            FilterStackEntry e = {prim, 0};

            if (!shouldRenderFilters(prim))
            {
                FilterStack.PushBack(e);
                return;
            }

            if (HALState & HS_InCachedTarget)
            {
                FilterStack.PushBack(e);
                return;
            }

            GetEvent(Event_Filter).Begin(__FUNCTION__);

            if (MaskStackTop != 0 && !prim->GetMaskPresent() && prim->GetCacheState() != CacheablePrimitive::Cache_Target)
                applyDepthStencilMode(DepthStencil_Disabled, MaskStackTop);

            applyRasterModeImpl(RasterMode_Solid);

            HALState |= HS_DrawingFilter;

            if (prim->GetCacheState() == CacheablePrimitive::Cache_Uncached)
            {
                const Matrix2x4<float>& m = e.pPrimitive->GetAreaMatrix().GetMatrix2D();
                e.pRenderTarget = *CreateTempRenderTarget(ImageSize((unsigned long)m.Sx(), (unsigned long)m.Sy()), prim->GetMaskPresent());
                Rect<float> frameRect(m.Tx(), m.Ty(), m.Tx() + m.Sx(), m.Ty() + m.Sy());
                PushRenderTarget(frameRect, e.pRenderTarget);
                applyBlendMode(Blend_Normal, false, true);

                if (prim->GetMaskPresent() && checkDepthStencilBufferCaps())
                {
                    if (StencilAvailable)
                        applyDepthStencilMode(DepthStencil_StencilClear, MaskStackTop);
                    else if (DepthBufferAvailable)
                        applyDepthStencilMode(DepthStencil_DepthWrite, MaskStackTop);

                    const Matrix2x4<float>& viewMtx = Matrices->GetFullViewportMatrix(e.pRenderTarget->BufferSize);
                    drawMaskClearRectangles(&viewMtx, 1);

                    applyDepthStencilMode(DepthStencil_Disabled, MaskStackTop);
                }
            }
            else
            {
                HALState |= HS_InCachedFilter;
                CacheableIndex = (int)FilterStack.GetSize();
                GetRQProcessor().SetQueueEmitFilter(RenderQueueProcessor::QPF_CacheableOnly);
            }
            FilterStack.PushBack(e);
        }
    }
}
}   // namespace f4m_1423342d0

// @f4 0x142335e40
// Scaleform::Render::HAL::beginDisplay   render_hal.cpp:502
namespace f4m_142335e50 {
namespace Scaleform
{
class String
{
public:
    void* pData;
    String(const char* pdata);
    String(const String& src);
    ~String();
};

namespace Render
{
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(T a, T b, T c, T d) { this->x1 = a; this->y1 = b; this->x2 = c; this->y2 = d; }
};

struct Color
{
    union
    {
        uint32_t Raw;
        struct
        {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };

    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    Color(uint32_t c) { Raw = c; }
    uint8_t GetAlpha() const { return Channels.Alpha; }
};

class Viewport
{
public:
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
    uint32_t Flags;

    Viewport() {}

    template <class T>
    bool GetClippedRect(Rect<T>* prect, bool orient = false) const;
};

template <class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
    void RemoveNode() { pPrev->pNext = pNext; pNext->pPrev = pPrev; }
};

class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
    Color BackgroundColor;
    Viewport VP;
};

enum BlendMode
{
    Blend_None = 0
};

class MatrixState
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual Viewport GetViewport(const Viewport& vp) const = 0;
};

enum EventType
{
    Event_BeginDisplay = 4
};

class RenderEvent
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Begin(String name) = 0;
};

class HAL
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void beginScene();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void clearSolidRectangle(const Rect<int>& r, Color color, bool blend);
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual RenderEvent& GetEvent(EventType eventType);
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();

    uint8_t pad08[0x08];
    uint32_t HALState;
    uint8_t pad14[0x14];
    MatrixState* Matrices;
    uint8_t pad30[0x1F0];
    struct HALBlendState
    {
        BlendMode Mode;
        bool SourceAc;
        bool ForceAc;
    };
    HALBlendState CurrentBlendState;
    uint8_t pad228[0x88];
    struct ListAllocBase
    {
        struct NodeType { NodeType* pNext; };
        uint8_t pad00[0x18];
        NodeType* FirstEmptySlot;
        void Free(BeginDisplayData* ptr)
        {
            ((NodeType*)ptr)->pNext = FirstEmptySlot;
            FirstEmptySlot = (NodeType*)ptr;
        }
    };
    ListAllocBase BeginDisplayDataList;
    uint8_t pad2D0[0x20];
    Viewport VP;
    Rect<int> ViewRect;

    void applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
    void applyBlendMode(const HALBlendState& state)
    {
        applyBlendMode(state.Mode, state.SourceAc, state.ForceAc);
    }
    virtual void beginDisplay(BeginDisplayData* data);
};

// src: PC_PDB_2019 0x142335e50
void HAL::beginDisplay(BeginDisplayData* data)
{
    if (!(HALState & 2))
        return;
    GetEvent(Event_BeginDisplay).Begin("Scaleform::Render::HAL::beginDisplay");
    HALState |= 8;

    Color backgroundColor(data->BackgroundColor);
    BeginDisplayDataList.Free(data);

    if (!(HALState & 4))
    {
        beginScene();
        HALState |= 0x400;
    }

    applyBlendMode(CurrentBlendState);
        unk290();

        const Viewport& vp = data->VP;
    VP = Matrices->GetViewport(vp);
        if (VP.GetClippedRect(&ViewRect, false))
            HALState |= 0x20;
        else
            HALState &= ~0x20;

        unk88();

        if (backgroundColor.GetAlpha() > 0 && !(vp.Flags & 0x200))
        {
            clearSolidRectangle(Rect<int>(0, 0, vp.Width, vp.Height), backgroundColor, true);
        }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142335e50
