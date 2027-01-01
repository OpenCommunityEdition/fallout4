#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420f4ea0
// Scaleform::Alg::QuickSortSliced<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AutoTabSortFunctor>   sf_alg.h:171
namespace f4m_1420f4eb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on Swap (Kernel/SF_Alg.h:28).
// src: PC_PDB_2019 0x1420f4eb0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    template<class R>
    inline Ptr(Ptr<R> &src)
    {
        if (src) src->AddRef();
        pObject = src;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
template <typename T>   inline const T Abs(const T v);
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less)
{
    enum
    {
        Threshold = 9
    };
    if(end - start <  2) return;
    SPInt  stack[80];
    SPInt* top   = stack;
    SPInt  base  = (SPInt)start;
    SPInt  limit = (SPInt)end;
    for(;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;
        if(len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);
            i = base + 1;
            j = limit - 1;
            if(less(arr[j],    arr[i])) Swap(arr[j],    arr[i]);
            if(less(arr[base], arr[i])) Swap(arr[base], arr[i]);
            if(less(arr[j], arr[base])) Swap(arr[j], arr[base]);
            for(;;)
            {
                do i++; while( less(arr[i], arr[base]) );
                do j--; while( less(arr[base], arr[j]) );
                if( i > j )
                {
                    break;
                }
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);
            if(j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base   = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit  = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;
            for(; i < limit; j = i, i++)
            {
                for(; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if(j == base)
                    {
                        break;
                    }
                }
            }
            if(top > stack)
            {
                top  -= 2;
                base  = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
}
template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       ;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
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
    inline Point<T> Center() const     ;
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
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
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
typedef Matrix2x4<float> Matrix2F;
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
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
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
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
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
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
public:
    Matrix                  GetLevelMatrix() const              ;
public:
    bool                        IsDisplayObjContainer() const;
    DisplayObjContainer*        CharToDisplayObjContainer_Unsafe();
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    struct FillTabableParams
    {
        ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem>* Array;
        bool    TabIndexed;
        bool    InclFocusEnabled;
    };
    virtual RectF           GetFocusRect() const;
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
public:
    void                FillTabableArray(InteractiveObject::FillTabableParams* params);
};
}}
namespace Scaleform { namespace GFx {
class Sprite : public DisplayObjContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class TabIndexSortFunctor
{
public:
    inline bool operator()(const InteractiveObject* a, const InteractiveObject* b) const;
};
class AutoTabSortFunctor
{
    enum
    {
        Epsilon = 20
    };
public:
    inline bool operator()(const InteractiveObject* a, const InteractiveObject* b) const
    {
        DisplayObjectBase::Matrix ma = a->GetLevelMatrix();
        DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
        RectF aRect  = ma.EncloseTransform(a->GetFocusRect());
        RectF bRect  = mb.EncloseTransform(b->GetFocusRect());
        PointF centerA = aRect.Center();
        PointF centerB = bRect.Center();
        if (Alg::Abs(aRect.y1 - bRect.y1) <= Epsilon ||
            Alg::Abs(aRect.y2 - bRect.y2) <= Epsilon ||
            Alg::Abs(centerA.y - centerB.y) <= Epsilon)
        {
            return centerA.x < centerB.x;
        }
        return centerA.y < centerB.y;
    }
};
struct FocusGroupDescr
{
    ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
    enum
    {
        TabableArray_Initialized        = 0x1,
        TabableArray_WithFocusEnabled   = 0x2
    };
    UInt8                               TabableArrayStatus;
    void                ResetTabableArray();
    Sprite* GetModalClip(MovieImpl* proot);
};
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    FocusGroupDescr*        pFocusGroup;
    bool                    InclFocusEnabled;
};
class MovieImpl : public Movie
{
public:
    struct LevelInfo
    {
        Ptr<InteractiveObject>  pSprite;
    };
protected:
    void                FillTabableArray(const ProcessFocusKeyInfo* pfocusInfo);
public:
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
}}
template void Scaleform::Alg::QuickSortSliced<
    Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::GFx::StatMV_Other_Mem>,
    Scaleform::GFx::AutoTabSortFunctor
>(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::GFx::StatMV_Other_Mem>& arr,
  Scaleform::UPInt start, Scaleform::UPInt end, Scaleform::GFx::AutoTabSortFunctor less);

}   // namespace f4m_1420f4eb0

// @f4 0x1420f5370
// Scaleform::Alg::QuickSortSliced<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::TabIndexSortFunctor>   sf_alg.h:171
namespace f4m_1420f5380 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    uint64_t vtable;
    mutable int32_t RefCount;
    void AddRef() const { RefCount++; }
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator=(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    operator C*() const { return pObject; }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
public:
    uint8_t unk10[0xac];
    int16_t TabIndex;
};

class TabIndexSortFunctor {
public:
    bool operator()(const InteractiveObject* a, const InteractiveObject* b) const {
        return a->TabIndex < b->TabIndex;
    }
};

}  // namespace GFx

struct ArrayDH_IObj_1420f5380 {
    Ptr<GFx::InteractiveObject>* Data;
    Ptr<GFx::InteractiveObject>& operator[](size_t i) { return Data[i]; }
};

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp(a);
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1420f5380
void QuickSortSliced_1420f5380(
    ArrayDH_IObj_1420f5380& arr,
    size_t start,
    size_t end,
    GFx::TabIndexSortFunctor less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1420f5380

// @f4 0x1420fb8e0
// Scaleform::GFx::MovieImpl::ActivateFocusCapture   gfx_playerimpl.cpp:4356
namespace f4m_1420fb8f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420fb8f0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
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
public:
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class Key
{
public:
    enum Code
    {
        None            = 0,
        A               = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0            = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        KP_0            = 96,
        KP_1,
        KP_2,
        KP_3,
        KP_4,
        KP_5,
        KP_6,
        KP_7,
        KP_8,
        KP_9,
        KP_Multiply,
        KP_Add,
        KP_Enter,
        KP_Subtract,
        KP_Decimal,
        KP_Divide,
        F1              = 112,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,
        Backspace       = 8,
        Tab,
        Clear           = 12,
        Return,
        Shift           = 16,
        Control,
        Alt,
        Pause,
        CapsLock        = 20,
        Escape          = 27,
        Space           = 32,
        PageUp,
        PageDown,
        End             = 35,
        Home,
        Left,
        Up,
        Right,
        Down,
        PrintScreen     = 44,
        Insert          = 45,
        Delete,
        Help,
        NumLock         = 144,
        ScrollLock      = 145,
        LeftShift       = 160,
        RightShift,
        LeftControl,
        RightControl,
        LeftAlt,
        RightAlt,
        Semicolon       = 186,
        Equal           = 187,
        Comma           = 188,
        Minus           = 189,
        Period          = 190,
        Slash           = 191,
        Bar             = 192,
        BracketLeft     = 219,
        Backslash       = 220,
        BracketRight    = 221,
        Quote           = 222,
        OEM_AX          = 0xE1,
        OEM_102         = 0xE2,
        ICO_HELP        = 0xE3,
        ICO_00          = 0xE4,
        KeyCount
    };
};
}
namespace Scaleform { namespace GFx {
class Event : public NewOverrideBase<Stat_Default_Mem>
{
public:
    enum EventType
    {
        Unknown,
        MouseMove,
        MouseDown,
        MouseUp,
        MouseWheel,
        KeyDown,
        KeyUp,
        SceneResize,
        SetFocus,
        KillFocus,
        TouchBegin,
        TouchEnd,
        TouchMove,
        TouchTap,
        GestureBegin,
        Gesture,
        GestureEnd,
        GestureSimple,
        GamePadAnalog,
        OrientationChanged,
        AppLifecycle,
        DoShowMouse,
        DoHideMouse,
        DoSetMouseCursor,
        EnableClipping,
        DisableClipping,
		Accelerometer,
		Geolocation,
		Status,
        Char,
        IME
    };
};
class KeyEvent : public Event
{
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
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    struct KeyEntry
    {
        UInt32              WcharCode;
        UInt32              Code;
        UByte               AsciiCode;
        UInt8               KeysState;
        UInt8               KeyboardIndex;
    };
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
};
}}
namespace Scaleform {
namespace GFx {
struct FocusGroupDescr
{
};
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    FocusGroupDescr*        pFocusGroup;
    Ptr<InteractiveObject>  CurFocused;
    int                     CurFocusIdx;
    RectF                   Prev_aRect;
    UInt32                  PrevKeyCode;
    UInt32                  KeyCode;
    UInt8                   KeyboardIndex;
    UInt8                   KeysState;
    bool                    ManualFocus;
    bool                    InclFocusEnabled;
    bool                    Initialized;
    ProcessFocusKeyInfo():pFocusGroup(0), CurFocusIdx(-1),PrevKeyCode(0),KeyCode(0),
        KeyboardIndex(0), KeysState(0), ManualFocus(false),InclFocusEnabled(false),
        Initialized(false) {}
};
class MovieImpl : public Movie
{
public:
    void                ProcessFocusKey(Event::EventType event,
                                        const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                        ProcessFocusKeyInfo* pfocusInfo);
    void                FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo);
public:
    void                ActivateFocusCapture(unsigned controllerIdx);
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ActivateFocusCapture(unsigned controllerIdx)
{
    ProcessFocusKeyInfo focusKeyInfo;
    InputEventsQueue::QueueEntry::KeyEntry keyEntry;
    keyEntry.Code = Key::Tab;
    keyEntry.KeysState = 0;
    keyEntry.KeyboardIndex = (UInt8)controllerIdx;
    ProcessFocusKey(KeyEvent::KeyDown, keyEntry, &focusKeyInfo);
    FinalizeProcessFocusKey(&focusKeyInfo);
}
}}
}   // namespace f4m_1420fb8f0

// @f4 0x1420fc240
// Scaleform::GFx::MovieImpl::Advance   gfx_playerimpl.cpp:1398
namespace f4m_1420fc250 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::Advance (with Capture,
//      ProcessUnloadQueue, UpdateAllRenderNodes, ResetTabableArrays inlined as in the game)

typedef unsigned __int64 UPInt;
typedef unsigned __int64 UInt64;
typedef unsigned long UInt32;
typedef unsigned char UInt8;
typedef unsigned short UInt16;

extern "C" void* memmove(void*, const void*, UPInt);
extern "C" void* memset(void*, int, UPInt);
extern "C" void* memcpy(void*, const void*, UPInt);
extern "C" float fmodf(float, float);
extern unsigned char stateQuery[];
// The library writes (float)fmod(TimeRemainder, FrameTime) with float arguments: that is the C++ float
// overload from the compiler's <math.h>, an inline wrapper around fmodf. Reproduced here (no CRT include).
inline float fmod(float _X, float _Y)
    {return (fmodf(_X, _Y)); }

namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
    void Release();
};

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C& robj)
    {
        int __dz0 = 0; (void)__dz0;
        if (pObject) pObject->Release();
        pObject = &robj;
        return *this;
    }
    Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    const ValueType* GetFirst() const { return (const ValueType*)Root.pNext; }
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const
    {
        return p == (const ValueType*)&Root;
    }
private:
    ListNode<B> Root;
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH {
    static void Destruct(T* pobj) { pobj->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, int SID>
struct AllocatorDH {
};

template<class T, class A, class P>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    P Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        (void)oldSize;
    }
};

template<class T, class A, class P>
struct ArrayDataDH : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        (void)oldSize;
    }
    const void* pHeap;
};

template<class T, int SID, class P = ArrayDefaultPolicy>
class ArrayLH {
public:
    typedef AllocatorLH<T, SID> AllocatorType;
    ArrayData<T, AllocatorLH<T, SID>, P> Data;

    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }
    void Clear() { Data.Resize(0); }
    void RemoveAt(UPInt index)
    {
        if ((&Data.Size)[0] == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
};

template<class T, int SID, class P = ArrayDefaultPolicy>
class ArrayDH {
public:
    ArrayDataDH<T, AllocatorDH<T, SID>, P> Data;
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
};

class AmpStats;
class MemoryHeap;

class Timer {
public:
    static UInt64 GetProfileTicks();
};

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{ return (a < b) ? a : b; }
}

namespace Render {

template<typename T> class Matrix3x4;

template<class T> class Rect
{
public:
    T x1, y1, x2, y2;
};

class TreeContainer;
class DrawableImageContext;
class ThreadCommandQueue;

class ScreenToWorld
{
public:
    UInt64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    UInt64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    UInt64 unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    UInt64 unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    using Matrix2x4Data<T>::M;

    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);

    inline void        SetMatrix(const Matrix2x4 &m);
    void     SetIdentity();
    void     SetInverse(const Matrix2x4& m);
    Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&      Invert();
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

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
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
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
    *(M[0] + 2) = *(M[1] + 2) = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}

template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;

        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}

typedef Matrix2x4<float> Matrix2F;

template<typename T> class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    // Q14: rows 16-byte aligned. Not in the kit; from the library's public source as I recall it
    // (Render_Matrix3x4.h wraps this member in SF_SIMD_ALIGN). The frame shows the matrices at 16-byte offsets.
    __declspec(align(16)) T M[Rows][4];
};

template<typename T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;
    typedef Matrix3x4 Matrix3F;

    Matrix3x4()                              { SetIdentity(); }
    inline Matrix3x4(
        T v1, T v2, T v3, T v4,
        T v5, T v6, T v7, T v8,
        T v9, T v10, T v11, T v12
        )
    {
        M[0][0] = v1;
        M[0][1] = v2;
        M[0][2] = v3;
        M[0][3] = v4;

        M[1][0] = v5;
        M[1][1] = v6;
        M[1][2] = v7;
        M[1][3] = v8;

        M[2][0] = v9;
        M[2][1] = v10;
        M[2][2] = v11;
        M[2][3] = v12;
    }
    Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
    void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }

    void MultiplyMatrix(const Matrix3F& m1, const Matrix3F& m2);
    void MultiplyMatrix(const Matrix2x4<T>& m1, const Matrix3F& m2);

    void Prepend(const Matrix3x4 &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixThis, matrixA);
    }
    void Append(const Matrix3x4 &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixA, matrixThis);
    }
    void Append(const Matrix2x4<T> &matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixA, matrixThis);
    }
    inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
    {
        Set(m);
        return *this;
    }
    inline Matrix3x4<T> GetInverse() const;
    T&   Tx() { return M[0][3]; }
    T&   Ty() { return M[1][3]; }
    T&   Tz() { return M[2][3]; }
    T    Tx() const { return M[0][3]; }
    T    Ty() const { return M[1][3]; }
    T    Tz() const { return M[2][3]; }
    void  Invert()                          { *this = GetInverse(); }
};

