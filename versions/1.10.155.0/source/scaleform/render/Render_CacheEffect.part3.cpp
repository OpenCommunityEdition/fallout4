#include "f4_common.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14244e0e0
// Scaleform::Render::BlendModeEffect::Create   render_cacheeffect.cpp:347
namespace f4m_14244e0f0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, BlendModeEffect::Create
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.h, TreeCacheNode::GetNodeData
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.h, TreeNode::GetDisplayData, NodeData::Cx
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h, EntryRef::GetDisplayData, SnapshotPage::GetCleanData
// src: PC_PDB_2019 0x14244e0f0
extern "C" void* memset(void* dst, int value, size_t count);

bool IsInValueSet2_7_13_14(unsigned);

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;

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

class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};

struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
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
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};

class Memory
{
public:
    static MemoryHeap *pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return pGlobalHeap->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,__FILE__,__LINE__)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};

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
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void AddRef() const { ++RefCount; }
    void Release() const;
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
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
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
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
};
}

namespace Scaleform { namespace Render {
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
    inline void SetRect(T w, T h)                                { SetRect(0, 0, w, h); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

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
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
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
    public:
        Matrix3x4()                              { SetIdentity(); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    typedef Matrix3x4<float> Matrix3F;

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
    Matrix4x4()                              { SetIdentity(); }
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

class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    Cxform();
};

namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::HMatrix;
    using MatrixPoolImpl::MatrixPool;
}}

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
    };
};
struct EntryHandle
{
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void      AddRef();
    inline void      Release();
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    unsigned     RefCount;
    void   AddRef() { RefCount++; }
    void   Release();
};
inline void      EntryHandle::AddRef()              { pHeader->AddRef(); }
inline void      EntryHandle::Release()             { pHeader->Release(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle MatrixPoolImpl_HMatrix_NullHandle;
public:
    HMatrix(const HMatrix& other) : pHandle(other.pHandle)
    {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->AddRef();
    }
    ~HMatrix()
    {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->Release();
    }
    void            SetCxform(const Cxform& m);
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
public:
    HMatrix  CreateMatrix(const Matrix2F& m, unsigned formatBits = Has_2D);
};
}}}

namespace Scaleform { namespace Render {
class TreeCacheNode;
class StateData
{
protected:
    union {
        void*   pInterface;
        UPInt   ArraySize;
    };
    union {
        void*   pData;
        UPInt   DataValue;
    };
};
class StateBag : private StateData
{
};
class State : public StateData
{
};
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
class BlendState : public State
{
public:
    BlendMode GetBlendMode() const    { return (BlendMode)DataValue; }
    static bool IsTargetAllocationNeededForBlendMode(BlendMode mode)
    {
        return IsInValueSet2_7_13_14(mode);
    }
};
}}

namespace Scaleform { namespace Render { namespace ContextImpl {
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
    virtual ~EntryData() ;
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class Entry;
struct EntryPage;
struct SnapshotPage;
class Snapshot;
class Entry
{
protected:
    union {
        Entry*      pPrev;
        void*       pChange;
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
public:
    inline const EntryData* GetDisplayDataBase() const;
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

    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData*       GetDisplayData() const
    {
        return pPage->pDisplaySnapshotPage->GetCleanData(Index);
    }
};

inline const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
}}}

namespace Scaleform { namespace Render {
class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
    };
    inline const NodeData* GetDisplayData() const   { return (const NodeData*)ContextImpl::Entry::GetDisplayDataBase(); }
};
}}

namespace Scaleform { namespace Render {
enum SortKeyType
{
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};
typedef void* SortKeyData;
struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) {}
    virtual void Release(SortKeyData) {}
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;

    void addRef() const  { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
public:
    SortKey(const SortKey& src) : pImpl(src.pImpl), Data(src.Data) { addRef(); }
    ~SortKey() { release(); }
    SortKey(SortKeyType blendKeyType, BlendMode mode);
};
class BundleEntry;
class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* entry);
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
    inline BundleEntry(TreeCacheNode* node, const SortKey& key);
};

