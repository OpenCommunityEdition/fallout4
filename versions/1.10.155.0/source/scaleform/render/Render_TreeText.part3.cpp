#include "f4_common.h"
#include <new>
#include <math.h>

// @f4 0x1423f28b0
// Scaleform::Render::TreeText::Filter::InitByDefaultValues   render_treetext.cpp:617
namespace f4m_1423f28c0 {
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::TextFilter vftable (no symbol-map name)
extern const void* const DAT_142ee00a8[];
// 100.0f (no symbol-map name)
extern const float DAT_142c4b7a8;
// 1.0f (no symbol-map name)
extern const float DAT_142c48d60;

namespace Scaleform
{
    typedef unsigned char UByte;

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class SF_NOVTABLE RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}

            T x, y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                UByte Blue, Green, Red, Alpha;
            };

            Color() {}
            Color(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }
            void SetRGBA(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        struct BlurFilterParams
        {
            BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0.0f, 0.0f), Strength(1.0f)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned Mode;
            unsigned Passes;
            float BlurX, BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        namespace Text
        {
            struct SF_NOVTABLE TextFilter : public RefCountBaseNTS<TextFilter, 74>
            {
                __forceinline TextFilter()
                {
                    *reinterpret_cast<const void* const**>(this) = DAT_142ee00a8;
                    SetDefaultShadow();
                }

                void SetDefaultShadow();

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };
        }

        namespace TreeText
        {
            struct Filter
            {
                void InitByDefaultValues();

                unsigned Type;
                union
                {
                    struct
                    {
                        float BlurX, BlurY, Strength;
                    } Blur;
                    struct
                    {
                        float BlurX, BlurY, Strength;
                        unsigned Color;
                        UByte Flags;
                    } Glow;
                    struct
                    {
                        float BlurX, BlurY, Strength;
                        unsigned Color;
                        UByte Flags;
                        float Angle, Distance;
                    } DropShadow;
                };
            };

            // src: PC_PDB_2019 0x1423f28c0
            void Filter::InitByDefaultValues()
            {
                Text::TextFilter tf;
                DropShadow.BlurX = tf.BlurX;
                DropShadow.BlurY = tf.BlurY;
                DropShadow.Strength = tf.BlurStrength * 100.0f;
                DropShadow.Flags = UByte(tf.ShadowFlags | 0x80);
                DropShadow.Color = (tf.ShadowParams.Colors[0].Raw & 0xFFFFFF) | (unsigned(tf.ShadowAlpha) << 24);
                DropShadow.Angle = tf.ShadowAngle / 10.0f;
                DropShadow.Distance = tf.ShadowDistance * 0.05f;
            }
        }
    }
}
}   // namespace f4m_1423f28c0

