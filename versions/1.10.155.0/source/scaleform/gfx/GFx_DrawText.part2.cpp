#include "f4_common.h"
#include <windows.h>
#include <new>

// @f4 0x1422e9c80
// Scaleform::GFx::DrawTextManager::DrawTextManager   gfx_drawtext.cpp:559
namespace f4m_1422e9c90 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1422e9c90
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    Lock(unsigned spinCount = 0);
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
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
        HeapDesc(unsigned  flags = 0,
                 UPInt minAlign = 16,
                 UPInt granularity = 8*1024,
                 UPInt reserve = 8*1024,
                 UPInt threshold=~UPInt(0),
                 UPInt limit = 0,
                 UPInt heapId = 0,
                 UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign),
              Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit),
              HeapId(heapId), Arena(arena)
        { }
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
            MemoryHeap* CreateHeap(const char* name,
                                   unsigned  flags = 0,
                                   UPInt minAlign = 16,
                                   UPInt granularity = 16*1024,
                                   UPInt reserve = 16*1024,
                                   UPInt threshold=~UPInt(0),
                                   UPInt limit = 0,
                                   UPInt heapId = 0,
                                   UPInt arena = 0)
    {
        HeapDesc desc(flags, minAlign, granularity, reserve, threshold, limit, heapId, arena);
        return CreateHeap(name, desc);
    }
    unsigned        GetFlags()      const { return Info.Desc.Flags; }
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
protected:
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; } void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }         void operator delete(void *p) ;   void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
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
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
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
    inline Rect( )                                         ;
};
typedef Rect<float>  RectF;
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
    Viewport();
};
}}
namespace Scaleform {
template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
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
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    friend class Entry;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
    Ptr<HandleData> pData;
public:
    RTHandle(Entry* entry);
    ~RTHandle();
};
template<class C>
class DisplayHandle : public RTHandle
{
public:
    DisplayHandle(C* entry) : RTHandle(entry) { }
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
    void            destroyHelper();
protected:
    EntryData*      getWritableData(unsigned changeBits);
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    EntryData(EntryType type = ET_Base, UInt16 flags = 0);
    virtual bool        PropagateUp(Entry* entry) const;
protected:
    UInt16      Type;
};
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)
            Scaleform::Memory::AllocInHeap((pHeap),(sizeof(typename T::NodeData)));
        Construct<typename T::NodeData>(pdata);
        return (T*)createEntryHelper(pdata);
    }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool   CaptureCalled;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
    Entry*      createEntryHelper(EntryData* pdata);
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin(Context::EntryData::EntryType type = Context::EntryData::ET_Base)
        : B(type) { }
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            ;
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline bool            operator != (Color c) const        { return Raw != c.Raw; }
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        NodeData(Context::EntryData::EntryType type = ET_Base)
            : Context::EntryData(type, NF_Visible) { }
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
    };
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
        typedef ContextData_ImplMixin<NodeData, TreeNode::NodeData> BaseClass;
    protected:
        NodeData(Context::EntryData::EntryType type)
            :  BaseClass(type) { }
    public:
        TreeNodeArray Children;
    };
};
class TreeRoot : public TreeContainer
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeContainer::NodeData>
    {
    public:
        Viewport VP;
        Color    BGColor;
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); } inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void SetBackgroundColor(const Color& color)
    {
        if (GetReadOnlyData()->BGColor != color)
        {
            NodeData* data = GetWritableData(Change_Viewport);
            data->BGColor = color;
        }
    }
};
typedef DisplayHandle<TreeRoot> TreeRootDisplayHandle;
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    HashSetBase() : pTable(0)                       {   }
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    float                           LetterSpacing;
    UInt16       PresentMask;
public:
    TextFormat(MemoryHeap* pheap = 0);
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    enum
    {
        InitialFormatCacheCap = 100,
        FormatCacheCapacityDelta = 10
    };
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
    TextFormat                  EntryTextFormat;
    UInt8                       Flags;