inline BundleEntry::BundleEntry(TreeCacheNode* node, const SortKey& key)
    : pNextPattern(0), pChain(0), ChainHeight(0), IndexHint(0),
      Key(key), pSourceNode(node)
{
    Removed = false;
}
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
public:
    CacheEffect(CacheEffect* next)
       :  pNext(next), Length(0)
    { }
    virtual ~CacheEffect() ;
};
class BlendModeEffect : public CacheEffect
{
public:
    BlendModeEffect(TreeCacheNode* node, const HMatrix& m, const BlendState& state, CacheEffect* next);
    BundleEntry             StartEntry, EndEntry;
    HMatrix                 BoundsMatrix;
    static CacheEffect* Create(TreeCacheNode*, const State*, CacheEffect* next);
};
class CacheEffectChain
{
    CacheEffect* pEffect;
};
}}

namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode() ;
    TreeCacheNode*          pRoot;
    TreeNode*               pNode;
    void*                   pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    MatrixPool&           GetMatrixPool() const;
    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* boundAreaMatrix,
                                       const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                       RectF* cullRect = 0);
    void            CalcViewMatrix(Matrix3F* pviewMatrix, Matrix4F *pviewProj) const;
};
}}

namespace Scaleform { namespace Render {
// @f4-second-body 0x14244e7f0
BlendModeEffect::BlendModeEffect(TreeCacheNode* node, const HMatrix& m, const BlendState& state, CacheEffect* next)
:   CacheEffect(next),
    StartEntry(node, SortKey(SortKey_BlendModeStart, state.GetBlendMode())),
    EndEntry(node, SortKey(SortKey_BlendModeEnd, BlendState::IsTargetAllocationNeededForBlendMode(state.GetBlendMode()) ? Blend_Invalid : Blend_Count)),
    BoundsMatrix(m)
{
}

CacheEffect* BlendModeEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
{
    Matrix3F    viewMatrix;
    Matrix4F    viewProjMatrix;
    Matrix2F    areaMatrix;
    RectF       blendBounds;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    if (!node->calcCacheableBounds(&blendBounds, &areaMatrix, viewMatrix, viewProjMatrix ))
    {
        blendBounds.SetRect(0,0);
        areaMatrix.SetIdentity();
    }
    HMatrix     m = node->GetMatrixPool().CreateMatrix(areaMatrix);
    const TreeNode::NodeData* nodeData = node->GetNodeData();
    m.SetCxform(nodeData->Cx);
    return new((Scaleform::MemAddressPtr)((void*)node)) BlendModeEffect(node, m, *(BlendState*)stateArg, next);
}
}}
}   // namespace f4m_14244e0f0