template<typename T>
inline void Matrix3x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
}
    template<typename T>
    inline Matrix3x4<T> Matrix3x4<T>::GetInverse() const
    {
        T m00 = M[0][0], m01 = M[0][1], m02 = M[0][2], m03 = M[0][3];
        T m10 = M[1][0], m11 = M[1][1], m12 = M[1][2], m13 = M[1][3];
        T m20 = M[2][0], m21 = M[2][1], m22 = M[2][2], m23 = M[2][3];
        T m30 = 0, m31 = 0, m32 = 0, m33 = 1;

        T v0 = m20 * m31 - m21 * m30;
        T v1 = m20 * m32 - m22 * m30;
        T v2 = m20 * m33 - m23 * m30;
        T v3 = m21 * m32 - m22 * m31;
        T v4 = m21 * m33 - m23 * m31;
        T v5 = m22 * m33 - m23 * m32;

        T t00 = + (v5 * m11 - v4 * m12 + v3 * m13);
        T t10 = - (v5 * m10 - v2 * m12 + v1 * m13);
        T t20 = + (v4 * m10 - v2 * m11 + v0 * m13);
        T t30 = - (v3 * m10 - v1 * m11 + v0 * m12);

        T det = (t00 * m00 + t10 * m01 + t20 * m02 + t30 * m03);
        if (det == 0)
        {
            // Not invertible - this happens sometimes (ie. sample6.Swf)
            // Arbitrary fallback, set to identity and negate translation
            Matrix3x4<T> tmp;   // identity
            tmp.Tx() = -Tx();
            tmp.Ty() = -Ty();
            tmp.Tz() = -Tz();
            return tmp;
        }
        T invDet = 1 / det;

        T d00 = t00 * invDet;
        T d10 = t10 * invDet;
        T d20 = t20 * invDet;
//        T d30 = t30 * invDet;

        T d01 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d11 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d21;
        d21 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d31 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        v0 = m10 * m31 - m11 * m30;
        v1 = m10 * m32 - m12 * m30;
        v2 = m10 * m33 - m13 * m30;
        v3 = m11 * m32 - m12 * m31;
        v4 = m11 * m33 - m13 * m31;
        v5 = m12 * m33 - m13 * m32;

        T d02 = + (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d12 = - (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d22 = + (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d32 = - (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        v0 = m21 * m10 - m20 * m11;
        v1 = m22 * m10 - m20 * m12;
        v2 = m23 * m10 - m20 * m13;
        v3 = m22 * m11 - m21 * m12;
        v4 = m23 * m11 - m21 * m13;
        v5 = m23 * m12 - m22 * m13;

        T d03 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
        T d13 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
        T d23 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
//        T d33 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

        return Matrix3x4<T>(
            d00, d01, d02, d03,
            d10, d11, d12, d13,
            d20, d21, d22, d23
            );
    }

    //////////////////////////////////////////////////////////////////////////
    // ** End Inline Implementation
    //////////////////////////////////////////////////////////////////////////


typedef Matrix3x4<float> Matrix3F;

namespace ContextImpl {

class EntryData
{
public:
    virtual ~EntryData() {}
protected:
    UInt16 unk08;
    UInt16 Flags;
    UInt32 unk0C;
};

class NodeData : public EntryData
{
    Matrix3F M34;
public:
    bool Is3D() const { return (Flags & 0x200) != 0; }
    const Matrix2F& M2D() const { return *(Matrix2F*)(void*)&M34; }
    const Matrix3F& M3D() const { return M34; }
};

class EntryChange
{
public:
    void*    pNode;
    unsigned ChangeBits;
};

class SnapshotPage
{
public:
    UInt64     unk00, unk08, unk10, unk18, unk20;
    EntryData* pData[1];
};

class Entry
{
protected:
    EntryChange* pChange;
    UPInt        RefCount;
    void*        pNative;
    void*        pRenderer;
    Entry*       pParent;
    void*        PNodePrev;
    void*        PNodeNext;
public:
    EntryChange* GetChange() const { return pChange; }
    Entry*       GetParent() const { return pParent; }
    inline const EntryData* GetReadOnlyDataBase() const;
};

class EntryPage
{
public:
    UInt64        unk00, unk08, unk10, unk18;
    SnapshotPage* pSnapshotPage;
    UInt64        unk28, unk30;
    Entry         Entries[1];
};

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(4096-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetData() const
    {
        return pPage->pSnapshotPage->pData[Index];
    }
};

const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}

template<class T> struct DisplayHandle
{
    void* pHandle;
};

class Context
{
public:
    bool ContextImpl_Context_HasChanges() const;
    bool HasChanges() const { return ContextImpl_Context_HasChanges(); }
    bool Capture();
private:
    UInt64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    UInt64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    UInt64 unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    UInt64 unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    UInt64 unk100, unk108;
};

}

class TreeNode : public ContextImpl::Entry
{
public:
    typedef ContextImpl::NodeData NodeData;

    bool HasChanges(unsigned cb) const
    {
        if (GetChange())
            return (GetChange()->ChangeBits & cb) != 0;
        return false;
    }
    TreeNode* GetParent() const { return static_cast<TreeNode*>(ContextImpl::Entry::GetParent()); }
    const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    const Matrix2F&   M2D() const { return GetReadOnlyData()->M2D(); }
    const Matrix3F&   M3D() const { return GetReadOnlyData()->M3D(); }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
    void SetMatrix(const Matrix2F& m);
    void SetMatrix3D(const Matrix3F& m);
};

class TreeRoot : public TreeNode {};

}

namespace GFx {

using Render::Matrix2F;
using Render::Matrix3F;
using Render::TreeNode;
using Render::TreeRoot;

template<int mask> inline void G_SetFlag(UInt32& flags, bool b)
{
    if (b) flags |= mask; else flags &= ~mask;
}
template<int mask> inline bool G_IsFlagSet(UInt32 flags)
{
    return (flags & mask) != 0;
}

class Log : public RefCountVImpl {
public:
    static Log* Scaleform_Log_GetGlobalLog();
    static Log* GetGlobalLog() { return Scaleform_Log_GetGlobalLog(); }
};

class State : public RefCountVImpl {
public:
    enum StateType { State_None };
    StateType SType;
};

class UserEventHandler : public State {};
class FSCommandHandler : public State {};
class ExternalInterface : public State {};
class ActionControl : public State {
public:
    enum ActionControlFlags
    {
        Action_Verbose              = 0x01,
        Action_ErrorSuppress        = 0x02,
        Action_LogRootFilenames     = 0x04,
        Action_LogChildFilenames    = 0x08,
        Action_LongFilenames        = 0x10
    };
    unsigned ActionFlags;
    unsigned GetActionFlags() const { return ActionFlags; }
};
class LogState : public State {
public:
    void*    pLogBaseVt;
    Ptr<Log> pLog;
    Log*     GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
};
class FontLib : public State {};
class FontMap : public State {};
class FontProvider : public State {};
class Translator : public State {};

class StateBag {
public:
    virtual ~StateBag();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const;
};

class StateBagImpl {
public:
    void*    pVt;
    int      RefCount;
    StateBag Bag;
    void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const
    { Bag.GetStatesAddRef(pstates, pstateTypes, count); }
};

class FontManagerStates {
public:
    UInt8 CheckStateChange(FontLib* pfl, FontMap* pfm, FontProvider* pfp, Translator* ptr);
};

class FontManager {
public:
    virtual ~FontManager();
    virtual void f01();
    virtual void f02();
    virtual void CleanCache();
};

class BindTaskData {
public:
    UInt64   unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    UInt64   unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    UInt64   unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    UInt64   unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    UInt32   unkF0;
    // Q14: volatile. Not in the kit; from the library's public source as I recall it (the loader thread
    // updates this count). The bytes show the field re-read through pDefImpl on every loop pass.
    volatile UInt32 BytesLoaded;
};

class MovieDefImpl {
public:
    virtual ~MovieDefImpl();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual unsigned GetLoadingFrame() const;
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual float GetFrameRate() const;
    UInt64            unk08, unk10, unk18, unk20, unk28, unk30;
    BindTaskData*     pBindData;
    UInt32 GetBytesLoaded() const { return pBindData->BytesLoaded; }
    void AddRef();
    void Release();
};

class MovieDefRootNode : public ListNode<MovieDefRootNode>
{
public:
    virtual ~MovieDefRootNode();
    unsigned         SpriteRefCount;
    MovieDefImpl*    pDefImpl;
    unsigned         LoadingFrame;
    UInt32           BytesLoaded;
    bool             ImportFlag;
    Ptr<FontManager> pFontManager;
};



class DisplayObjectBase
{
public:
    struct IndirectTransformDataType
    {
        Matrix3F OrigTransformMatrix;
        bool     IsOrig3D;
    };
    TreeNode* GetRenderNode() const;
    const IndirectTransformDataType* GetIndirectTransformData() const { return pIndXFormData; }
private:
    UInt64                     unk00, unk08, unk10, unk18, unk20, unk28;
    UInt64                     unk30, unk38, unk40, unk48, unk50, unk58;
    IndirectTransformDataType* pIndXFormData;
};

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void OnEventUnload();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void SetStateChangeFlags(UInt8 flags);
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual unsigned GetLoadingFrame() const;
    virtual void ExecuteFrame0Events();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual bool RemoveDisplayObject(DisplayObjectBase* ch);

    UInt64             unk10, unk18, unk20, unk28, unk30;
    InteractiveObject* pParent;
    UInt64             unk40, unk48, unk50, unk58, unk60, unk68;
    UInt64             unk70, unk78, unk80, unk88, unk90, unk98;
    InteractiveObject* pNextUnloaded;
    InteractiveObject* GetParent() const { return pParent; }
};

class DisplayObjContainer : public InteractiveObject {};

class ASIntervalTimerIntf : public RefCountVImpl {
public:
    virtual void i01();
    virtual void Invoke(class MovieImpl* proot, float frameTime);
    virtual bool IsActive() const;
    virtual void Clear();
    virtual void i05();
    virtual UInt64 GetNextInvokeTime() const;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void v01() = 0;
    virtual void AdvanceFrame(bool nextFrame) = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void DoActions() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void SuspendGC(bool) = 0;
};

class DrawingContextBase { public: virtual ~DrawingContextBase(); int RefCount; };
class DrawingContext : public DrawingContextBase, public ListNode<DrawingContext>
{
public:
    UInt64   unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    UInt64   unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    UInt64   unkA0, unkA8, unkB0, unkB8, unkC0;
    UInt32   unkC8;
    UInt8    States;
    enum { State_Dirty = 0x80 };
    bool    IsDirty() const { return (States & State_Dirty) != 0; }
    void UpdateRenderNode();
};

class LoadQueueEntry;
class LoadQueueEntryMT;
class ObjectInterface;
class ExternalLibPtr;
class ReturnValueHolder;
class IMECandidateListStyle;
class MultitouchInterface;

struct Viewport
{
    UInt32 BufferWidth, BufferHeight, Left, Top, Width, Height;
    UInt32 ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
    UInt32 Flags;
    float  Scale, AspectRatio;
};

struct InputEventsQueue
{
    struct QueueEntry
    {
        UInt64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    };
    QueueEntry Queue[100];
    UInt64     unk1F40, unk1F48, unk1F50, unk1F58;
};

struct MouseState
{
    UInt64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
};

struct KeyboardState
{
    UInt64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    UInt64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    UInt64 unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    UInt64 unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    UInt64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    UInt64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    UInt64 unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    UInt64 unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    UInt64 unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    UInt64 unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    UInt64 unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    UInt64 unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    UInt64 unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    UInt64 unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    UInt64 unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    UInt64 unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    UInt64 unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    UInt64 unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    UInt64 unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    UInt64 unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    UInt64 unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    UInt64 unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    UInt64 unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    UInt64 unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    UInt64 unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    UInt64 unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    UInt64 unk680;
};

struct DragState
{
    UInt64 unk00, unk08, unk10, unk18, unk20, unk28;
};
struct FocusGroupDescr
{
    void*                              FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, 327> TabableArray;
    void*                              LastFocused;
    void*                              ModalClip;
    UInt32                             LastFocusKeyCode;
    UInt32                             unk3C;
    UInt64                             unk40, unk48;
    bool                               FocusRectShown;
    enum
    {
        TabableArray_Initialized        = 0x1,
        TabableArray_WithFocusEnabled   = 0x2
    };
    UInt8                              TabableArrayStatus;
    UInt16                             unk52;
    UInt32                             unk54;
    UInt64                             unk58;
    void ResetTabableArray()
    {
        if (TabableArrayStatus & TabableArray_Initialized)
        {
            TabableArray.Resize(0);
            TabableArrayStatus = 0;
        }
    }
};

class MovieImpl
{
public:
    enum FlagsType
    {
        Flag_CachedLogFlag          = 0x00000002,
        Flag_VerboseAction          = 0x00000004,
        Flag_LogRootFilenames       = 0x00000008,
        Flag_LogChildFilenames      = 0x00000010,
        Flag_LogLongFilenames       = 0x00000020,
        Flag_SuppressActionErrors   = 0x00000040,
        Flag_NeedMouseUpdate        = 0x00000080,
        Flag_LevelClipsChanged      = 0x00000100,
        Flag_AdvanceCalled          = 0x00000200,
        Flag_HasChanges             = 0x00000400,
        Flag_Paused                 = 0x00100000
    };
    enum Flags2Type
    {
        Flag2_RegisteredFontsChanged = 0x00000002
    };

    struct LevelInfo {
        int Level;
        Ptr<DisplayObjContainer> pSprite;
    };

    struct IndirectTransPair
    {
        Ptr<TreeNode>               TransformParent;
        Ptr<DisplayObjectBase>      Obj;
        void*                       OriginalParent;
        mutable int                 OrigParentDepth;
    };

    virtual ~MovieImpl();
    virtual float Advance(float deltaT, unsigned frameCatchUpCount, bool capture);
    virtual void Capture(bool onChangeOnly = true);

    void ProcessMovieDefToKillList();
    void ProcessInput();
    void ProcessLoadQueue();
    void ProcessUnloadQueue();
    void AdvanceFrame(bool nextFrame, float framePos);
    bool AreRegisteredFontsChanged() const { return G_IsFlagSet<Flag2_RegisteredFontsChanged>(Flags2); }
    void UpdateAllRenderNodes();
    void UpdateAllDrawingContexts();
    void ResetTabableArrays();
protected:
    void UpdateFocusRectRenderNodes();
public:

    // Movie base members (vtable pointer at 0)
    UInt64                          unk08;
    UInt64                          unk10;
    ASMovieRootBase*                pASMovieRoot;

    LoadQueueEntry*                 pLoadQueueHead;
    UInt32                          LastLoadQueueEntryCnt;
    UInt32                          unk2C;
    Ptr<AmpStats>                   AdvanceStats;
    ObjectInterface*                pObjectInterface;
    MemoryHeap*                     pHeap;
    Ptr<MovieDefImpl>               pMainMovieDef;
    InteractiveObject*              pMainMovie;
    ArrayLH<LevelInfo, 327>         MovieLevels;
    List<MovieDefRootNode>          RootMovieDefNodes;
    StateBagImpl*                   pStateBag;
    Ptr<TreeRoot>                   pRenderRoot;
    Render::ContextImpl::DisplayHandle<TreeRoot> hDisplayRoot;
    Ptr<Render::TreeContainer>      pTopMostRoot;
    Viewport                        mViewport;
    float                           PixelScale;
    float                           ViewScaleX;
    float                           ViewScaleY;
    float                           ViewOffsetX;
    float                           ViewOffsetY;
    UInt32                          ViewScaleMode;
    UInt32                          ViewAlignment;
    Render::Rect<float>             VisibleFrameRect;
    Render::Rect<float>             SafeRect;
    Matrix2F                        ViewportMatrix;
    Render::ScreenToWorld           ScreenToWorld;
    Ptr<Log>                        pCachedLog;
    Ptr<UserEventHandler>           pUserEventHandler;
    Ptr<FSCommandHandler>           pFSCommandHandler;
    Ptr<ExternalInterface>          pExtIntfHandler;
    FontManagerStates*              pFontManagerStates;
    ExternalLibPtr*                 pXMLObjectManager;
    UInt64                          TimeElapsed;
    float                           TimeRemainder;
    float                           FrameTime;
    unsigned                        ForceFrameCatchUp;
    UInt32                          unk264;
    GFx::InputEventsQueue           InputEventsQueue;
    UInt32                          BackgroundColor;
    UInt32                          unk21CC;
    MouseState                      mMouseState[1];
    unsigned                        MouseCursorCount;
    unsigned                        ControllerCount;
    void*                           UserData;
    KeyboardState                   KeyboardStates[1];
    ReturnValueHolder*              pRetValHolder;
    UInt32                          InstanceNameCount;
    UInt32                          unk28C4;
    DragState                       CurrentDragStates[1];
    void*                           StickyVariables;
    ArrayLH<Ptr<InteractiveObject>, 327> TopmostLevelCharacters;
    UInt64                          StartTickMs;
    UInt64                          PauseTickMs;
    ArrayLH<Ptr<ASIntervalTimerIntf>, 327> IntervalTimers;
    int                             LastIntervalTimerId;
    UInt32                          unk2944;
    Ptr<Render::TreeContainer>      FocusRectContainerNode;
    FocusGroupDescr                 FocusGroups[16];
    unsigned                        FocusGroupsCnt;
    UInt8                           FocusGroupIndexes[16];
    bool                            FocusRectChanged;
    InteractiveObject*              pPlayListHead;
    InteractiveObject*              pPlayListOptHead;
    InteractiveObject*              pUnloadListHead;
    UInt32                          Flags;
    UInt32                          Flags2;
    IMECandidateListStyle*          pIMECandidateListStyle;
    LoadQueueEntryMT*               pLoadQueueMTHead;
    void*                           RegisteredFontsData;
    UPInt                           RegisteredFontsSize;
    UPInt                           RegisteredFontsCapacity;
    List<DrawingContext>            DrawingContextList;
    void*                           MovieDefKillListData;
    UPInt                           MovieDefKillListSize;
    UPInt                           MovieDefKillListCapacity;
    Ptr<ASMovieRootBase>            pSavedASMovieRoot;
    Render::ContextImpl::Context    RenderContext;
    char                            PreviouslyCaptured;
    Ptr<Render::DrawableImageContext> DIContext;
    Render::ThreadCommandQueue*     pRTCommandQueue;
    Ptr<MultitouchInterface>        MultitouchHAL;
    UInt32                          MultitouchMode;
    UInt32                          unk3114;
    Ptr<InteractiveObject>          GestureTopMostChar;
    UInt32                          DeviceOrientation;
    UInt32                          unk3124;
    IndirectTransPair*              IndirectTransformPairsData;
    UPInt                           IndirectTransformPairsSize;
    UPInt                           IndirectTransformPairsCapacity;
};


// @f4-second-body 0x142106700
void MovieImpl::ProcessUnloadQueue()
{
    if (pUnloadListHead)
    {
        InteractiveObject* pnextCh = 0;
        for (InteractiveObject* pcurCh = pUnloadListHead; pcurCh; pcurCh = pnextCh)
        {
            pnextCh = pcurCh->pNextUnloaded;
            pcurCh->pNextUnloaded = 0;
            pcurCh->OnEventUnload();

            InteractiveObject* pparent = pcurCh->GetParent();
            if (pparent)
                pparent->RemoveDisplayObject((DisplayObjectBase*)pcurCh);

            pcurCh->Release();
        }
        pUnloadListHead = 0;
    }
}

// @f4-second-body 0x14210b960
void MovieImpl::UpdateAllRenderNodes()
{
    UpdateAllDrawingContexts();
    if (FocusRectChanged)
        UpdateFocusRectRenderNodes();
}
inline void MovieImpl::UpdateAllDrawingContexts()
{
    DrawingContext* curDC = DrawingContextList.GetFirst();
    for (; !DrawingContextList.IsNull(curDC); curDC = curDC->pNext)
    {
        if (curDC->IsDirty())
        {
            curDC->UpdateRenderNode();
        }
    }
}
inline void MovieImpl::ResetTabableArrays()
{
    for (unsigned i = 0; i < FocusGroupsCnt; ++i)
    {
        FocusGroups[i].ResetTabableArray();
    }
}

// @f4-second-body 0x1420fdad0
void MovieImpl::Capture(bool onChangeOnly)
{
    if (!onChangeOnly || RenderContext.HasChanges() || MovieDefKillListSize != 0)
    {
        if (IndirectTransformPairsSize)
        {
            for (UPInt i = 0, n = IndirectTransformPairsSize; i < n; ++i)
            {
                const IndirectTransPair& p = IndirectTransformPairsData[i];

                TreeNode* node = p.Obj->GetRenderNode();

                const unsigned CHBITS = 0x80040181u;

                bool changed = node->HasChanges(CHBITS);
                if (!changed)
                {
                    TreeNode* cur;
                    int depth = 0;
                    for (cur = p.TransformParent; cur && cur != pRenderRoot; cur = cur->GetParent(), ++depth)
                    {
                        if (cur->HasChanges(CHBITS))
                        {
                            changed = true;
                            break;
                        }
                    }
                    if (depth != p.OrigParentDepth)
                    {
                        changed = true;
                        p.OrigParentDepth = depth;
                    }
                    else if (!changed)
                    {
                        for (cur = node->GetParent() ; cur && cur != pRenderRoot; cur = cur->GetParent())
                        {
                            if (cur->HasChanges(CHBITS))
                            {
                                changed = true;
                                break;
                            }
                        }
                    }
                }

                if (changed)
                {
                    const DisplayObjectBase::IndirectTransformDataType* ixf =
                        p.Obj->GetIndirectTransformData();
                    Matrix3F revm(ixf->OrigTransformMatrix);
                    bool _3d = (&ixf->IsOrig3D)[0];
                    for (TreeNode* cur = p.TransformParent; cur && cur != pRenderRoot; cur = cur->GetParent())
                    {
                        if (cur->Is3D())
                        {
                            revm.Append(cur->M3D());
                            _3d = true;
                        }
                        else
                            revm.Append(cur->M2D());
                    }

                    Matrix3F wm;
                    for (TreeNode* cur = node->GetParent() ; cur && cur != pRenderRoot; cur = cur->GetParent())
                    {
                        if (cur->Is3D())
                        {
                            wm.Append(cur->M3D());
                            _3d = true;
                        }
                        else
                            wm.Append(cur->M2D());
                    }
                    if (_3d)
                    {
                        wm.Invert();
                        wm.Prepend(revm);
                        node->SetMatrix3D(wm);
                    }
                    else
                    {
                        Matrix2F& revm2 = *(Matrix2F*)(void*)&revm;
                        Matrix2F& wm2 = *(Matrix2F*)(void*)&wm;
                        wm2.Invert();
                        wm2.Prepend(revm2);
                        node->SetMatrix(wm2);
                    }
                }
            }
        }

        G_SetFlag<Flag_HasChanges>(Flags,
            (G_IsFlagSet<Flag_HasChanges>(Flags) || RenderContext.HasChanges()));

        pASMovieRoot->SuspendGC(true);
        RenderContext.Capture();
        pASMovieRoot->SuspendGC(false);

        PreviouslyCaptured = 1;
    }
    else if (PreviouslyCaptured > 0)
    {
        pASMovieRoot->SuspendGC(true);
        RenderContext.Capture();
        pASMovieRoot->SuspendGC(false);

        --PreviouslyCaptured;
    }
}

// src: PC_PDB_2019 0x1420fc250
float MovieImpl::Advance(float deltaT, unsigned frameCatchUpCount, bool capture)
{
    if (G_IsFlagSet<Flag_Paused>(Flags))
    {
        if (capture)
            MovieImpl::Capture();
        return 0.05f;
    }

    if (!pMainMovie)
    {
        if (capture)
            MovieImpl::Capture();
        return pMainMovieDef ? (1.0f / pMainMovieDef->GetFrameRate()) : 0.0f;
    }

    int __kp0 = 0; (void)__kp0;
    int __kp1 = 0; (void)__kp1;
    int __kp2 = 0; (void)__kp2;
    int __kp3 = 0; (void)__kp3;
    int __kp4 = 0; (void)__kp4;
    int __kp5 = 0; (void)__kp5;
    int __kp6 = 0; (void)__kp6;
    int __kp7 = 0; (void)__kp7;
    int __kp8 = 0; (void)__kp8;
    int __kp9 = 0; (void)__kp9;
    int __kp10 = 0; (void)__kp10;
    int __kp11 = 0; (void)__kp11;
    int __kp12 = 0; (void)__kp12;
    int __kp13 = 0; (void)__kp13;
    int __kp14 = 0; (void)__kp14;
    int __kp15 = 0; (void)__kp15;
    ProcessMovieDefToKillList();

    

    if (deltaT < 0.0f)
    {
        deltaT = 0.0f;
    }

    G_SetFlag<Flag_AdvanceCalled>(Flags, true);

    Ptr<ActionControl>           pac;

    State*                        pstates[10]    = {0,0,0,0,0,0,0,0,0,0};
    pStateBag->GetStatesAddRef(pstates, (const State::StateType*)stateQuery, 9);

    Ptr<LogState> logState;

    pUserEventHandler   = *(UserEventHandler*)  pstates[0];
    pFSCommandHandler   = *(FSCommandHandler*)  pstates[1];
    pExtIntfHandler     = *(ExternalInterface*) pstates[2];
    pac                 = *(ActionControl*)     pstates[3];
    logState            = *(LogState*)          pstates[4];
    pCachedLog = logState ? logState->GetLog() : 0;

    UInt8 stateChangeFlag = 0u;
    {
        Ptr<FontLib>      fl = *(FontLib*)            pstates[5];
        Ptr<FontMap>      fm = *(FontMap*)            pstates[6];
        Ptr<FontProvider> fp = *(FontProvider*)       pstates[7];
        Ptr<Translator>   tr = *(Translator*)         pstates[8];
        stateChangeFlag = pFontManagerStates->CheckStateChange(fl,fm,fp,tr);
    }

    G_SetFlag<Flag_CachedLogFlag>(Flags, true);

    if (pac)
    {
        G_SetFlag<Flag_VerboseAction>(Flags, (pac->GetActionFlags() & ActionControl::Action_Verbose) != 0);
        G_SetFlag<Flag_SuppressActionErrors>(Flags, (pac->GetActionFlags() & ActionControl::Action_ErrorSuppress) != 0);
        G_SetFlag<Flag_LogRootFilenames>(Flags, (pac->GetActionFlags() & ActionControl::Action_LogRootFilenames) != 0);
        G_SetFlag<Flag_LogLongFilenames>(Flags, (pac->GetActionFlags() & ActionControl::Action_LongFilenames) != 0);
        G_SetFlag<Flag_LogChildFilenames>(Flags, (pac->GetActionFlags() & ActionControl::Action_LogChildFilenames) != 0);
    }
    else
    {
        G_SetFlag<Flag_VerboseAction>(Flags, 0);
        G_SetFlag<Flag_SuppressActionErrors>(Flags, 0);
        G_SetFlag<Flag_LogRootFilenames>(Flags, 0);
        G_SetFlag<Flag_LogLongFilenames>(Flags, 0);
        G_SetFlag<Flag_LogChildFilenames>(Flags, 0);
    }

    MovieDefRootNode *pdefNode = RootMovieDefNodes.GetFirst();
    while(!RootMovieDefNodes.IsNull(pdefNode))
    {
        if (!pdefNode->ImportFlag)
        {
            pdefNode->BytesLoaded  = pdefNode->pDefImpl->GetBytesLoaded();
            pdefNode->LoadingFrame = pdefNode->pDefImpl->GetLoadingFrame();
        }

        if (stateChangeFlag)
            pdefNode->pFontManager->CleanCache();

        pdefNode = pdefNode->pNext;
    }

    if (stateChangeFlag || AreRegisteredFontsChanged())
    {
        for (unsigned i = 0; i < MovieLevels.GetSize(); i++)
            MovieLevels[i].pSprite->SetStateChangeFlags(stateChangeFlag);
    }

    if ((pMainMovie->GetLoadingFrame() == 0))
    {
        if (capture)
            MovieImpl::Capture();
        G_SetFlag<Flag_CachedLogFlag>(Flags, 0);
        return 0;
    }

    unsigned   movieIndex;
    if (G_IsFlagSet<Flag_LevelClipsChanged>(Flags) && (pMainMovie->GetLoadingFrame() > 0))
    {
        G_SetFlag<Flag_LevelClipsChanged>(Flags, false);
        for (movieIndex = (unsigned)MovieLevels.GetSize(); movieIndex > 0; movieIndex--)
        {
            MovieLevels[movieIndex-1].pSprite->ExecuteFrame0Events();
        }

        pASMovieRoot->DoActions();
        ProcessUnloadQueue();
        ProcessLoadQueue();
    }

    TimeElapsed += UInt64(deltaT * 1000000.f);
    TimeRemainder += deltaT;

    UInt64 advanceStart = Timer::GetProfileTicks();
    float minDelta = FrameTime;

    if (IntervalTimers.GetSize() > 0)
    {
        UInt64 minDeltaMicroSecs = static_cast<UInt64>(minDelta * 1000000.f);
        UPInt i, n;
        unsigned needCompress = 0;
        for (i = 0, n = IntervalTimers.GetSize(); i < n; ++i)
        {
            if (IntervalTimers[i] && IntervalTimers[i]->IsActive())
            {
                IntervalTimers[i]->Invoke(this, FrameTime);

                UInt64 delta = IntervalTimers[i]->GetNextInvokeTime() - TimeElapsed;
                if (delta < minDeltaMicroSecs)
                {
                    minDeltaMicroSecs = delta;
                }
            }
            else
            {
                ++needCompress;
            }
        }
        if (needCompress)
        {
            n = IntervalTimers.GetSize();
            unsigned j;
            for (i = j = 0; i < n; ++i)
            {
                if (!IntervalTimers[j] || !IntervalTimers[j]->IsActive())
                {
                    IntervalTimers[j]->Clear();
                    IntervalTimers.RemoveAt(j);
                }
                else
                    ++j;
            }
        }
        minDelta = minDeltaMicroSecs * 1000000.f;
    }

    ProcessInput();

    if (TimeRemainder >= FrameTime)
    {
        pASMovieRoot->DoActions();

        bool frameCatchUp = frameCatchUpCount > 0 || ForceFrameCatchUp > 0;
        do
        {
            if (frameCatchUp)
                TimeRemainder -= FrameTime;
            else
                TimeRemainder = (float)fmod(TimeRemainder, FrameTime);

            float framePos = (TimeRemainder >= FrameTime) ? 0.0f : (TimeRemainder / FrameTime);

            {
                AdvanceFrame(1, framePos);
            }

            pASMovieRoot->DoActions();
            ProcessUnloadQueue();
            ProcessLoadQueue();
            if (ForceFrameCatchUp > 0)
                ForceFrameCatchUp--;

        } while((frameCatchUpCount-- > 0 && TimeRemainder >= FrameTime) || ForceFrameCatchUp > 0);
        G_SetFlag<Flag_NeedMouseUpdate>(Flags, true);

        pASMovieRoot->AdvanceFrame(true);
    }
    else
    {
        float framePos = TimeRemainder / FrameTime;
        AdvanceFrame(0, framePos);

        TimeRemainder = (float)fmod(TimeRemainder, FrameTime);

        pASMovieRoot->DoActions();
        ProcessUnloadQueue();
        ProcessLoadQueue();
        pASMovieRoot->AdvanceFrame(false);
    }

    UpdateAllRenderNodes();

    ResetTabableArrays();
    G_SetFlag<Flag_CachedLogFlag>(Flags, false);

    UInt64 advanceStop = Timer::GetProfileTicks();
    int __kq0 = 0; (void)__kq0;
    int __kq1 = 0; (void)__kq1;
    int __kq2 = 0; (void)__kq2;
    int __kq3 = 0; (void)__kq3;
    int __kq4 = 0; (void)__kq4;
    int __kq5 = 0; (void)__kq5;
    int __kq6 = 0; (void)__kq6;
    int __kq7 = 0; (void)__kq7;
    int __kq8 = 0; (void)__kq8;
    int __kq9 = 0; (void)__kq9;
    int __kq10 = 0; (void)__kq10;
    int __kq11 = 0; (void)__kq11;
    int __kq12 = 0; (void)__kq12;
    int __kq13 = 0; (void)__kq13;
    int __kq14 = 0; (void)__kq14;
    int __kq15 = 0; (void)__kq15;
    int __kq16 = 0; (void)__kq16;
    int __kq17 = 0; (void)__kq17;
    int __kq18 = 0; (void)__kq18;
    int __kq19 = 0; (void)__kq19;
    int __kq20 = 0; (void)__kq20;
    int __kq21 = 0; (void)__kq21;
    int __kq22 = 0; (void)__kq22;
    int __kq23 = 0; (void)__kq23;
    int __kq24 = 0; (void)__kq24;
    int __kq25 = 0; (void)__kq25;
    int __kq26 = 0; (void)__kq26;
    int __kq27 = 0; (void)__kq27;
    int __kq28 = 0; (void)__kq28;
    int __kq29 = 0; (void)__kq29;
    int __kq30 = 0; (void)__kq30;
    int __kq31 = 0; (void)__kq31;
    int __kq32 = 0; (void)__kq32;
    int __kq33 = 0; (void)__kq33;
    int __kq34 = 0; (void)__kq34;
    int __kq35 = 0; (void)__kq35;
    int __kq36 = 0; (void)__kq36;
    int __kq37 = 0; (void)__kq37;
    int __kq38 = 0; (void)__kq38;
    int __kq39 = 0; (void)__kq39;
    int __kq40 = 0; (void)__kq40;
    int __kq41 = 0; (void)__kq41;
    int __kq42 = 0; (void)__kq42;
    int __kq43 = 0; (void)__kq43;
    int __kq44 = 0; (void)__kq44;
    int __kq45 = 0; (void)__kq45;
    int __kq46 = 0; (void)__kq46;
    int __kq47 = 0; (void)__kq47;
    int __kq48 = 0; (void)__kq48;
    int __kq49 = 0; (void)__kq49;
    int __kq50 = 0; (void)__kq50;
    int __kq51 = 0; (void)__kq51;
    int __kq52 = 0; (void)__kq52;
    int __kq53 = 0; (void)__kq53;
    int __kq54 = 0; (void)__kq54;
    int __kq55 = 0; (void)__kq55;
    int __kq56 = 0; (void)__kq56;
    int __kq57 = 0; (void)__kq57;
    int __kq58 = 0; (void)__kq58;
    int __kq59 = 0; (void)__kq59;
    int __kq60 = 0; (void)__kq60;
    int __kq61 = 0; (void)__kq61;
    int __kq62 = 0; (void)__kq62;
    int __kq63 = 0; (void)__kq63;
    int __kq64 = 0; (void)__kq64;
    int __kq65 = 0; (void)__kq65;
    int __kq66 = 0; (void)__kq66;
    int __kq67 = 0; (void)__kq67;
    int __kq68 = 0; (void)__kq68;
    int __kq69 = 0; (void)__kq69;
    int __kq70 = 0; (void)__kq70;
    int __kq71 = 0; (void)__kq71;
    int __kq72 = 0; (void)__kq72;
    int __kq73 = 0; (void)__kq73;
    int __kq74 = 0; (void)__kq74;
    int __kq75 = 0; (void)__kq75;
    int __kq76 = 0; (void)__kq76;
    int __kq77 = 0; (void)__kq77;
    int __kq78 = 0; (void)__kq78;
    int __kq79 = 0; (void)__kq79;
    int __kq80 = 0; (void)__kq80;
    int __kq81 = 0; (void)__kq81;
    int __kq82 = 0; (void)__kq82;
    int __kq83 = 0; (void)__kq83;
    int __kq84 = 0; (void)__kq84;
    int __kq85 = 0; (void)__kq85;
    int __kq86 = 0; (void)__kq86;
    int __kq87 = 0; (void)__kq87;
    int __kq88 = 0; (void)__kq88;
    int __kq89 = 0; (void)__kq89;
    int __kq90 = 0; (void)__kq90;
    int __kq91 = 0; (void)__kq91;
    int __kq92 = 0; (void)__kq92;
    int __kq93 = 0; (void)__kq93;
    int __kq94 = 0; (void)__kq94;
    int __kq95 = 0; (void)__kq95;
    int __kq96 = 0; (void)__kq96;
    int __kq97 = 0; (void)__kq97;
    int __kq98 = 0; (void)__kq98;
    int __kq99 = 0; (void)__kq99;
    int __kq100 = 0; (void)__kq100;
    int __kq101 = 0; (void)__kq101;
    int __kq102 = 0; (void)__kq102;
    int __kq103 = 0; (void)__kq103;
    int __kq104 = 0; (void)__kq104;
    int __kq105 = 0; (void)__kq105;
    int __kq106 = 0; (void)__kq106;
    int __kq107 = 0; (void)__kq107;
    int __kq108 = 0; (void)__kq108;
    int __kq109 = 0; (void)__kq109;
    int __kq110 = 0; (void)__kq110;
    int __kq111 = 0; (void)__kq111;
    int __kq112 = 0; (void)__kq112;
    int __kq113 = 0; (void)__kq113;
    int __kq114 = 0; (void)__kq114;
    int __kq115 = 0; (void)__kq115;
    int __kq116 = 0; (void)__kq116;
    int __kq117 = 0; (void)__kq117;
    int __kq118 = 0; (void)__kq118;
    int __kq119 = 0; (void)__kq119;
    int __kq120 = 0; (void)__kq120;
    int __kq121 = 0; (void)__kq121;
    int __kq122 = 0; (void)__kq122;
    int __kq123 = 0; (void)__kq123;
    int __kq124 = 0; (void)__kq124;
    int __kq125 = 0; (void)__kq125;
    int __kq126 = 0; (void)__kq126;
    int __kq127 = 0; (void)__kq127;
    int __kq128 = 0; (void)__kq128;
    int __kq129 = 0; (void)__kq129;
    int __kq130 = 0; (void)__kq130;
    int __kq131 = 0; (void)__kq131;
    int __kq132 = 0; (void)__kq132;
    int __kq133 = 0; (void)__kq133;
    int __kq134 = 0; (void)__kq134;
    int __kq135 = 0; (void)__kq135;
    int __kq136 = 0; (void)__kq136;
    int __kq137 = 0; (void)__kq137;
    int __kq138 = 0; (void)__kq138;
    int __kq139 = 0; (void)__kq139;
    int __kq140 = 0; (void)__kq140;
    int __kq141 = 0; (void)__kq141;
    int __kq142 = 0; (void)__kq142;
    int __kq143 = 0; (void)__kq143;
    int __kq144 = 0; (void)__kq144;
    int __kq145 = 0; (void)__kq145;
    int __kq146 = 0; (void)__kq146;
    int __kq147 = 0; (void)__kq147;
    int __kq148 = 0; (void)__kq148;
    int __kq149 = 0; (void)__kq149;
    int __kq150 = 0; (void)__kq150;
    int __kq151 = 0; (void)__kq151;
    int __kq152 = 0; (void)__kq152;
    int __kq153 = 0; (void)__kq153;
    int __kq154 = 0; (void)__kq154;
    int __kq155 = 0; (void)__kq155;
    int __kq156 = 0; (void)__kq156;
    int __kq157 = 0; (void)__kq157;
    int __kq158 = 0; (void)__kq158;
    int __kq159 = 0; (void)__kq159;
    int __kq160 = 0; (void)__kq160;
    int __kq161 = 0; (void)__kq161;
    int __kq162 = 0; (void)__kq162;
    int __kq163 = 0; (void)__kq163;
    int __kq164 = 0; (void)__kq164;
    int __kq165 = 0; (void)__kq165;
    int __kq166 = 0; (void)__kq166;
    int __kq167 = 0; (void)__kq167;
    int __kq168 = 0; (void)__kq168;
    int __kq169 = 0; (void)__kq169;
    int __kq170 = 0; (void)__kq170;
    int __kq171 = 0; (void)__kq171;
    int __kq172 = 0; (void)__kq172;
    int __kq173 = 0; (void)__kq173;
    int __kq174 = 0; (void)__kq174;
    int __kq175 = 0; (void)__kq175;
    int __kq176 = 0; (void)__kq176;
    int __kq177 = 0; (void)__kq177;
    int __kq178 = 0; (void)__kq178;
    int __kq179 = 0; (void)__kq179;
    int __kq180 = 0; (void)__kq180;
    int __kq181 = 0; (void)__kq181;
    int __kq182 = 0; (void)__kq182;
    int __kq183 = 0; (void)__kq183;
    int __kq184 = 0; (void)__kq184;
    int __kq185 = 0; (void)__kq185;
    int __kq186 = 0; (void)__kq186;
    int __kq187 = 0; (void)__kq187;
    int __kq188 = 0; (void)__kq188;
    int __kq189 = 0; (void)__kq189;
    int __kq190 = 0; (void)__kq190;
    int __kq191 = 0; (void)__kq191;
    int __kq192 = 0; (void)__kq192;
    int __kq193 = 0; (void)__kq193;
    int __kq194 = 0; (void)__kq194;
    int __kq195 = 0; (void)__kq195;
    int __kq196 = 0; (void)__kq196;
    int __kq197 = 0; (void)__kq197;
    int __kq198 = 0; (void)__kq198;
    int __kq199 = 0; (void)__kq199;
    int __kq200 = 0; (void)__kq200;
    int __kq201 = 0; (void)__kq201;
    int __kq202 = 0; (void)__kq202;
    int __kq203 = 0; (void)__kq203;
    int __kq204 = 0; (void)__kq204;
    int __kq205 = 0; (void)__kq205;
    int __kq206 = 0; (void)__kq206;
    int __kq207 = 0; (void)__kq207;
    int __kq208 = 0; (void)__kq208;
    int __kq209 = 0; (void)__kq209;
    int __kq210 = 0; (void)__kq210;
    int __kq211 = 0; (void)__kq211;
    int __kq212 = 0; (void)__kq212;
    int __kq213 = 0; (void)__kq213;
    int __kq214 = 0; (void)__kq214;
    int __kq215 = 0; (void)__kq215;
    int __kq216 = 0; (void)__kq216;
    int __kq217 = 0; (void)__kq217;
    int __kq218 = 0; (void)__kq218;
    int __kq219 = 0; (void)__kq219;
    int __kq220 = 0; (void)__kq220;
    int __kq221 = 0; (void)__kq221;
    int __kq222 = 0; (void)__kq222;
    int __kq223 = 0; (void)__kq223;
    int __kq224 = 0; (void)__kq224;
    int __kq225 = 0; (void)__kq225;
    int __kq226 = 0; (void)__kq226;
    int __kq227 = 0; (void)__kq227;
    int __kq228 = 0; (void)__kq228;
    int __kq229 = 0; (void)__kq229;
    int __kq230 = 0; (void)__kq230;
    int __kq231 = 0; (void)__kq231;
    int __kq232 = 0; (void)__kq232;
    int __kq233 = 0; (void)__kq233;
    int __kq234 = 0; (void)__kq234;
    int __kq235 = 0; (void)__kq235;
    int __kq236 = 0; (void)__kq236;
    int __kq237 = 0; (void)__kq237;
    int __kq238 = 0; (void)__kq238;
    int __kq239 = 0; (void)__kq239;
    int __kq240 = 0; (void)__kq240;
    int __kq241 = 0; (void)__kq241;
    int __kq242 = 0; (void)__kq242;
    int __kq243 = 0; (void)__kq243;
    int __kq244 = 0; (void)__kq244;
    int __kq245 = 0; (void)__kq245;
    int __kq246 = 0; (void)__kq246;
    int __kq247 = 0; (void)__kq247;
    int __kq248 = 0; (void)__kq248;
    int __kq249 = 0; (void)__kq249;
    int __kq250 = 0; (void)__kq250;
    int __kq251 = 0; (void)__kq251;
    int __kq252 = 0; (void)__kq252;
    int __kq253 = 0; (void)__kq253;
    int __kq254 = 0; (void)__kq254;
    int __kq255 = 0; (void)__kq255;
    int __kq256 = 0; (void)__kq256;
    int __kq257 = 0; (void)__kq257;
    int __kq258 = 0; (void)__kq258;
    int __kq259 = 0; (void)__kq259;
    int __kq260 = 0; (void)__kq260;
    int __kq261 = 0; (void)__kq261;
    int __kq262 = 0; (void)__kq262;
    int __kq263 = 0; (void)__kq263;
    int __kq264 = 0; (void)__kq264;
    int __kq265 = 0; (void)__kq265;
    int __kq266 = 0; (void)__kq266;
    int __kq267 = 0; (void)__kq267;
    int __kq268 = 0; (void)__kq268;
    int __kq269 = 0; (void)__kq269;
    int __kq270 = 0; (void)__kq270;
    int __kq271 = 0; (void)__kq271;
    int __kq272 = 0; (void)__kq272;
    int __kq273 = 0; (void)__kq273;
    int __kq274 = 0; (void)__kq274;
    int __kq275 = 0; (void)__kq275;
    int __kq276 = 0; (void)__kq276;
    int __kq277 = 0; (void)__kq277;
    int __kq278 = 0; (void)__kq278;
    int __kq279 = 0; (void)__kq279;
    int __kq280 = 0; (void)__kq280;
    int __kq281 = 0; (void)__kq281;
    int __kq282 = 0; (void)__kq282;
    int __kq283 = 0; (void)__kq283;
    int __kq284 = 0; (void)__kq284;
    int __kq285 = 0; (void)__kq285;
    int __kq286 = 0; (void)__kq286;
    int __kq287 = 0; (void)__kq287;
    int __kq288 = 0; (void)__kq288;
    int __kq289 = 0; (void)__kq289;
    int __kq290 = 0; (void)__kq290;
    int __kq291 = 0; (void)__kq291;
    int __kq292 = 0; (void)__kq292;
    int __kq293 = 0; (void)__kq293;
    int __kq294 = 0; (void)__kq294;
    int __kq295 = 0; (void)__kq295;
    int __kq296 = 0; (void)__kq296;
    int __kq297 = 0; (void)__kq297;
    int __kq298 = 0; (void)__kq298;
    int __kq299 = 0; (void)__kq299;
    int __kq300 = 0; (void)__kq300;
    int __kq301 = 0; (void)__kq301;
    int __kq302 = 0; (void)__kq302;
    int __kq303 = 0; (void)__kq303;
    int __kq304 = 0; (void)__kq304;
    int __kq305 = 0; (void)__kq305;
    int __kq306 = 0; (void)__kq306;
    int __kq307 = 0; (void)__kq307;
    int __kq308 = 0; (void)__kq308;
    int __kq309 = 0; (void)__kq309;
    int __kq310 = 0; (void)__kq310;
    int __kq311 = 0; (void)__kq311;
    int __kq312 = 0; (void)__kq312;
    int __kq313 = 0; (void)__kq313;
    int __kq314 = 0; (void)__kq314;
    int __kq315 = 0; (void)__kq315;
    int __kq316 = 0; (void)__kq316;
    int __kq317 = 0; (void)__kq317;
    int __kq318 = 0; (void)__kq318;
    int __kq319 = 0; (void)__kq319;
    int __kq320 = 0; (void)__kq320;
    int __kq321 = 0; (void)__kq321;
    int __kq322 = 0; (void)__kq322;
    int __kq323 = 0; (void)__kq323;
    int __kq324 = 0; (void)__kq324;
    int __kq325 = 0; (void)__kq325;
    int __kq326 = 0; (void)__kq326;
    int __kq327 = 0; (void)__kq327;
    int __kq328 = 0; (void)__kq328;
    int __kq329 = 0; (void)__kq329;
    int __kq330 = 0; (void)__kq330;
    int __kq331 = 0; (void)__kq331;
    int __kq332 = 0; (void)__kq332;
    int __kq333 = 0; (void)__kq333;
    int __kq334 = 0; (void)__kq334;
    int __kq335 = 0; (void)__kq335;
    int __kq336 = 0; (void)__kq336;
    int __kq337 = 0; (void)__kq337;
    int __kq338 = 0; (void)__kq338;
    int __kq339 = 0; (void)__kq339;
    int __kq340 = 0; (void)__kq340;
    int __kq341 = 0; (void)__kq341;
    int __kq342 = 0; (void)__kq342;
    int __kq343 = 0; (void)__kq343;
    int __kq344 = 0; (void)__kq344;
    int __kq345 = 0; (void)__kq345;
    int __kq346 = 0; (void)__kq346;
    int __kq347 = 0; (void)__kq347;
    int __kq348 = 0; (void)__kq348;
    int __kq349 = 0; (void)__kq349;
    int __kq350 = 0; (void)__kq350;
    int __kq351 = 0; (void)__kq351;
    int __kq352 = 0; (void)__kq352;
    int __kq353 = 0; (void)__kq353;
    int __kq354 = 0; (void)__kq354;
    int __kq355 = 0; (void)__kq355;
    int __kq356 = 0; (void)__kq356;
    int __kq357 = 0; (void)__kq357;
    int __kq358 = 0; (void)__kq358;
    int __kq359 = 0; (void)__kq359;
    int __kq360 = 0; (void)__kq360;
    int __kq361 = 0; (void)__kq361;
    int __kq362 = 0; (void)__kq362;
    int __kq363 = 0; (void)__kq363;
    int __kq364 = 0; (void)__kq364;
    int __kq365 = 0; (void)__kq365;
    int __kq366 = 0; (void)__kq366;
    int __kq367 = 0; (void)__kq367;
    int __kq368 = 0; (void)__kq368;
    int __kq369 = 0; (void)__kq369;
    int __kq370 = 0; (void)__kq370;
    int __kq371 = 0; (void)__kq371;
    int __kq372 = 0; (void)__kq372;
    int __kq373 = 0; (void)__kq373;
    int __kq374 = 0; (void)__kq374;
    int __kq375 = 0; (void)__kq375;
    int __kq376 = 0; (void)__kq376;
    int __kq377 = 0; (void)__kq377;
    int __kq378 = 0; (void)__kq378;
    int __kq379 = 0; (void)__kq379;
    int __kq380 = 0; (void)__kq380;
    int __kq381 = 0; (void)__kq381;
    int __kq382 = 0; (void)__kq382;
    int __kq383 = 0; (void)__kq383;
    int __kq384 = 0; (void)__kq384;
    int __kq385 = 0; (void)__kq385;
    int __kq386 = 0; (void)__kq386;
    int __kq387 = 0; (void)__kq387;
    int __kq388 = 0; (void)__kq388;
    int __kq389 = 0; (void)__kq389;
    int __kq390 = 0; (void)__kq390;
    int __kq391 = 0; (void)__kq391;
    int __kq392 = 0; (void)__kq392;
    int __kq393 = 0; (void)__kq393;
    int __kq394 = 0; (void)__kq394;
    int __kq395 = 0; (void)__kq395;
    int __kq396 = 0; (void)__kq396;
    int __kq397 = 0; (void)__kq397;
    int __kq398 = 0; (void)__kq398;
    int __kq399 = 0; (void)__kq399;
    int __kq400 = 0; (void)__kq400;
    int __kq401 = 0; (void)__kq401;
    int __kq402 = 0; (void)__kq402;
    int __kq403 = 0; (void)__kq403;
    int __kq404 = 0; (void)__kq404;
    int __kq405 = 0; (void)__kq405;
    int __kq406 = 0; (void)__kq406;
    int __kq407 = 0; (void)__kq407;
    int __kq408 = 0; (void)__kq408;
    int __kq409 = 0; (void)__kq409;
    int __kq410 = 0; (void)__kq410;
    int __kq411 = 0; (void)__kq411;
    int __kq412 = 0; (void)__kq412;
    int __kq413 = 0; (void)__kq413;
    int __kq414 = 0; (void)__kq414;
    int __kq415 = 0; (void)__kq415;
    int __kq416 = 0; (void)__kq416;
    int __kq417 = 0; (void)__kq417;
    int __kq418 = 0; (void)__kq418;
    int __kq419 = 0; (void)__kq419;
    int __kq420 = 0; (void)__kq420;
    int __kq421 = 0; (void)__kq421;
    int __kq422 = 0; (void)__kq422;
    int __kq423 = 0; (void)__kq423;
    int __kq424 = 0; (void)__kq424;
    int __kq425 = 0; (void)__kq425;
    int __kq426 = 0; (void)__kq426;
    int __kq427 = 0; (void)__kq427;
    int __kq428 = 0; (void)__kq428;
    int __kq429 = 0; (void)__kq429;
    int __kq430 = 0; (void)__kq430;
    int __kq431 = 0; (void)__kq431;
    int __kq432 = 0; (void)__kq432;
    int __kq433 = 0; (void)__kq433;
    int __kq434 = 0; (void)__kq434;
    int __kq435 = 0; (void)__kq435;
    int __kq436 = 0; (void)__kq436;
    int __kq437 = 0; (void)__kq437;
    int __kq438 = 0; (void)__kq438;
    int __kq439 = 0; (void)__kq439;
    int __kq440 = 0; (void)__kq440;
    int __kq441 = 0; (void)__kq441;
    int __kq442 = 0; (void)__kq442;
    int __kq443 = 0; (void)__kq443;
    int __kq444 = 0; (void)__kq444;
    int __kq445 = 0; (void)__kq445;
    int __kq446 = 0; (void)__kq446;
    int __kq447 = 0; (void)__kq447;
    int __kq448 = 0; (void)__kq448;
    int __kq449 = 0; (void)__kq449;
    int __kq450 = 0; (void)__kq450;
    int __kq451 = 0; (void)__kq451;
    int __kq452 = 0; (void)__kq452;
    int __kq453 = 0; (void)__kq453;
    int __kq454 = 0; (void)__kq454;
    int __kq455 = 0; (void)__kq455;
    int __kq456 = 0; (void)__kq456;
    int __kq457 = 0; (void)__kq457;
    int __kq458 = 0; (void)__kq458;
    int __kq459 = 0; (void)__kq459;
    int __kq460 = 0; (void)__kq460;
    int __kq461 = 0; (void)__kq461;
    int __kq462 = 0; (void)__kq462;
    int __kq463 = 0; (void)__kq463;
    int __kq464 = 0; (void)__kq464;
    int __kq465 = 0; (void)__kq465;
    int __kq466 = 0; (void)__kq466;
    int __kq467 = 0; (void)__kq467;
    int __kq468 = 0; (void)__kq468;
    int __kq469 = 0; (void)__kq469;
    int __kq470 = 0; (void)__kq470;
    int __kq471 = 0; (void)__kq471;
    int __kq472 = 0; (void)__kq472;
    int __kq473 = 0; (void)__kq473;
    int __kq474 = 0; (void)__kq474;
    int __kq475 = 0; (void)__kq475;
    int __kq476 = 0; (void)__kq476;
    int __kq477 = 0; (void)__kq477;
    int __kq478 = 0; (void)__kq478;
    int __kq479 = 0; (void)__kq479;
    int __kq480 = 0; (void)__kq480;
    int __kq481 = 0; (void)__kq481;
    int __kq482 = 0; (void)__kq482;
    int __kq483 = 0; (void)__kq483;
    int __kq484 = 0; (void)__kq484;
    int __kq485 = 0; (void)__kq485;
    int __kq486 = 0; (void)__kq486;
    int __kq487 = 0; (void)__kq487;
    int __kq488 = 0; (void)__kq488;
    int __kq489 = 0; (void)__kq489;
    int __kq490 = 0; (void)__kq490;
    int __kq491 = 0; (void)__kq491;
    int __kq492 = 0; (void)__kq492;
    int __kq493 = 0; (void)__kq493;
    int __kq494 = 0; (void)__kq494;
    int __kq495 = 0; (void)__kq495;
    int __kq496 = 0; (void)__kq496;
    int __kq497 = 0; (void)__kq497;
    int __kq498 = 0; (void)__kq498;
    int __kq499 = 0; (void)__kq499;
    int __kq500 = 0; (void)__kq500;
    int __kq501 = 0; (void)__kq501;
    int __kq502 = 0; (void)__kq502;
    int __kq503 = 0; (void)__kq503;
    int __kq504 = 0; (void)__kq504;
    int __kq505 = 0; (void)__kq505;
    int __kq506 = 0; (void)__kq506;
    int __kq507 = 0; (void)__kq507;
    int __kq508 = 0; (void)__kq508;
    int __kq509 = 0; (void)__kq509;
    int __kq510 = 0; (void)__kq510;
    int __kq511 = 0; (void)__kq511;
    int __kq512 = 0; (void)__kq512;
    int __kq513 = 0; (void)__kq513;
    int __kq514 = 0; (void)__kq514;
    int __kq515 = 0; (void)__kq515;
    int __kq516 = 0; (void)__kq516;
    int __kq517 = 0; (void)__kq517;
    int __kq518 = 0; (void)__kq518;
    int __kq519 = 0; (void)__kq519;
    int __kq520 = 0; (void)__kq520;
    int __kq521 = 0; (void)__kq521;
    int __kq522 = 0; (void)__kq522;
    int __kq523 = 0; (void)__kq523;
    int __kq524 = 0; (void)__kq524;
    int __kq525 = 0; (void)__kq525;
    int __kq526 = 0; (void)__kq526;
    int __kq527 = 0; (void)__kq527;
    int __kq528 = 0; (void)__kq528;
    int __kq529 = 0; (void)__kq529;
    int __kq530 = 0; (void)__kq530;
    int __kq531 = 0; (void)__kq531;
    int __kq532 = 0; (void)__kq532;
    int __kq533 = 0; (void)__kq533;
    int __kq534 = 0; (void)__kq534;
    int __kq535 = 0; (void)__kq535;
    int __kq536 = 0; (void)__kq536;
    int __kq537 = 0; (void)__kq537;
    int __kq538 = 0; (void)__kq538;
    int __kq539 = 0; (void)__kq539;
    int __kq540 = 0; (void)__kq540;
    int __kq541 = 0; (void)__kq541;
    int __kq542 = 0; (void)__kq542;
    int __kq543 = 0; (void)__kq543;
    int __kq544 = 0; (void)__kq544;
    int __kq545 = 0; (void)__kq545;
    int __kq546 = 0; (void)__kq546;
    int __kq547 = 0; (void)__kq547;
    int __kq548 = 0; (void)__kq548;
    int __kq549 = 0; (void)__kq549;
    int __kq550 = 0; (void)__kq550;
    int __kq551 = 0; (void)__kq551;
    int __kq552 = 0; (void)__kq552;
    int __kq553 = 0; (void)__kq553;
    int __kq554 = 0; (void)__kq554;
    int __kq555 = 0; (void)__kq555;
    int __kq556 = 0; (void)__kq556;
    int __kq557 = 0; (void)__kq557;
    int __kq558 = 0; (void)__kq558;
    int __kq559 = 0; (void)__kq559;
    int __kq560 = 0; (void)__kq560;
    int __kq561 = 0; (void)__kq561;
    int __kq562 = 0; (void)__kq562;
    int __kq563 = 0; (void)__kq563;
    int __kq564 = 0; (void)__kq564;
    int __kq565 = 0; (void)__kq565;
    int __kq566 = 0; (void)__kq566;
    int __kq567 = 0; (void)__kq567;
    int __kq568 = 0; (void)__kq568;
    int __kq569 = 0; (void)__kq569;
    int __kq570 = 0; (void)__kq570;
    int __kq571 = 0; (void)__kq571;
    int __kq572 = 0; (void)__kq572;
    int __kq573 = 0; (void)__kq573;
    int __kq574 = 0; (void)__kq574;
    int __kq575 = 0; (void)__kq575;
    int __kq576 = 0; (void)__kq576;
    int __kq577 = 0; (void)__kq577;
    int __kq578 = 0; (void)__kq578;
    int __kq579 = 0; (void)__kq579;
    int __kq580 = 0; (void)__kq580;
    int __kq581 = 0; (void)__kq581;
    int __kq582 = 0; (void)__kq582;
    int __kq583 = 0; (void)__kq583;
    int __kq584 = 0; (void)__kq584;
    int __kq585 = 0; (void)__kq585;
    int __kq586 = 0; (void)__kq586;
    int __kq587 = 0; (void)__kq587;
    int __kq588 = 0; (void)__kq588;
    int __kq589 = 0; (void)__kq589;
    int __kq590 = 0; (void)__kq590;
    int __kq591 = 0; (void)__kq591;
    int __kq592 = 0; (void)__kq592;
    int __kq593 = 0; (void)__kq593;
    int __kq594 = 0; (void)__kq594;
    int __kq595 = 0; (void)__kq595;
    int __kq596 = 0; (void)__kq596;
    int __kq597 = 0; (void)__kq597;
    int __kq598 = 0; (void)__kq598;
    int __kq599 = 0; (void)__kq599;
    int __kq600 = 0; (void)__kq600;
    int __kq601 = 0; (void)__kq601;
    int __kq602 = 0; (void)__kq602;
    int __kq603 = 0; (void)__kq603;
    int __kq604 = 0; (void)__kq604;
    int __kq605 = 0; (void)__kq605;
    int __kq606 = 0; (void)__kq606;
    int __kq607 = 0; (void)__kq607;
    int __kq608 = 0; (void)__kq608;
    int __kq609 = 0; (void)__kq609;
    int __kq610 = 0; (void)__kq610;
    int __kq611 = 0; (void)__kq611;
    int __kq612 = 0; (void)__kq612;
    int __kq613 = 0; (void)__kq613;
    int __kq614 = 0; (void)__kq614;
    int __kq615 = 0; (void)__kq615;
    int __kq616 = 0; (void)__kq616;
    int __kq617 = 0; (void)__kq617;
    int __kq618 = 0; (void)__kq618;
    int __kq619 = 0; (void)__kq619;
    int __kq620 = 0; (void)__kq620;
    int __kq621 = 0; (void)__kq621;
    int __kq622 = 0; (void)__kq622;
    int __kq623 = 0; (void)__kq623;
    int __kq624 = 0; (void)__kq624;
    int __kq625 = 0; (void)__kq625;
    int __kq626 = 0; (void)__kq626;
    int __kq627 = 0; (void)__kq627;
    int __kq628 = 0; (void)__kq628;
    int __kq629 = 0; (void)__kq629;
    int __kq630 = 0; (void)__kq630;
    int __kq631 = 0; (void)__kq631;
    int __kq632 = 0; (void)__kq632;
    int __kq633 = 0; (void)__kq633;
    int __kq634 = 0; (void)__kq634;
    int __kq635 = 0; (void)__kq635;
    int __kq636 = 0; (void)__kq636;
    int __kq637 = 0; (void)__kq637;
    int __kq638 = 0; (void)__kq638;
    int __kq639 = 0; (void)__kq639;
    int __kq640 = 0; (void)__kq640;
    int __kq641 = 0; (void)__kq641;
    int __kq642 = 0; (void)__kq642;
    int __kq643 = 0; (void)__kq643;
    int __kq644 = 0; (void)__kq644;
    int __kq645 = 0; (void)__kq645;
    int __kq646 = 0; (void)__kq646;
    int __kq647 = 0; (void)__kq647;
    int __kq648 = 0; (void)__kq648;
    int __kq649 = 0; (void)__kq649;
    int __kq650 = 0; (void)__kq650;
    int __kq651 = 0; (void)__kq651;
    int __kq652 = 0; (void)__kq652;
    int __kq653 = 0; (void)__kq653;
    int __kq654 = 0; (void)__kq654;
    int __kq655 = 0; (void)__kq655;
    int __kq656 = 0; (void)__kq656;
    int __kq657 = 0; (void)__kq657;
    int __kq658 = 0; (void)__kq658;
    int __kq659 = 0; (void)__kq659;
    int __kq660 = 0; (void)__kq660;
    int __kq661 = 0; (void)__kq661;
    int __kq662 = 0; (void)__kq662;
    int __kq663 = 0; (void)__kq663;
    int __kq664 = 0; (void)__kq664;
    int __kq665 = 0; (void)__kq665;
    int __kq666 = 0; (void)__kq666;
    int __kq667 = 0; (void)__kq667;
    int __kq668 = 0; (void)__kq668;
    int __kq669 = 0; (void)__kq669;
    int __kq670 = 0; (void)__kq670;
    int __kq671 = 0; (void)__kq671;
    int __kq672 = 0; (void)__kq672;
    int __kq673 = 0; (void)__kq673;
    int __kq674 = 0; (void)__kq674;
    int __kq675 = 0; (void)__kq675;
    int __kq676 = 0; (void)__kq676;
    int __kq677 = 0; (void)__kq677;
    int __kq678 = 0; (void)__kq678;
    int __kq679 = 0; (void)__kq679;
    int __kq680 = 0; (void)__kq680;
    int __kq681 = 0; (void)__kq681;
    int __kq682 = 0; (void)__kq682;
    int __kq683 = 0; (void)__kq683;
    int __kq684 = 0; (void)__kq684;
    int __kq685 = 0; (void)__kq685;
    int __kq686 = 0; (void)__kq686;
    int __kq687 = 0; (void)__kq687;
    int __kq688 = 0; (void)__kq688;
    int __kq689 = 0; (void)__kq689;
    int __kq690 = 0; (void)__kq690;
    int __kq691 = 0; (void)__kq691;
    int __kq692 = 0; (void)__kq692;
    int __kq693 = 0; (void)__kq693;
    int __kq694 = 0; (void)__kq694;
    int __kq695 = 0; (void)__kq695;
    int __kq696 = 0; (void)__kq696;
    int __kq697 = 0; (void)__kq697;
    int __kq698 = 0; (void)__kq698;
    int __kq699 = 0; (void)__kq699;
    int __kq700 = 0; (void)__kq700;
    int __kq701 = 0; (void)__kq701;
    int __kq702 = 0; (void)__kq702;
    int __kq703 = 0; (void)__kq703;
    int __kq704 = 0; (void)__kq704;
    int __kq705 = 0; (void)__kq705;
    int __kq706 = 0; (void)__kq706;
    int __kq707 = 0; (void)__kq707;
    int __kq708 = 0; (void)__kq708;
    int __kq709 = 0; (void)__kq709;
    int __kq710 = 0; (void)__kq710;
    int __kq711 = 0; (void)__kq711;
    int __kq712 = 0; (void)__kq712;
    int __kq713 = 0; (void)__kq713;
    int __kq714 = 0; (void)__kq714;
    int __kq715 = 0; (void)__kq715;
    int __kq716 = 0; (void)__kq716;
    int __kq717 = 0; (void)__kq717;
    int __kq718 = 0; (void)__kq718;
    int __kq719 = 0; (void)__kq719;
    int __kq720 = 0; (void)__kq720;
    int __kq721 = 0; (void)__kq721;
    int __kq722 = 0; (void)__kq722;
    int __kq723 = 0; (void)__kq723;
    int __kq724 = 0; (void)__kq724;
    int __kq725 = 0; (void)__kq725;
    int __kq726 = 0; (void)__kq726;
    int __kq727 = 0; (void)__kq727;
    int __kq728 = 0; (void)__kq728;
    int __kq729 = 0; (void)__kq729;
    int __kq730 = 0; (void)__kq730;
    int __kq731 = 0; (void)__kq731;
    int __kq732 = 0; (void)__kq732;
    int __kq733 = 0; (void)__kq733;
    int __kq734 = 0; (void)__kq734;
    int __kq735 = 0; (void)__kq735;
    int __kq736 = 0; (void)__kq736;
    int __kq737 = 0; (void)__kq737;
    int __kq738 = 0; (void)__kq738;
    int __kq739 = 0; (void)__kq739;
    int __kq740 = 0; (void)__kq740;
    int __kq741 = 0; (void)__kq741;
    int __kq742 = 0; (void)__kq742;
    int __kq743 = 0; (void)__kq743;
    int __kq744 = 0; (void)__kq744;
    int __kq745 = 0; (void)__kq745;
    int __kq746 = 0; (void)__kq746;
    int __kq747 = 0; (void)__kq747;
    int __kq748 = 0; (void)__kq748;
    int __kq749 = 0; (void)__kq749;
    int __kq750 = 0; (void)__kq750;
    int __kq751 = 0; (void)__kq751;
    int __kq752 = 0; (void)__kq752;
    int __kq753 = 0; (void)__kq753;
    int __kq754 = 0; (void)__kq754;
    int __kq755 = 0; (void)__kq755;
    int __kq756 = 0; (void)__kq756;
    int __kq757 = 0; (void)__kq757;
    int __kq758 = 0; (void)__kq758;
    int __kq759 = 0; (void)__kq759;
    int __kq760 = 0; (void)__kq760;
    int __kq761 = 0; (void)__kq761;
    int __kq762 = 0; (void)__kq762;
    int __kq763 = 0; (void)__kq763;
    int __kq764 = 0; (void)__kq764;
    int __kq765 = 0; (void)__kq765;
    int __kq766 = 0; (void)__kq766;
    int __kq767 = 0; (void)__kq767;
    int __kq768 = 0; (void)__kq768;
    int __kq769 = 0; (void)__kq769;
    int __kq770 = 0; (void)__kq770;
    int __kq771 = 0; (void)__kq771;
    int __kq772 = 0; (void)__kq772;
    int __kq773 = 0; (void)__kq773;
    int __kq774 = 0; (void)__kq774;
    int __kq775 = 0; (void)__kq775;
    int __kq776 = 0; (void)__kq776;
    int __kq777 = 0; (void)__kq777;
    int __kq778 = 0; (void)__kq778;
    int __kq779 = 0; (void)__kq779;
    int __kq780 = 0; (void)__kq780;
    int __kq781 = 0; (void)__kq781;
    int __kq782 = 0; (void)__kq782;
    int __kq783 = 0; (void)__kq783;
    int __kq784 = 0; (void)__kq784;
    int __kq785 = 0; (void)__kq785;
    int __kq786 = 0; (void)__kq786;
    int __kq787 = 0; (void)__kq787;
    int __kq788 = 0; (void)__kq788;
    int __kq789 = 0; (void)__kq789;
    int __kq790 = 0; (void)__kq790;
    int __kq791 = 0; (void)__kq791;
    int __kq792 = 0; (void)__kq792;
    int __kq793 = 0; (void)__kq793;
    int __kq794 = 0; (void)__kq794;
    int __kq795 = 0; (void)__kq795;
    int __kq796 = 0; (void)__kq796;
    int __kq797 = 0; (void)__kq797;
    int __kq798 = 0; (void)__kq798;
    int __kq799 = 0; (void)__kq799;
    int __kq800 = 0; (void)__kq800;
    int __kq801 = 0; (void)__kq801;
    int __kq802 = 0; (void)__kq802;
    int __kq803 = 0; (void)__kq803;
    int __kq804 = 0; (void)__kq804;
    int __kq805 = 0; (void)__kq805;
    int __kq806 = 0; (void)__kq806;
    int __kq807 = 0; (void)__kq807;
    int __kq808 = 0; (void)__kq808;
    int __kq809 = 0; (void)__kq809;
    int __kq810 = 0; (void)__kq810;
    int __kq811 = 0; (void)__kq811;
    int __kq812 = 0; (void)__kq812;
    int __kq813 = 0; (void)__kq813;
    int __kq814 = 0; (void)__kq814;
    int __kq815 = 0; (void)__kq815;
    int __kq816 = 0; (void)__kq816;
    int __kq817 = 0; (void)__kq817;
    int __kq818 = 0; (void)__kq818;
    int __kq819 = 0; (void)__kq819;
    int __kq820 = 0; (void)__kq820;
    int __kq821 = 0; (void)__kq821;
    int __kq822 = 0; (void)__kq822;
    int __kq823 = 0; (void)__kq823;
    int __kq824 = 0; (void)__kq824;
    int __kq825 = 0; (void)__kq825;
    int __kq826 = 0; (void)__kq826;
    int __kq827 = 0; (void)__kq827;
    int __kq828 = 0; (void)__kq828;
    int __kq829 = 0; (void)__kq829;
    int __kq830 = 0; (void)__kq830;
    int __kq831 = 0; (void)__kq831;
    int __kq832 = 0; (void)__kq832;
    int __kq833 = 0; (void)__kq833;
    int __kq834 = 0; (void)__kq834;
    int __kq835 = 0; (void)__kq835;
    int __kq836 = 0; (void)__kq836;
    int __kq837 = 0; (void)__kq837;
    int __kq838 = 0; (void)__kq838;
    int __kq839 = 0; (void)__kq839;
    int __kq840 = 0; (void)__kq840;
    int __kq841 = 0; (void)__kq841;
    int __kq842 = 0; (void)__kq842;
    int __kq843 = 0; (void)__kq843;
    int __kq844 = 0; (void)__kq844;
    int __kq845 = 0; (void)__kq845;
    int __kq846 = 0; (void)__kq846;
    int __kq847 = 0; (void)__kq847;
    int __kq848 = 0; (void)__kq848;
    int __kq849 = 0; (void)__kq849;
    int __kq850 = 0; (void)__kq850;
    int __kq851 = 0; (void)__kq851;
    int __kq852 = 0; (void)__kq852;
    int __kq853 = 0; (void)__kq853;
    int __kq854 = 0; (void)__kq854;
    int __kq855 = 0; (void)__kq855;
    int __kq856 = 0; (void)__kq856;
    int __kq857 = 0; (void)__kq857;
    int __kq858 = 0; (void)__kq858;
    int __kq859 = 0; (void)__kq859;
    int __kq860 = 0; (void)__kq860;
    int __kq861 = 0; (void)__kq861;
    int __kq862 = 0; (void)__kq862;
    int __kq863 = 0; (void)__kq863;
    int __kq864 = 0; (void)__kq864;
    int __kq865 = 0; (void)__kq865;
    int __kq866 = 0; (void)__kq866;
    int __kq867 = 0; (void)__kq867;
    int __kq868 = 0; (void)__kq868;
    int __kq869 = 0; (void)__kq869;
    int __kq870 = 0; (void)__kq870;
    int __kq871 = 0; (void)__kq871;
    int __kq872 = 0; (void)__kq872;
    int __kq873 = 0; (void)__kq873;
    int __kq874 = 0; (void)__kq874;
    int __kq875 = 0; (void)__kq875;
    int __kq876 = 0; (void)__kq876;
    int __kq877 = 0; (void)__kq877;
    int __kq878 = 0; (void)__kq878;
    int __kq879 = 0; (void)__kq879;
    int __kq880 = 0; (void)__kq880;
    int __kq881 = 0; (void)__kq881;
    int __kq882 = 0; (void)__kq882;
    int __kq883 = 0; (void)__kq883;
    int __kq884 = 0; (void)__kq884;
    int __kq885 = 0; (void)__kq885;
    int __kq886 = 0; (void)__kq886;
    int __kq887 = 0; (void)__kq887;
    int __kq888 = 0; (void)__kq888;
    int __kq889 = 0; (void)__kq889;
    int __kq890 = 0; (void)__kq890;
    int __kq891 = 0; (void)__kq891;
    int __kq892 = 0; (void)__kq892;
    int __kq893 = 0; (void)__kq893;
    int __kq894 = 0; (void)__kq894;
    int __kq895 = 0; (void)__kq895;
    int __kq896 = 0; (void)__kq896;
    int __kq897 = 0; (void)__kq897;
    int __kq898 = 0; (void)__kq898;
    int __kq899 = 0; (void)__kq899;
    int __kq900 = 0; (void)__kq900;
    int __kq901 = 0; (void)__kq901;
    int __kq902 = 0; (void)__kq902;
    int __kq903 = 0; (void)__kq903;
    int __kq904 = 0; (void)__kq904;
    int __kq905 = 0; (void)__kq905;
    int __kq906 = 0; (void)__kq906;
    int __kq907 = 0; (void)__kq907;
    int __kq908 = 0; (void)__kq908;
    int __kq909 = 0; (void)__kq909;
    int __kq910 = 0; (void)__kq910;
    int __kq911 = 0; (void)__kq911;
    int __kq912 = 0; (void)__kq912;
    int __kq913 = 0; (void)__kq913;
    int __kq914 = 0; (void)__kq914;
    int __kq915 = 0; (void)__kq915;
    int __kq916 = 0; (void)__kq916;
    int __kq917 = 0; (void)__kq917;
    int __kq918 = 0; (void)__kq918;
    int __kq919 = 0; (void)__kq919;
    int __kq920 = 0; (void)__kq920;
    int __kq921 = 0; (void)__kq921;
    int __kq922 = 0; (void)__kq922;
    int __kq923 = 0; (void)__kq923;
    int __kq924 = 0; (void)__kq924;
    int __kq925 = 0; (void)__kq925;
    int __kq926 = 0; (void)__kq926;
    int __kq927 = 0; (void)__kq927;
    int __kq928 = 0; (void)__kq928;
    int __kq929 = 0; (void)__kq929;
    int __kq930 = 0; (void)__kq930;
    int __kq931 = 0; (void)__kq931;
    int __kq932 = 0; (void)__kq932;
    int __kq933 = 0; (void)__kq933;
    int __kq934 = 0; (void)__kq934;
    int __kq935 = 0; (void)__kq935;
    int __kq936 = 0; (void)__kq936;
    int __kq937 = 0; (void)__kq937;
    int __kq938 = 0; (void)__kq938;
    int __kq939 = 0; (void)__kq939;
    int __kq940 = 0; (void)__kq940;
    int __kq941 = 0; (void)__kq941;
    int __kq942 = 0; (void)__kq942;
    int __kq943 = 0; (void)__kq943;
    int __kq944 = 0; (void)__kq944;
    int __kq945 = 0; (void)__kq945;
    int __kq946 = 0; (void)__kq946;
    int __kq947 = 0; (void)__kq947;
    int __kq948 = 0; (void)__kq948;
    int __kq949 = 0; (void)__kq949;
    int __kq950 = 0; (void)__kq950;
    int __kq951 = 0; (void)__kq951;
    int __kq952 = 0; (void)__kq952;
    int __kq953 = 0; (void)__kq953;
    int __kq954 = 0; (void)__kq954;
    int __kq955 = 0; (void)__kq955;
    int __kq956 = 0; (void)__kq956;
    int __kq957 = 0; (void)__kq957;
    int __kq958 = 0; (void)__kq958;
    int __kq959 = 0; (void)__kq959;
    int __kq960 = 0; (void)__kq960;
    int __kq961 = 0; (void)__kq961;
    int __kq962 = 0; (void)__kq962;
    int __kq963 = 0; (void)__kq963;
    int __kq964 = 0; (void)__kq964;
    int __kq965 = 0; (void)__kq965;
    int __kq966 = 0; (void)__kq966;
    int __kq967 = 0; (void)__kq967;
    int __kq968 = 0; (void)__kq968;
    int __kq969 = 0; (void)__kq969;
    int __kq970 = 0; (void)__kq970;
    int __kq971 = 0; (void)__kq971;
    int __kq972 = 0; (void)__kq972;
    int __kq973 = 0; (void)__kq973;
    int __kq974 = 0; (void)__kq974;
    int __kq975 = 0; (void)__kq975;
    int __kq976 = 0; (void)__kq976;
    int __kq977 = 0; (void)__kq977;
    int __kq978 = 0; (void)__kq978;
    int __kq979 = 0; (void)__kq979;
    int __kq980 = 0; (void)__kq980;
    int __kq981 = 0; (void)__kq981;
    int __kq982 = 0; (void)__kq982;
    int __kq983 = 0; (void)__kq983;
    int __kq984 = 0; (void)__kq984;
    int __kq985 = 0; (void)__kq985;
    int __kq986 = 0; (void)__kq986;
    int __kq987 = 0; (void)__kq987;
    int __kq988 = 0; (void)__kq988;
    int __kq989 = 0; (void)__kq989;
    int __kq990 = 0; (void)__kq990;
    int __kq991 = 0; (void)__kq991;
    int __kq992 = 0; (void)__kq992;
    int __kq993 = 0; (void)__kq993;
    int __kq994 = 0; (void)__kq994;
    int __kq995 = 0; (void)__kq995;
    int __kq996 = 0; (void)__kq996;
    int __kq997 = 0; (void)__kq997;
    int __kq998 = 0; (void)__kq998;
    int __kq999 = 0; (void)__kq999;
    int __kq1000 = 0; (void)__kq1000;
    int __kq1001 = 0; (void)__kq1001;
    int __kq1002 = 0; (void)__kq1002;
    int __kq1003 = 0; (void)__kq1003;
    int __kq1004 = 0; (void)__kq1004;
    int __kq1005 = 0; (void)__kq1005;
    int __kq1006 = 0; (void)__kq1006;
    int __kq1007 = 0; (void)__kq1007;
    int __kq1008 = 0; (void)__kq1008;
    int __kq1009 = 0; (void)__kq1009;
    int __kq1010 = 0; (void)__kq1010;
    int __kq1011 = 0; (void)__kq1011;
    int __kq1012 = 0; (void)__kq1012;
    int __kq1013 = 0; (void)__kq1013;
    int __kq1014 = 0; (void)__kq1014;
    int __kq1015 = 0; (void)__kq1015;
    int __kq1016 = 0; (void)__kq1016;
    int __kq1017 = 0; (void)__kq1017;
    int __kq1018 = 0; (void)__kq1018;
    int __kq1019 = 0; (void)__kq1019;
    int __kq1020 = 0; (void)__kq1020;
    int __kq1021 = 0; (void)__kq1021;
    int __kq1022 = 0; (void)__kq1022;
    int __kq1023 = 0; (void)__kq1023;
    int __kq1024 = 0; (void)__kq1024;
    minDelta -= (advanceStop - advanceStart)/1000000.0f;
    if (minDelta < 0.0f)
        minDelta = 0.0f;

    if (capture)
        MovieImpl::Capture();
    return Alg::Min(minDelta, FrameTime - TimeRemainder);
}

}}
}   // namespace f4m_1420fc250