public:
    Allocator(MemoryHeap* pheap, UInt8 flags = 0)
      : TextFormatStorageCap(InitialFormatCacheCap),ParagraphFormatStorageCap(InitialFormatCacheCap),
        NewParagraphId(1), pHeap(pheap), EntryTextFormat(pheap), Flags(flags) {}
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
public:
    void        AddRef();
    void        Release();
    virtual ~Resource();
};
class ResourceLib : public RefCountBase<ResourceLib, Stat_Default_Mem>
{
    ResourceWeakLib*      pWeakLib;
public:
    inline ResourceWeakLib* GetWeakLib() const  { return pWeakLib; }
};
class ResourceWeakLib : public ResourceLibBase
{
    struct ResourceNode
    {
        struct HashOp
        {
        };
    };
    ResourceLib *                pStrongLib;
    Lock                         ResourceLock;
    HashSet<ResourceNode, ResourceNode::HashOp>    Resources;
    Ptr<MemoryHeap>               pImageHeap;
public:
    ResourceWeakLib(ResourceLib *pstrongLib);
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class   FontLib;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class Translator : public State
{
};
class FontProvider : public State
{
};
class FontMap : public State
{
public:
    class MapEntry
    {
    public:
        String         Name;
        float           ScaleFactor;
    };
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    void                        SetLog(Log *plog);
    Ptr<Log>                    GetLog() const;
    inline void                 SetFontLib(FontLib* pfl);
    inline Ptr<FontLib>         GetFontLib() const;
    inline void                 SetFontProvider(FontProvider *ptr)       { SetState(State::State_FontProvider, ptr); }
    inline Ptr<FontProvider>    GetFontProvider() const                    { return *(FontProvider*) GetStateAddRef(State::State_FontProvider); }
    inline void                 SetFontMap(FontMap *ptr)                 { SetState(State::State_FontMap, ptr); }
    inline Ptr<FontMap>         GetFontMap() const                          { return *(FontMap*) GetStateAddRef(State::State_FontMap); }
};
class Loader : public StateBag
{
public:
    ResourceLib*    GetResourceLib() const;
};
}}
namespace Scaleform { namespace GFx {
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
public:
    DrawTextManager(Loader* ploader);
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding
{
    friend class MovieDefImpl;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDataDef;
}}
namespace Scaleform { namespace GFx {
class FontLib : public State
{
};
inline void StateBag::SetFontLib(FontLib* pri)
{
    SetState(State::State_FontLib, pri);
}
inline Ptr<FontLib>  StateBag::GetFontLib() const
{
    return *(FontLib*) GetStateAddRef(State::State_FontLib);
}
}}
namespace Scaleform { namespace GFx {
class FontHandle : public Render::Text::FontHandle
{
};
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
public:
    FontManagerStates(StateBag* pdelegate) : pDelegate(pdelegate) {}
    Ptr<FontLib>      pFontLib;
    Ptr<FontMap>      pFontMap;
    Ptr<FontProvider> pFontProvider;
    Ptr<Translator>   pTranslator;
private:
    StateBag*       pDelegate;
};
class FontManager : public Render::Text::FontManagerBase
{
public:
    struct NodePtr
    {
    };
    struct NodePtrHashOp
    {
    };
    typedef HashSetLH<NodePtr, NodePtrHashOp, NodePtrHashOp> FontSet;
protected:
    FontSet                 CreatedFonts;
    Array<Ptr<MovieDataDef> >  FontMovies;
    MovieDefImpl*           pDefImpl;
    ResourceWeakLib*        pWeakLib;
    FontManagerStates*      pState;
    Ptr<FontHandle>         pEmptyFont;
    FontMap::MapEntry       FontMapEntry;
    MovieImpl*              pMovie;
    Ptr<FontHandle>      pIMECandidateFont;
public:
    FontManager(ResourceWeakLib *pweakLib, FontManagerStates* pState);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate)
    {
        pDelegate = pdelegate;
    }
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
    Ptr<LoaderImpl>             pLoaderImpl;
    UInt8                       RTFlags;
    Context                     RenderContext;
    TreeRootDisplayHandle       DispHandle;
    DrawTextManagerImpl();
};
DrawTextManager::DrawTextManager(Loader* ploader)
{
    unsigned flags = (MemoryHeap::Heap_UserDebug & Memory::GetHeapByAddress(this)->GetFlags());
    pHeap = Memory::GetGlobalHeap()->CreateHeap("DrawText Manager", flags);
    pImpl = new(pHeap) DrawTextManagerImpl();
    pImpl->pMovieDef = 0;
    pImpl->pStateBag    = *new StateBagImpl(0);
    if (ploader->GetLog())
        pImpl->pStateBag->SetLog(ploader->GetLog());
    else
        pImpl->pStateBag->SetLog(Ptr<Log>(*new Log));
    pImpl->pTextAllocator  = *new(pHeap) Text::Allocator(pHeap);
    pImpl->pFontStates     = *new FontManagerStates(pImpl->pStateBag);
    if (ploader->GetFontLib())
        pImpl->pStateBag->SetFontLib(ploader->GetFontLib());
    if (ploader->GetFontMap())
        pImpl->pStateBag->SetFontMap(ploader->GetFontMap());
    if (ploader->GetFontProvider())
        pImpl->pStateBag->SetFontProvider(ploader->GetFontProvider());
    Ptr<ResourceLib> pstrongLib = ploader->GetResourceLib();
    if (pstrongLib)
        pImpl->pWeakLib    = pstrongLib->GetWeakLib();
    else
        pImpl->pWeakLib    = *new ResourceWeakLib(0);
    pImpl->pFontManager    = *new(pHeap) FontManager(pImpl->pWeakLib, pImpl->pFontStates);
    pImpl->pRootNode = *pImpl->RenderContext.CreateEntry<TreeRoot>();
    pImpl->pRootNode->SetBackgroundColor(0);
    pImpl->DispHandle = Render::TreeRootDisplayHandle(pImpl->pRootNode);
}
}}
}   // namespace f4m_1422e9c90

// @f4 0x1422ea290
// Scaleform::GFx::DrawTextManager::DrawTextManager   gfx_drawtext.cpp:508
namespace f4m_1422ea2a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1422ea2a0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    Lock(unsigned spinCount = 0);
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
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
        HeapDesc(unsigned  flags = 0,
                 UPInt minAlign = 16,
                 UPInt granularity = 8*1024,
                 UPInt reserve = 8*1024,
                 UPInt threshold=~UPInt(0),
                 UPInt limit = 0,
                 UPInt heapId = 0,
                 UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign),
              Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit),
              HeapId(heapId), Arena(arena)
        { }
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
            MemoryHeap* CreateHeap(const char* name,
                                   unsigned  flags = 0,
                                   UPInt minAlign = 16,
                                   UPInt granularity = 16*1024,
                                   UPInt reserve = 16*1024,
                                   UPInt threshold=~UPInt(0),
                                   UPInt limit = 0,
                                   UPInt heapId = 0,
                                   UPInt arena = 0)
    {
        HeapDesc desc(flags, minAlign, granularity, reserve, threshold, limit, heapId, arena);
        return CreateHeap(name, desc);
    }
    unsigned        GetFlags()      const { return Info.Desc.Flags; }
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
protected:
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc(sz); return p; } void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }         void operator delete(void *p) ;   void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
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
    inline Ptr(C &robj) : pObject(&robj)
    { }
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
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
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
    inline Rect( )                                         ;
};
typedef Rect<float>  RectF;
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
    Viewport();
};
}}
namespace Scaleform {
template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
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
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
    class MovieDef;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    friend class Entry;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
    Ptr<HandleData> pData;
public:
    RTHandle(Entry* entry);
    ~RTHandle();
};
template<class C>
class DisplayHandle : public RTHandle
{
public:
    DisplayHandle(C* entry) : RTHandle(entry) { }
};
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
    void            destroyHelper();
protected:
    EntryData*      getWritableData(unsigned changeBits);
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    EntryData(EntryType type = ET_Base, UInt16 flags = 0);
    virtual bool        PropagateUp(Entry* entry) const;
protected:
    UInt16      Type;
};
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)
            Scaleform::Memory::AllocInHeap((pHeap),(sizeof(typename T::NodeData)));
        Construct<typename T::NodeData>(pdata);
        return (T*)createEntryHelper(pdata);
    }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
    Entry*      createEntryHelper(EntryData* pdata);
};
inline const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
inline EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
inline EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin(Context::EntryData::EntryType type = Context::EntryData::ET_Base)
        : B(type) { }
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            ;
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline bool            operator != (Color c) const        { return Raw != c.Raw; }
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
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
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        NodeData(Context::EntryData::EntryType type = ET_Base)
            : Context::EntryData(type, NF_Visible) { }
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
    };
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
        typedef ContextData_ImplMixin<NodeData, TreeNode::NodeData> BaseClass;
    protected:
        NodeData(Context::EntryData::EntryType type)
            :  BaseClass(type) { }
    public:
        TreeNodeArray Children;
    };
};
class TreeRoot : public TreeContainer
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeContainer::NodeData>
    {
    public:
        Viewport VP;
        Color    BGColor;
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); } inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void SetBackgroundColor(const Color& color)
    {
        if (GetReadOnlyData()->BGColor != color)
        {
            NodeData* data = GetWritableData(Change_Viewport);
            data->BGColor = color;
        }
    }
};
typedef DisplayHandle<TreeRoot> TreeRootDisplayHandle;
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    HashSetBase() : pTable(0)                       {   }
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt16       PresentMask;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
    TextFormat                  EntryTextFormat;
    UInt8                       Flags;
