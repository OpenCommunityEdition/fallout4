#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <windows.h>
#include <math.h>

// @f4 0x142330410
// Scaleform::Render::HAL::HAL   render_hal.cpp:333
namespace f4m_142330420 {
extern const char DAT_142d274a0;
extern const char DAT_142eeb1b0;
extern const char DAT_142ebbaf0;
extern const char DAT_142ebba80;

namespace Scaleform {

class MemoryHeap;
void Link_RenderStats(); // src: PC_PDB_2019 0x14243e410

// src: reasoned layout of the reference-counted base
struct RefCountImplCore {
    RefCountImplCore(const void* derivedTable) : VTable(&DAT_142d274a0)
    {
        static_cast<AtomicCounter&>(RefCount) = 1;
        VTable = derivedTable;
    }

private:
    typedef volatile int AtomicCounter;

    const void* VTable;
    int RefCount;
};

// src: reasoned layout of the intrusive list and its sentinel
template <class T>
struct ListNode {
    T* Prev;
    T* Next;
};

template <class T>
struct List {
    ListNode<T> Root;

    List()
    {
        T* sentinel = static_cast<T*>(&Root);
        Root.Prev = sentinel;
        Root.Next = sentinel;
    }
};

// src: reasoned layout of the local-heap array
template <class T>
struct ArrayLH {
    T* Data;
    size_t Size;
    size_t Capacity;

    ArrayLH() : Data(0), Size(0), Capacity(0) {}
};

// src: reasoned layout of the paged display-data allocator
template <class T, unsigned PageSize>
struct ListAllocLH_POD {
    struct Page;
    Page* Pages;
    T* FreeItems;
    unsigned NumElementsInPage;
    Page* LastPage;
    Page** NextPage;

    ListAllocLH_POD()
        : Pages(0), FreeItems(0), NumElementsInPage(PageSize), LastPage(0), NextPage(&Pages)
    {}
};

namespace Render {

class HAL;
class MatrixState;
class RenderBufferManager;
class ThreadCommandQueue;
struct BeginDisplayData;
struct RenderQueueItem;

// src: PC_PDB_2019 0x142330420
struct UserDataState {
    struct Data;
};

// src: reasoned layout of the polymorphic list node
struct HALNotify : ListNode<HALNotify> {
    virtual ~HALNotify();
};

// src: PC_PDB_2019 0x14232f790
class RenderQueue {
public:
    RenderQueue();

private:
    RenderQueueItem* Items;
    size_t Size;
    size_t Head;
    size_t Tail;
};

// src: PC_PDB_2019 0x14232f7b0
class RenderQueueProcessor {
public:
    RenderQueueProcessor(RenderQueue& queue, HAL* hal);

private:
    // src: reasoned storage for queue processing and its work buffers
    RenderQueue& Queue;
    HAL* Owner;
    void* CacheInterface;
    RenderQueueItem* CurrentItem;
    size_t PrepareBuffer[24];
    size_t EmitBuffer[13];
};

// src: reasoned name for the pass used outside a display
enum DisplayPass {
    DisplayPass_All = 3
};

// src: reasoned retail layout of the profiling state
struct ProfileViews {
    const void* VTable;
    struct ProfileModifier {
        const void* VTable;
        unsigned Flags;

        ProfileModifier() : Flags(0)
        {
            VTable = &DAT_142ebba80;
        }
    };

    ProfileModifier Modifier;

    ProfileViews() : VTable(&DAT_142ebbaf0) {}
};

// src: reasoned layout of the viewport and rectangle
struct Viewport {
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
    unsigned Flags;

    Viewport()
    {
        BufferWidth = BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
    }
};

struct Rect {
    int Left;
    int Top;
    int Right;
    int Bottom;

    Rect() : Left(0), Top(0), Right(0), Bottom(0) {}
};

template <class T>
struct Matrix3x4;
template <class T>
struct Matrix4x4;

// src: PC_PDB_2019 0x142330420
class HAL : public RefCountImplCore {
public:
    HAL(ThreadCommandQueue* commandQueue);

private:
    struct Stats {
        size_t Primitives;
        size_t Meshes;
        size_t Triangles;

        Stats() : Primitives(0), Meshes(0), Triangles(0) {}
    };

    // src: reasoned names for default blend, stencil, and raster states
    struct HALBlendState {
        unsigned Mode;
        bool SourceAlpha;
        bool ForceAlpha;
        bool Enabled;

        HALBlendState() : Mode(0), SourceAlpha(false), ForceAlpha(false), Enabled(false) {}
    };

    enum DepthStencilMode {
        DepthStencil_Disabled = 1
    };

    enum RasterModeType {
        RasterMode_Solid = 0
    };

    struct BlendStackEntry;
    struct MaskStackEntry;
    struct RenderTargetEntry;
    struct FilterStackEntry;