// @f4 0x1423f2ac0
// Scaleform::Render::TreeText::NodeData::PropagateUp   render_treetext.cpp:47
namespace f4m_1423f2ad0 {
// src: PC_PDB_2019 0x1423f2ad0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (TreeText::NodeData::PropagateUp), in our own words.
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their vtable offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000() = 0;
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
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
    };

    // src: PDB 1.10.155 (class, the reference counted base)
    class RefCountImpl
    {
    public:
        void AddRef();
        void Release();

        unsigned char unknownField000[0x10];
    };

    // src: PDB 1.10.155 (class template, the smart pointer; the operations are forced inline in the library)
    template <class ObjT>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(ObjT& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Rect, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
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

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<T>& rc) { SetRect(rc); }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            const Rect<T>& operator=(const Rect<T>& rc)
            {
                SetRect(rc);
                return *this;
            }

            bool operator!=(const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class template Matrix2x4, the transform entry used here)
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
            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        // src: PDB 1.10.155 (class template Matrix3x4, the transform entry used here)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (enum, the change bits used here)
        enum ChangeBits
        {
            Change_AproxBounds = 0x00000008,
            Change_Shape = 0x00000400,
            Change_TextLayout = Change_Shape
        };

        // src: PDB 1.10.155 (class, the text layout and its builder)
        class TextLayout : public RefCountImpl
        {
        public:
            class Builder
            {
            public:
                Builder(MemoryHeap* heap);
                ~Builder();

                unsigned char unknownField000[0x7f0];
            };

            TextLayout(const Builder& bld);

            const RectF& GetBounds() const { return Bounds; }

            unsigned char unknownField010[0x40];
            RectF Bounds;                           // +0x50
            unsigned char unknownField060[0x60];
        };

        namespace Text
        {
            // src: PDB 1.10.155 (class)
            class DocView
            {
            public:
                enum RTFlags
                {
                    RTFlags_ReformatReq = 0x1,
                    RTFlags_CompleteReformatReq = 0x2
                };

                bool IsReformatReq() const { return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0; }
                void Format();
                void CreateVisibleTextLayout(TextLayout::Builder& builder);

                unsigned char unknownField000[0x14b];
                unsigned char RTFlags;              // +0x14b
            };
        }

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class)
            class EntryData
            {
            public:
                virtual void unknown000();
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual bool PropagateUp(class Entry* entry) const;

                unsigned short Type;                // +0x8
                unsigned short Flags;               // +0xa
            };

            // src: PDB 1.10.155 (class)
            class Entry
            {
            protected:
                EntryData* getWritableData(unsigned changeBits);
            };
        }

        // src: PDB 1.10.155 (class)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (enum, the node flags used here)
            enum NodeFlags
            {
                NF_Visible = 0x0001,
                NF_3D = 0x0200
            };

            // src: PDB 1.10.155 (class)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                Matrix3x4<float> M34;               // +0x10
                unsigned char unknownField040[0x30];    // the state bag and the color transform
                RectF AproxLocalBounds;             // +0x70
                RectF AproxParentBounds;            // +0x80

                bool expandByFilterBounds(RectF* bounds, bool boundsEmpty) const;
                void updateOriginalBoundState(const RectF& bounds);

                bool IsVisible() const { return (Flags & NF_Visible) != 0; }
                bool Is3D() const { return (Flags & NF_3D) != 0; }

                const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
                const Matrix3x4<float>& M3D() const { return M34; }
            };
        };

        // src: PDB 1.10.155 (class)
        class TreeText : public TreeNode
        {
        public:
            enum TextFlagBits
            {
                TextFlags_RebuildLayout = 0x01
            };

            // src: PDB 1.10.155 (class)
            class NodeData : public TreeNode::NodeData
            {
            public:
                virtual bool PropagateUp(ContextImpl::Entry* entry) const;

                Ptr<Text::DocView> pDocView;        // +0x90
                Ptr<TextLayout> pLayout;            // +0x98
                unsigned char TextFlags;            // +0xa0
            };

            NodeData* GetWritableData(unsigned changeBits) { return static_cast<NodeData*>(getWritableData(changeBits)); }
        };

        bool TreeText::NodeData::PropagateUp(ContextImpl::Entry* entry) const
        {
            RectF bounds, parentBounds, orgBounds;

            if (pDocView)
            {
                if (pDocView->IsReformatReq())
                    pDocView->Format();

                if ((TextFlags & TextFlags_RebuildLayout) != 0)
                {
                    TextLayout::Builder bld(Memory::GetGlobalHeap());
                    pDocView->CreateVisibleTextLayout(bld);

                    TreeText* pc = (TreeText*)entry;
                    NodeData* data = pc->GetWritableData(Change_TextLayout);
                    data->pLayout = *new (Memory::AllocAutoHeap(this, sizeof(TextLayout), AllocInfo(74))) TextLayout(bld);
                    data->TextFlags &= ~TextFlags_RebuildLayout;
                }
            }

            if (pLayout)
            {
                bounds = pLayout->GetBounds();

                orgBounds = bounds;
                expandByFilterBounds(&bounds, false);
                if (!Is3D())
                    M2D().EncloseTransform(&parentBounds, bounds);
                else
                    M3D().EncloseTransform(&parentBounds, bounds);
            }

            if ((bounds != AproxLocalBounds) || (parentBounds != bounds))
            {
                TreeText* pc = (TreeText*)entry;
                NodeData* d = pc->GetWritableData(Change_AproxBounds);

                d->AproxLocalBounds = bounds;
                d->AproxParentBounds = parentBounds;
                d->updateOriginalBoundState(orgBounds);
                return IsVisible();
            }
            return false;
        }
    }
}
}   // namespace f4m_1423f2ad0