public:
    Allocator(MemoryHeap* pheap, UInt8 flags = 0);
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceReport;
class FileTypeConstants
{
};
class ResourceKey
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
private:
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ~Resource();
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    virtual ResourceReport* GetResourceReport()          ;
};
class ResourceLib : public RefCountBase<ResourceLib, Stat_Default_Mem>
{
};
class ResourceWeakLib : public ResourceLibBase
{
    struct ResourceNode
    {
        struct HashOp
        {
        };
    };
    ResourceLib *                pStrongLib;
    Lock                         ResourceLock;
    HashSet<ResourceNode, ResourceNode::HashOp>    Resources;
    Ptr<MemoryHeap>               pImageHeap;
public:
    ResourceWeakLib(ResourceLib *pstrongLib);
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDataDef;
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class Translator : public State
{
};
class FontProvider : public State
{
};
class FontMap : public State
{
public:
    class MapEntry
    {
    public:
        String         Name;
        float           ScaleFactor;
    };
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    void                        SetLog(Log *plog);
};
}}
namespace Scaleform { namespace GFx {
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
public:
    DrawTextManager(MovieDef* pmovieDef = 0);
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    virtual unsigned    GetVersion() const = 0;
    virtual unsigned    GetLoadingFrame() const = 0;
    virtual float       GetWidth() const = 0;
    virtual float       GetHeight() const = 0;
    virtual unsigned    GetFrameCount() const = 0;
    virtual float       GetFrameRate() const = 0;
    virtual RectF       GetFrameRect() const = 0;
    virtual unsigned    GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void        WaitForLoadFinish(bool cancel = false) const = 0;
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding
{
    friend class MovieDefImpl;
};
}}
namespace Scaleform { namespace GFx {
class FontLib : public State
{
};
}}
namespace Scaleform { namespace GFx {
class FontHandle : public Render::Text::FontHandle
{
};
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
public:
    FontManagerStates(StateBag* pdelegate) : pDelegate(pdelegate) {}
    Ptr<FontLib>      pFontLib;
    Ptr<FontMap>      pFontMap;
    Ptr<FontProvider> pFontProvider;
    Ptr<Translator>   pTranslator;
private:
    StateBag*       pDelegate;
};
class FontManager : public Render::Text::FontManagerBase
{
public:
    struct NodePtr
    {
    };
    struct NodePtrHashOp
    {
    };
    typedef HashSetLH<NodePtr, NodePtrHashOp, NodePtrHashOp> FontSet;
protected:
    FontSet                 CreatedFonts;
    Array<Ptr<MovieDataDef> >  FontMovies;
    MovieDefImpl*           pDefImpl;
    ResourceWeakLib*        pWeakLib;
    FontManagerStates*      pState;
    Ptr<FontHandle>         pEmptyFont;
    FontMap::MapEntry       FontMapEntry;
    MovieImpl*              pMovie;
    Ptr<FontHandle>      pIMECandidateFont;
public:
    FontManager(MovieImpl* movie, MovieDefImpl *pdefImpl, FontManagerStates* pState);
    FontManager(ResourceWeakLib *pweakLib, FontManagerStates* pState);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate)
    {
        pDelegate = pdelegate;
    }
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
private:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<ResourceWeakLib>    pWeakResourceLib;
public:
    ResourceWeakLib* GetWeakLib() const  { return pWeakResourceLib; }
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    ResourceWeakLib*    GetWeakLib() const          { return pLoaderImpl->GetWeakLib(); }
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
    Ptr<LoaderImpl>             pLoaderImpl;
    UInt8                       RTFlags;
    Context                     RenderContext;
    TreeRootDisplayHandle       DispHandle;
    DrawTextManagerImpl();
};
DrawTextManager::DrawTextManager(MovieDef* pmovieDef)
{
    unsigned flags = (MemoryHeap::Heap_UserDebug & Memory::GetHeapByAddress(this)->GetFlags());
    pHeap = Memory::GetGlobalHeap()->CreateHeap("DrawText Manager", flags);
    pImpl = new(pHeap) DrawTextManagerImpl();
    pImpl->pMovieDef = pmovieDef;
    if (pmovieDef)
    {
        pmovieDef->WaitForLoadFinish();
        MovieDefImpl* pdefImpl = static_cast<MovieDefImpl*>(pmovieDef);
        pImpl->pStateBag   = *new StateBagImpl(pdefImpl->pStateBag);
    }
    else
    {
        pImpl->pStateBag   = *new StateBagImpl(0);
        pImpl->pStateBag->SetLog(Ptr<Log>(*new Log));
    }
    if (pImpl->pStateBag)
    {
        pImpl->pTextAllocator  = *new(pHeap) Text::Allocator(pHeap);
        pImpl->pFontStates     = *new FontManagerStates(pImpl->pStateBag);
        if (pImpl->pMovieDef)
        {
            MovieDefImpl* pdefImpl = static_cast<MovieDefImpl*>(pmovieDef);
            pImpl->pFontManager    = *new(pHeap) FontManager(0, pdefImpl, pImpl->pFontStates);
            pImpl->pWeakLib        = pdefImpl->GetWeakLib();
        }
        else
        {
            pImpl->pWeakLib        = *new ResourceWeakLib(0);
            pImpl->pFontManager    = *new(pHeap) FontManager(pImpl->pWeakLib, pImpl->pFontStates);
        }
    }
    pImpl->pRootNode = *pImpl->RenderContext.CreateEntry<TreeRoot>();
    pImpl->pRootNode->SetBackgroundColor(0);
    pImpl->DispHandle = Render::TreeRootDisplayHandle(pImpl->pRootNode);
}
}}
}   // namespace f4m_1422ea2a0