// @f4 0x14244e2c0
// Scaleform::Render::FilterEffect::Create   render_cacheeffect.cpp:502
namespace f4m_14244e2d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14244e2d0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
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
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Memory.h",228)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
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
    inline void SetRect(T w, T h)                                { SetRect(0, 0, w, h); }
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
 public:
    inline Matrix2x4();
     void     SetIdentity();
     void     SetZero();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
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
    public:
        Matrix3x4()                              { SetIdentity(); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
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
    Matrix4x4()                              { SetIdentity(); }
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
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    Cxform();
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::HMatrix;
    using MatrixPoolImpl::MatrixPool;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
    };
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void      Release();
};
class DataHeader : public HMatrixConstants
{
public:
    void   Release();
};
inline void      EntryHandle::Release()             { pHeader->Release(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle MatrixPoolImpl_HMatrix_NullHandle;
public:
    ~HMatrix()
    {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->Release();
    }
    void            SetCxform(const Cxform& m);
    void            SetTextureMatrix(const Matrix2F& m, unsigned index);
    void            SetUserDataFloat(const float *data, UPInt count);
    const Matrix2F& GetMatrix2D() const;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
public:
    HMatrix  CreateMatrix(const Matrix2F& m, unsigned formatBits = Has_2D);
};
}}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
enum FilterType
{
    Filter_Blur             = 0,
    Filter_Shadow           = 1,
    Filter_Glow             = 2,
    Filter_Bevel            = 3,
    Filter_GradientGlow     = 4,
    Filter_GradientBevel    = 5,
    Filter_Blur_End         = Filter_GradientBevel,
    Filter_ColorMatrix      = 8,
    Filter_Convolution      = 9,
    Filter_DisplacementMap  = 10,
    Filter_CacheAsBitmap,
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
class Filter;
class FilterState : public State
{
public:
    const FilterSet* GetFilters() const;
    UPInt         GetFilterCount() const;
    const Filter* GetFilter(UPInt index) const;
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    FilterType GetFilterType() const ;
};
class BlurFilterImpl : public Filter
{
};
class GradientFilter : public BlurFilterImpl
{
public:
    void    GenerateGradientImage(PrimitiveFillManager& mgr) const;
};
}}
namespace Scaleform { namespace Render {
enum SortKeyType
{
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
public:
    SortKey(SortKeyType filterKeyType, const FilterSet* filters);
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
    inline BundleEntry(TreeCacheNode* node, const SortKey& key);
};
}}
namespace Scaleform { namespace Render {
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
public:
    CacheEffect(CacheEffect* next)
       :  pNext(next), Length(0)
    { }
    virtual ~CacheEffect() ;
};
class FilterEffect : public CacheEffect
{
public:
    FilterEffect(TreeCacheNode* node, const HMatrix& m, const FilterState& state, CacheEffect* next);
    bool                    Contributing;
    BundleEntry             StartEntry, EndEntry;
    HMatrix                 BoundsMatrix;
    static CacheEffect* Create(TreeCacheNode*, const State*, CacheEffect* next);
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    PrimitiveFillManager& GetPrimitiveFillManager() const;
    MatrixPool&           GetMatrixPool() const;
    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };
    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* boundAreaMatrix,
                                       const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                       RectF* cullRect = 0);
    void            CalcViewMatrix(Matrix3F* pviewMatrix, Matrix4F *pviewProj) const;
    void            CalcCxform(Cxform& dest) const;
};
}}
namespace Scaleform { namespace Render {
FilterEffect::FilterEffect(TreeCacheNode* node, const HMatrix& m, const FilterState& state, CacheEffect* next)
: CacheEffect(next),
  Contributing(true),
  StartEntry(node, SortKey(SortKey_FilterStart, state.GetFilters())),
  EndEntry(node, SortKey(SortKey_FilterEnd, (FilterSet*)0)),
  BoundsMatrix(m)
{
    Matrix2F zero;
    zero.SetZero();
    BoundsMatrix.SetTextureMatrix(zero, 1);
    BoundsMatrix.SetUserDataFloat(&(m.GetMatrix2D().M[0][0]), 8);
    for (unsigned i = 0; i < state.GetFilterCount(); ++i)
    {
        const Filter* filter = state.GetFilter(i);
        if (filter->GetFilterType() == Filter_GradientBevel ||
            filter->GetFilterType() == Filter_GradientGlow)
        {
            const GradientFilter* gradientFilter = reinterpret_cast<const GradientFilter*>(filter);
            gradientFilter->GenerateGradientImage(node->GetPrimitiveFillManager());
        }
    }
}
CacheEffect* FilterEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
{
    RectF       filterBounds;
    Matrix2F    filterAreaMatrix;
    Cxform      filterCx;
    Matrix3F    viewMatrix;
    Matrix4F    viewProjMatrix;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    node->CalcCxform(filterCx);
    if (!node->calcCacheableBounds(&filterBounds, &filterAreaMatrix, viewMatrix, viewProjMatrix ))
	{
		filterBounds.SetRect(0,0);
        filterAreaMatrix.SetIdentity();
	}
    HMatrix     m = node->GetMatrixPool().CreateMatrix(filterAreaMatrix);
    m.SetCxform(filterCx);
    return new((Scaleform::MemAddressPtr)((void*)node)) FilterEffect(node, m, *(FilterState*)stateArg, next);
}
}}
}   // namespace f4m_14244e2d0