    unsigned HALState;
    DisplayPass CurrentPass;
    List<HALNotify> NotifyList;
    MatrixState* Matrices;
    ProfileViews Profiler;
    Stats AccumulatedStats;
    unsigned long VMCFlags;
    unsigned long FillFlags;
    void* RenderThreadID;
    MemoryHeap* pHeap;
    ThreadCommandQueue* pRTCommandQueue;
    RenderQueue Queue;
    RenderBufferManager* pRenderBufferManager;
    RenderQueueProcessor QueueProcessor;
    ArrayLH<Matrix3x4<float> > ViewMatrix3DStack;
    ArrayLH<Matrix4x4<float> > ProjectionMatrix3DStack;
    HALBlendState CurrentBlendState;
    DepthStencilMode CurrentDepthStencilState;
    unsigned CurrentStencilRef;
    bool StencilChecked;
    bool StencilAvailable;
    bool MultiBitStencil;
    bool DepthBufferAvailable;
    RasterModeType NextSceneRasterMode;
    RasterModeType CurrentSceneRasterMode;
    RasterModeType AppliedSceneRasterMode;
    ArrayLH<BlendStackEntry> BlendModeStack;
    ArrayLH<MaskStackEntry> MaskStack;
    unsigned MaskStackTop;
    ArrayLH<RenderTargetEntry> RenderTargetStack;
    ArrayLH<FilterStackEntry> FilterStack;
    int CacheableIndex;
    int CacheablePrepIndex;
    ListAllocLH_POD<BeginDisplayData, 127> BeginDisplayDataList;
    ArrayLH<const UserDataState::Data*> UserDataStack;
    Viewport VP;
    Rect ViewRect;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x142330420
HAL::HAL(ThreadCommandQueue* commandQueue)
    : RefCountImplCore(&DAT_142eeb1b0), HALState(0), CurrentPass(DisplayPass_All), Matrices(0),
      VMCFlags(0), FillFlags(0), RenderThreadID(0), pHeap(0), pRTCommandQueue(commandQueue),
      pRenderBufferManager(0), QueueProcessor(Queue, this),
      CurrentDepthStencilState(DepthStencil_Disabled), CurrentStencilRef(0),
      StencilChecked(false), StencilAvailable(false), MultiBitStencil(false), DepthBufferAvailable(false),
      NextSceneRasterMode(RasterMode_Solid), CurrentSceneRasterMode(RasterMode_Solid),
      AppliedSceneRasterMode(RasterMode_Solid), MaskStackTop(0), CacheableIndex(-1), CacheablePrepIndex(-1)
{
    pHeap = Scaleform_Memory_pGlobalHeap;
    Link_RenderStats();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142330420

// @f4 0x1423306e0
// Scaleform::Render::MatrixState::MatrixState   render_hal.cpp:26
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1423306f0 {
#define SF_NOVTABLE __declspec(novtable)

// Render::MatrixState vftable
extern const void* const DAT_142ebbb90[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        C* pObject;
    };

    namespace Render
    {
        class HAL;
        class StereoImplBase : public RefCountBase<StereoImplBase, 2>
        {
        };

        enum StereoDisplay
        {
            StereoCenter,
            StereoLeft,
            StereoRight
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            Matrix2x4(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
            {
                M[0][0] = sx;
                M[0][1] = shx;
                M[0][2] = 0;
                M[0][3] = tx;
                M[1][0] = shy;
                M[1][1] = sy;
                M[1][2] = 0;
                M[1][3] = ty;
            }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }
            static Matrix2x4 Translation(T tx, T ty) { return Matrix2x4(1, 0, tx, 0, 1, ty); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[1][2] = 0;
                M[0][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m2).Append(m1);
            }
            Matrix2x4& Append(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[1][0] * m.M[0][1];
                M[1][0] = t.M[0][0] * m.M[1][0] + t.M[1][0] * m.M[1][1];
                M[0][1] = t.M[0][1] * m.M[0][0] + t.M[1][1] * m.M[0][1];
                M[1][1] = t.M[0][1] * m.M[1][0] + t.M[1][1] * m.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = t.M[0][3] * m.M[0][0] + t.M[1][3] * m.M[0][1] + m.M[0][3];
                M[1][3] = t.M[0][3] * m.M[1][0] + t.M[1][3] * m.M[1][1] + m.M[1][3];
                return *this;
            }

            void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1)
            {
                M[0][0] = m0.M[0][0] * m1.M[0][0] + m0.M[1][0] * m1.M[0][1];
                M[1][0] = m0.M[0][0] * m1.M[1][0] + m0.M[1][0] * m1.M[1][1];
                M[0][1] = m0.M[0][1] * m1.M[0][0] + m0.M[1][1] * m1.M[0][1];
                M[1][1] = m0.M[0][1] * m1.M[1][0] + m0.M[1][1] * m1.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = m0.M[0][3] * m1.M[0][0] + m0.M[1][3] * m1.M[0][1] + m1.M[0][3];
                M[1][3] = m0.M[0][3] * m1.M[1][0] + m0.M[1][3] * m1.M[1][1] + m1.M[1][3];
            }

            Matrix2x4& operator=(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
                return *this;
            }

            T M[2][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Matrix3x4<float> Matrix3F;
        typedef Matrix4x4<float> Matrix4F;

        class SF_NOVTABLE MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            MatrixState();
            MatrixState(HAL* phal);

            Matrix2F View2D;
            Matrix3F View3D;
            Matrix4F Proj3D;
            Matrix4F Proj3DLeft;
            Matrix4F Proj3DRight;
            Matrix2F User;
            Matrix2F User3D;
            Matrix2F Orient2D;
            Matrix4F Orient3D;
            Rect<int> ViewRectOriginal;
            Rect<int> ViewRect;
            Matrix2F UserView;
            Matrix4F UVPO;
            Matrix4F ViewRectCompensated3D;
            bool UVPOChanged;
            bool OrientationSet;
            StereoDisplay S3DDisplay;
            Ptr<StereoImplBase> S3DImpl;
            HAL* pHAL;
            Matrix2F FullViewportMVP;
        };

        // src: PC_PDB_2019 0x1423306f0
        MatrixState::MatrixState(HAL* phal)
            : RefCountBase<MatrixState, 65>(DAT_142ebbb90), UVPOChanged(false), OrientationSet(false), S3DDisplay(StereoCenter), pHAL(phal)
        {
            FullViewportMVP = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
        }
    }
}
}   // namespace f4m_1423306f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142330a50
// Scaleform::Render::MatrixState::MatrixState   render_hal.cpp:34
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142330a60 {
#define SF_NOVTABLE __declspec(novtable)

// Render::MatrixState vftable
extern const void* const DAT_142ebbb90[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        C* pObject;
    };

    namespace Render
    {
        class HAL;
        class StereoImplBase : public RefCountBase<StereoImplBase, 2>
        {
        };

        enum StereoDisplay
        {
            StereoCenter,
            StereoLeft,
            StereoRight
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            Matrix2x4(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
            {
                M[0][0] = sx;
                M[0][1] = shx;
                M[0][2] = 0;
                M[0][3] = tx;
                M[1][0] = shy;
                M[1][1] = sy;
                M[1][2] = 0;
                M[1][3] = ty;
            }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }
            static Matrix2x4 Translation(T tx, T ty) { return Matrix2x4(1, 0, tx, 0, 1, ty); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[1][2] = 0;
                M[0][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m2).Append(m1);
            }
            Matrix2x4& Append(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[1][0] * m.M[0][1];
                M[1][0] = t.M[0][0] * m.M[1][0] + t.M[1][0] * m.M[1][1];
                M[0][1] = t.M[0][1] * m.M[0][0] + t.M[1][1] * m.M[0][1];
                M[1][1] = t.M[0][1] * m.M[1][0] + t.M[1][1] * m.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = t.M[0][3] * m.M[0][0] + t.M[1][3] * m.M[0][1] + m.M[0][3];
                M[1][3] = t.M[0][3] * m.M[1][0] + t.M[1][3] * m.M[1][1] + m.M[1][3];
                return *this;
            }

            void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1)
            {
                M[0][0] = m0.M[0][0] * m1.M[0][0] + m0.M[1][0] * m1.M[0][1];
                M[1][0] = m0.M[0][0] * m1.M[1][0] + m0.M[1][0] * m1.M[1][1];
                M[0][1] = m0.M[0][1] * m1.M[0][0] + m0.M[1][1] * m1.M[0][1];
                M[1][1] = m0.M[0][1] * m1.M[1][0] + m0.M[1][1] * m1.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = m0.M[0][3] * m1.M[0][0] + m0.M[1][3] * m1.M[0][1] + m1.M[0][3];
                M[1][3] = m0.M[0][3] * m1.M[1][0] + m0.M[1][3] * m1.M[1][1] + m1.M[1][3];
            }

            Matrix2x4& operator=(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
                return *this;
            }

            T M[2][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Matrix3x4<float> Matrix3F;
        typedef Matrix4x4<float> Matrix4F;

        class SF_NOVTABLE MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            MatrixState();
            MatrixState(HAL* phal);

            Matrix2F View2D;
            Matrix3F View3D;
            Matrix4F Proj3D;
            Matrix4F Proj3DLeft;
            Matrix4F Proj3DRight;
            Matrix2F User;
            Matrix2F User3D;
            Matrix2F Orient2D;
            Matrix4F Orient3D;
            Rect<int> ViewRectOriginal;
            Rect<int> ViewRect;
            Matrix2F UserView;
            Matrix4F UVPO;
            Matrix4F ViewRectCompensated3D;
            bool UVPOChanged;
            bool OrientationSet;
            StereoDisplay S3DDisplay;
            Ptr<StereoImplBase> S3DImpl;
            HAL* pHAL;
            Matrix2F FullViewportMVP;
        };

        // src: PC_PDB_2019 0x142330a60
        MatrixState::MatrixState()
            : RefCountBase<MatrixState, 65>(DAT_142ebbb90), UVPOChanged(false), OrientationSet(false), S3DDisplay(StereoCenter), pHAL(0)
        {
            FullViewportMVP = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
        }
    }
}
}   // namespace f4m_142330a60
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142331190
// Scaleform::Render::HAL::FilterStackEntry::operator=
namespace f4m_1423311a0 {
class DispatchInterface1423311a0_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1423311a0_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t HAL_FilterStackEntry_op_assign(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value131 = typed2->field0;
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_AddRef(value131);
    }
    const uint64_t value291 = typed1->field0;
    if (!(value291 == 0)) {
        Scaleform_RefCountImpl_Release(value291);
    }
    const uint64_t value421 = typed2->field0;
    typed1->field0 = value421;
    const uint64_t value481 = typed2->field8;
    if (!(value481 == 0)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value481);
        reinterpret_cast<DispatchInterface1423311a0_3c*>(value481)->Invoke();
    }
    const uint64_t value631 = typed1->field8;
    if (!(value631 == 0)) {
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value631);
        reinterpret_cast<DispatchInterface1423311a0_4b*>(value631)->Invoke();
    }
    const uint64_t value781 = typed2->field8;
    typed1->field8 = value781;
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_1423311a0

// @f4 0x142331400
// Scaleform::Render::HAL::`scalar deleting destructor'
namespace f4m_142331410 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_HAL_dtor(void* apThis);

void* Render_HAL_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_HAL_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142331410

// @f4 0x142331440
// Scaleform::Render::HALBeginDisplayItem::`scalar deleting destructor'
namespace f4m_142331450 {
void op_delete(void *object);

extern void *DAT_142eeb0a8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_HALBeginDisplayItem_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeb0a8;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142331450

// @f4 0x142331470
// Scaleform::Render::HALEndDisplayItem::`scalar deleting destructor'
namespace f4m_142331480 {
extern void* DAT_142eeb0a8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_HALEndDisplayItem_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb0a8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142331480

// @f4 0x142331690
// Scaleform::Render::RenderEvent::Begin   render_events.h:73
namespace f4m_1423316a0 {
struct FUN_1423316a0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

class FUN_1423316a0_Heap
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();    virtual void Free(FUN_1423316a0_Object* object); // 0x60
};

extern FUN_1423316a0_Heap* Scaleform_Memory_pGlobalHeap;

// Reasoned: drops a reference to the object held in a tagged pointer; frees it at zero.
struct FUN_1423316a0_Owner
{
    void Render_RenderEvent_Begin(uintptr_t* handle);
};

void FUN_1423316a0_Owner::Render_RenderEvent_Begin(uintptr_t* handle)
{
    FUN_1423316a0_Object* object = (FUN_1423316a0_Object*)(*handle & ~(uintptr_t)3);
    if (_InterlockedDecrement(&object->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
}
}   // namespace f4m_1423316a0

// @f4 0x1423316b0
// Scaleform::Render::HAL::BeginDisplay   render_hal.cpp:466
namespace f4m_1423316c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::BeginDisplay (no checkState branch in the game)
// src: PC_PDB_2019 0x1423316c0

namespace Scaleform {

typedef unsigned long long UPInt;
typedef unsigned long UInt32;

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render {

class Color
{
public:
    UInt32 Raw;
    inline Color() {}
    inline Color(const Color &c) { Raw = c.Raw; }
    inline const Color& operator = (const Color &c) { Raw = c.Raw; return *this; }
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    Viewport() {}
    Viewport(const Viewport& src)
    {
        BufferWidth = src.BufferWidth; BufferHeight = src.BufferHeight;
        Left = src.Left; Top = src.Top; Width = src.Width; Height = src.Height; Flags = src.Flags;
        ScissorLeft = src.ScissorLeft; ScissorTop = src.ScissorTop; ScissorWidth = src.ScissorWidth; ScissorHeight = src.ScissorHeight;
    }
};

class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
    BeginDisplayData() { }
    BeginDisplayData( const Color & bgcol, const Viewport & vpin) :
    BackgroundColor(bgcol), VP(vpin) {}
    Color       BackgroundColor;
    Viewport    VP;
};

}

template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *) {}
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
};

template<class T, int SID = 2> struct AllocatorLH_POD : ConstructorPOD<T> {};

template<class T, int PageSize, class Allocator> class ListAllocBase
{
public:
    T* Alloc(const T& v)
    {
        T* ret = allocate();
        Allocator::Construct(ret, v);
        return ret;
    }
    void* FirstPage;
    void* LastPage;
    unsigned NumElementsInPage;
    void* FirstEmptySlot;
    void* pHeapOrPtr;
private:
    T* allocate();
};

template<class T, int PageSize = 127, int SID = 2>
class ListAllocLH_POD : public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};

namespace Render {

class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual ~Interface() {}
    };
    RenderQueueItem(Interface* i, void* data) : pImpl(i), Data(data) { }
    RenderQueueItem(const RenderQueueItem& other) : pImpl(other.pImpl), Data(other.Data) { }
    Interface* pImpl;
    void*      Data;
};

extern RenderQueueItem::Interface Render_HALBeginDisplayItem_Instance;

enum { HS_InFrame = 0x2, HS_InScene = 0x4 };

class HAL
{
public:
    virtual ~HAL();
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
    virtual void beginDisplay(BeginDisplayData* data);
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
    virtual void Draw(const RenderQueueItem& item);
    inline void Draw(RenderQueueItem::Interface* i, void* data = 0)
    {
        Draw(RenderQueueItem(i, data));
    }

    void BeginDisplay(Color backgroundColor, const Viewport& vpin);