// @f4 0x1422eaed0
// Scaleform::GFx::DrawTextManager::CheckFontStatesChange   gfx_drawtext.cpp:955
namespace f4m_1422eaee0 {
namespace Scaleform {
namespace GFx {
class State {
public:
    void Scaleform_RefCountImpl_Release() const;
};
class Translator : public State {};
class FontLib : public State {};
class FontProvider : public State {};
class FontMap : public State {};

template<class T> class StateRef {
    T* pState;
public:
    explicit StateRef(State* acquired) : pState(static_cast<T*>(acquired)) {}
    ~StateRef()
    {
        if (pState)
            pState->Scaleform_RefCountImpl_Release(); // Release the reference acquired by GetStateAddRef.
    }
    T* GetPtr() const { return pState; }
};

class StateBag {
public:
    enum StateType {
        State_Translator = 1,
        State_FontLib = 0x14,
        State_FontProvider = 0x16,
        State_FontMap = 0x17
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;
};

class FontManagerStates {
public:
    unsigned char CheckStateChange(FontLib*, FontMap*, FontProvider*, Translator*);
};

struct DrawTextManagerImpl {
    unsigned char managerState[0x28];
    FontManagerStates* pFontManagerStates;
};

class DrawTextManagerRefCount {
    unsigned char referenceState[8];
public:
    virtual ~DrawTextManagerRefCount();
};

class DrawTextManager : public DrawTextManagerRefCount, public StateBag {
    DrawTextManagerImpl* pImpl;

protected:
    void CheckFontStatesChange();
};

// src: PC_PDB_2019 0x1422eaee0
void DrawTextManager::CheckFontStatesChange()
{
    const StateRef<Translator> translator(GetStateAddRef(State_Translator));
    const StateRef<FontProvider> provider(GetStateAddRef(State_FontProvider));
    const StateRef<FontMap> map(GetStateAddRef(State_FontMap));
    const StateRef<FontLib> library(GetStateAddRef(State_FontLib));
    pImpl->pFontManagerStates->CheckStateChange(library.GetPtr(), map.GetPtr(), provider.GetPtr(), translator.GetPtr());
}
}
}
}   // namespace f4m_1422eaee0

// @f4 0x1422eb030
// Scaleform::GFx::DrawTextManager::CreateHtmlText   gfx_drawtext.cpp:787
namespace f4m_1422eb040 {
namespace Scaleform {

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
    virtual void* Alloc(size_t size, int flags);   // 0x50
};

class String
{
public:
    void* pData;
};

namespace Render {

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

namespace Text {
class DocView;
class TextFormat;
class ParagraphFormat;
}

class TreeNode
{
public:
    void* pad[3];
};

class TreeText : public TreeNode
{
public:
    Text::DocView* GetDocView() const;
};

class TreeContainer
{
public:
    bool Add(TreeNode* node);
    bool Insert(size_t index, TreeNode* node);
};

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual void v0();
    virtual void v1();
    virtual void SetText(const wchar_t* ptext, size_t len);   // 0x10
    virtual void v3();
    virtual void v4();
    virtual void SetHtmlText(const String& str);   // 0x28
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void SetRect(const Render::Rect<float>& viewRect);   // 0x98
    void* pad08;
};

class DrawTextImpl : public DrawText
{
public:
    DrawTextImpl(DrawTextManager* pmgr);

    DrawTextManager* pDrawTextCtxt;    // 0x10
    Render::TreeText* pTextNode;       // 0x18
    void* pHeap;                       // 0x20
};

class DrawTextManagerImpl;

class DrawTextManager
{
public:
    struct TextParams
    {
        uint32_t TextColor;
        int HAlignment;
        int VAlignment;
        int FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

    DrawText* CreateHtmlText(const String& str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned depth);
protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& params, const Render::Text::TextFormat* ptxtFmt, const Render::Text::ParagraphFormat* pparaFmt);

public:
    void* pad[3];
    DrawTextManagerImpl* pImpl;   // 0x18
    MemoryHeap* pHeap;            // 0x20
};

class DrawTextManagerImpl
{
public:
    Render::TreeContainer* pRoot;
    char pad[0x38 - 8];
    DrawTextManager::TextParams DefaultParams;
};

// src: PC_PDB_2019 0x1422eb040
DrawText* DrawTextManager::CreateHtmlText(const String& str, const Render::Rect<float>& viewRect, const DrawTextManager::TextParams* ptxtParams, unsigned depth)
{
    void* mem = pHeap->Alloc(0x28, 0);
    DrawTextImpl* ptext = mem ? new (mem) DrawTextImpl(this) : 0;
    ptext->SetRect(viewRect);
    if (!ptxtParams)
        ptxtParams = &pImpl->DefaultParams;
    SetTextParams(ptext->pTextNode->GetDocView(), *ptxtParams, 0, 0);
    ptext->SetHtmlText(str);
    if (depth == (unsigned)-1)
        pImpl->pRoot->Add(ptext->pTextNode);
    else
        pImpl->pRoot->Insert(depth, ptext->pTextNode);
    return ptext;
}

}
}
}   // namespace f4m_1422eb040

// @f4 0x1422eb200
// Scaleform::GFx::DrawTextManager::CreateHtmlText   gfx_drawtext.cpp:774
namespace f4m_1422eb210 {
namespace Scaleform {

class MemoryHeap {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();

public:
    struct AllocInfo;
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace Render {
template <class T> class Rect {
    T x1, y1, x2, y2;
};

namespace Text {
class DocView;
class TextFormat;
class ParagraphFormat;
}

class TreeNode;
class TreeText {
public:
    Text::DocView* GetDocView() const;
};

class TreeContainer {
public:
    bool Add(TreeNode* node);
    bool Insert(size_t index, TreeNode* node);
};
}

namespace GFx {
class DrawTextManager;

class DrawText {
    long RefCount;

public:
    virtual ~DrawText();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void SetHtmlText(const wchar_t* text, size_t length);
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void SetRect(const Render::Rect<float>& rect);
};

class DrawTextImpl : public DrawText {
    DrawTextManager* pManager;

public:
    Render::TreeText* pText;

private:
    MemoryHeap* pHeap;

public:
    explicit DrawTextImpl(DrawTextManager* manager);
};

class DrawTextManagerImpl;

class DrawTextManager {
public:
    struct TextParams;
    DrawText* CreateHtmlText(const wchar_t* text, const Render::Rect<float>& viewRect,
                             const TextParams* params, unsigned int depth);

protected:
    void SetTextParams(Render::Text::DocView* doc, const TextParams& params,
                       const Render::Text::TextFormat* textFormat,
                       const Render::Text::ParagraphFormat* paragraphFormat);

private:
    unsigned char managerBases[0x18];
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

class DrawTextManagerImpl {
public:
    Render::TreeContainer* pRoot;
    unsigned char otherState[0x30];
    struct DefaultParamsStorage {
        unsigned __int64 data[5];
    } DefaultParams;
};
}
}

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1422eb210
DrawText* DrawTextManager::CreateHtmlText(const wchar_t* text, const Render::Rect<float>& viewRect,
                                         const TextParams* params, unsigned int depth)
{
    DrawTextImpl* drawText = new (pHeap->Alloc(sizeof(DrawTextImpl), nullptr)) DrawTextImpl(this);
    drawText->SetRect(viewRect);
    if (!params)
        params = reinterpret_cast<const TextParams*>(&pImpl->DefaultParams);
    SetTextParams(drawText->pText->GetDocView(), *params, nullptr, nullptr);
    drawText->SetHtmlText(text, size_t(-1));
    if (depth == unsigned(-1))
        pImpl->pRoot->Add(reinterpret_cast<Render::TreeNode*>(drawText->pText));
    else
        pImpl->pRoot->Insert(depth, reinterpret_cast<Render::TreeNode*>(drawText->pText));
    return drawText;
}

}
}
}   // namespace f4m_1422eb210