// @f4 0x14244e610
// Scaleform::Render::MaskEffect::Create   render_cacheeffect.cpp:276
namespace f4m_14244e620 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14244e620
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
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
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Memory.h",228)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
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
 public:
    inline Matrix2x4();
     void     SetIdentity();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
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
    public:
        Matrix3x4()                              { SetIdentity(); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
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
    Matrix4x4()                              { SetIdentity(); }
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
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::HMatrix;
    using MatrixPoolImpl::MatrixPool;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
    };
};
struct EntryHandle
{
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void      Release();
};
class DataHeader : public HMatrixConstants
{
public:
    void   Release();
};
inline void      EntryHandle::Release()             { pHeader->Release(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle MatrixPoolImpl_HMatrix_NullHandle;
public:
    ~HMatrix()
    {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->Release();
    }
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
public:
    HMatrix  CreateMatrix(const Matrix2F& m, unsigned formatBits = Has_2D);
};
}}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
enum SortKeyMaskType
{
    SortKeyMask_Push,
    SortKeyMask_End,
    SortKeyMask_Pop,
    SortKeyMask_Item_Count
};
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
public:
    SortKey(SortKeyMaskType maskType);
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
    inline BundleEntry(TreeCacheNode* node, const SortKey& key);
};
}}
namespace Scaleform { namespace Render {
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
public:
    CacheEffect(CacheEffect* next)
       :  pNext(next), Length(0)
    { }
    virtual ~CacheEffect() ;
};
enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};
class MaskEffect : public CacheEffect
{
public:
    MaskEffect(TreeCacheNode* node,
               const MaskEffectState mes, const HMatrix& areaMatrix,
               CacheEffect* next);
    BundleEntry     StartEntry, EndEntry, PopEntry;
    MaskEffectState MES;
    HMatrix         BoundsMatrix;
    static CacheEffect*    Create(TreeCacheNode*, const State*, CacheEffect* next);
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    MatrixPool&           GetMatrixPool() const;
    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* boundAreaMatrix,
                                   const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix);
    void            CalcViewMatrix(Matrix3F* pviewMatrix, Matrix4F *pviewProj) const;
};
}}
namespace Scaleform { namespace Render {
MaskEffect::MaskEffect(TreeCacheNode* node,
                       const MaskEffectState mes, const HMatrix& areaMatrix,
                       CacheEffect* next)
: CacheEffect(next),
  StartEntry(node, SortKey(SortKeyMask_Push)),
  EndEntry(node, SortKey(SortKeyMask_End)),
  PopEntry(node, SortKey(SortKeyMask_Pop)),
  MES(mes), BoundsMatrix(areaMatrix)
{
}
CacheEffect* MaskEffect::Create(TreeCacheNode* node, const State*, CacheEffect* next)
{
    RectF       maskBounds;
    Matrix2F    maskAreaMatrix;
    Matrix3F    viewMatrix;
    Matrix4F    viewProjMatrix;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    MaskEffectState mes = node->calcMaskBounds(&maskBounds, &maskAreaMatrix,
                                               viewMatrix, viewProjMatrix);
    HMatrix     m = node->GetMatrixPool().CreateMatrix(maskAreaMatrix);
    return new((Scaleform::MemAddressPtr)((void*)node)) MaskEffect(node, mes, m, next);
}
}}
}   // namespace f4m_14244e620