    char pad0[8];
    unsigned int HALState;
    char pad1[0x2b0 - 0x14];
    ListAllocLH_POD<BeginDisplayData, 127, 2> BeginDisplayDataList;
};

void HAL::BeginDisplay(Color backgroundColor, const Viewport& vpin)
{
    if (!(HALState & HS_InFrame))
        return;

    BeginDisplayData entry(backgroundColor, vpin);
    BeginDisplayData* data = BeginDisplayDataList.Alloc(entry);

    if ( !(HALState & HS_InScene) )
        beginDisplay(data);
    else
        Draw(&Render_HALBeginDisplayItem_Instance, data);
}

}}
}   // namespace f4m_1423316c0

// @f4 0x142331800
// Scaleform::Render::HAL::BeginFrame   render_hal.cpp:389
namespace f4m_142331810 {
struct ProfileScope_142331810
{
    uint64_t unk00;                     
};

struct SubObject_142331810
{
    void** vtable;                      
};

struct RenderObject_142331810
{
    void** vtable;                      
    uint64_t unk08;                     
    uint32_t flags;                     
};

void* Scaleform_String_ctor(ProfileScope_142331810* scope, const char* name);
void Render_RenderQueueProcessor_BeginFrame(void* target);

bool Render_HAL_BeginFrame(RenderObject_142331810* object)
{
    uint32_t flags = object->flags;
    if ((flags & 1) == 0)
        return false;
    if ((flags & 0x2000) != 0)
        return false;

    SubObject_142331810* frame = ((SubObject_142331810* (*)(RenderObject_142331810*, int))object->vtable[0x1e0 / 8])(object, 1);
    void** frameVtable = frame->vtable;

    ProfileScope_142331810 scope;
    void* marker = Scaleform_String_ctor(&scope, "Scaleform::Render::HAL::BeginFrame");
    ((void (*)(SubObject_142331810*, void*))frameVtable[0x10 / 8])(frame, marker);

    object->flags |= 2;

    SubObject_142331810* display = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x208 / 8])(object);
    if (display != 0)
    {
        SubObject_142331810* next = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x208 / 8])(object);
        ((void (*)(SubObject_142331810*))next->vtable[8 / 8])(next);
    }

    void* handle = ((void* (*)(RenderObject_142331810*))object->vtable[0x200 / 8])(object);
    Render_RenderQueueProcessor_BeginFrame(handle);

    SubObject_142331810* stage = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x1f0 / 8])(object);
    ((void (*)(SubObject_142331810*))stage->vtable[0x18 / 8])(stage);

    SubObject_142331810* context = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x1e8 / 8])(object);
    ((void (*)(SubObject_142331810*))context->vtable[0x48 / 8])(context);

    SubObject_142331810* tail = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x98 / 8])(object);
    ((void (*)(SubObject_142331810*))tail->vtable[0x18 / 8])(tail);

    return true;
}
}   // namespace f4m_142331810

// @f4 0x1423318f0
// Scaleform::Render::HAL::BeginScene   render_hal.cpp:602
#pragma push_macro("VPAD10")
namespace f4m_142331900 {
// src: PC_PDB_2019 0x142331900

namespace Scaleform {

class String {
public:
    String(const char* pdata);
    void* pData;
};

namespace Render {

enum BlendMode {};

class RenderEvent {
public:
    virtual void v0();
    virtual void v1();
    virtual void Begin(const String& name); // +0x10 (2)
};

class Events {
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
    virtual void BeginFrame(); // +0x58 (11)
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()

class HAL {
public:
    virtual ~HAL();
    VPAD10(a); VPAD10(b); VPAD10(c); VPAD10(d);
    virtual void v_148(bool); // +0x148 (41)
    VPAD10(e);
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual RenderEvent* GetEvent(int id); // +0x1e0 (60)
    virtual Events* GetEvents();           // +0x1e8 (61)
    VPAD10(f);
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77();
    virtual void v_270(int, bool);         // +0x270 (78)
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v_2a0(int);               // +0x2a0 (84)

    uint64_t f08;                          // +0x08
    unsigned int HALState;                 // +0x10
    uint32_t pad14;                        // +0x14
    uint64_t f18[(0x220 - 0x18) / 8];
    uint32_t f220;                         // +0x220
    uint16_t pad224;
    uint8_t f226;                          // +0x226
    uint8_t pad227;
    uint32_t f228;                         // +0x228
    int32_t f22c;                          // +0x22c
    uint32_t f230;                         // +0x230
    int32_t NextSceneRasterMode;           // +0x234
    int32_t CurrentSceneRasterMode;        // +0x238
    int32_t AppliedSceneRasterMode;        // +0x23c

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);
    bool BeginScene();
};

// src: PC_PDB_2019 0x142331900
bool HAL::BeginScene()
{
    if (!(HALState & 2)) {
        return false;
    }
    GetEvent(2)->Begin(String("Scaleform::Render::HAL::BeginScene"));
    if (GetEvents()) {
        GetEvents()->BeginFrame();
    }
    f220 = 0x14;
    f226 = 0;
    applyBlendMode(static_cast<BlendMode>(0), false, false);
    v_148(true);
    f228 = 0;
    f22c = -1;
    v_270(1, false);
    int32_t mode = NextSceneRasterMode;
    CurrentSceneRasterMode = mode;
    AppliedSceneRasterMode = 3;
    if (mode != 3) {
        v_2a0(mode);
        AppliedSceneRasterMode = mode;
    }
    HALState |= 4;
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142331900
#pragma pop_macro("VPAD10")

// @f4 0x142331a00
// Scaleform::Render::HAL::CalcHWViewMatrix   render_hal.cpp:566
namespace f4m_142331a10 {
namespace Scaleform {
namespace Render {

template<class T>
struct Rect {
    T x1, y1, x2, y2;
};

template<class T>
struct Matrix2x4 {
    T M[2][4];

    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

class MatrixState_142331a10 {
public:
    void CalcViewportMatrix_142331a10(unsigned int flags, Matrix2x4<float>* pm, const Rect<int>& viewRect, int dx, int dy);
};

void MatrixState_142331a10::CalcViewportMatrix_142331a10(unsigned int flags, Matrix2x4<float>* pm, const Rect<int>& viewRect, int dx, int dy) {
    int w = viewRect.x2 - viewRect.x1;
    int h = viewRect.y2 - viewRect.y1;
    float fw = static_cast<float>(w);
    float fh = static_cast<float>(h);
    float halfX = 0.0f;
    float halfY = 0.0f;
    if (flags & 0x100) {
        halfX = (w > 0) ? (1.0f / fw) : 0.0f;
        halfY = (h > 0) ? (1.0f / fh) : 0.0f;
    }
    pm->SetIdentity();
    if (flags & 1) {
        pm->M[0][0] = 2.0f / fw;
        pm->M[1][1] = 2.0f / fh;
        pm->M[0][3] = -1.0f - static_cast<float>(dx) * pm->M[0][0] - halfX;
        pm->M[1][3] = -1.0f - static_cast<float>(dy) * pm->M[1][1] - halfY;
    } else {
        pm->M[0][0] = 2.0f / fw;
        pm->M[1][1] = -2.0f / fh;
        pm->M[0][3] = -1.0f - static_cast<float>(dx) * pm->M[0][0] - halfX;
        pm->M[1][3] = 1.0f - static_cast<float>(dy) * pm->M[1][1] + halfY;
    }
}

}
}
}   // namespace f4m_142331a10

// @f4 0x142331b80
// Scaleform::Render::HAL::Stats::Clear   render_hal.h:264
namespace f4m_142331b90 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields10And8And0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
}
}   // namespace f4m_142331b90

// @f4 0x142331f50
// Scaleform::Render::MatrixState::Copy   render_hal.cpp:156
namespace f4m_142331f60 {
struct RefObject_142331f60 {
    virtual ~RefObject_142331f60();
    virtual void Apply(void* value);
    virtual void* GetValue();
};

void Scaleform_RefCountImpl_AddRef(RefObject_142331f60* object);
void Scaleform_RefCountImpl_Release(RefObject_142331f60* object);

struct Quad_142331f60 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
    {
        unk00 = a;
        unk04 = b;
        unk08 = c;
        unk0c = d;
    }
};

struct RefHandle_142331f60 {
    RefObject_142331f60* object;
    RefHandle_142331f60& operator=(const RefHandle_142331f60& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        if (object)
            Scaleform_RefCountImpl_Release(object);
        object = other.object;
        return *this;
    }
};

struct State_142331f60 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint32_t unke0;
    uint32_t unke4;
    uint32_t unke8;
    uint32_t unkec;
    uint32_t unkf0;
    uint32_t unkf4;
    uint32_t unkf8;
    uint32_t unkfc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13c;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    Quad_142331f60 unk1c0;
    Quad_142331f60 unk1d0;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25c;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26c;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint8_t unk280;
    uint8_t unk281;
    uint32_t unk284;
    RefHandle_142331f60 unk288;
    uint64_t unk290;
};

// Copies the settings block of source into target, marks target as changed and shares
// source's attached object with it.
void Render_MatrixState_Copy(void* owner, State_142331f60* target, const State_142331f60* source)
{
    target->unk10 = source->unk10;
    target->unk14 = source->unk14;
    target->unk18 = source->unk18;
    target->unk1c = source->unk1c;
    target->unk20 = source->unk20;
    target->unk24 = source->unk24;
    target->unk28 = source->unk28;
    target->unk2c = source->unk2c;
    target->unk30 = source->unk30;
    target->unk34 = source->unk34;
    target->unk38 = source->unk38;
    target->unk3c = source->unk3c;
    target->unk40 = source->unk40;
    target->unk44 = source->unk44;
    target->unk48 = source->unk48;
    target->unk4c = source->unk4c;
    target->unk50 = source->unk50;
    target->unk54 = source->unk54;
    target->unk58 = source->unk58;
    target->unk5c = source->unk5c;
    target->unk60 = source->unk60;
    target->unk64 = source->unk64;
    target->unk68 = source->unk68;
    target->unk6c = source->unk6c;
    target->unk70 = source->unk70;
    target->unk74 = source->unk74;
    target->unk78 = source->unk78;
    target->unk7c = source->unk7c;
    target->unk80 = source->unk80;
    target->unk84 = source->unk84;
    target->unk88 = source->unk88;
    target->unk8c = source->unk8c;
    target->unk90 = source->unk90;
    target->unk94 = source->unk94;
    target->unk98 = source->unk98;
    target->unk9c = source->unk9c;
    target->unka0 = source->unka0;
    target->unka4 = source->unka4;
    target->unka8 = source->unka8;
    target->unkac = source->unkac;
    target->unkb0 = source->unkb0;
    target->unkb4 = source->unkb4;
    target->unkb8 = source->unkb8;
    target->unkbc = source->unkbc;
    target->unkc0 = source->unkc0;
    target->unkc4 = source->unkc4;
    target->unkc8 = source->unkc8;
    target->unkcc = source->unkcc;
    target->unkd0 = source->unkd0;
    target->unkd4 = source->unkd4;
    target->unkd8 = source->unkd8;
    target->unkdc = source->unkdc;
    target->unke0 = source->unke0;
    target->unke4 = source->unke4;
    target->unke8 = source->unke8;
    target->unkec = source->unkec;
    target->unkf0 = source->unkf0;
    target->unkf4 = source->unkf4;
    target->unkf8 = source->unkf8;
    target->unkfc = source->unkfc;
    target->unk100 = source->unk100;
    target->unk104 = source->unk104;
    target->unk108 = source->unk108;
    target->unk10c = source->unk10c;
    target->unk110 = source->unk110;
    target->unk114 = source->unk114;
    target->unk118 = source->unk118;
    target->unk11c = source->unk11c;
    target->unk120 = source->unk120;
    target->unk124 = source->unk124;
    target->unk128 = source->unk128;
    target->unk12c = source->unk12c;
    target->unk130 = source->unk130;
    target->unk134 = source->unk134;
    target->unk138 = source->unk138;
    target->unk13c = source->unk13c;
    target->unk140 = source->unk140;
    target->unk144 = source->unk144;
    target->unk148 = source->unk148;
    target->unk14c = source->unk14c;
    target->unk150 = source->unk150;
    target->unk154 = source->unk154;
    target->unk158 = source->unk158;
    target->unk15c = source->unk15c;
    target->unk160 = source->unk160;
    target->unk164 = source->unk164;
    target->unk168 = source->unk168;
    target->unk16c = source->unk16c;
    target->unk170 = source->unk170;
    target->unk174 = source->unk174;
    target->unk178 = source->unk178;
    target->unk17c = source->unk17c;
    target->unk180 = source->unk180;
    target->unk184 = source->unk184;
    target->unk188 = source->unk188;
    target->unk18c = source->unk18c;
    target->unk190 = source->unk190;
    target->unk194 = source->unk194;
    target->unk198 = source->unk198;
    target->unk19c = source->unk19c;
    target->unk1a0 = source->unk1a0;
    target->unk1a4 = source->unk1a4;
    target->unk1a8 = source->unk1a8;
    target->unk1ac = source->unk1ac;
    target->unk1b0 = source->unk1b0;
    target->unk1b4 = source->unk1b4;
    target->unk1b8 = source->unk1b8;
    target->unk1bc = source->unk1bc;
    target->unk1c0.Set(source->unk1c0.unk00, source->unk1c0.unk04, source->unk1c0.unk08, source->unk1c0.unk0c);
    target->unk1d0.Set(source->unk1d0.unk00, source->unk1d0.unk04, source->unk1d0.unk08, source->unk1d0.unk0c);
    target->unk1e0 = source->unk1e0;
    target->unk1e4 = source->unk1e4;
    target->unk1e8 = source->unk1e8;
    target->unk1ec = source->unk1ec;
    target->unk1f0 = source->unk1f0;
    target->unk1f4 = source->unk1f4;
    target->unk1f8 = source->unk1f8;
    target->unk1fc = source->unk1fc;
    target->unk200 = source->unk200;
    target->unk204 = source->unk204;
    target->unk208 = source->unk208;
    target->unk20c = source->unk20c;
    target->unk210 = source->unk210;
    target->unk214 = source->unk214;
    target->unk218 = source->unk218;
    target->unk21c = source->unk21c;
    target->unk220 = source->unk220;
    target->unk224 = source->unk224;
    target->unk228 = source->unk228;
    target->unk22c = source->unk22c;
    target->unk230 = source->unk230;
    target->unk234 = source->unk234;
    target->unk238 = source->unk238;
    target->unk23c = source->unk23c;
    target->unk240 = source->unk240;
    target->unk244 = source->unk244;
    target->unk248 = source->unk248;
    target->unk24c = source->unk24c;
    target->unk250 = source->unk250;
    target->unk254 = source->unk254;
    target->unk258 = source->unk258;
    target->unk25c = source->unk25c;
    target->unk260 = source->unk260;
    target->unk264 = source->unk264;
    target->unk268 = source->unk268;
    target->unk26c = source->unk26c;
    target->unk270 = source->unk270;
    target->unk274 = source->unk274;
    target->unk278 = source->unk278;
    target->unk27c = source->unk27c;
    target->unk280 = 1;
    target->unk281 = source->unk281;
    const RefHandle_142331f60& sourceHandle = source->unk288;
    if (sourceHandle.object) {
        target->unk288 = source->unk288;
        RefObject_142331f60* object = target->unk288.object;
        object->Apply(sourceHandle.object->GetValue());
    }
    target->unk284 = source->unk284;
    target->unk290 = source->unk290;
}
}   // namespace f4m_142331f60

// @f4 0x142332740
// Scaleform::Render::HAL::CreatePrimitiveFill   render_hal.cpp:667
namespace f4m_142332750 {
class DispatchInterface142332750_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};
uint64_t Render_PrimitiveFillData_ctor(uint64_t, uint64_t);

extern unsigned char DAT_142eeb0a0[];

uint64_t Render_HAL_CreatePrimitiveFill(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142332750_1b*>(value1)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40), 0);
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint32_t*>(callResult1 + 0x8) = 1;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142eeb0a0);
        Render_PrimitiveFillData_ctor(callResult1 + 0x10, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x38) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_142332750