// @f4 0x1422eb460
// Scaleform::GFx::DrawTextManager::CreateText   gfx_drawtext.cpp:748
namespace f4m_1422eb470 {
namespace Scaleform {

class String;

// src: Scaleform SDK (MemoryHeap::Alloc is virtual slot 10)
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
    virtual void* Alloc(uint64_t size, const void* info);
};

namespace Render {

template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
};

namespace Text { class DocView; class TextFormat; class ParagraphFormat; }

// src: PC_PDB_2019 (Scaleform::Render::TreeNode)
class TreeNode
{
};

// src: PC_PDB_2019 (Scaleform::Render::TreeText)
class TreeText : public TreeNode
{
public:
    Text::DocView* GetDocView() const;
};

// src: PC_PDB_2019 (Scaleform::Render::TreeContainer)
class TreeContainer : public TreeNode
{
public:
    bool Add(TreeNode* node);
    bool Insert(uint64_t index, TreeNode* node);
};

}  // namespace Render

namespace GFx {

class DrawTextManager;

// src: Scaleform SDK (DrawText: SetText(const String&) is slot 1, SetRect slot 19)
class DrawText
{
public:
    virtual ~DrawText();
    virtual void SetText(const String& str);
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
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void SetRect(const Render::Rect<float>& viewRect);

    int32_t RefCount;  // 08
};

// src: PC_PDB_2019 (Scaleform::GFx::DrawTextImpl)
class DrawTextImpl : public DrawText
{
public:
    DrawTextImpl(DrawTextManager* pmgr);

    void* pDrawTextCtxt;           // 10
    Render::TreeText* pTextNode;   // 18
    void* pDocView;                // 20
};

// src: PC_PDB_2019 (Scaleform::GFx::DrawTextManagerImpl)
struct DrawTextManagerImpl;

// src: PC_PDB_2019 (Scaleform::GFx::DrawTextManager)
class DrawTextManager
{
public:
    // src: PC_PDB_2019 (Scaleform::GFx::DrawTextManager::TextParams)
    struct TextParams
    {
        uint32_t TextColor;     // 00
        int32_t HAlignment;     // 04
        int32_t VAlignment;     // 08
        int32_t FontStyle;      // 0C
        float FontSize;         // 10
        String* FontName;       // 18
        bool Underline;         // 20
        bool Multiline;         // 21
        bool WordWrap;          // 22
    };

    DrawText* CreateText(const String& str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned int depth);

protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& params, const Render::Text::TextFormat* tfmt, const Render::Text::ParagraphFormat* pfmt);

public:
    void* vtable;                    // 00 (RefCountBaseNTS)
    int32_t RefCount;                // 08
    void* pStateBagImpl;             // 10 (StateBag)
    DrawTextManagerImpl* pImpl;      // 18
    MemoryHeap* pHeap;               // 20
};

struct DrawTextManagerImpl
{
    Render::TreeContainer* pRootNode;          // 00
    char Pad08[0x30];
    DrawTextManager::TextParams DefaultTextParams;  // 38
};

// src: PC_PDB_2019 0x1422eb470
DrawText* DrawTextManager::CreateText(const String& str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned int depth)
{
    void* mem = pHeap->Alloc(sizeof(DrawTextImpl), 0);
    DrawTextImpl* ptext = new (mem) DrawTextImpl(this);
    ptext->SetRect(viewRect);
    ptext->SetText(str);
    if (!ptxtParams)
        ptxtParams = &pImpl->DefaultTextParams;
    SetTextParams(ptext->pTextNode->GetDocView(), *ptxtParams, 0, 0);
    if (depth == ~0u)
        pImpl->pRootNode->Add(ptext->pTextNode);
    else
        pImpl->pRootNode->Insert(depth, ptext->pTextNode);
    return ptext;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422eb470

// @f4 0x1422eb630
// Scaleform::GFx::DrawTextManager::CreateText   gfx_drawtext.cpp:735
namespace f4m_1422eb640 {
namespace Scaleform {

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
    virtual void* Alloc(size_t size, int flags);   // 0x50
};

class String
{
public:
    void* pData;
};

namespace Render {

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

namespace Text {
class DocView;
class TextFormat;
class ParagraphFormat;
}

class TreeNode
{
public:
    void* pad[3];
};

class TreeText : public TreeNode
{
public:
    Text::DocView* GetDocView() const;
};

class TreeContainer
{
public:
    bool Add(TreeNode* node);
    bool Insert(size_t index, TreeNode* node);
};

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual void v0();
    virtual void v1();
    virtual void SetText(const wchar_t* ptext, size_t len);   // 0x10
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void SetRect(const Render::Rect<float>& viewRect);   // 0x98
    void* pad08;
};

class DrawTextImpl : public DrawText
{
public:
    DrawTextImpl(DrawTextManager* pmgr);

    DrawTextManager* pDrawTextCtxt;    // 0x10
    Render::TreeText* pTextNode;       // 0x18
    void* pHeap;                       // 0x20
};

class DrawTextManagerImpl;

class DrawTextManager
{
public:
    struct TextParams
    {
        uint32_t TextColor;
        int HAlignment;
        int VAlignment;
        int FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

    DrawText* CreateText(const wchar_t* pwstr, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned depth);
protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& params, const Render::Text::TextFormat* ptxtFmt, const Render::Text::ParagraphFormat* pparaFmt);

public:
    void* pad[3];
    DrawTextManagerImpl* pImpl;   // 0x18
    MemoryHeap* pHeap;            // 0x20
};

class DrawTextManagerImpl
{
public:
    Render::TreeContainer* pRoot;
    char pad[0x38 - 8];
    DrawTextManager::TextParams DefaultParams;
};

// src: PC_PDB_2019 0x1422eb640
DrawText* DrawTextManager::CreateText(const wchar_t* pwstr, const Render::Rect<float>& viewRect, const DrawTextManager::TextParams* ptxtParams, unsigned depth)
{
    void* mem = pHeap->Alloc(0x28, 0);
    DrawTextImpl* ptext = mem ? new (mem) DrawTextImpl(this) : 0;
    ptext->SetRect(viewRect);
    ptext->SetText(pwstr, (size_t)-1);
    if (!ptxtParams)
        ptxtParams = &pImpl->DefaultParams;
    SetTextParams(ptext->pTextNode->GetDocView(), *ptxtParams, 0, 0);
    if (depth == (unsigned)-1)
        pImpl->pRoot->Add(ptext->pTextNode);
    else
        pImpl->pRoot->Insert(depth, ptext->pTextNode);
    return ptext;
}

}
}
}   // namespace f4m_1422eb640