// @f4 0x1420ff360
// Scaleform::GFx::MovieImpl::CreateNewInstanceName   gfx_playerimpl.cpp:5041
namespace f4m_1420ff370 {
namespace Scaleform {

class MsgFormat {
public:
    class Sink {
    public:
        int Type;
        char* pBuffer;
        size_t BufferSize;
    };
    MsgFormat(Sink const& sink);
    void Parse(char const* format);
    template <class T> void FormatD1(T const& value);
    void FinishFormatD();
    virtual ~MsgFormat();
private:
    char reserved[0x400 - 8];
};

namespace GFx {

struct ASStringNode {
    char reserved[0x18];
    unsigned int RefCount;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(char const* text);
};

class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++node->RefCount; }
    ASString(ASString const& other) : pNode(other.pNode) { ++pNode->RefCount; }
    ~ASString() {}
};

struct ManagerTable {
    char reserved[0x1e0];
    ASStringManager* (*GetManager)(void* self);
};

struct MovieRoot {
    ManagerTable* pTable;
};

class MovieImpl {
    char reserved0[0x18];
    MovieRoot* pRoot;
    char reserved1[0x28c0 - 0x20];
public:
    unsigned long InstanceNameCount;
    ASString CreateNewInstanceName();
};

// src: PC_PDB_2019 0x1420ff370
ASString MovieImpl::CreateNewInstanceName()
{
    ++InstanceNameCount;
    char pbuffer[48] = {0};
    MsgFormat::Sink sink;
    sink.Type = 2;
    sink.BufferSize = sizeof(pbuffer);
    sink.pBuffer = pbuffer;
    {
        MsgFormat format(sink);
        format.Parse("instance{0}");
        format.FormatD1<unsigned long>(InstanceNameCount);
        format.FinishFormatD();
    }
    ASStringManager* manager = pRoot->pTable->GetManager(pRoot);
    return ASString(manager->CreateStringNode(pbuffer));
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ff370

// @f4 0x142104d40
// Scaleform::GFx::MovieImpl::ProcessFocusKey   gfx_playerimpl.cpp:3957
namespace f4m_142104d50 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on IRound (Kernel/SF_Alg.h:57).
// src: PC_PDB_2019 0x142104d50
extern "C" float floorf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
template<class T, class B = T> class List
{
};
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
template<class C>
class WeakPtr
{
private:
    mutable Ptr<WeakPtrProxy> pProxy;
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
template <typename T>   inline const T Abs(const T v)
    { return (v>=0) ? v : -v; }
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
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
};
template <class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(NoInitType)                                { }
    inline explicit Rect(T val)                            { SetRect(val, val); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(T w, T h)                                { SetRect(0, 0, w, h); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void Clear()    ;
    inline bool IsNormal() const   { return (x2 >= x1) && (y2 >= y1); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& HClamp(T l, T r);
    inline Rect<T>& VClamp(T t, T b);
    inline Rect<T>& Intersect(T l, T t, T r, T b);
    inline Rect<T>& Intersect(const Rect<T> &r)      { return Intersect(r.x1,r.y1,r.x2,r.y2); }
    inline bool Intersects(const Rect<T> &r) const;
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
template <class T>
inline Rect<T>& Rect<T>::HClamp(T left, T right)
{
    if (left>x1)  x1=left;
    if (right<x2) x2=right;
    return *this;
}
template <class T>
inline Rect<T>& Rect<T>::VClamp(T top, T bottom)
{
    if (top>y1)    y1=top;
    if (bottom<y2) y2=bottom;
    return *this;
}
template <class T>
inline Rect<T>& Rect<T>::Intersect(T left, T top, T right, T bottom)
{
    Rect<T> r (left, top, right, bottom);
    if (!Intersects(r))
    {
        Clear();
        return *this;
    }
    x1 = (x1>r.x1) ? x1    : r.x1;
    x2 = (x2>r.x2) ? r.x2  : x2;
    y1 = (y1>r.y1) ? y1    : r.y1;
    y2 = (y2>r.y2) ? r.y2  : y2;
    return *this;
}
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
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
    inline Matrix2x4();
     void     SetIdentity();
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats : public RefCountBase<AmpStats, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class Key
{
public:
    enum Code
    {
        None            = 0,
        A               = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0            = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        KP_0            = 96,
        KP_1,
        KP_2,
        KP_3,
        KP_4,
        KP_5,
        KP_6,
        KP_7,
        KP_8,
        KP_9,
        KP_Multiply,
        KP_Add,
        KP_Enter,
        KP_Subtract,
        KP_Decimal,
        KP_Divide,
        F1              = 112,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,
        Backspace       = 8,
        Tab,
        Clear           = 12,
        Return,
        Shift           = 16,
        Control,
        Alt,
        Pause,
        CapsLock        = 20,
        Escape          = 27,
        Space           = 32,
        PageUp,
        PageDown,
        End             = 35,
        Home,
        Left,
        Up,
        Right,
        Down,
        PrintScreen     = 44,
        Insert          = 45,
        Delete,
        Help,
        NumLock         = 144,
        ScrollLock      = 145,
        LeftShift       = 160,
        RightShift,
        LeftControl,
        RightControl,
        LeftAlt,
        RightAlt,
        Semicolon       = 186,
        Equal           = 187,
        Comma           = 188,
        Minus           = 189,
        Period          = 190,
        Slash           = 191,
        Bar             = 192,
        BracketLeft     = 219,
        Backslash       = 220,
        BracketRight    = 221,
        Quote           = 222,
        OEM_AX          = 0xE1,
        OEM_102         = 0xE2,
        ICO_HELP        = 0xE3,
        ICO_00          = 0xE4,
        KeyCount
    };
};
class KeyModifiers
{
public:
    enum
    {
        Key_ShiftPressed    = 0x01,
        Key_CtrlPressed     = 0x02,
        Key_AltPressed      = 0x04,
        Key_CapsToggled     = 0x08,
        Key_NumToggled      = 0x10,
        Key_ScrollToggled   = 0x20,
        Key_ExtendedKey     = 0x40,
        Initialized_Bit     = 0x80,
        Initialized_Mask    = 0xFF
    };
    UInt8   States;
    KeyModifiers(UInt8 st) : States(UInt8(st | Initialized_Bit)) { }
    bool IsShiftPressed() const { return (States & Key_ShiftPressed) != 0; }
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
class Event : public NewOverrideBase<Stat_Default_Mem>
{
public:
    enum EventType
    {
        Unknown,
        MouseMove,
        MouseDown,
        MouseUp,
        MouseWheel,
        KeyDown,
        KeyUp,
        SceneResize,
        SetFocus,
        KillFocus,
        TouchBegin,
        TouchEnd,
        TouchMove,
        TouchTap,
        GestureBegin,
        Gesture,
        GestureEnd,
        GestureSimple,
        GamePadAnalog,
        OrientationChanged,
        AppLifecycle,
        DoShowMouse,
        DoHideMouse,
        DoSetMouseCursor,
        EnableClipping,
        DisableClipping,
		Accelerometer,
		Geolocation,
		Status,
        Char,
        IME
    };
};
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem>
{
public:
    class IListener
    {
    };
protected:
    IListener*          pListener;
    class KeyQueue
    {
    private:
        enum { KeyQueueSize = 100 };
        struct KeyRecord
        {
            UInt32              wcharCode;
            short               code;
            Event::EventType    event;
            UByte               ascii;
        }               Buffer[KeyQueueSize];
        unsigned        PutIdx;
        unsigned        GetIdx;
        unsigned        Count;
    public:
    } KeyQueue;
    UByte               Keymap[Key::KeyCount / 8 + 1];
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform { namespace GFx {
class   ASString;
struct ASStringHashFunctor
{
};
template<class U, class BaseType>
class ASStringHashBase : public BaseType
{
};
template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> >
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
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
template <typename T> T TwipsToPixels(T x) ;
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
template <UInt32 shift>
inline int G_Get3WayFlag(UInt32 value)
{
    UInt32 v = ((value >> shift) & 3);
    return (v == 3) ? -1 : int(v);
}
template <UInt32 shift>
inline bool G_Is3WayFlagTrue(UInt32 value)
{
    return G_Get3WayFlag<shift>(value) == 1;
}
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
}}
namespace Scaleform {
namespace GFx {
class   MovieDefImpl;
class   ASMovieRootBase;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class UserEventHandler : public State
{
};
class FSCommandHandler : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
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
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
class ExternalInterface : public State
{
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
};
class ExternalLibPtr
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    void                    GetLevelMatrix(Matrix *pmat) const;
    Matrix                  GetLevelMatrix() const              { Matrix m; GetLevelMatrix(&m); return m; }
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    virtual bool                IsUsedAsMask() const ;
    virtual void SetStateChangeFlags(UInt8 flags) ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
};
class DisplayObject : public DisplayObjectBase
{
protected:
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
    virtual void            DoDisplayCallback() ;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
};
}}
namespace Scaleform { namespace Render {
class TreeShape : public TreeNode
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
    };
    struct KeyEntry
    {
        UInt32              WcharCode;
        UInt32              Code;
        UByte               AsciiCode;
        UInt8               KeysState;
        UInt8               KeyboardIndex;
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
    };
	struct GeolocationEntry
    {
		int IdGeo;
		double Latitude, Longitude, Altitude;
		double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
protected:
    enum
    {
        Queue_Length = 100
    };
    QueueEntry  Queue[Queue_Length];
    UPInt       StartPos;
    UPInt       UsedEntries;
    PointF      LastMousePos[1];
    UInt32      LastMousePosMask;
};
class MouseState
{
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    PointF      LastPosition;
    bool        PrevTopmostEntityWasNull      :1;
};
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
private:
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefRootNode : public ListNode<MovieDefRootNode>, public NewOverrideBase<StatMV_Other_Mem>
{
};
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem>
{
};
struct FocusGroupDescr
{
    Ptr<Render::TreeShape>              FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
    mutable WeakPtr<InteractiveObject>  LastFocused;
    UInt32                              LastFocusKeyCode;
    RectF                               LastFocusedRect;
    bool                                FocusRectShown;
};
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    FocusGroupDescr*        pFocusGroup;
    Ptr<InteractiveObject>  CurFocused;
    int                     CurFocusIdx;
    RectF                   Prev_aRect;
    UInt32                  PrevKeyCode;
    UInt32                  KeyCode;
    UInt8                   KeyboardIndex;
    UInt8                   KeysState;
    bool                    ManualFocus;
    bool                    InclFocusEnabled;
};
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem>
    {
    };
    class DragState
    {
    public:
        InteractiveObject*  pCharacter;
        InteractiveObject*  pTopmostEntity;
        bool                LockCenter;
        PointF              BoundLT;
        PointF              BoundRB;
        PointF              CenterDelta;
    };
    struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem>
    {
    };
    enum FlagsType
    {
        Flag_ViewportSet                    = 0x0001,
        Flag_CachedLogFlag                  = 0x0002,
        Flag_VerboseAction                  = 0x0004,
        Flag_LogRootFilenames               = 0x0008,
        Flag_LogChildFilenames              = 0x0010,
        Flag_LogLongFilenames               = 0x0020,
        Flag_SuppressActionErrors           = 0x0040,
        Flag_NeedMouseUpdate                = 0x0080,
        Flag_LevelClipsChanged              = 0x0100,
        Flag_AdvanceCalled                  = 0x0200,
        Flag_HasChanges                     = 0x0400,
        Flag_NoInvisibleAdvanceFlag         = 0x0800,
        Flag_SetCursorTypeFuncOverloaded    = 0x1000,
        Flag_ContinueAnimation              = 0x2000,
        Flag_StageAutoOrients               = 0x4000,
        Flag_OnEventLoadProgressCalled      = 0x8000,
        Flag_DisableFocusAutoRelByClick     = 0x010000,
        Flag_BackgroundSetByTag             = 0x020000,
        Flag_MovieIsFocused                 = 0x040000,
        Flag_OptimizedAdvanceListInvalid    = 0x080000,
        Flag_Paused                         = 0x100000,
        Flag_ExitRequested                  = 0x200000,
        Shift_DisableFocusAutoRelease       = 22,
        Shift_AlwaysEnableFocusArrowKeys    = 24,
        Shift_AlwaysEnableKeyboardPress     = 26,
        Shift_DisableFocusRolloverEvent     = 28,
        Shift_DisableFocusKeys              = 30
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
    bool                IsAlwaysEnableFocusArrowKeys() const;
    void                InitFocusKeyInfo(ProcessFocusKeyInfo* pfocusInfo,
                                         const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                         bool inclFocusEnabled,
                                         FocusGroupDescr* pfocusGroup = 0);
    void                ProcessFocusKey(Event::EventType event,
                                        const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                        ProcessFocusKeyInfo* pfocusInfo);
protected:
    const FocusGroupDescr&  GetFocusGroup(unsigned controllerIdx) const
    {
        return FocusGroups[FocusGroupIndexes[controllerIdx]];
    }
public:
    inline bool         IsFocusRectShown(unsigned controllerIdx) const
    {
        return GetFocusGroup(controllerIdx).FocusRectShown;
    }
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    float                       ViewOffsetX, ViewOffsetY;
    ScaleModeType               ViewScaleMode;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
    Render::ScreenToWorld       ScreenToWorld;
    mutable Ptr<Log>            pCachedLog;
    Ptr<UserEventHandler>       pUserEventHandler;
    Ptr<FSCommandHandler>       pFSCommandHandler;
    Ptr<ExternalInterface>      pExtIntfHandler;
    Ptr<FontManagerStates>      pFontManagerStates;
    ExternalLibPtr*             pXMLObjectManager;
    UInt64                      TimeElapsed;
    float                       TimeRemainder;
    float                       FrameTime;
    unsigned                    ForceFrameCatchUp;
    GFx::InputEventsQueue			InputEventsQueue;
    Color                       BackgroundColor;
    MouseState                  mMouseState[1];
    unsigned                    MouseCursorCount;
    void*                       UserData;
    KeyboardState               KeyboardStates[1];
protected:
    ReturnValueHolder*          pRetValHolder;
public:
    UInt32                      InstanceNameCount;
    DragState                   CurrentDragStates[1];
    ASStringHash<StickyVarNode*> StickyVariables;
    ArrayLH<Ptr<InteractiveObject>, StatMV_Other_Mem> TopmostLevelCharacters;
    UInt64                                  StartTickMs, PauseTickMs;
    ArrayLH<Ptr<ASIntervalTimerIntf> ,StatMV_Other_Mem> IntervalTimers;
    int                                     LastIntervalTimerId;
    Ptr<Render::TreeContainer>              FocusRectContainerNode;
    FocusGroupDescr                         FocusGroups[16];
    unsigned                                FocusGroupsCnt;
    UInt8                                   FocusGroupIndexes[16];
    InteractiveObject*                      pPlayListHead;
    InteractiveObject*                      pPlayListOptHead;
    InteractiveObject*                      pUnloadListHead;
    UInt32                                  Flags;
};
inline bool MovieImpl::IsAlwaysEnableFocusArrowKeys() const
{
    return G_Is3WayFlagTrue<Shift_AlwaysEnableFocusArrowKeys>(Flags);
}
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ProcessFocusKey(Event::EventType event,
                                const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                ProcessFocusKeyInfo* pfocusInfo)
{
    if (event == Event::KeyDown)
    {
        if (keyEntry.Code == Key::Tab ||
            ((IsFocusRectShown(keyEntry.KeyboardIndex) || pfocusInfo->ManualFocus) &&
            (keyEntry.Code == Key::Left || keyEntry.Code == Key::Right ||
             keyEntry.Code == Key::Up || keyEntry.Code == Key::Down)))
        {
            InitFocusKeyInfo(pfocusInfo, keyEntry, false);
            const FocusGroupDescr& focusGroup = *pfocusInfo->pFocusGroup;
            int tabableArraySize = (int)focusGroup.TabableArray.GetSize();
            if (keyEntry.Code == Key::Tab)
            {
                int cnt;
                int curFocusIdx = pfocusInfo->CurFocusIdx;
                pfocusInfo->CurFocusIdx = -1;
                for (cnt = 0; cnt < tabableArraySize; ++cnt)
                {
                    if (KeyModifiers(keyEntry.KeysState).IsShiftPressed())
                    {
                        if (--curFocusIdx < 0)
                            curFocusIdx = tabableArraySize-1;
                    }
                    else
                    {
                        if (++curFocusIdx >= tabableArraySize)
                            curFocusIdx = 0;
                    }
                    if (focusGroup.TabableArray[curFocusIdx] &&
                        (pfocusInfo->InclFocusEnabled || focusGroup.TabableArray[curFocusIdx]->IsTabable()) &&
                        focusGroup.TabableArray[curFocusIdx]->IsFocusAllowed(this, pfocusInfo->KeyboardIndex))
                    {
                        pfocusInfo->CurFocusIdx = curFocusIdx;
                        break;
                    }
                }
            }
            else if (pfocusInfo->CurFocused)
            {
                if (pfocusInfo->CurFocused->IsFocusRectEnabled() || IsAlwaysEnableFocusArrowKeys() || pfocusInfo->ManualFocus)
                {
                    DisplayObjectBase::Matrix ma = pfocusInfo->CurFocused->GetLevelMatrix();
                    RectF aRect  = ma.EncloseTransform(pfocusInfo->CurFocused->GetFocusRect());
                    if (pfocusInfo->PrevKeyCode == keyEntry.Code)
                    {
                        if (keyEntry.Code == Key::Up || keyEntry.Code == Key::Down)
                        {
                            aRect.x1      = pfocusInfo->Prev_aRect.x1;
                            aRect.x2     = pfocusInfo->Prev_aRect.x2;
                        }
                        else if (keyEntry.Code == Key::Right || keyEntry.Code == Key::Left)
                        {
                            aRect.y1       = pfocusInfo->Prev_aRect.y1;
                            aRect.y2    = pfocusInfo->Prev_aRect.y2;
                        }
                    }
                    else
                    {
                        pfocusInfo->Prev_aRect  = aRect;
                        pfocusInfo->PrevKeyCode = keyEntry.Code;
                    }
                    if (keyEntry.Code == Key::Right || keyEntry.Code == Key::Left)
                    {
                        int newFocusIdx = pfocusInfo->CurFocusIdx;
                        RectF newFocusRect;
                        newFocusRect.x1 = newFocusRect.x2 = (keyEntry.Code == Key::Right) ? float(2147483647) : float((-2147483647 - 1));
                        newFocusRect.y1 = newFocusRect.y2 = float(2147483647);
                        bool hitStipe = false;
                        for (int i = 0; i < tabableArraySize - 1; ++i)
                        {
                            newFocusIdx = (keyEntry.Code == Key::Right) ? newFocusIdx + 1 : newFocusIdx - 1;
                            if (newFocusIdx >= tabableArraySize)
                                newFocusIdx = 0;
                            else if (newFocusIdx < 0)
                                newFocusIdx = tabableArraySize - 1;
                            Ptr<InteractiveObject> b = focusGroup.TabableArray[newFocusIdx];
                            if ((!pfocusInfo->InclFocusEnabled && !b->IsTabable()) ||
                                !b->IsFocusAllowed(this, pfocusInfo->KeyboardIndex))
                            {
                                continue;
                            }
                            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
                            RectF bRect  = mb.EncloseTransform(b->GetFocusRect());
                            bool  curHitStripe    = false;
                            RectF stripeRect;
                            if (keyEntry.Code == Key::Right)
                                stripeRect = RectF(aRect.x2+1, aRect.y1, float(3.402823466e+38F), aRect.y2);
                            else
                                stripeRect = RectF(float(1.175494351e-38F), aRect.y1, aRect.x1-1, aRect.y2);
                            if (bRect.Intersects(stripeRect))
                            {
                                RectF intersectionRect = bRect;
                                intersectionRect.Intersect(stripeRect);
                                if (intersectionRect.Height() >= 40)
                                    curHitStripe    = true;
                            }
                            if (curHitStripe)
                            {
                                if (!hitStipe)
                                {
                                    pfocusInfo->CurFocusIdx = newFocusIdx;
                                    newFocusRect            = bRect;
                                    hitStipe                = true;
                                    continue;
                                }
                            }
                            if (hitStipe && !curHitStripe)
                                continue;
                            PointF vector1, vector2;
                            if (keyEntry.Code == Key::Right)
                            {
                                PointF ptBeg(aRect.x2, aRect.y1 + aRect.Height()/2);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.HClamp  (aRect.x2, bRect.x2);
                                newrect.HClamp(aRect.x2, newFocusRect.x2);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Width())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x1, bRect.y1 + bRect.Height()/2);
                                PointF ptEnd2(newrect.x1, newFocusRect.y1 + newFocusRect.Height()/2);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.x < 0)
                                    continue;
                            }
                            else
                            {
                                PointF ptBeg(aRect.x1, aRect.y1 + aRect.Height()/2);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.HClamp  (bRect.x1, aRect.x1);
                                newrect.HClamp(newFocusRect.x1, aRect.x1);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Width())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x2, bRect.y1 + bRect.Height()/2);
                                PointF ptEnd2(newrect.x2, newFocusRect.y1 + newFocusRect.Height()/2);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.x > 0)
                                    continue;
                            }
                            if ((hitStipe &&
                                 (Alg::Abs(vector1.x) < Alg::Abs(vector2.x) || (vector1.x == vector2.x && Alg::Abs(vector1.y) < Alg::Abs(vector2.y)))) ||
                                (!hitStipe &&
                                (vector1.x*vector1.x + vector1.y*vector1.y <
                                vector2.x*vector2.x + vector2.y*vector2.y)))
                            {
                                pfocusInfo->CurFocusIdx = newFocusIdx;
                                newFocusRect            = bRect;
                            }
                        }
                    }
                    else if (keyEntry.Code == Key::Up || keyEntry.Code == Key::Down)
                    {
                        int newFocusIdx = pfocusInfo->CurFocusIdx;
                        RectF newFocusRect(0);
                        newFocusRect.x1 = float(2147483647);
                        newFocusRect.y1 = (keyEntry.Code == Key::Down) ? float(2147483647) : float((-2147483647 - 1));
                        bool hitStipe = false;
                        for (int i = 0; i < tabableArraySize - 1; ++i)
                        {
                            newFocusIdx = (keyEntry.Code == Key::Down) ? newFocusIdx + 1 : newFocusIdx - 1;
                            if (newFocusIdx >= tabableArraySize)
                                newFocusIdx = 0;
                            else if (newFocusIdx < 0)
                                newFocusIdx = tabableArraySize - 1;
                            Ptr<InteractiveObject> b  = focusGroup.TabableArray[newFocusIdx];
                            if ((!pfocusInfo->InclFocusEnabled && !b->IsTabable()) ||
                                !b->IsFocusAllowed(this, pfocusInfo->KeyboardIndex))
                            {
                                continue;
                            }
                            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
                            RectF bRect  = mb.EncloseTransform(b->GetFocusRect());
                            bool  curHitStripe    = false;
                            RectF stripeRect;
                            if (keyEntry.Code == Key::Down)
                                stripeRect = RectF(aRect.x1, aRect.y2 + 1, aRect.x2, float(3.402823466e+38F));
                            else
                                stripeRect = RectF(aRect.x1, float(1.175494351e-38F), aRect.x2, aRect.y1 - 1);
                            if (bRect.Intersects(stripeRect))
                            {
                                RectF intersectionRect = bRect;
                                intersectionRect.Intersect(stripeRect);
                                if (intersectionRect.Width() >= 40)
                                    curHitStripe    = true;
                            }
                            if (curHitStripe)
                            {
                                if (!hitStipe)
                                {
                                    pfocusInfo->CurFocusIdx = newFocusIdx;
                                    newFocusRect = bRect;
                                    hitStipe = true;
                                    continue;
                                }
                            }
                            if (hitStipe && !curHitStripe)
                                continue;
                            PointF vector1, vector2;
                            if (keyEntry.Code == Key::Up)
                            {
                                PointF ptBeg(aRect.x1 + aRect.Width()/2, aRect.y1);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.VClamp  (bRect.y1, aRect.y1);
                                newrect.VClamp(newFocusRect.y1, aRect.y1);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Height())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x1 + brect.Width()/2, brect.y2);
                                PointF ptEnd2(newrect.x1 + newrect.Width()/2, newrect.y2);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.y > 0)
                                    continue;
                            }
                            else
                            {
                                PointF ptBeg(aRect.x1 + aRect.Width()/2, aRect.y2);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.VClamp  (aRect.y2, bRect.y2);
                                newrect.VClamp(aRect.y2, newFocusRect.y2);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Height())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x1 + brect.Width()/2, brect.y1);
                                PointF ptEnd2(newrect.x1 + newrect.Width()/2, newrect.y1);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.y < 0)
                                    continue;
                            }
                            if ((hitStipe &&
                                (Alg::Abs(vector1.y) < Alg::Abs(vector2.y) || (vector1.y == vector2.y && Alg::Abs(vector1.x) < Alg::Abs(vector2.x)))) ||
                                (!hitStipe &&
                                (vector1.x*vector1.x + vector1.y*vector1.y <
                                vector2.x*vector2.x + vector2.y*vector2.y)))
                            {
                                pfocusInfo->CurFocusIdx = newFocusIdx;
                                newFocusRect = bRect;
                            }
                        }
                    }
                }
            }
            if (pfocusInfo->CurFocusIdx >= 0 && pfocusInfo->CurFocusIdx < tabableArraySize)
            {
                pfocusInfo->CurFocused = focusGroup.TabableArray[pfocusInfo->CurFocusIdx];
            }
            else
            {
                pfocusInfo->CurFocused = 0;
            }
        }
    }
}
}}
}   // namespace f4m_142104d50