// @f4 0x142332830
// Scaleform::Render::HAL::Draw   render_hal.h:409
namespace f4m_142332840 {
class DispatchInterface142332840_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Render_HAL_Draw(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142332840_16*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_142332840

// @f4 0x142332860
// Scaleform::Render::HAL::Draw   render_hal.cpp:744
namespace f4m_142332870 {
extern char Render_HALBeginDisplayItem_Instance;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 Scaleform::Render::RenderQueueItem
class RenderQueueItem
{
public:
    void* pImpl;
    void* Data;
};

// src: PC_PDB_2019 Scaleform::Render::RenderQueue
class RenderQueue
{
public:
    // src: PC_PDB_2019 0x14232fb80
    RenderQueueItem* ReserveHead();

    void AdvanceHead()
    {
        HeadReserved = false;
        ++QueueHead;
        if (QueueHead == QueueSize)
            QueueHead = 0;
    }

    unsigned int QueueSize;
    RenderQueueItem* pQueue;
    unsigned int QueueHead;
    unsigned int QueueTail;
    bool HeadReserved;
};

// src: PC_PDB_2019 Scaleform::Render::RenderQueueProcessor
class RenderQueueProcessor
{
public:
    enum QueueProcessMode
    {
        Mode0,
        Mode1
    };

    // src: PC_PDB_2019 0x14232fa60
    void ProcessQueue(QueueProcessMode mode);
};

// src: PC_PDB_2019 Scaleform::Render::HAL
class HAL
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual RenderQueueProcessor& v64();
    virtual void Draw(RenderQueueItem const& item);

    char pad08[8];
    unsigned int HALState;
    char pad14[0x6C];
    RenderQueue Queue;
};

// src: PC_PDB_2019 0x142332870
void HAL::Draw(RenderQueueItem const& item)
{
    if (item.pImpl == &Render_HALBeginDisplayItem_Instance || (HALState & 8))
    {
        RenderQueueProcessor& processor = v64();
        RenderQueueItem* queueItem = Queue.ReserveHead();
        if (!queueItem)
        {
            processor.ProcessQueue(RenderQueueProcessor::Mode1);
            queueItem = Queue.ReserveHead();
        }
        *queueItem = item;
        Queue.AdvanceHead();
        processor.ProcessQueue(RenderQueueProcessor::Mode0);
    }
}

}
}
}   // namespace f4m_142332870

// @f4 0x142332900
// Scaleform::Render::HAL::DrawBundleEntries   render_hal.cpp:709
namespace f4m_142332910 {
// src: PC_PDB_2019 0x142332910
// Scaleform::Render::HAL::DrawBundleEntries: draws a run of bundle entries; when the HAL needs a prepass and the
// current pass is "all", the run is drawn once for the prepass and once for the final pass.

namespace Scaleform
{
namespace Render
{

enum DisplayPass
{
    Display_Prepass = 1,
    Display_Final = 2,
    Display_All = Display_Prepass | Display_Final
};

class Renderer2DImpl;
struct BundleEntry;

class Bundle
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Draw(void* drawKey, BundleEntry* entry, Renderer2DImpl* r2d);
};

struct BundleEntry
{
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned int ChainHeight;
    Bundle* pBundle;
    void* pDrawKey;
};

class BundleIterator
{
public:
    BundleIterator(const BundleIterator& other) : pFirst(other.pFirst), pLast(other.pLast) {}
    operator bool() const { return pFirst != 0; }
    BundleEntry* operator->() const { return pFirst; }
    void operator++()
    {
        if (pFirst == pLast)
            pFirst = pLast = 0;
        else
            pFirst = pFirst->pNextPattern;
    }

    BundleEntry* pFirst;
    BundleEntry* pLast;
};

struct RenderQueueProcessor
{
    void* processorFields[5];
    unsigned int QueueState;         // +0x28
    unsigned int QueueEmitFilter;    // +0x2c
    unsigned int QueuePrepareFilter; // +0x30
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class HAL : public RefCountImplCore
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool IsPrepassRequired();
    virtual void SetDisplayPass(DisplayPass pass);
    virtual void Slot31();
    virtual void DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual RenderQueueProcessor* GetRQProcessor();