// @f4 0x1422eb9e0
// Scaleform::GFx::DrawTextManager::GetHtmlTextExtent   gfx_drawtext.cpp:917
namespace f4m_1422eb9f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422eb9f0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct HeapInfo
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline Size<T>& Expand(T w, T h)              { Width+=w; Height+=h; return *this; }
    inline Size<T>& Expand(T value)               { return Expand(value,value); }
};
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
};
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const String& src);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
    operator const char*() const        { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
    class MovieDef;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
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
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyleManagerBase
{
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayDH<HTMLImageTagInfo>           HTMLImageTagInfoArray;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void ParseHtml(const char* putf8Str, UPInt utf8Len, bool condenseWhite,
        StyledText::HTMLImageTagInfoArray* pimgInfoArr = 0, const StyleManagerBase* pstyleMgr = 0,
        const TextFormat* defTxtFmt = 0, const ParagraphFormat* defParaFmt = 0);
    void ParseHtml(const char* putf8Str, UPInt utf8Len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF),
        StyledText::HTMLImageTagInfoArray* pimgInfoArr = 0, const StyleManagerBase* pstyleMgr = 0,
        const TextFormat* defTxtFmt = 0, const ParagraphFormat* defParaFmt = 0)
    {
        ParseHtml(putf8Str, utf8Len, false, pimgInfoArr, pstyleMgr, defTxtFmt, defParaFmt);
    }
    float    GetTextWidth();
    float    GetTextHeight();
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::SizeF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class FontManager;
class FontManagerStates;
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
    void                CheckFontStatesChange();
public:
    SizeF GetHtmlTextExtent(const String& str, float width = 0, const TextParams* ptxtParams = 0);
protected:
    void            SetTextParams(Text::DocView* pdoc, const TextParams& txtParams,
                                  const Text::TextFormat* tfmt = 0, const Text::ParagraphFormat* pfmt = 0);
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
};
SizeF DrawTextManager::GetHtmlTextExtent(const String& str, float width, const TextParams* ptxtParams)
{
    CheckFontStatesChange();
    Text::TextFormat tfmt(pHeap);
    Text::ParagraphFormat pfmt;
    TextParams txtParams = (ptxtParams) ? *ptxtParams : pImpl->DefaultTextParams;
    Ptr<Text::DocView> ptempText = *CreateTempDoc(txtParams, &tfmt, &pfmt, PixelsToTwips(width), 0);
    txtParams.Multiline = txtParams.WordWrap = false;
    SetTextParams(ptempText, txtParams, &tfmt, &pfmt);
    ptempText->ParseHtml(str);
    SizeF sz(TwipsToPixels(ptempText->GetTextWidth()), TwipsToPixels(ptempText->GetTextHeight()));
    sz.Expand(TwipsToPixels(Render::Text::PixelsToFixp(2.f)*2));
    return sz;
}
}}
}   // namespace f4m_1422eb9f0

// @f4 0x1422ebbb0
// Scaleform::GFx::DrawTextManager::GetHtmlTextExtent   gfx_drawtext.cpp:883
namespace f4m_1422ebbc0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ebbc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct HeapInfo
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline Size<T>& Expand(T w, T h)              { Width+=w; Height+=h; return *this; }
    inline Size<T>& Expand(T value)               { return Expand(value,value); }
};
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
};
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const String& src);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
    class MovieDef;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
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
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyleManagerBase
{
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayDH<HTMLImageTagInfo>           HTMLImageTagInfoArray;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void ParseHtml(const char* putf8Str, UPInt utf8Len, bool condenseWhite,
        StyledText::HTMLImageTagInfoArray* pimgInfoArr = 0, const StyleManagerBase* pstyleMgr = 0,
        const TextFormat* defTxtFmt = 0, const ParagraphFormat* defParaFmt = 0);
    void ParseHtml(const char* putf8Str, UPInt utf8Len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF),
        StyledText::HTMLImageTagInfoArray* pimgInfoArr = 0, const StyleManagerBase* pstyleMgr = 0,
        const TextFormat* defTxtFmt = 0, const ParagraphFormat* defParaFmt = 0)
    {
        ParseHtml(putf8Str, utf8Len, false, pimgInfoArr, pstyleMgr, defTxtFmt, defParaFmt);
    }
    float    GetTextWidth();
    float    GetTextHeight();
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::SizeF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class FontManager;
class FontManagerStates;
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
    void                CheckFontStatesChange();
public:
    SizeF GetHtmlTextExtent(const char* putf8Str, float width = 0, const TextParams* ptxtParams = 0);
protected:
    void            SetTextParams(Text::DocView* pdoc, const TextParams& txtParams,
                                  const Text::TextFormat* tfmt = 0, const Text::ParagraphFormat* pfmt = 0);
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
};
SizeF DrawTextManager::GetHtmlTextExtent(const char* putf8Str, float width, const TextParams* ptxtParams)
{
    CheckFontStatesChange();
    Text::TextFormat tfmt(pHeap);
    Text::ParagraphFormat pfmt;
    TextParams txtParams = (ptxtParams) ? *ptxtParams : pImpl->DefaultTextParams;
    Ptr<Text::DocView> ptempText = *CreateTempDoc(txtParams, &tfmt, &pfmt, PixelsToTwips(width), 0);
    txtParams.Multiline = txtParams.WordWrap = false;
    SetTextParams(ptempText, txtParams, &tfmt, &pfmt);
    ptempText->ParseHtml(putf8Str);
    SizeF sz(TwipsToPixels(ptempText->GetTextWidth()), TwipsToPixels(ptempText->GetTextHeight()));
    sz.Expand(TwipsToPixels(Render::Text::PixelsToFixp(2.f)*2));
    return sz;
}
}}
}   // namespace f4m_1422ebbc0

// @f4 0x1422ebd80
// Scaleform::GFx::DrawTextManager::GetHtmlTextExtent   gfx_drawtext.cpp:900
namespace f4m_1422ebd90 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ebd90
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct HeapInfo
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline Size<T>& Expand(T w, T h)              { Width+=w; Height+=h; return *this; }
    inline Size<T>& Expand(T value)               { return Expand(value,value); }
};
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
};
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const String& src);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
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
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class Cxform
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
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
};
template <class T>
class PtrCompare
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyleManagerBase
{
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayDH<HTMLImageTagInfo>           HTMLImageTagInfoArray;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void ParseHtml(const wchar_t* pwStr, UPInt strLen = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF), bool condenseWhite = false,
        StyledText::HTMLImageTagInfoArray* pimgInfoArr = 0, const StyleManagerBase* pstyleMgr = 0,
        const TextFormat* defTxtFmt = 0, const ParagraphFormat* defParaFmt = 0);
    float    GetTextWidth();
    float    GetTextHeight();
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::SizeF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceWeakLib : public ResourceLibBase
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class FontManager;
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
    void                CheckFontStatesChange();
public:
    SizeF GetHtmlTextExtent(const wchar_t* pwstr, float width = 0, const TextParams* ptxtParams = 0);