// @f4 0x14244e930
// Scaleform::Render::FilterEffect::FilterEffect   render_cacheeffect.cpp:378
namespace f4m_14244e940 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const DAT_143029cb0[];
// Scaleform::Render::FilterEffect vftable (unnamed in the symbol map)
extern const void* const DAT_143029d40[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // stand-in: only the auto-heap allocation (slot 14) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;
        class TreeCacheNode;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void AddRef(void* data);
            virtual void Release(void* data);
        };

        class FilterSet;

        enum SortKeyType
        {
            SortKey_FilterStart = 8,
            SortKey_FilterEnd = 9
        };

        class SortKey
        {
        public:
            SortKey(SortKeyType type, const FilterSet* filters);
            SortKey(const SortKey& src) : pImpl(src.pImpl), pData(src.pData) { pImpl->AddRef(pData); }
            ~SortKey() { pImpl->Release(pData); }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            BundleEntry(TreeCacheNode* pnode, const SortKey& key)
                : pNextPattern(0), pChain(0), ChainHeight(0), Key(key), pBundle(0), pSourceNode(pnode) { Removed = false; }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
            SortKey Key;
            Ptr<Bundle> pBundle;
            bool Removed;
            TreeCacheNode* pSourceNode;
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            Matrix2x4(T v) { M[0][0] = v; M[0][1] = v; M[0][2] = v; M[0][3] = v; M[1][0] = v; M[1][1] = v; M[1][2] = v; M[1][3] = v; }
            void SetIdentity()
            {
                M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
            }

            __declspec(align(16)) T M[2][4];
        };

        template <class T>
        class Matrix3x4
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
        class Matrix4x4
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

        class Cxform
        {
        public:
            Cxform();

            float M[2][4];
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();

                void* pHandle;
                unsigned RefCount;
                unsigned short unk0C;
                unsigned char unk0E;
                unsigned char Format;
                float Data[4];
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                HMatrix(const HMatrix& src)
                {
                    pHandle = src.pHandle;
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->RefCount++;
                }

                static HMatrixHandle& GetNullHandle();

                void SetCxform(const Cxform& cx);
                void SetTextureMatrix(const Matrix2x4<float>& m, unsigned index);
                void SetUserData(const void* data, UPInt size);
                const float* GetUserData() const;

                HMatrixHandle* pHandle;
            };

            class MatrixPool
            {
            public:
                HMatrix CreateMatrix(const Matrix2x4<float>& m, unsigned formatBits);
            };
        };

        enum MaskEffectState
        {
            MES_None,
            MES_Clipped,
            MES_Culled
        };

        class StateData
        {
        public:
            class Interface;

            Interface* pInterface;
            void* pData;
        };

        class State : public StateData
        {
        };

        class FilterState : public State
        {
        public:
            const FilterSet* GetFilters() const;
        };

        enum CacheableBoundResult
        {
            CacheableBound_Failed,
            CacheableBound_Succeeded
        };

        class TreeCacheNode
        {
        public:
            void CalcViewMatrix(Matrix3x4<float>* m, Matrix4x4<float>* m2) const;
            MaskEffectState calcMaskBounds(Rect<float>* maskBounds, Matrix2x4<float>* boundsMatrix, const Matrix3x4<float>& viewMatrix, const Matrix4x4<float>& projMatrix);
            MatrixPoolImpl::MatrixPool& GetMatrixPool() const;
            void CalcCxform(Cxform& cx) const;
            CacheableBoundResult calcCacheableBounds(Rect<float>* bounds, Matrix2x4<float>* boundsMatrix, const Matrix3x4<float>& viewMatrix, const Matrix4x4<float>& projMatrix, Rect<float>* frameRect = 0);
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            CacheEffect(CacheEffect* next) : pNext(next), Length(0) {}
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = DAT_143029cb0; }

            CacheEffect* pNext;
            unsigned long Length;
        };

        class SF_NOVTABLE FilterEffect : public CacheEffect
        {
        public:
            FilterEffect(TreeCacheNode* node, const MatrixPoolImpl::HMatrix& m, const FilterState& state, CacheEffect* next);
            virtual ~FilterEffect();

            bool Contributing;
            BundleEntry StartEntry;
            BundleEntry EndEntry;
            MatrixPoolImpl::HMatrix BoundsMatrix;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle MatrixPoolImpl_HMatrix_NullHandle_2;
// Scaleform::Render::MatrixPoolImpl element offset table, [format][element] in 16-byte units (unnamed in the symbol map)
extern const unsigned char MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return MatrixPoolImpl_HMatrix_NullHandle_2;
        }

        inline const float* MatrixPoolImpl::HMatrix::GetUserData() const
        {
            DataHeader* header = pHandle->pHeader;
            return (const float*)((unsigned char*)header->Data + (MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[header->Format & 0xF][4] << 4));
        }

        // src: PC_PDB_2019 0x14244e940
        FilterEffect::FilterEffect(TreeCacheNode* node, const MatrixPoolImpl::HMatrix& m, const FilterState& state, CacheEffect* next)
            : CacheEffect(next), Contributing((*reinterpret_cast<const void* const**>(this) = DAT_143029d40, true)),
              StartEntry(node, SortKey(SortKey_FilterStart, state.GetFilters())),
              EndEntry(node, SortKey(SortKey_FilterEnd, 0)),
              BoundsMatrix(m)
        {
            Matrix2x4<float> zero(0.0f);
            BoundsMatrix.SetTextureMatrix(zero, 1);
            BoundsMatrix.SetUserData(m.GetUserData(), sizeof(Matrix2x4<float>));
        }
    }
}
}   // namespace f4m_14244e940