    unsigned int HALState;
    DisplayPass CurrentPass;
};

void HAL::DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d)
{
    if (CurrentPass == Display_All && IsPrepassRequired())
    {
        SetDisplayPass(Display_Prepass);
        DrawBundleEntries(ibundles, r2d);
        SetDisplayPass(Display_Final);
        DrawBundleEntries(ibundles, r2d);
        SetDisplayPass(Display_All);
        return;
    }

    switch (CurrentPass)
    {
    case Display_Prepass:
        GetRQProcessor()->QueuePrepareFilter = 1;
        GetRQProcessor()->QueueEmitFilter = 1;
        break;
    case Display_Final:
    case Display_All:
        GetRQProcessor()->QueuePrepareFilter = 0;
        GetRQProcessor()->QueueEmitFilter = 0;
        break;
    }

    while (ibundles)
    {
        ibundles->pBundle->Draw(ibundles->pDrawKey, ibundles.pFirst, r2d);
        ++ibundles;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142332910

// @f4 0x142332ac0
// Scaleform::Render::HAL::DrawableCommandGetFlags   render_hal.cpp:1406
namespace f4m_142332ad0 {
// Scaleform::Render::HAL::DrawableCommandGetFlags  // src: PDB 1.10.155

struct DICommand;  // src: PDB 1.10.155

struct DICommandVTable  // src: PDB 1.10.155
{
    void* firstSlot;
    int (*GetType)(DICommand* command);
};

struct DICommand  // src: PDB 1.10.155
{
    DICommandVTable* vtable;
};

int Render_HAL_DrawableCommandGetFlags(void*, DICommand* command)
{
    if (command == nullptr)
        return 0;

    switch (command->vtable->GetType(command))
    {
    case 0:  return 10;
    case 1:  return 10;
    case 2:  return 10;
    case 3:  return 6;
    case 4:  return 6;
    case 5:  return 6;
    case 6:  return 6;
    case 7:  return 6;
    case 8:  return 6;
    case 9:  return 6;
    case 10: return 6;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    case 14: return 0;
    case 15: return 0;
    case 16: return 0;
    case 17: return 6;
    case 18: return 0;
    case 19: return 6;
    case 20: return 0;
    case 21: return 0;
    case 22: return 0;
    case 23: return 0;
    case 24: return 6;
    case 25: return 2;
    default: return 0;
    }
}
}   // namespace f4m_142332ad0

// @f4 0x142332b80
// Scaleform::Render::HAL::DrawableCompare   render_hal.h:587
namespace f4m_142332b90 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawableCompare()
{
}
}   // namespace f4m_142332b90

// @f4 0x142332b90
// Scaleform::Render::HAL::DrawableCopyChannel   render_hal.h:589
namespace f4m_142332ba0 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawableCopyChannel()
{
}
}   // namespace f4m_142332ba0

// @f4 0x142332ba0
// Scaleform::Render::HAL::DrawableCopyPixels   render_hal.h:594
namespace f4m_142332bb0 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawableCopyPixels()
{
}
}   // namespace f4m_142332bb0

// @f4 0x142332bb0
// Scaleform::Render::HAL::DrawableCopyback   render_hal.h:599
namespace f4m_142332bc0 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawableCopyback()
{
}
}   // namespace f4m_142332bc0

// @f4 0x142332bc0
// Scaleform::Render::HAL::DrawableCxform   render_hal.h:585
namespace f4m_142332bd0 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawableCxform()
{
}
}   // namespace f4m_142332bd0

// @f4 0x142332bd0
// Scaleform::Render::HAL::DrawableMerge   render_hal.h:591
namespace f4m_142332be0 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawableMerge()
{
}
}   // namespace f4m_142332be0

// @f4 0x142332be0
// Scaleform::Render::HAL::DrawablePaletteMap   render_hal.h:597
namespace f4m_142332bf0 {
// Does nothing (an empty override or callback).
void Render_HAL_DrawablePaletteMap()
{
}
}   // namespace f4m_142332bf0

// @f4 0x142332fc0
// Scaleform::Render::HAL::GetEvent   render_hal.cpp:1328
namespace f4m_142332fd0 {
struct ResourcePolicy
{
    const void* dispatch;
};

extern ResourcePolicy defaultEvent_f;
extern uint32_t DAT_146591b40;
extern const void* const DAT_142eeb158[];
void GetEvent_2_destroy_defaultEvent();
int atexit_f(void (*cleanup)());

ResourcePolicy* Render_HAL_GetEvent()
{
    const uint32_t initialized = 1;
    if (!(DAT_146591b40 & initialized))
    {
        DAT_146591b40 |= initialized;
        defaultEvent_f.dispatch = DAT_142eeb158;
        atexit_f(GetEvent_2_destroy_defaultEvent);
    }
    return &defaultEvent_f;
}
}   // namespace f4m_142332fd0

// @f4 0x142333050
// Scaleform::Render::StereoImplBase::GetParams   render_hal.h:110
namespace f4m_142333060 {
struct Self142333060 {
    void* f00;
    void* f08;
    char value10;
};

void* Render_StereoImplBase_GetParams(Self142333060* self) {
    return &self->value10;
}
}   // namespace f4m_142333060

// @f4 0x142333060
// Scaleform::Render::HAL::GetProfiler   render_hal.h:610
namespace f4m_142333070 {
struct Self142333070 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char value30;
};

void* Render_HAL_GetProfiler(Self142333070* self) {
    return &self->value30;
}
}   // namespace f4m_142333070

// @f4 0x1423333f0
// Scaleform::Render::MatrixState::GetUVP   render_hal.cpp:300
namespace f4m_142333400 {
struct Cls_142333400 {
    void** vtable;
    uint8_t unk08[0x1c8];
    uint32_t field1d0;
    uint32_t field1d4;
    uint32_t field1d8;
    uint32_t field1dc;
    uint8_t unk1e0[0xa0];
    uint8_t field280;
};

struct Arg_142333400 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

extern "C" Cls_142333400* Render_MatrixState_GetUVP(Cls_142333400* self, Arg_142333400* arg)
{
    uint32_t r9d = arg->a;
    if (r9d != self->field1d0
        || arg->c != self->field1d8
        || arg->b != self->field1d4
        || arg->d != self->field1dc) {
        uint32_t dd = arg->d;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        uint32_t cc = arg->c;
        uint32_t bb = arg->b;
        self->field1d0 = r9d;
        self->field1d4 = bb;
        self->field1d8 = cc;
        self->field1dc = dd;
        self->field280 = 1;
    }
    void** vt = self->vtable;
    typedef void (*Fn)(Cls_142333400*);
    Fn fn = reinterpret_cast<Fn>(vt[9]);
    fn(self);
    return reinterpret_cast<Cls_142333400*>(reinterpret_cast<uint8_t*>(self) + 0x200);
}
}   // namespace f4m_142333400

// @f4 0x142333ae0
// Scaleform::Render::HAL::PopProj3D   render_hal.cpp:1399
namespace f4m_142333af0 {
namespace Scaleform
{

template <int SID, int Granularity, int NeverShrink>
struct ArrayConstPolicy
{
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void Resize(size_t newSize);
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }
};

template <class T>
class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

namespace Render
{

template <class T>
class Matrix4x4
{
public:
    T M[4][4];

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                M[i][j] = other.M[i][j];
            }
        }
        return *this;
    }
};

struct MatrixState
{
    uint8_t unk00[0x60];
    Matrix4x4<float> Proj3D;
    uint8_t unkA0[0x1e0];
    bool Proj3DChanged;

    void SetProj3D(const Matrix4x4<float>& m)
    {
        Proj3D = m;
    }
};

}
}

extern Scaleform::Render::Matrix4x4<float> Render_Matrix4x4_Identity;

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    void PopProj3D();

    uint8_t unk00[0x28];
    Ptr<MatrixState> Matrices;
    uint8_t unk30[0x1d8];
    ArrayLH<Matrix4x4<float>, 2, ArrayConstPolicy<0, 8, 1> > ProjectionMatrix3DStack;
};

// src: PC_PDB_2019 0x142333af0
void HAL::PopProj3D()
{
    ProjectionMatrix3DStack.PopBack();
    Matrices->SetProj3D(ProjectionMatrix3DStack.GetSize()
        ? ProjectionMatrix3DStack.Back()
        : Render_Matrix4x4_Identity);
    Matrices->Proj3DChanged = true;
}

}
}
}   // namespace f4m_142333af0

// @f4 0x142333bd0
// Scaleform::Render::HAL::PopUserData   render_hal.cpp:1441
namespace f4m_142333be0 {
// The list at 0x2d8 (count at +0x08).
struct FUN_142333be0_List
{
    void Scaleform_ArrayData_Resize(uint64_t index); // removes an entry
    uint64_t unk00;
    uint64_t count; // 0x08
};

// Reasoned: removes the last entry of the list at 0x2d8.
struct FUN_142333be0_Owner
{
    void Render_HAL_PopUserData();

    uint8_t            unk000[0x2d8];
    FUN_142333be0_List list; // 0x2d8
};

void FUN_142333be0_Owner::Render_HAL_PopUserData()
{
    FUN_142333be0_List& l = list;
    l.Scaleform_ArrayData_Resize(l.count - 1);
}
}   // namespace f4m_142333be0

// @f4 0x142333bf0
// Scaleform::Render::HAL::PopView3D   render_hal.cpp:1392
namespace f4m_142333c00 {
namespace Scaleform
{

template <int SID, int Size, int Shrink>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <typename T, int SID>
struct AllocatorLH
{
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData
{
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Resize(size_t newSize);
};

template <typename T, int SID, typename SizePolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }
    void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }
    const T& Back() const { return Data.Data[Data.Size - 1]; }
};

namespace Render
{

template <typename T>
class Matrix3x4
{
public:
    T M[3][4];
};

extern const Matrix3x4<float> Render_Matrix3x4_Identity;

class MatrixState
{
public:
    uint8_t unk00[0x30];
    Matrix3x4<float> View3D;
    uint8_t unk60[0x280 - 0x60];
    bool UVPOChanged;