protected:
    void            SetTextParams(Text::DocView* pdoc, const TextParams& txtParams,
                                  const Text::TextFormat* tfmt = 0, const Text::ParagraphFormat* pfmt = 0);
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
};
SizeF DrawTextManager::GetHtmlTextExtent(const wchar_t* pwstr, float width, const TextParams* ptxtParams)
{
    CheckFontStatesChange();
    Text::TextFormat tfmt(pHeap);
    Text::ParagraphFormat pfmt;
    TextParams txtParams = (ptxtParams) ? *ptxtParams : pImpl->DefaultTextParams;
    Ptr<Text::DocView> ptempText = *CreateTempDoc(txtParams, &tfmt, &pfmt, PixelsToTwips(width), 0);
    txtParams.Multiline = txtParams.WordWrap = false;
    SetTextParams(ptempText, txtParams, &tfmt, &pfmt);
    ptempText->ParseHtml(pwstr);
    SizeF sz(TwipsToPixels(ptempText->GetTextWidth()), TwipsToPixels(ptempText->GetTextHeight()));
    sz.Expand(TwipsToPixels(Render::Text::PixelsToFixp(2.f)*2));
    return sz;
}
}}
}   // namespace f4m_1422ebd90

// @f4 0x1422ec0d0
// Scaleform::GFx::DrawTextManager::GetTextExtent   gfx_drawtext.cpp:864
namespace f4m_1422ec0e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ec0e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct HeapInfo
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline Size<T>& Expand(T w, T h)              { Width+=w; Height+=h; return *this; }
    inline Size<T>& Expand(T value)               { return Expand(value,value); }
};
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
};
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const String& src);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
    operator const char*() const        { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
    class MovieDef;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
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
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void Text_DocView_SetText(const char* putf8String, UPInt stringSize = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    float    GetTextWidth();
    float    GetTextHeight();
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::SizeF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class FontManager;
class FontManagerStates;
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
    void                CheckFontStatesChange();
public:
    SizeF GetTextExtent(const String& str, float width = 0, const TextParams* ptxtParams = 0);
protected:
    void            SetTextParams(Text::DocView* pdoc, const TextParams& txtParams,
                                  const Text::TextFormat* tfmt = 0, const Text::ParagraphFormat* pfmt = 0);
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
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
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
};
SizeF DrawTextManager::GetTextExtent(const String& str, float width, const TextParams* ptxtParams)
{
    CheckFontStatesChange();
    Text::TextFormat tfmt(pHeap);
    Text::ParagraphFormat pfmt;
    TextParams txtParams = (ptxtParams) ? *ptxtParams : pImpl->DefaultTextParams;
    Ptr<Text::DocView> ptempText = *CreateTempDoc(txtParams, &tfmt, &pfmt, PixelsToTwips(width), 0);
    txtParams.Multiline = txtParams.WordWrap = false;
    SetTextParams(ptempText, txtParams, &tfmt, &pfmt);
    ptempText->Text_DocView_SetText(str);
    SizeF sz(TwipsToPixels(ptempText->GetTextWidth()), TwipsToPixels(ptempText->GetTextHeight()));
    sz.Expand(TwipsToPixels(Render::Text::PixelsToFixp(2.f)*2));
    return sz;
}
}}
}   // namespace f4m_1422ec0e0

// @f4 0x1422ec290
// Scaleform::GFx::DrawTextManager::GetTextExtent   gfx_drawtext.cpp:830
namespace f4m_1422ec2a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ec2a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct HeapInfo
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline Size<T>& Expand(T w, T h)              { Width+=w; Height+=h; return *this; }
    inline Size<T>& Expand(T value)               { return Expand(value,value); }
};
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
};
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const String& src);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
    class MovieDef;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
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
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void Text_DocView_SetText(const char* putf8String, UPInt stringSize = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    float    GetTextWidth();
    float    GetTextHeight();
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::SizeF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class FontManager;
class FontManagerStates;
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
    void                CheckFontStatesChange();
public:
    SizeF GetTextExtent(const char* putf8Str, float width = 0, const TextParams* ptxtParams = 0);
protected:
    void            SetTextParams(Text::DocView* pdoc, const TextParams& txtParams,
                                  const Text::TextFormat* tfmt = 0, const Text::ParagraphFormat* pfmt = 0);
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
};
SizeF DrawTextManager::GetTextExtent(const char* putf8Str, float width, const TextParams* ptxtParams)
{
    CheckFontStatesChange();
    Text::TextFormat tfmt(pHeap);
    Text::ParagraphFormat pfmt;
    TextParams txtParams = (ptxtParams) ? *ptxtParams : pImpl->DefaultTextParams;
    Ptr<Text::DocView> ptempText = *CreateTempDoc(txtParams, &tfmt, &pfmt, PixelsToTwips(width), 0);
    txtParams.Multiline = txtParams.WordWrap = false;
    SetTextParams(ptempText, txtParams, &tfmt, &pfmt);
    ptempText->Text_DocView_SetText(putf8Str);
    SizeF sz(TwipsToPixels(ptempText->GetTextWidth()), TwipsToPixels(ptempText->GetTextHeight()));
    sz.Expand(TwipsToPixels(Render::Text::PixelsToFixp(2.f)*2));
    return sz;
}
}}
}   // namespace f4m_1422ec2a0

// @f4 0x1422ec440
// Scaleform::GFx::DrawTextManager::GetTextExtent   gfx_drawtext.cpp:847
namespace f4m_1422ec450 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ec450
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct HeapInfo
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline Size<T>& Expand(T w, T h)              { Width+=w; Height+=h; return *this; }
    inline Size<T>& Expand(T value)               { return Expand(value,value); }
};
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
};
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const String& src);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
    class MovieDef;
}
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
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
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
public:
    TextFormat(MemoryHeap* pheap = 0);
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void Text_DocView_SetText_2(const wchar_t* pstring, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    float    GetTextWidth();
    float    GetTextHeight();
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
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
namespace GFx {
using Render::Color;
using Render::SizeF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class FontManager;
class FontManagerStates;
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
    void                CheckFontStatesChange();
public:
    SizeF GetTextExtent(const wchar_t* pwstr, float width = 0, const TextParams* ptxtParams = 0);
protected:
    void            SetTextParams(Text::DocView* pdoc, const TextParams& txtParams,
                                  const Text::TextFormat* tfmt = 0, const Text::ParagraphFormat* pfmt = 0);
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
    Ptr<FontManagerStates>      pFontStates;
    Ptr<ResourceWeakLib>        pWeakLib;
    DrawTextManager::TextParams DefaultTextParams;
};
SizeF DrawTextManager::GetTextExtent(const wchar_t* pwstr, float width, const TextParams* ptxtParams)
{
    CheckFontStatesChange();
    Text::TextFormat tfmt(pHeap);
    Text::ParagraphFormat pfmt;
    TextParams txtParams = (ptxtParams) ? *ptxtParams : pImpl->DefaultTextParams;
    Ptr<Text::DocView> ptempText = *CreateTempDoc(txtParams, &tfmt, &pfmt, PixelsToTwips(width), 0);
    txtParams.Multiline = txtParams.WordWrap = false;
    SetTextParams(ptempText, txtParams, &tfmt, &pfmt);
    ptempText->Text_DocView_SetText_2(pwstr);
    SizeF sz(TwipsToPixels(ptempText->GetTextWidth()), TwipsToPixels(ptempText->GetTextHeight()));
    sz.Expand(TwipsToPixels(Render::Text::PixelsToFixp(2.f)*2));
    return sz;
}
}}
}   // namespace f4m_1422ec450