// @f4 0x142105c40
// Scaleform::GFx::MovieImpl::ProcessInput   gfx_playerimpl.cpp:1901
namespace f4m_142105c50 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp:1906 (MovieImpl::ProcessInput),
//      Src/GFx/GFx_PlayerImpl.cpp:1993 (MovieImpl::ProcessGamePadAnalog, inlined),
//      Src/GFx/GFx_PlayerImpl.cpp:2107 (MovieImpl::ProcessMouse, second body),
//      Src/GFx/GFx_PlayerImpl.h:269 (ProcessFocusKeyInfo), Src/GFx/GFx_Input.h:34
//      (InputEventsQueueEntry), :233 (InputEventsQueue), :335 (MouseState), :466 (EventId),
//      :656 (ButtonEventId), :669 (GamePadAnalogEventId), Src/Kernel/SF_RefCount.h:364 (Ptr),
//      Src/Kernel/SF_Memory.h:222 (NewOverrideBase), Src/Kernel/SF_KeyCodes.h:172
//      (KeyModifiers), Src/Render/Render_Types2D.h:186 (Point), :830 (RectData<float>,
//      SF_SIMD_ALIGN), Src/Kernel/SF_SIMD_SSE.h:27 (SF_SIMD_ALIGN)
// src: PC_PDB_2019 0x142105c50

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned char    UInt8;
typedef signed char      SInt8;
typedef unsigned short   UInt16;
typedef unsigned long    UInt32;