    void SetView3D(const Matrix3x4<float>& m) { View3D = m; }
};

class HAL
{
public:
    uint8_t unk00[0x28];
    MatrixState* Matrices;
    uint8_t unk30[0x1f0 - 0x30];
    ArrayLH<Matrix3x4<float>, 2, ArrayConstPolicy<0, 8, 1> > ViewMatrix3DStack;

    void PopView3D();
};

// src: PC_PDB_2019 0x142333c00
void HAL::PopView3D()
{
    ViewMatrix3DStack.PopBack();
    const Matrix3x4<float>& mat = ViewMatrix3DStack.GetSize()
        ? ViewMatrix3DStack.Back()
        : Render_Matrix3x4_Identity;
    Matrices->SetView3D(mat);
    Matrices->UVPOChanged = true;
}

}
}
}   // namespace f4m_142333c00

// @f4 0x142333cb0
// Scaleform::Render::HAL::PrepareCacheable   render_hal.cpp:1161
namespace f4m_142333cc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::PrepareCacheable
// src: PC_PDB_2019 0x142333cc0

namespace Scaleform { namespace Render {

typedef size_t UPInt;

struct RenderTargetData {
    char pad[0x18];
    UPInt CacheID;
};

enum RenderTargetStatus { RTS_Available, RTS_InUse, RTS_Unresolved, RTS_Lost };
enum RenderTargetUse { RTUse_Unused, RTUse_InUse };

class RenderTarget {
public:
    virtual ~RenderTarget() {}
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual RenderTargetStatus GetStatus() const;
    virtual void SetInUse(RenderTargetUse inUse);
    char pad[0x20 - 8];
    RenderTargetData* pRenderTargetData;
    RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
};

class CacheablePrimitive {
public:
    enum CacheState { Cache_Uncached, Cache_PreTarget, Cache_Target, Cache_Count };
    static const unsigned MaximumCachedResults = 2;
    char pad[0x18];
    CacheState Caching;
    CacheState GetCacheState() const { return Caching; }
    void Render_CacheablePrimitive_GetCacheResults(RenderTarget** presults, unsigned resultCount);
    void SetCacheResults(CacheState state, RenderTarget** presults, unsigned resultCount);
};

class RenderQueueProcessor {
public:
    enum QueuePrepareFilter { QPF_All, QPF_CacheableOnly };
    char pad[0x2c];
    QueuePrepareFilter PrepareFilter;
    void SetQueuePrepareFilter(QueuePrepareFilter f) { PrepareFilter = f; }
};

class HALBase {
public:
    virtual ~HALBase();
    virtual void hv1();
    virtual void hv2();
    virtual void hv3();
    virtual void hv4();
    virtual void hv5();
    virtual void hv6();
    virtual void hv7();
    virtual void hv8();
    virtual void hv9();
    virtual void hv10();
    virtual void hv11();
    virtual void hv12();
    virtual void hv13();
    virtual void hv14();
    virtual void hv15();
    virtual void hv16();
    virtual void hv17();
    virtual void hv18();
    virtual void hv19();
    virtual void hv20();
    virtual void hv21();
    virtual void hv22();
    virtual void hv23();
    virtual void hv24();
    virtual void hv25();
    virtual void hv26();
    virtual void hv27();
    virtual void hv28();
    virtual void hv29();
    virtual void hv30();
    virtual void hv31();
    virtual void hv32();
    virtual void hv33();
    virtual void hv34();
    virtual void hv35();
    virtual void hv36();
    virtual void hv37();
    virtual void hv38();
    virtual void hv39();
    virtual void hv40();
    virtual void hv41();
    virtual void hv42();
    virtual void hv43();
    virtual void hv44();
    virtual void hv45();
    virtual void hv46();
    virtual void hv47();
    virtual void hv48();
    virtual void hv49();
    virtual void hv50();
    virtual void hv51();
    virtual void hv52();
    virtual void hv53();
    virtual void hv54();
    virtual void hv55();
    virtual void hv56();
    virtual void hv57();
    virtual void hv58();
    virtual void hv59();
    virtual void hv60();
    virtual void hv61();
    virtual void hv62();
    virtual void hv63();
    virtual RenderQueueProcessor& GetRQProcessor();
};

class HAL : public HALBase {
public:
    enum HALStateFlags { HS_InDisplay = 0x00008 };
    enum DisplayPass { Display_All, Display_Prepass, Display_Final };
    long long RefCountBase;
    unsigned    HALState;
    DisplayPass CurrentPass;
    char pad[0x2ac - 0x18 - 0];
    int CacheablePrepIndex;

    virtual void PrepareCacheable(CacheablePrimitive* prim, bool unprepare);
};

void HAL::PrepareCacheable(CacheablePrimitive* prim, bool unprepare)
{
    if ((HALState & HS_InDisplay) != HS_InDisplay)
        return;

    if ( prim->GetCacheState() != CacheablePrimitive::Cache_Uncached || unprepare)
    {
        if ( !unprepare )
        {
            RenderTarget* results[CacheablePrimitive::MaximumCachedResults];
            prim->Render_CacheablePrimitive_GetCacheResults(results, CacheablePrimitive::MaximumCachedResults);

            bool validCache = true;
            for ( unsigned cr = 0; cr < CacheablePrimitive::MaximumCachedResults; ++cr )
            {
                if ( !results[cr] )
                {
                    validCache = (cr != 0);
                    break;
                }

                if ( results[cr]->GetStatus() == RTS_Lost || results[cr]->GetStatus() == RTS_Unresolved ||
                    results[cr]->GetRenderTargetData()->CacheID != reinterpret_cast<UPInt>(prim) )
                {
                    validCache = false;
                    break;
                }
            }

            CacheablePrepIndex++;

            if (!validCache)
            {
                prim->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);
                return;
            }

            if (CacheablePrepIndex == 0)
            {
                for ( unsigned cr = 0; cr < CacheablePrimitive::MaximumCachedResults; ++cr )
                {
                    if ( results[cr] )
                        results[cr]->SetInUse(RTUse_InUse);
                }
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_CacheableOnly);
            }
        }
        else if ( CacheablePrepIndex >= 0 )
        {
            if (CacheablePrepIndex == 0 && CurrentPass != Display_Prepass)
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_All);
            else if (CacheablePrepIndex == 0 && CurrentPass == Display_Prepass)
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_CacheableOnly);

            --CacheablePrepIndex;
        }
    }
    else if (prim->GetCacheState() == CacheablePrimitive::Cache_Uncached)
    {
        if (CurrentPass == Display_Prepass)
        {
            GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_All);
        }

        if (!unprepare && CacheablePrepIndex >= 0)
            CacheablePrepIndex++;
    }
}

}}
}   // namespace f4m_142333cc0

// @f4 0x142334890
// Scaleform::Render::HAL::PushProj3D   render_hal.cpp:1385
namespace f4m_1423348a0 {
uint64_t Scaleform_ArrayData_PushBack_3(uint64_t, uint64_t, uint64_t);

uint64_t Render_HAL_PushProj3D(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    *reinterpret_cast<uint32_t*>(value2 + 0x60) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x64) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x68) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x6c) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(value2 + 0x70) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(value2 + 0x74) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(value2 + 0x78) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(value2 + 0x7c) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(value2 + 0x80) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(value2 + 0x84) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(value2 + 0x88) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(value2 + 0x8c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(value2 + 0x90) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(value2 + 0x94) = value28;
    const uint32_t value30 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(value2 + 0x98) = value30;
    const uint32_t value32 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(value2 + 0x9c) = value32;
    const uint64_t value34 = *reinterpret_cast<const uint64_t*>((arg1 + 0x208) - 0x1e0);
    *reinterpret_cast<uint8_t*>(value34 + 0x280) = 1;
    return Scaleform_ArrayData_PushBack_3((arg1 + 0x208), arg2, value2);
}
}   // namespace f4m_1423348a0

// @f4 0x142334940
// Scaleform::Render::HAL::PushUserData   render_hal.cpp:1436
namespace f4m_142334950 {
struct PtrBuffer_142334950
{
    void** data;                // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void Scaleform_ArrayDataBase_Reserve(void* arg, uint64_t newCapacity);
    void Resize(uint64_t newSize);
};

void PtrBuffer_142334950::Resize(uint64_t newSize)
{
    if (newSize < size)
    {
        if (newSize >= (capacity >> 1))
            return;
        Scaleform_ArrayDataBase_Reserve(this, newSize);
    }
    else
    {
        if (newSize <= capacity)
            return;
        Scaleform_ArrayDataBase_Reserve(this, newSize + (newSize >> 2));
    }
}

struct Owner_142334950
{
    char pad00[0x2d8];
    PtrBuffer_142334950 items;  // 0x2d8
};

void Render_HAL_PushUserData(Owner_142334950* self, void* value)
{
    PtrBuffer_142334950* buffer = &self->items;
    uint64_t newSize = buffer->size + 1;
    buffer->Resize(newSize);
    buffer->size = newSize;
    void** slot = buffer->data + (newSize - 1);
    if (slot)
        *slot = value;
}
}   // namespace f4m_142334950

// @f4 0x1423349c0
// Scaleform::Render::HAL::PushView3D   render_hal.cpp:1377
namespace f4m_1423349d0 {
struct SourceData_1423349d0
{
    uint32_t values[12];   
};

struct TargetData_1423349d0
{
    uint8_t unk00[0x30];   
    uint32_t values[12];   
    uint8_t unk60[0x220];  
    uint8_t flag280;       
};

struct Owner_1423349d0
{
    uint8_t unk000[0x28];          
    TargetData_1423349d0* target;  
    uint8_t unk030[0x1c0];         
    void* unk1f0;                  
};

void Scaleform_ArrayData_PushBack_4(void* arg);

void Render_HAL_PushView3D(Owner_1423349d0* owner, SourceData_1423349d0* source)
{
    TargetData_1423349d0* target = owner->target;
    target->values[0] = source->values[0];
    target->values[1] = source->values[1];
    target->values[2] = source->values[2];
    target->values[3] = source->values[3];
    target->values[4] = source->values[4];
    target->values[5] = source->values[5];
    target->values[6] = source->values[6];
    target->values[7] = source->values[7];
    target->values[8] = source->values[8];
    target->values[9] = source->values[9];
    target->values[10] = source->values[10];
    target->values[11] = source->values[11];

    void* other = *(void**)((char*)owner + 0x28);
    ((TargetData_1423349d0*)other)->flag280 = 1;

    Scaleform_ArrayData_PushBack_4(&owner->unk1f0);
}
}   // namespace f4m_1423349d0