// @f4 0x1422ed3c0
// Scaleform::GFx::DrawTextManager::SetTextParams   gfx_drawtext.cpp:654
namespace f4m_1422ed3d0 {
namespace Scaleform {

typedef uint8_t UInt8;
typedef uint16_t UInt16;
typedef int16_t SInt16;
typedef uint32_t UInt32;
typedef size_t UPInt;

static const UPInt SF_MAX_UPINT = ~UPInt(0);

class MemoryHeap;

class String {
public:
    void* pData;
};

class StringDH {
public:
    void* pData;
    MemoryHeap* pHeap;
};

namespace Render {

struct Color {
    UInt32 Raw;
};

namespace Text {

class Allocator;

class TextFormat {
public:
    enum {
        PresentMask_Color = 1,
        PresentMask_FontSize = 8
    };

    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat& operator=(const TextFormat& src);

    void SetBold(bool bold);
    void SetItalic(bool italic);
    void SetUnderline(bool underline);
    void SetFontName(const String& fontName);

    void SetColor(Color c) {
        ColorV = c.Raw;
        PresentMask |= PresentMask_Color;
    }
    void SetFontSize(float fontSize) {
        FontSize = (fontSize < 3276.8f) ? UInt16(fontSize * 20) : UInt16(65535);
        PresentMask |= PresentMask_FontSize;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    StringDH FontList;
    StringDH Url;
    void* pImageDesc;
    void* pFontHandle;
    UInt32 ColorV;
    SInt16 LetterSpacing;
    UInt16 FontSize;
    UInt8 FormatFlags;
    UInt16 PresentMask;
};

class ParagraphFormat {
public:
    enum AlignType {
        Align_Left = 0,
        Align_Right = 1,
        Align_Justify = 2,
        Align_Center = 3
    };
    enum {
        PresentMask_Alignment = 1,
        Mask_Align = 0x600,
        Shift_Align = 9
    };

    ParagraphFormat()
        : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0),
          RightMargin(0), PresentMask(0) {}
    ~ParagraphFormat();
    ParagraphFormat& operator=(const ParagraphFormat& src);

    void SetAlignment(AlignType align) {
        PresentMask = UInt16((PresentMask & ~Mask_Align) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    unsigned* pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
};

class StyledText {
public:
    void SetDefaultTextFormat(const TextFormat& defaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat& defaultParagraphFmt);
};

class DocView {
public:
    enum ViewVAlignment {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };
    enum {
        Flags_Multiline = 4,
        RTFlags_ReformatReq = 1
    };

    class DocumentText : public StyledText {
    };

    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetWordWrap();

    void SetMultiline() { Flags |= Flags_Multiline; }
    void SetVAlignment(ViewVAlignment valign) {
        AlignProps = UInt8((AlignProps & ~0xC) | ((valign & 3) << 2));
        RTFlags |= RTFlags_ReformatReq;
    }
    StyledText* GetStyledText() const { return pDocument; }

    void* pVTable;
    UInt32 RefCount;
    DocumentText* pDocument;
    UInt8 Pad18[0x130];
    UInt8 Flags;
    UInt8 AlignProps;
    UInt8 FlagsEx;
    UInt8 RTFlags;
};

}
}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManagerImpl;

class DrawTextManager {
public:
    struct TextParams {
        Render::Color TextColor;
        DrawText::Alignment HAlignment;
        DrawText::VAlignment VAlignment;
        DrawText::FontStyle FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams, const Render::Text::TextFormat* tfmt,
                       const Render::Text::ParagraphFormat* pfmt);

    void* pVTable;
    UInt32 RefCount;
    void* pStateBag;
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1422ed3d0
void DrawTextManager::SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams,
                                    const Render::Text::TextFormat* tfmt, const Render::Text::ParagraphFormat* pfmt)
{
    Render::Text::TextFormat textFmt(pHeap);
    Render::Text::ParagraphFormat paraFmt;
    if (tfmt)
        textFmt = *tfmt;
    if (pfmt)
        paraFmt = *pfmt;

    textFmt.SetColor(txtParams.TextColor);
    switch (txtParams.FontStyle) {
    case DrawText::Normal:
        textFmt.SetBold(false);
        textFmt.SetItalic(false);
        break;
    case DrawText::Bold:
        textFmt.SetBold(true);
        textFmt.SetItalic(false);
        break;
    case DrawText::Italic:
        textFmt.SetBold(false);
        textFmt.SetItalic(true);
        break;
    case DrawText::BoldItalic:
        textFmt.SetBold(true);
        textFmt.SetItalic(true);
        break;
    }
    textFmt.SetFontName(txtParams.FontName);
    textFmt.SetFontSize(txtParams.FontSize);
    textFmt.SetUnderline(txtParams.Underline);

    Render::Text::ParagraphFormat::AlignType align;
    switch (txtParams.HAlignment) {
    case DrawText::Align_Right:
        align = Render::Text::ParagraphFormat::Align_Right;
        break;
    case DrawText::Align_Center:
        align = Render::Text::ParagraphFormat::Align_Center;
        break;
    case DrawText::Align_Justify:
        align = Render::Text::ParagraphFormat::Align_Justify;
        break;
    default:
        align = Render::Text::ParagraphFormat::Align_Left;
    }
    paraFmt.SetAlignment(align);

    Render::Text::DocView::ViewVAlignment valign;
    switch (txtParams.VAlignment) {
    case DrawText::VAlign_Center:
        valign = Render::Text::DocView::VAlign_Center;
        break;
    case DrawText::VAlign_Bottom:
        valign = Render::Text::DocView::VAlign_Bottom;
        break;
    default:
        valign = Render::Text::DocView::VAlign_Top;
    }
    pdoc->SetVAlignment(valign);

    if (txtParams.Multiline) {
        pdoc->SetMultiline();
        if (txtParams.WordWrap)
            pdoc->SetWordWrap();
    }
    pdoc->SetTextFormat(textFmt);
    pdoc->SetParagraphFormat(paraFmt);
    pdoc->GetStyledText()->SetDefaultTextFormat(textFmt);
    pdoc->GetStyledText()->SetDefaultParagraphFormat(paraFmt);
}

}
}
}   // namespace f4m_1422ed3d0