// @f4 0x1423f3270
// Scaleform::Render::TreeText::SetFilters   render_treetext.cpp:631
namespace f4m_1423f3280 {
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::TextFilter vftable (no symbol-map name)
extern const void* const DAT_142ee00a8[];

namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned __int64 UPInt;
    typedef short SInt16;

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();
        // don't copy the refcount
        void operator=(const RefCountNTSImplCore&) {}

        int RefCount;
    };

    class SF_NOVTABLE RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}
            void SetPoint(T x0, T y0) { x = x0; y = y0; }
            const Point& operator=(const Point& p) { SetPoint(p.x, p.y); return *this; }

            T x, y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                UByte Blue, Green, Red, Alpha;
            };

            Color() {}
            Color(unsigned long raw) { Raw = raw; }
            UByte GetAlpha() const { return Channels.Alpha; }
            Color(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }
            void SetRGBA(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        struct BlurFilterParams
        {
            BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0.0f, 0.0f), Strength(1.0f)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned Mode;
            unsigned Passes;
            float BlurX, BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];

            bool EqualsAll(const BlurFilterParams& other) const;
        };

        namespace Text
        {
            struct SF_NOVTABLE TextFilter : public RefCountBaseNTS<TextFilter, 74>
            {
                __forceinline TextFilter()
                {
                    *reinterpret_cast<const void* const**>(this) = DAT_142ee00a8;
                    SetDefaultShadow();
                }

                void SetDefaultShadow();

                void UpdateShadowOffset()
                {
                    ShadowParams.Offset = Point<float>(cosf(ShadowAngle) * ShadowDistance, sinf(ShadowAngle) * ShadowDistance);
                }

                bool operator==(const TextFilter& f) const
                {
                    return BlurX == f.BlurX && BlurY == f.BlurY && BlurStrength == f.BlurStrength && ShadowParams.EqualsAll(f.ShadowParams) &&
                           ShadowFlags == f.ShadowFlags && ShadowAlpha == f.ShadowAlpha && ShadowAngle == f.ShadowAngle && ShadowDistance == f.ShadowDistance;
                }
                bool operator!=(const TextFilter& f) const { return !(*this == f); }

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };
        }

        namespace Text
        {
            class DocView
            {
            public:
                char Pad[0xe0];
                TextFilter Filter;
            };
        }

        template <class C>
        class Ptr
        {
        public:
            C* operator->() const { return pObject; }
            operator C*() const { return pObject; }

            C* pObject;
        };

        inline float PixelsToTwips(float x) { return x * 20.0f; }

        class ContextImpl
        {
        public:
            class EntryPage;

            class EntryData
            {
            public:
                char Pad[0x90];
            };

            class SnapshotPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                EntryData* pData[1];
            };

            class Entry
            {
            public:
                EntryPage* GetEntryPage() const;
                const EntryData* getReadOnlyDataBase() const;

            protected:
                EntryData* getWritableData(unsigned changeBits);
                void addToPropagateImpl();
                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                Entry* pPropagateNext;
                void* unk30;
            };

            class EntryPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                SnapshotPage* pSnapshotPage;
                void* unk28;
                void* unk30;
                Entry Entries[1];
            };
        };

        inline ContextImpl::EntryPage* ContextImpl::Entry::GetEntryPage() const
        {
            return (EntryPage*)((UPInt)this & ~(UPInt)0xfff);
        }

        struct EntryRef
        {
            EntryRef(ContextImpl::EntryPage* page, unsigned index) : pPage(page), Index(index) {}
            const ContextImpl::EntryData* Get() const;

            ContextImpl::EntryPage* pPage;
            unsigned Index;
        };

        inline const ContextImpl::EntryData* EntryRef::Get() const
        {
            return pPage->pSnapshotPage->pData[Index];
        }

        inline const ContextImpl::EntryData* ContextImpl::Entry::getReadOnlyDataBase() const
        {
            EntryPage* page = GetEntryPage();
            return EntryRef(page, (unsigned)(this - page->Entries)).Get();
        }

        class TreeNode : public ContextImpl::Entry
        {
        };

        class TreeText : public TreeNode
        {
        public:
            enum
            {
                Change_TextLayout = 0x400
            };

            enum FilterType
            {
                Filter_DropShadow = 1,
                Filter_Blur = 2,
                Filter_Glow = 3
            };

            struct Filter
            {
                unsigned Type;
                union
                {
                    struct
                    {
                        float BlurX, BlurY, Strength;
                    } Blur;
                    struct
                    {
                        float BlurX, BlurY, Strength;
                        unsigned Color;
                        UByte Flags;
                    } Glow;
                    struct
                    {
                        float BlurX, BlurY, Strength;
                        unsigned Color;
                        UByte Flags;
                        float Angle, Distance;
                    } DropShadow;
                };
            };

            class NodeData : public ContextImpl::EntryData
            {
            public:
                enum
                {
                    TextFlags_Dirty = 1
                };

                Ptr<Text::DocView> pDocView;
                void* pLayout;
                UByte TextFlags;
            };

            const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(getReadOnlyDataBase()); }
            NodeData* GetWritableData(unsigned changeBits) { return static_cast<NodeData*>(getWritableData(changeBits)); }

            void SetFilters(const Filter* filters, UPInt filtersCnt);
        };

        // src: PC_PDB_2019 0x1423f3280
        void TreeText::SetFilters(const Filter* filters, UPInt filtersCnt)
        {
            const NodeData* pdata = GetReadOnlyData();
            if (pdata->pDocView)
            {
                Text::TextFilter tf;
                for (UPInt i = 0; i < filtersCnt; ++i)
                {
                    switch (filters[i].Type)
                    {
                    case Filter_DropShadow:
                        tf.ShadowFlags = filters[i].DropShadow.Flags;
                        tf.ShadowParams.BlurX = PixelsToTwips(filters[i].DropShadow.BlurX);
                        tf.ShadowParams.BlurY = PixelsToTwips(filters[i].DropShadow.BlurY);
                        tf.ShadowParams.Strength = filters[i].DropShadow.Strength / 100.0f;
                        tf.ShadowAlpha = Color(filters[i].DropShadow.Color).GetAlpha();
                        tf.ShadowAngle = float(filters[i].DropShadow.Angle * 3.14159265358979323846 / 180.0);
                        tf.ShadowDistance = float(SInt16(PixelsToTwips(filters[i].DropShadow.Distance)));
                        tf.ShadowParams.Colors[0] = Color(filters[i].DropShadow.Color);
                        tf.UpdateShadowOffset();
                        break;
                    case Filter_Blur:
                        tf.BlurX = PixelsToTwips(filters[i].Blur.BlurX);
                        tf.BlurY = PixelsToTwips(filters[i].Blur.BlurY);
                        tf.BlurStrength = filters[i].Blur.Strength / 100.0f;
                        break;
                    case Filter_Glow:
                        tf.ShadowFlags = filters[i].Glow.Flags;
                        tf.ShadowParams.BlurX = PixelsToTwips(filters[i].Glow.BlurX);
                        tf.ShadowParams.BlurY = PixelsToTwips(filters[i].Glow.BlurY);
                        tf.ShadowParams.Strength = filters[i].Glow.Strength / 100.0f;
                        tf.ShadowAlpha = Color(filters[i].Glow.Color).GetAlpha();
                        tf.ShadowParams.Colors[0] = Color(filters[i].Glow.Color);
                        tf.ShadowAngle = 0;
                        tf.ShadowDistance = 0;
                        tf.UpdateShadowOffset();
                        break;
                    }
                }
                Text::DocView* pdocView = pdata->pDocView;
                if (pdocView->Filter != tf)
                    pdocView->Filter = tf;
            }
            GetWritableData(Change_TextLayout)->TextFlags |= NodeData::TextFlags_Dirty;
            AddToPropagate();
        }
    }
}
}   // namespace f4m_1423f3280