// @f4 0x14244fed0
// Scaleform::Render::MaskEffect::Update   render_cacheeffect.cpp:185
namespace f4m_14244fee0 {
namespace Scaleform { namespace Render {

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
class __declspec(align(16)) RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    void SetRect(T left, T top, T right, T bottom)
    {
        this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom;
    }
};

typedef Rect<float> RectF;

template<class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template<>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

template<class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() { SetIdentity(); }
    void SetIdentity()
    {
        this->M[0][0] = 1.0f;
        this->M[0][1] = 0.0f;
        this->M[0][2] = 0.0f;
        this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f;
        this->M[1][1] = 1.0f;
        this->M[1][2] = 0.0f;
        this->M[1][3] = 0.0f;
    }
};

typedef Matrix2x4<float> Matrix2F;

template<class T>
class Matrix3x4Data
{
public:
    __declspec(align(16)) T M[3][4];
};

template<class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() { SetIdentity(); }
    void Clear() { memset(this->M, 0, sizeof(this->M)); }
    void SetIdentity()
    {
        Clear();

        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
    }
};

typedef Matrix3x4<float> Matrix3F;

template<class T>
class Matrix4x4Data
{
public:
    __declspec(align(16)) T M[4][4];
};

template<class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4() { SetIdentity(); }
    void Clear() { memset(this->M, 0, sizeof(this->M)); }
    void SetIdentity()
    {
        Clear();

        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
        this->M[3][3] = 1;
    }
};

typedef Matrix4x4<float> Matrix4F;

enum SortKeyType
{
    SortKey_MaskStart = 4
};

enum SortKeyMaskType
{
    SortKeyMask_Push
};

enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};

class TreeCacheNode;

struct SortKey
{
    struct Interface
    {
        unsigned Type;
        unsigned Flags;
        virtual ~Interface() { }
        virtual void AddRef(void*) { }
        virtual void Release(void*) { }
    };

    Interface* pImpl;
    void* Data;

    SortKey(SortKeyMaskType);
    void addRef() const { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
    ~SortKey() { release(); }
    SortKey& operator=(const SortKey& source)
    {
        source.addRef();
        release();
        pImpl = source.pImpl;
        Data = source.Data;
        return *this;
    }
    SortKeyType GetType() const { return static_cast<SortKeyType>(pImpl->Type); }
};

struct BundleEntry
{
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    void* pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;

    void ClearBundle();
};

class MatrixPoolImpl
{
public:
    class HMatrix
    {
        void* pHandle;
    public:
        void SetMatrix2D(const Matrix2F& matrix);
    };
};

class TreeCacheNode
{
public:
    void CalcViewMatrix(Matrix3F* viewMatrix, Matrix4F* viewProjMatrix) const;
    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* areaMatrix,
                                   const Matrix3F& viewMatrix,
                                   const Matrix4F& viewProjMatrix);
};

class State;

class CacheEffect
{
protected:
    CacheEffect* pNext;
    unsigned Length;
public:
    CacheEffect(CacheEffect* next) : pNext(next), Length(0) { }
    virtual ~CacheEffect() { }
    virtual int GetType() const = 0;
    virtual TreeCacheNode* GetSourceNode() const = 0;
    virtual bool Update(const State*) = 0;
    virtual void ChainNext(void*, void*) = 0;
    virtual void GetRange(void*) = 0;
};

class MaskEffect : public CacheEffect
{
public:
    BundleEntry StartEntry;
    BundleEntry EndEntry;
    BundleEntry PopEntry;
    MaskEffectState MES;
    MatrixPoolImpl::HMatrix BoundsMatrix;

    using CacheEffect::CacheEffect;
    virtual bool Update(const State* stateArg);
};

// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, MaskEffect::Update
// src: PC_PDB_2019 0x14244fee0
bool MaskEffect::Update(const State* stateArg)
{
    bool updateParent = false;
    TreeCacheNode* node = StartEntry.pSourceNode;
    if (!node)
        return false;

    RectF maskBounds;
    Matrix2F maskAreaMatrix;
    Matrix3F viewMatrix;
    Matrix4F viewProjMatrix;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    MaskEffectState mes = node->calcMaskBounds(&maskBounds, &maskAreaMatrix,
                                               viewMatrix, viewProjMatrix);

    SortKeyType keyType = SortKey_MaskStart;
    SortKeyMaskType keyConstructType = SortKeyMask_Push;
    if (keyType != StartEntry.Key.GetType())
    {
        StartEntry.ClearBundle();
        StartEntry.Key = SortKey(keyConstructType);
        updateParent = true;
    }

    MES = mes;
    BoundsMatrix.SetMatrix2D(maskAreaMatrix);
    return updateParent;
}

}}
}   // namespace f4m_14244fee0