// Src/Kernel/SF_RefCount.h:166 (RefCountNTSImpl)
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount; }
    void AddRef() const { RefCount++; }
    void Release() const;
};

// Src/Kernel/SF_RefCount.h:79 (RefCountVImpl)
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

// Src/Kernel/SF_Memory.h:222 (NewOverrideBase)
enum { StatMV_Other_Mem = 1 };
template<int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
};

// Src/GFx/GFx_Types.h:120 (G_SetFlag / G_IsFlagSet / G_Get3WayFlag / G_Is3WayFlagTrue)
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state)
{
    (state) ? (pvalue |= mask) : (pvalue &= (~mask));
}
template <UInt32 mask>
inline bool G_IsFlagSet(UInt32 value)
{
    return (value & mask) != 0;
}
template <UInt32 shift>
inline int G_Get3WayFlag(UInt32 value)
{
    UInt32 v = ((value >> shift) & 3);
    return (v == 3) ? -1 : int(v);
}
template <UInt32 shift>
inline bool G_Is3WayFlagTrue(UInt32 value)
{
    return G_Get3WayFlag<shift>(value) == 1;
}

// Src/Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* GetPtr() const { return pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
    Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
};

// Src/Kernel/SF_RefCount.h:472 (WeakPtrProxy / WeakPtr)
class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release();
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
    {
        C* pobject = 0;
        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

namespace Render {

template<class T>
class Point
{
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
    Point(const Point<T>& pt) : x(pt.x), y(pt.y) { }
    void Clear() { x=y=0; }
};
typedef Point<float> PointF;

// Src/Render/Render_Types2D.h:336, :830 (RectData<float>, SF_SIMD_ALIGN)
template <typename T>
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
template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    void SetRect(T l, T t, T r, T b) { this->x1=l; this->y1=t; this->x2=r; this->y2=b; }
    void SetRect(const Rect<T> &rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    void Clear() { SetRect(0, 0, 0, 0); }
};
typedef Rect<float>  RectF;

} // namespace Render

namespace GFx {

using Render::PointF;
using Render::RectF;

// Src/GFx/GFx_Types.h:112 (FocusMovedType)
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

// Src/Kernel/SF_KeyCodes.h:172 (KeyModifiers)
class KeyModifiers
{
public:
    enum
    {
        Key_ShiftPressed    = 0x01,
        Initialized_Bit     = 0x80
    };
    UInt8   States;
    KeyModifiers() : States(0) { }
    KeyModifiers(UInt8 st) : States(UInt8(st | Initialized_Bit)) { }
};

class MovieDefImpl;
class MovieDefRootNode;
class ASString;
class InputEventsQueueEntry;
class MouseState;
struct ProcessFocusKeyInfo;
class Movie;
class MovieImpl;
class ASMovieRootBase;
class EventId;

// Src/GFx/GFx_DisplayObject.h:523 (InteractiveObject)
class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80(); virtual void i81(); virtual void i82(); virtual void i83(); virtual void i84(); virtual void i85(); virtual void i86(); virtual void i87(); virtual void i88(); virtual void i89(); virtual void i90(); virtual void i91(); virtual void i92(); virtual void i93(); virtual void i94(); virtual void i95(); virtual void i96(); virtual void i97();
    virtual void OnMouseWheelEvent(int delta);
    virtual void PropagateMouseEvent(const EventId& id);
    void DoMouseDrag(unsigned mouseIndex);
};

// Src/GFx/GFx_Loader.h (State, ASSupport, IMEManagerBase, StateBag)
class State : public RefCountVImpl
{
};

class ASSupport : public State
{
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04(); virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08(); virtual void m09(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28(); virtual void m29();
    virtual bool IsMovieActive(Movie* pmovie) const;
    void OnMouseDown(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
    void OnMouseUp(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<IMEManagerBase> GetIMEManager() const
    {
        return *(IMEManagerBase*)GetStateAddRef(0x1b);
    }
};

// Src/GFx/GFx_Player.h:1712 (Movie)
class Movie : public RefCountNTSImpl, public StateBag
{
public:
    ASMovieRootBase* pASMovieRoot;
};

// Src/GFx/GFx_ASMovieRootBase.h:41 (ASMovieRootBase)
class ASMovieRootBase : public RefCountNTSImpl
{
protected:
    MovieImpl*      pMovieImpl;
    Ptr<ASSupport>  pASSupport;
    UByte           AVMVersion;
public:
    int GetAVMVersion() const { return AVMVersion; }
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(void* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual void*       GetRootMovie(void* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, int fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            int fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
};

// Src/GFx/GFx_Input.h:466 (EventId)
class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_Load              = 0x000001,
        Event_EnterFrame        = 0x000002,
        Event_Unload            = 0x000004,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020,
        Event_KeyDown           = 0x000040,
        Event_KeyUp             = 0x000080,
        Event_Data              = 0x000100,
        Event_Initialize        = 0x000200,
        Event_Press             = 0x000400,
        Event_Release           = 0x000800,
        Event_ReleaseOutside    = 0x001000,
        Event_RollOver          = 0x002000,
        Event_RollOut           = 0x004000,
        Event_DragOver          = 0x008000,
        Event_DragOut           = 0x010000,
        Event_KeyPress          = 0x020000,
        Event_Construct         = 0x040000,
        Event_PressAux          = 0x080000,
        Event_ReleaseAux        = 0x100000,
        Event_ReleaseOutsideAux = 0x200000,
        Event_DragOverAux       = 0x400000,
        Event_DragOutAux        = 0x800000,
        Event_AuxEventMask      = 0xF80000,
        Event_ButtonEventsMask  = 0xFBFC00,
        Event_LastCombined      = Event_DragOutAux,
        Event_NextAfterCombined = (Event_LastCombined << 1),
        Event_LoadStart         = Event_NextAfterCombined,
        Event_LoadError,
        Event_LoadProgress,
        Event_LoadInit,
        Event_SockClose,
        Event_SockConnect,
        Event_SockData,
        Event_SockXML,
        Event_XMLLoad,
        Event_XMLData,
        Event_MouseOver,
        Event_MouseOut,
        Event_Click,
        Event_DoubleClick,
        Event_MouseWheel,
        Event_Added,
        Event_Removed,
        Event_Activate,
        Event_Deactivate,
        Event_Render,
        Event_Resize,
        Event_FrameConstructed,
        Event_ExitFrame,
        Event_TouchBegin,
        Event_TouchEnd,
        Event_TouchMove,
        Event_TouchTap,
        Event_TouchOver,
        Event_TouchOut,
        Event_TouchRollOver,
        Event_TouchRollOut,
        Event_GestureBegin,
        Event_GestureEnd,
        Event_GestureUpdate,
        Event_GestureAll,
        Event_GamePadAnalogChange,
        Event_AccelerometerUpdate,
        Event_GeolocationUpdate,
        Event_Status,
        Event_End,
        Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5
    };
    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    KeyModifiers        KeysState;
    SInt8               MouseWheelDelta;
    EventId(UInt32 id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0),
        RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }
};

// Src/GFx/GFx_Input.h:656 (ButtonEventId)
class ButtonEventId : public EventId
{
public:
    ButtonEventId(UInt32 id, int mouseIndex = -1, unsigned rollOverCnt = 0, UInt8 buttonId = 0)
        : EventId(id)
    {
        ButtonId    = buttonId;
        MouseIndex  = (SInt8)mouseIndex;
        RollOverCnt = (UInt8)rollOverCnt;
    }
};

// Src/GFx/GFx_Input.h:669 (GamePadAnalogEventId)
class GamePadAnalogEventId : public EventId
{
public:
    float   AnalogX;
    float   AnalogY;

    GamePadAnalogEventId(UInt32 padKeyCode, int controllerIdx, float xvalue, float yvalue)
        : EventId(EventId::Event_GamePadAnalogChange), AnalogX(xvalue), AnalogY(yvalue)
    {
        KeyCode = padKeyCode;
        ControllerIndex = (SInt8)controllerIdx;
    }
};

// Src/GFx/GFx_Input.h:34 (InputEventsQueueEntry)
class InputEventsQueueEntry
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonMask
    {
        MouseButton_Left   = 1,
        MouseButton_Right  = 2,
        MouseButton_Middle = 4
    };
    enum MouseButtonFlags
    {
        MouseButton_Released = 0x80,
        MouseButton_Move     = 0x40,
        MouseButton_Wheel    = 0x20
    };
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
        QE_Accelerometer,
        QE_Geolocation,
        QE_Status
    } t;
    struct MouseEntry
    {
        float               PosX, PosY;
        ButtonsStateType    ButtonsState;
        SInt8               WheelScrollDelta;
        UInt8               Flags;
        UInt8               MouseIndex;

        PointF GetPosition() const   { return PointF(PosX, PosY); }
        bool IsButtonsStateChanged() const  { return ButtonsState != 0; }
        bool IsAnyButtonPressed() const
        {
            return !(Flags & (MouseButton_Move | MouseButton_Released)) &&
                ButtonsState != 0;
        }
        bool IsLeftButton() const     { return (ButtonsState & MouseButton_Left) != 0; }
        bool IsMouseWheel() const     { return (Flags & MouseButton_Wheel) != 0; }
    };
    struct GamePadAnalogEntry
    {
        UInt32  Code;
        float   AnalogX, AnalogY;
        UInt8   ControllerIndex;
    };
    union Entry
    {
        MouseEntry          mouseEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
        double              pad[9];
    } u;
    bool IsMouseEntry() const { return t == QE_Mouse; }
    bool IsKeyEntry() const { return t == QE_Key; }
    bool IsAnalogGampadEntry() const { return t == QE_AnalogGamePad; }
    bool IsAccelerometerEntry() const { return t == QE_Accelerometer; }
    bool IsGeolocationEntry() const { return t == QE_Geolocation; }
    bool IsStatusEntry() const { return t == QE_Status; }
    const MouseEntry& GetMouseEntry() const { return u.mouseEntry; }
    const GamePadAnalogEntry& GetGamePadAnalogEntry() const { return u.gamepadAnalogEntry; }
};

// Src/GFx/GFx_Input.h:233 (InputEventsQueue)
class InputEventsQueue
{
    enum
    {
        Queue_Length = 100,
        GFX_MAX_MICE_SUPPORTED = 1
    };
    InputEventsQueueEntry Queue[Queue_Length];
    UPInt       StartPos;
    UPInt       UsedEntries;
    PointF      LastMousePos[GFX_MAX_MICE_SUPPORTED];
    UInt32      LastMousePosMask;
public:
    typedef InputEventsQueueEntry QueueEntry;
    bool IsQueueEmpty() const { return UsedEntries == 0 && LastMousePosMask == 0; }
    const QueueEntry* GetEntry();
};

// Src/GFx/GFx_Input.h:335 (MouseState)
class MouseState
{
    void*       MS_pad0[6];
    unsigned    CurButtonsState;  // 0x30
    unsigned    PrevButtonsState; // 0x34
    PointF      LastPosition;     // 0x38
    unsigned    mPresetCursorType;// 0x40
    unsigned    CursorType;       // 0x44
    int         WheelDelta;       // 0x48
    bool        TopmostEntityIsNull                :1;
    bool        PrevTopmostEntityWasNull           :1;
    bool        MouseInsideEntityLast              :1;
    bool        MouseMoved                         :1;
    bool        Activated                          :1;
public:
    void UpdateState(const InputEventsQueueEntry&);
    bool IsMouseMoved() const { return MouseMoved; }
    unsigned GetButtonsState() const { return CurButtonsState; }
    bool IsActivated() const { return Activated; }
    void ResetPrevButtonsState() { PrevButtonsState = CurButtonsState; }
    PointF GetLastPosition() const
    {
        return LastPosition;
    }
    void SetTopmostEntity(InteractiveObject* pch);
};

// Src/GFx/GFx_PlayerImpl.h (DragState, FocusGroupDescr, LevelInfo)
struct DragState
{
    InteractiveObject* pCharacter;
    InteractiveObject* pTopmostEntity;
    char               pad[0x30 - 0x10];
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

struct LevelInfo
{
    UPInt              Id;
    InteractiveObject* pSprite;
};

// Src/GFx/GFx_PlayerImpl.h:269 (ProcessFocusKeyInfo)
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    ProcessFocusKeyInfo():pFocusGroup(0),CurFocusIdx(-1),PrevKeyCode(0),KeyCode(0),
        KeyboardIndex(0), KeysState(0), ManualFocus(false),InclFocusEnabled(false),
        Initialized(false) {}
    FocusGroupDescr*        pFocusGroup;
    Ptr<InteractiveObject>  CurFocused;
    int                     CurFocusIdx;
    RectF                   Prev_aRect;
    UInt32                  PrevKeyCode;
    UInt32                  KeyCode;
    UInt8                   KeyboardIndex;
    UInt8                   KeysState;
    bool                    ManualFocus;
    bool                    InclFocusEnabled;
    bool                    Initialized;
};

class MovieImpl : public Movie
{
public:
    enum
    {
        Flag_NeedMouseUpdate            = 0x0080,
        Flag_DisableFocusAutoRelByClick = 0x010000,
        Shift_DisableFocusAutoRelease   = 22
    };

    void ProcessInput();
    void ProcessKeyboard(const InputEventsQueue::QueueEntry* qe,
                         ProcessFocusKeyInfo* focusKeyInfo);
    void ProcessMouse(const InputEventsQueue::QueueEntry* qe,
                      UInt32* miceProceededMask, bool avm2);
    void ProcessStatus(const InputEventsQueue::QueueEntry* qe);
    void ProcessAccelerometer(const InputEventsQueue::QueueEntry* qe);
    void ProcessGeolocation(const InputEventsQueue::QueueEntry* qe);
    void ProcessGamePadAnalog(const InputEventsQueue::QueueEntry* qe);
    InteractiveObject*  GetTopMostEntity(const PointF& mousePos, unsigned controllerIdx,
                                         bool testAll, const InteractiveObject* ignoreMC = 0);
    void FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo);
    void HideFocusRect(unsigned controllerIdx);
    bool QueueSetFocusTo(InteractiveObject* pNewFocus, InteractiveObject* pNewFocusCh,
                         unsigned controllerIdx, FocusMovedType fmt,
                         ProcessFocusKeyInfo* focusKeyInfo = 0);

    bool IsDisableFocusAutoRelease() const { return G_Is3WayFlagTrue<Shift_DisableFocusAutoRelease>(Flags); }
    bool IsDisableFocusAutoReleaseByMouseClick() const { return G_IsFlagSet<Flag_DisableFocusAutoRelByClick>(Flags); }
    InteractiveObject* GetDraggingCharacter(unsigned mouseIndex) { return CurrentDragStates[mouseIndex].pCharacter; }
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }

private:
    void CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter);

public:
    char pad_20_50[0x30];
    InteractiveObject*  pMainMovie;            // 0x50
    LevelInfo*          MovieLevelsData;       // 0x58
    UPInt               MovieLevelsSize;       // 0x60
    char pad_68_268[0x200];
    InputEventsQueue    InputEventsQueue;      // 0x268
    UInt32              BackgroundColor;       // 0x21c8
    char                pad_21cc[4];           // MouseState is 8-aligned
    MouseState          mMouseState[1];        // 0x21d0
    unsigned            MouseCursorCount;      // 0x2220
    char pad_2224_28c8[0x6a4];
    DragState           CurrentDragStates[1];  // 0x28c8
    char pad_28f8_2978[0x80];
    FocusGroupDescr     FocusGroups[1];        // 0x2978
    char pad_29d8_2f54[0x57c];
    UInt8               FocusGroupIndexes[1];  // 0x2f54
    char pad_2f55_2f80[0x2b];
    UInt32              Flags;                 // 0x2f80
};

void MovieImpl::ProcessInput()
{
    // *** Handle keyboard / mice
    if (pMainMovie)
    {
        // mouse event handling is different between AVM 1 and 2: for AS3 (avm2)
        // we need to call GetTopMostEntity with the parameter "testAll" set to true, thus,
        // it will test all objects, not only ones having button events.
        bool avm2 = (pASMovieRoot->GetAVMVersion() == 2);
        (void)avm2;

        ProcessFocusKeyInfo focusKeyInfo;
        UInt32              miceProceededMask = 0;
        UInt32              miceSupportedMask = ((1U << MouseCursorCount) - 1);

        while (!InputEventsQueue.IsQueueEmpty())
        {
            const InputEventsQueue::QueueEntry* qe = InputEventsQueue.GetEntry();
            if (qe->IsKeyEntry())
            {
                ProcessKeyboard(qe, &focusKeyInfo);
            }
            else if (qe->IsMouseEntry())
            {
                ProcessMouse(qe, &miceProceededMask, avm2);
            }
            else if (qe->IsAnalogGampadEntry())
            {
                ProcessGamePadAnalog(qe);
            }
            else if (qe->IsStatusEntry())
            {
                ProcessStatus(qe);
            }
            else if (qe->IsAccelerometerEntry())
            {
                ProcessAccelerometer(qe);
            }
            else if (qe->IsGeolocationEntry())
            {
                ProcessGeolocation(qe);
            }
        }

        if (G_IsFlagSet<Flag_NeedMouseUpdate>(Flags) && (miceProceededMask & miceSupportedMask) != miceSupportedMask)
        {
            for (unsigned mi = 0, mask = 1; mi < MouseCursorCount; ++mi, mask <<= 1)
            {
                if (!(miceProceededMask & mask))
                {
                    if (!mMouseState[mi].IsActivated())
                        continue; // this mouse is not activated yet
                    mMouseState[mi].ResetPrevButtonsState();
                    Ptr<InteractiveObject> ptopMouseCharacter =
                        GetTopMostEntity(mMouseState[mi].GetLastPosition(), mi, avm2);
                    mMouseState[mi].SetTopmostEntity(ptopMouseCharacter);

                    // check for necessity of changing cursor
                    CheckMouseCursorType(mi, ptopMouseCharacter);

                    pASMovieRoot->GenerateMouseEvents(mi);
                }
            }
        }

        FinalizeProcessFocusKey(&focusKeyInfo);
        G_SetFlag<Flag_NeedMouseUpdate>(Flags, false);
    }
}