// @f4 0x1423353b0
// Scaleform::Render::MatrixState::SetOrientation   render_hal.cpp:74
namespace f4m_1423353c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423353c0

namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
     void     SetIdentity();
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend const Matrix2x4      operator * (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return Matrix2x4<T>(m1).Prepend(m2);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = 0;
    M[0][3] = v2_Tx;
    M[1][0] = v3_Shy;
    M[1][1] = v4_Sy;
    M[1][2] = 0;
    M[1][3] = v5_Ty;
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
		View_Stereo_SplitV		= 0x40,
		View_Stereo_SplitH		= 0x80,
		View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
};
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
    bool                OrientationSet;
    virtual Viewport    SetOrientation(const Viewport& vp);
};
}}
namespace Scaleform { namespace Render {
Viewport MatrixState::SetOrientation(const Viewport& vp)
{
    OrientationSet = 0;
    UVPOChanged = 1;
    switch (vp.Flags & Viewport::View_Orientation_Mask)
    {
    case Viewport::View_Orientation_Normal:
        Orient2D.SetIdentity();
        Orient3D.SetIdentity();
        break;
    case Viewport::View_Orientation_R90:
    case Viewport::View_Orientation_L90:
        {
            OrientationSet = 1;
            float flipm = ((vp.Flags & Viewport::View_Orientation_Mask) == Viewport::View_Orientation_L90 ? -1.0f : 1.0f);
            Orient2D.SetMatrix(0, -flipm, flipm < 0 ? 0 : (float)vp.BufferWidth,
                               flipm, 0,  flipm < 0 ? (float)vp.BufferHeight : 0);
            Orient3D.M[0][0] = 0;
            Orient3D.M[0][1] = flipm;
            Orient3D.M[1][1] = 0;
            Orient3D.M[1][0] = -flipm;
        }
        break;
    }
    UserView = View2D * (User * Orient2D);
    Viewport viewport;
    PointF tl = Orient2D.Transform(PointF((float)vp.Left, (float)vp.Top));
    PointF br = Orient2D.Transform(PointF(float(vp.Left+vp.Width), float(vp.Top+vp.Height)));
    viewport.Flags = vp.Flags;
    viewport.Left = (int)ceilf(Alg::Min(tl.x, br.x));
    viewport.Top = (int)ceilf(Alg::Min(tl.y, br.y));
    viewport.Width = (int)ceilf(fabsf(tl.x - br.x));
    viewport.Height = (int)ceilf(fabsf(tl.y - br.y));
    if (viewport.Flags & Viewport::View_UseScissorRect)
    {
        PointF sctl = Orient2D.Transform(PointF((float)vp.ScissorLeft, (float)vp.ScissorTop));
        PointF scbr = Orient2D.Transform(PointF(float(vp.ScissorLeft+vp.ScissorWidth),
                                                float(vp.ScissorTop+vp.ScissorHeight)));
        viewport.Flags = vp.Flags;
        viewport.ScissorLeft = (int)ceilf(Alg::Min(sctl.x, scbr.x));
        viewport.ScissorTop = (int)ceilf(Alg::Min(sctl.y, scbr.y));
        viewport.ScissorWidth = (int)ceilf(fabsf(sctl.x - scbr.x));
        viewport.ScissorHeight = (int)ceilf(fabsf(sctl.y - scbr.y));
    }
    viewport.BufferWidth = vp.BufferWidth;
    viewport.BufferHeight = vp.BufferHeight;
    return viewport;
}
}}
}   // namespace f4m_1423353c0

// @f4 0x1423358d0
// Scaleform::Render::MatrixState::SetUserMatrix   render_hal.cpp:39
namespace f4m_1423358e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423358e0

namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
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
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend const Matrix2x4      operator * (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return Matrix2x4<T>(m1).Prepend(m2);
	}
    inline friend const PointF        operator * (const Matrix2x4 &m,  const PointF &pt)
	{
		return m.Transform(pt);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D);
};
}}
namespace Scaleform { namespace Render {
void MatrixState::SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D)
{
    UVPOChanged = 1;
    User = user;
    UserView = View2D * (User * Orient2D);
    User3D = user3D;
    if (ViewRect.Width() > 0 && ViewRect.Height() > 0)
    {
        float w = (float)(ViewRect.Width());
        float h = (float)(ViewRect.Height());
        PointF center = PointF(w * 0.5f, h * 0.5f);
        PointF dc = User3D * center - center;
        User3D.M[0][3] = ( 2.0f * dc.x / w);
        User3D.M[1][3] = (-2.0f * dc.y / h);
    }
    else
    {
        User3D.M[0][3] = 0.0f;
        User3D.M[1][3] = 0.0f;
    }
}
}}
}   // namespace f4m_1423358e0

// @f4 0x142335af0
// Scaleform::Render::MatrixState::SetViewportMatrix   render_hal.cpp:68
namespace f4m_142335b00 {
// An eight-float transform block.  src: reasoned name
struct Transform32
{
    float m_afValues[8];
};

// The transform product: fills the first block and returns it.  src: reasoned name
extern "C" Transform32& Scaleform_Render_op_times_2(Transform32& rOut, const Transform32& rA, const Transform32& rB);

// The object this initialiser fills in.  src: reasoned name
struct TransformHolder
{
    uint8_t m_uiUnk000[0x10];
    Transform32 m_kMat010;  // 0x10
    uint8_t m_uiUnk030[0x120 - 0x30];
    Transform32 m_kMat120;  // 0x120
    uint8_t m_uiUnk140[0x160 - 0x140];
    Transform32 m_kMat160;  // 0x160
    uint8_t m_uiUnk180[0x1e0 - 0x180];
    Transform32 m_kMat1E0;  // 0x1E0

    void Init(const Transform32* pMat);
};

// Copies the given transform in, then stores the product of the two later blocks
// into the 0x1E0 block.  src: reasoned name
void TransformHolder::Init(const Transform32* pMat)
{
    m_kMat010 = *pMat;

    Transform32 kFirst;
    Transform32 kSecond;
    const Transform32& rkProduct =
        Scaleform_Render_op_times_2(kSecond, m_kMat010, Scaleform_Render_op_times_2(kFirst, m_kMat120, m_kMat160));

    for (int i = 0; i < 8; ++i)
        m_kMat1E0.m_afValues[i] = rkProduct.m_afValues[i];
}
}   // namespace f4m_142335b00

// @f4 0x142335d00
// Scaleform::Render::HAL::applyBlendMode   render_hal.cpp:1008
namespace f4m_142335d10 {
namespace Scaleform
{
namespace Render
{
enum BlendMode
{
    Blend_None = 0,
    Blend_Normal = 1,
    Blend_Layer = 2,
    Blend_Multiply = 3,
    Blend_Screen = 4,
    Blend_Lighten = 5,
    Blend_Darken = 6,
    Blend_Difference = 7,
    Blend_Add = 8,
    Blend_Subtract = 9,
    Blend_Invert = 10,
    Blend_Alpha = 11,
    Blend_Erase = 12,
    Blend_Overlay = 13,
    Blend_HardLight = 14,
    Blend_Count = 20
};

// reasoned names: the profiler views can override the blend mode for display
class ProfileViews
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BlendMode GetBlendMode(BlendMode mode);
};

class HAL
{
public:
    enum FillFlagsType
    {
        FF_Multiply = 0x01,
        FF_Invert = 0x02,
        FF_Blending = 0x20
    };

    struct HALBlendState
    {
        BlendMode Mode;
        bool SourceAc;
        bool ForceAc;
    };

    virtual ~HAL();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void applyBlendModeImpl(BlendMode mode, bool sourceAc, bool forceAc);

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);

private:
    ProfileViews& GetProfiler() { return *(ProfileViews*)((char*)this + 0x30); }
    unsigned& GetFillFlags() { return *(unsigned*)((char*)this + 0x64); }
    HALBlendState& GetCurrentBlendState() { return *(HALBlendState*)((char*)this + 0x220); }
};

// src: PC_PDB_2019 0x142335d10
void HAL::applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc)
{
    if (GetCurrentBlendState().Mode == mode && GetCurrentBlendState().SourceAc == sourceAc &&
        GetCurrentBlendState().ForceAc == forceAc)
        return;

    if ((unsigned)mode >= Blend_Count)
        mode = Blend_None;
    mode = GetProfiler().GetBlendMode(mode);

    unsigned& fillFlags = GetFillFlags();
    fillFlags &= ~(FF_Multiply | FF_Invert);
    if (mode == Blend_Multiply || mode == Blend_Screen)
        fillFlags |= FF_Multiply;
    else if (mode == Blend_Invert)
        fillFlags |= FF_Invert;

    if (mode > Blend_Normal)
        fillFlags |= FF_Blending;
    else
        fillFlags &= ~FF_Blending;

    GetCurrentBlendState().Mode = mode;
    GetCurrentBlendState().SourceAc = sourceAc;
    GetCurrentBlendState().ForceAc = forceAc;
    applyBlendModeImpl(mode, sourceAc, forceAc);
}
}
}
}   // namespace f4m_142335d10

// @f4 0x142336020
// Scaleform::Render::HAL::destroyRenderBuffers   render_hal.cpp:662
namespace f4m_142336030 {
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(unsigned __int64, unsigned __int64, unsigned int);

void Render_HAL_destroyRenderBuffers(unsigned __int64 auiArg0)
{
	Scaleform_ArrayDataBase_ResizeNoConstruct_2(auiArg0 + 0x278, auiArg0 + 0x278, 0);
}
}   // namespace f4m_142336030

// @f4 0x142336040
// Scaleform::Render::HAL::drawCachedFilter   render_hal.h:575
namespace f4m_142336050 {
// Does nothing (an empty override or callback).
void Render_HAL_drawCachedFilter()
{
}
}   // namespace f4m_142336050