// Src/GFx/GFx_PlayerImpl.cpp:1993 (MovieImpl::ProcessGamePadAnalog, inlined into ProcessInput)
void MovieImpl::ProcessGamePadAnalog(const InputEventsQueue::QueueEntry* qe)
{
    const InputEventsQueue::QueueEntry::GamePadAnalogEntry& gpEntry = qe->GetGamePadAnalogEntry();
    // analog gamepad controls
    GamePadAnalogEventId eventId(gpEntry.Code, gpEntry.ControllerIndex, gpEntry.AnalogX, gpEntry.AnalogY);

    pASMovieRoot->NotifyGamePadAnalogEvent(&eventId);
}

// Src/GFx/GFx_PlayerImpl.cpp:2107 (MovieImpl::ProcessMouse)
// @f4-second-body 0x142106250
void MovieImpl::ProcessMouse(const InputEventsQueue::QueueEntry* qe, UInt32* miceProceededMask, bool avm2)
{
    // Proceed mouse
    *miceProceededMask |= (1 << qe->GetMouseEntry().MouseIndex);

    unsigned mi = qe->GetMouseEntry().MouseIndex;
    mMouseState[mi].UpdateState(*qe);

    Ptr<InteractiveObject> ptopMouseCharacter =
        GetTopMostEntity(qe->GetMouseEntry().GetPosition(), mi, avm2);
    mMouseState[mi].SetTopmostEntity(ptopMouseCharacter);

    if (GetDraggingCharacter(mi))
    {
        GetDraggingCharacter(mi)->DoMouseDrag(mi);
    }

    unsigned buttonsState = mMouseState[mi].GetButtonsState();
    // notify IME about mouse down/up
    if (qe->GetMouseEntry().IsButtonsStateChanged())
    {
        Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
        if (pIMEManager && pIMEManager->IsMovieActive(this))
        {
            if (qe->GetMouseEntry().IsAnyButtonPressed())
                pIMEManager->OnMouseDown(this, buttonsState, ptopMouseCharacter);
            else
                pIMEManager->OnMouseUp(this, buttonsState, ptopMouseCharacter);
        }
    }

    // Send mouse events.
    EventId::IdCode buttonEvent = EventId::Event_Invalid;
    if (qe->GetMouseEntry().IsButtonsStateChanged() && qe->GetMouseEntry().IsLeftButton())
    {
        buttonEvent = (qe->GetMouseEntry().IsAnyButtonPressed()) ?
            EventId::Event_MouseDown : EventId::Event_MouseUp;
    }

    for (unsigned movieIndex = (unsigned)MovieLevelsSize; movieIndex > 0; movieIndex--)
    {
        InteractiveObject* pmovie = MovieLevelsData[movieIndex-1].pSprite;
        ButtonEventId evt(buttonEvent, mi);
        evt.MouseWheelDelta = qe->GetMouseEntry().WheelScrollDelta;

        // Send mouse up/down events.
        if (buttonEvent != EventId::Event_Invalid)
            pmovie->PropagateMouseEvent(ButtonEventId(buttonEvent, mi));
        // Send move.
        if (mMouseState[mi].IsMouseMoved())
        {
            pmovie->PropagateMouseEvent(ButtonEventId(EventId::Event_MouseMove, mi));
        }
    }
    if ((!IsDisableFocusAutoReleaseByMouseClick() && qe->GetMouseEntry().IsButtonsStateChanged()) ||
        (!IsDisableFocusAutoRelease() && mMouseState[mi].IsMouseMoved()))
    {
        HideFocusRect(mi);
    }

    if (qe->GetMouseEntry().IsMouseWheel())
    {
        // no need to propagate the mouse wheel, just sent
        if (ptopMouseCharacter)
            ptopMouseCharacter->OnMouseWheelEvent(qe->GetMouseEntry().WheelScrollDelta);
    }

    pASMovieRoot->NotifyMouseEvent(qe, mMouseState[mi], mi);

    // check for necessity of changing cursor
    CheckMouseCursorType(mi, ptopMouseCharacter);

    // Send onKillFocus, if necessary
    if (qe->GetMouseEntry().IsAnyButtonPressed() && qe->GetMouseEntry().IsLeftButton())
    {
        Ptr<InteractiveObject> curFocused = GetFocusGroup(mi).LastFocused;
        if (ptopMouseCharacter != curFocused)
        {
            QueueSetFocusTo(ptopMouseCharacter, ptopMouseCharacter, mi, GFx::GFx_FocusMovedByMouse);
        }
    }

    pASMovieRoot->GenerateMouseEvents(mi);
}

}} // namespace Scaleform::GFx
}   // namespace f4m_142105c50

// @f4 0x14210a870
// Scaleform::GFx::Value::ToString   gfx_playerimpl.cpp:5313
namespace f4m_14210a880 {
namespace Scaleform {
struct MemoryHeap {
    struct Operations { void* earlier[12]; void (*Free)(MemoryHeap*, void*); } *ops;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
class String {
    struct DataDesc { size_t Size; long RefCount; };
    size_t HeapTypeBits;
public:
    String();
    String(const char*);
    String(const wchar_t*);
    void operator=(const String&);
    void operator=(const char*);
    ~String() {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(3));
        if (!_InterlockedDecrement(&data->RefCount)) Scaleform_Memory_pGlobalHeap->ops->Free(Scaleform_Memory_pGlobalHeap, data);
    }
};
size_t SFsprintf(char*,size_t,const char*,...);
namespace GFx {
namespace NumberUtil { const char* ToString(double, char* const, size_t, int); }
class Value {
    class ObjectInterface { public: void ToString(String*, const Value&) const; };
    ObjectInterface* pObjectInterface;
    enum ValueType { VT_Undefined, VT_Null, VT_Boolean, VT_Int, VT_UInt, VT_Number, VT_String, VT_WString, VT_Object, VT_Array, VT_DisplayObject, VT_Closure };
    ValueType Type;
    ValueType GetType() const { return ValueType(Type & 0x8f); }
    bool IsManaged() const { return (Type & 64) != 0; }
    union { bool BValue; int IValue; unsigned UIValue; double NValue;
            const char* StringValue; const char** ManagedString; const wchar_t* WString; } Data;
public:
    String ToString() const;
};
// src: PC_PDB_2019 0x14210a880
String Value::ToString() const {
    String result;
    switch (GetType()) {
    case 0: result = String("undefined"); break;
    case 1: result = String("null"); break;
    case 2: result = String(Data.BValue ? "true" : "false"); break;
    case 5: { char buf[64]; result = String(NumberUtil::ToString(Data.NValue,buf,sizeof(buf),10)); break; }
    case 3: { char buf[32]; SFsprintf(buf,sizeof(buf),"%d",Data.IValue); result = String(buf); break; }
    case 4: { char buf[32]; SFsprintf(buf,sizeof(buf),"%u",Data.UIValue); result = String(buf); break; }
    case 6: result = String(IsManaged() ? *Data.ManagedString : Data.StringValue); break;
    case 7: result = String(Data.WString); break;
    case 8: case 9: case 10: case 11: pObjectInterface->ToString(&result,*this); break;
    default: result = "<bad type>"; break;
    }
    return result;
}
} }
}   // namespace f4m_14210a880

// @f4 0x14210ae80
// Scaleform::GFx::MovieImpl::TranslateLocalToScreen   gfx_playerimpl.cpp:4923
namespace f4m_14210ae90 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::TranslateLocalToScreen
// src: PC_PDB_2019 0x14210ae90

namespace Scaleform { namespace Render {

template<class T> class Matrix2x4;
template<class T> struct Point { T x, y; Point() {} Point(const Point& p) { x = p.x; y = p.y; } Point& operator=(const Point& p) { x = p.x; y = p.y; return *this; } void Transform(const Matrix2x4<T>& m, const Point<T>& v) { x = m.M[0][0]*v.x + m.M[0][1]*v.y + m.M[0][3]; y = m.M[1][0]*v.x + m.M[1][1]*v.y + m.M[1][3]; } };

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
    Matrix2x4& AppendScaling(T sx, T sy)
    {
        M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
        M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
        return *this;
    }
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    }
    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};

}}

namespace Scaleform { namespace GFx {

typedef Render::Point<float> PointF;
typedef Render::Matrix2x4<float> Matrix2F;

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetWorldMatrix(void* pdata, Matrix2F* pmat) const;
        void ObjectRelease(Value* val, void* pdata);
    };

    bool GetWorldMatrix(Matrix2F* pmat) const
    {
        return pObjectInterface->GetWorldMatrix(mValue, pmat);
    }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManaged() { if (IsManagedValue()) pObjectInterface->ObjectRelease(this, mValue); }

    Value() : pObjectInterface(0), Type(0) {}
    ~Value() { ReleaseManaged(); }

    ObjectInterface* pObjectInterface;
    unsigned         Type;
    void*            mValue;
};

class ASMovieRootBase
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual bool GetVariable(Value* pval, const char* ppathToVar) const;
};

class MovieImpl
{
public:
    virtual ~MovieImpl();
    virtual bool TranslateLocalToScreen(const char* pathToMovieClip, const PointF& pt,
                                        PointF* presPt, Matrix2F* userMatrix);

    bool GetVariable(Value* pval, const char* ppathToVar) const
    {
        return pASMovieRoot->GetVariable(pval, ppathToVar);
    }

    char            pad0[16];
    ASMovieRootBase* pASMovieRoot;
    char            pad1[240];
    Matrix2F        ViewportMatrix;
};

bool MovieImpl::TranslateLocalToScreen(const char* pathToMovieClip, const PointF& pt,
                                       PointF* presPt, Matrix2F* userMatrix)
{
    Value res;
    bool  found = GetVariable(&res, pathToMovieClip);
    if (!found)
        return false;
    Matrix2F worldMatrix;
    if (!res.GetWorldMatrix(&worldMatrix))
        return false;
    Matrix2F mat = ViewportMatrix;
    mat.AppendScaling(20.f, 20.f);
    if (userMatrix)
        mat.Prepend(*userMatrix);
    mat.Prepend(worldMatrix);
    *presPt = mat.Transform(pt);
    return true;
}

}}
}   // namespace f4m_14210ae90