// @f4 0x1423361a0
// Scaleform::Render::HAL::drawUncachedFilter   render_hal.h:574
namespace f4m_1423361b0 {
// Does nothing (an empty override or callback).
void Render_HAL_drawUncachedFilter()
{
}
}   // namespace f4m_1423361b0

// @f4 0x142336250
// Scaleform::Render::HAL::endMaskDisplay   render_hal.cpp:1145
namespace f4m_142336260 {
struct Object;

struct Member258_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x258];
	Member258_Object k258;
	unsigned int u270;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(void*, void*, unsigned int);

void Render_HAL_endMaskDisplay(Object* apThis)
{
	apThis->u270 = 0;
	Scaleform_ArrayDataBase_ResizeNoConstruct(&apThis->k258, &apThis->k258, 0);
}
}   // namespace f4m_142336260

// @f4 0x142336270
// Scaleform::Render::HAL::getLastBlendModeOrDefault   render_hal.cpp:1090
namespace f4m_142336280 {
struct Target_142336280
{
    uint8_t unk00[0x50];        
    uint32_t value;             
};

struct Object_142336280
{
    Target_142336280* object;   
    uint8_t unk08[0x18];        
};

struct Owner_142336280
{
    uint8_t unk00[0x240];       
    Object_142336280* entries;   
    uint64_t count;             
};

uint32_t Render_HAL_getLastBlendModeOrDefault(Owner_142336280* owner)
{
    const uint64_t* __restrict countPtr = &owner->count;
    if (*countPtr >= 1)
        return ((Object_142336280*)((uint8_t*)(owner->count << 5) + (uintptr_t)owner->entries - 0x20))->object->value;
    return 1;
}
}   // namespace f4m_142336280

// @f4 0x1423362a0
// Scaleform::Render::HAL::initHAL   render_hal.cpp:340
namespace f4m_1423362b0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423362b0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eeb180[];
bool Render_RenderQueue_Initialize(uint8_t*, uint64_t);
uint8_t* Scaleform_GetCurrentThreadId();
void Scaleform_RefCountImpl_Release(uint8_t*);

struct Vol1423362b0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol1423362b0_0_uint64_t
{
    uint64_t volatile f;
};

bool Render_HAL_initHAL(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    uint32_t t7;
    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x10))();
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x28, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142d274a0;
        ((Vol1423362b0_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol1423362b0_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142eeb180;
        ((uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = 0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x14) = 0x3f400000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0x42500000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x1c) = 0x3f100000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x20) = 0x40cccccd;
        v0 = DAT_142eeb180;
        v1 = r2;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t4 = *(uint64_t*)(self + 0x28);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288));
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288) = v1;
    *(uint32_t*)(self + 0x60) = *(uint32_t*)(a1 + 0x8);
    t5 = *(uint64_t*)(a1 + 0x10);
    *(uint64_t*)(self + 0x68) = t5;
    if ((t5 == (uint64_t)0)) {
        r6 = Scaleform_GetCurrentThreadId();
        *(uint64_t*)(self + 0x68) = (uint64_t)r6;
        v2 = r6;
    } else {
        v2 = (uint8_t*)t5;
    }
    t7 = *(uint32_t*)(a1 + 0x28);
    return Render_RenderQueue_Initialize((self + 0x80), (uint64_t)t7);
}
}   // namespace f4m_1423362b0

// @f4 0x142336380
// Scaleform::Render::HAL::initMatrices   render_hal.cpp:365
namespace f4m_142336390 {
struct Local8;
class Type_146577eb0;
struct Object;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
unsigned __int64 Render_MatrixState_ctor(unsigned __int64, Object*);
void Scaleform_RefCountImpl_Release(unsigned __int64);

void Render_HAL_initMatrices(Object* apThis)
{
	Local8 kLocal8;
	Type_146577eb0* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x41;
	unsigned __int64 r0 = v0->V14(apThis, 0x2c0, &kLocal8);
	unsigned __int64 v1;
	if (r0)
	{
	unsigned __int64 r1 = Render_MatrixState_ctor(r0, apThis);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = apThis->u28;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	apThis->u28 = v1;
}
}   // namespace f4m_142336390

// @f4 0x1423363f0
// Scaleform::Render::HAL::profilerApplyUniform   render_hal.h:779
namespace f4m_142336400 {
// Does nothing (an empty override or callback).
void Render_HAL_profilerApplyUniform()
{
}
}   // namespace f4m_142336400

// @f4 0x142336400
// Scaleform::Render::HAL::profilerDrawCacheablePrimArea   render_hal.h:780
namespace f4m_142336410 {
// Does nothing (an empty override or callback).
void Render_HAL_profilerDrawCacheablePrimArea()
{
}
}   // namespace f4m_142336410

// @f4 0x142336840
// Scaleform::Render::HAL::shutdownHAL   render_hal.cpp:371
namespace f4m_142336850 {
struct ListLink {
    ListLink* prev;
    struct ListNode* next;
};

class ListNodeBase {
public:
    virtual void Unk00();
    virtual ~ListNodeBase();
};

struct ListNode : public ListNodeBase, public ListLink {
};

struct Cleanup;
void Render_RenderQueue_Shutdown(Cleanup* cleanup);

struct NodeOwner {
    bool Render_HAL_shutdownHAL();

    uint8_t unk00[0x10];
    uint32_t flags;
    uint32_t unk14;
    ListLink nodes;
    uint8_t unk28[0x58];
    uint8_t cleanup[8];
};

// Deletes every node and resets the owner.
bool NodeOwner::Render_HAL_shutdownHAL() {
    if (flags & 1) {
        ListNode* node = nodes.next;
        ListLink* sentinel = &nodes;
        while (node != static_cast<ListNode*>(sentinel)) {
            ListNode* next = node->next;
            delete node;
            node = next;
        }
        Render_RenderQueue_Shutdown(reinterpret_cast<Cleanup*>(cleanup));
        flags = 0;
    }
    return true;
}
}   // namespace f4m_142336850

// @f4 0x1423368b0
// Scaleform::Render::MatrixState::updateStereoProjection   render_hal.cpp:205
namespace f4m_1423368c0 {
struct Transform
{
    float elements[4][4];
};

struct TransformEvaluator;
struct TransformEvaluatorMethods
{
    void (*precedingMethods[3])(TransformEvaluator*);
    void (*Evaluate)(TransformEvaluator*, const Transform*, float, Transform*, Transform*, float);
};

struct TransformEvaluator
{
    TransformEvaluatorMethods* methods;
};

struct AnimatedTransform
{
    uint8_t animationState[0x5c];
    float timeOffset;
    Transform base;
    Transform forward;
    Transform inverse;
    uint8_t interpolationState[0x164];
    uint32_t mode;
    TransformEvaluator* evaluator;
};

Transform* Render_MatrixState_updateStereoProjection(AnimatedTransform* animation, float time)
{
    if (animation->mode && animation->evaluator)
    {
        TransformEvaluator* evaluator = animation->evaluator;
        float offset = -animation->timeOffset;
        if (animation->mode == 1)
        {
            Transform* output = &animation->forward;
            evaluator->methods->Evaluate(evaluator, &animation->base, offset, output, 0, time);
            return output;
        }
        if (animation->mode == 2)
        {
            Transform* output = &animation->inverse;
            evaluator->methods->Evaluate(evaluator, &animation->base, offset, 0, output, time);
            return output;
        }
    }
    return &animation->base;
}
}   // namespace f4m_1423368c0

// @f4 0x142b24990
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   render_types2d.h:365
namespace f4m_142b249a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b249a0

// @f4 0x142b249d0
// `dynamic initializer for 'Scaleform::Render::Matrix4x4<float>::Identity''   render_types2d.h:365
namespace f4m_142b249e0 {
struct Matrix_142b24170 {
    float m[4][4];
};
extern Matrix_142b24170 Render_Matrix4x4_Identity;

// Sets the global matrix at 0x1465819b0 to the identity (the same code as init_Identity_2).
void init_Identity_3()
{
    memset(&Render_Matrix4x4_Identity, 0, sizeof(Render_Matrix4x4_Identity));
    Render_Matrix4x4_Identity.m[0][0] = 1.0f;
    Render_Matrix4x4_Identity.m[1][1] = 1.0f;
    Render_Matrix4x4_Identity.m[2][2] = 1.0f;
    Render_Matrix4x4_Identity.m[3][3] = 1.0f;
}
}   // namespace f4m_142b249e0

// @f4 0x142b24a20
// `dynamic initializer for 'Scaleform::Render::HALBeginDisplayItem::Instance''   render_hal.cpp:462
namespace f4m_142b24a30 {
void destroy_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance()
{
    atexit_f(destroy_Instance);
}
}   // namespace f4m_142b24a30

// @f4 0x142b24a30
// `dynamic initializer for 'Scaleform::Render::HALEndDisplayItem::Instance''   render_hal.cpp:463
namespace f4m_142b24a40 {
void destroy_Instance_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance_2()
{
    atexit_f(destroy_Instance_2);
}
}   // namespace f4m_142b24a40

// @f4 0x142c018f0
// `dynamic atexit destructor for 'Scaleform::Render::HALBeginDisplayItem::Instance''
namespace f4m_142c01900 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb0a8;
extern void* Render_HALBeginDisplayItem_Instance;

void destroy_Instance()
{
    Render_HALBeginDisplayItem_Instance = &DAT_142eeb0a8;
}
}   // namespace f4m_142c01900

// @f4 0x142c01900
// `dynamic atexit destructor for 'Scaleform::Render::HALEndDisplayItem::Instance''
namespace f4m_142c01910 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb0a8;
extern void* Render_HALEndDisplayItem_Instance;

void destroy_Instance_2()
{
    Render_HALEndDisplayItem_Instance = &DAT_142eeb0a8;
}
}   // namespace f4m_142c01910

// @f4 0x142c01910
// `Scaleform::Render::HAL::GetEvent'::`2'::`dynamic atexit destructor for 'defaultEvent''
namespace f4m_142c01920 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb158;
extern void* defaultEvent_f;

void GetEvent_2_destroy_defaultEvent_2()
{
    defaultEvent_f = &DAT_142eeb158;
}
}   // namespace f4m_142c01920
