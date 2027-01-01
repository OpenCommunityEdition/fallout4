#pragma once
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"

namespace Scaleform { namespace Render { class Filter; class FilterSet; class State; class TreeCacheNode; class TreeNode; class TreeNodeArray; template <class T> class Matrix2x4; template <class T> class Matrix4x4; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class Entry; template <class T> struct NonlocalCloneArg; }}}

namespace Scaleform {

namespace Render {

class TreeNode : public Scaleform::Render::ContextImpl::Entry {
public:
    class NodeData : public Scaleform::Render::ContextImpl::EntryData {
    public:
        virtual Scaleform::Render::TreeCacheNode * updateCache(Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeNode *, unsigned short) const = 0;
        virtual void CopyGeomData(Scaleform::Render::TreeNode *, const Scaleform::Render::TreeNode &);
        virtual Scaleform::Render::TreeNode * CloneCreate(Scaleform::Render::ContextImpl::Context *) const;
        virtual bool CloneInit(Scaleform::Render::TreeNode *, Scaleform::Render::ContextImpl::Context *) const;
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src) :
            EntryData(ContextImpl::NonlocalCloneArg<EntryData>(*src.pC)),
            M34(src->M34),
            States(src->States),
            Cx(src->Cx),
            AproxLocalBounds(src->AproxLocalBounds),
            AproxParentBounds(src->AproxParentBounds) {
        }
        NodeData(EntryType type) : EntryData(type, NF_Visible) { }
        static void expandByFilterBounds(const Scaleform::Render::Filter *, Scaleform::Render::Rect<float> *);
        bool expandByFilterBounds(Scaleform::Render::Rect<float> *, bool) const;
        void updateOriginalBoundState(const Scaleform::Render::Rect<float> &);
        virtual void ReleaseNodes() const;
        void SetVisible(bool visible) {
            Flags &= ~NF_Visible;
            Flags |= visible ? NF_Visible : 0;
        }
        bool IsVisible() const { return (Flags & NF_Visible) != 0; }
        bool IsMaskNode() const { return (Flags & NF_MaskNode) != 0; }
        bool HasMask() const { return (Flags & NF_HasMask) != 0; }
        bool HasFilter() const { return (Flags & NF_HasFilter) != 0; }
        bool HasProjectionMatrix3D() const { return (Flags & NF_HasProjectionMatrix3D) != 0; }
        bool HasViewMatrix3D() const { return (Flags & NF_HasViewMatrix3D) != 0; }
        bool Is3D() const { return (Flags & NF_3D) != 0; }
        void Clear3D() { Flags &= ~NF_3D; }
        unsigned int GetFlags() const { return Flags; }
        EdgeAAMode GetEdgeAAMode() const { return (EdgeAAMode)(Flags & NF_EdgeAA_Mask); }
        void SetEdgeAAMode(Scaleform::Render::EdgeAAMode aeEdgeAAMode) {
            Flags &= ~NF_EdgeAA_Mask;
            Flags |= static_cast<unsigned short>(aeEdgeAAMode);
        }

            template <class S>
            const S *GetState() const { return States.GetState<S>(); }

        Scaleform::Render::TreeNode * GetMaskOwner() const;
        // Nodes that are not 3D use only the first two rows of the matrix.
        Matrix2x4<float> &M2D() { return *(Matrix2x4<float> *)&M34; }
        const Matrix2x4<float> &M2D() const { return *(const Matrix2x4<float> *)&M34; }
        Matrix3x4<float> &M3D() { return M34; }
        const Scaleform::Render::Matrix3x4<float> & M3D() const { return M34; }
        void SetMatrix(const Matrix2x4<float> &m) { M2D() = m; }
        void SetMatrix3D(const Matrix3x4<float> &m) {
            M34 = m;
            Flags |= NF_3D;
        }
    private:
        Scaleform::Render::Matrix3x4<float> M34;  // 0x10
    public:
        Scaleform::Render::StateBag States;  // 0x40
        Scaleform::Render::Cxform Cx;  // 0x50
        Scaleform::Render::Rect<float> AproxLocalBounds;  // 0x70
        Scaleform::Render::Rect<float> AproxParentBounds;  // 0x80
    };
    SF_RENDER_CONTEXT_ENTRY_INLINES(NodeData)

    void CopyGeomData(const Scaleform::Render::TreeNode &);
    Scaleform::Render::TreeNode * Clone(Scaleform::Render::ContextImpl::Context *) const;
    bool HasChanges(unsigned changeBits) const {
        ContextImpl::EntryChange *pchange = GetChange();
        return pchange ? (pchange->ChangeBits & changeBits) != 0 : false;
    }

    void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
    const Matrix2x4<float> &M2D() const { return GetReadOnlyData()->M2D(); }
    void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    const Matrix3x4<float> &M3D() const { return GetReadOnlyData()->M3D(); }
    void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    void ClearViewMatrix3D();
    bool GetViewMatrix3D(Matrix3x4<float> *pmatrix) const {
        const ViewMatrix3DState *pstate = GetState<ViewMatrix3DState>();
        if (!pstate)
            return false;
        *pmatrix = *pstate->GetViewMatrix3D();
        return true;
    }
    void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &);
    void ClearProjectionMatrix3D();
    bool GetProjectionMatrix3D(Matrix4x4<float> *pmatrix) const {
        const ProjectionMatrix3DState *pstate = GetState<ProjectionMatrix3DState>();
        if (!pstate)
            return false;
        *pmatrix = *pstate->GetProjectionMatrix3D();
        return true;
    }
    void CalcViewMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    void SetCxform(const Cxform &cx) { GetWritableData(Change_CxForm)->Cx = cx; }
    const Cxform &GetCxform() const { return GetReadOnlyData()->Cx; }
    void SetVisible(bool);
    bool IsVisible() const { return GetReadOnlyData()->IsVisible(); }
    unsigned GetFlags() const { return GetReadOnlyData()->GetFlags(); }
    void SetEdgeAAMode(Scaleform::Render::EdgeAAMode);
    EdgeAAMode GetEdgeAAMode() const { return GetReadOnlyData()->GetEdgeAAMode(); }
    const State *GetState(StateType state) const;
    template <class S>
    const S *GetState() const { return GetReadOnlyData()->GetState<S>(); }

    void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    Rect<float> GetScale9Grid() const {
        const Scale9State *pstate = GetState<Scale9State>();
        return pstate ? pstate->GetRect() : Rect<float>();
    }
    bool HasScale9Grid() const { return GetState<Scale9State>() != 0; }
    void SetBlendMode(Scaleform::Render::BlendMode);
    BlendMode GetBlendMode() const {
        const BlendState *pstate = GetState<BlendState>();
        return pstate ? pstate->GetBlendMode() : Blend_None;
    }
    void SetMaskNode(Scaleform::Render::TreeNode *);
    Scaleform::Render::TreeNode * GetMaskNode() const;
    void SetFilters(const Scaleform::Render::FilterSet *);
    const FilterSet *GetFilters() const {
        const FilterState *pstate = (const FilterState *)GetState(State_Filter);
        return pstate ? pstate->GetFilters() : 0;
    }
    void SetOrigScale9Parent(Scaleform::Render::TreeNode *);
    Scaleform::Render::TreeNode * GetOrigScale9Parent() const;
    void Clear3D();
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
    bool IsMaskNode() const { return GetReadOnlyData()->IsMaskNode(); }
    bool HasMask() const { return GetReadOnlyData()->HasMask(); }
    bool HasFilter() const { return GetReadOnlyData()->HasFilter(); }
    bool HasProjectionMatrix3D() const { return GetReadOnlyData()->HasProjectionMatrix3D(); }
    bool HasViewMatrix3D() const { return GetReadOnlyData()->HasViewMatrix3D(); }
    bool IsPartOfMask();
    Scaleform::Render::TreeNode * GetParent() const { return static_cast<Scaleform::Render::TreeNode *>(pParent); }
    const Rect<float> &GetAproxLocalBounds() const { return GetReadOnlyData()->AproxLocalBounds; }
    const Rect<float> &GetAproxParentBounds() const { return GetReadOnlyData()->AproxParentBounds; }
    void SetRendererString(const char *);
    const char * GetRendererString() const;
    void SetRendererFloat(float);
    float GetRendererFloat() const;
    void DisableBatching(bool);
    bool IsBatchingDisabled() const;
    void appendAncestorMatrices(Scaleform::Render::Matrix2x4<float> *) const;
protected:
    bool setThisAsMaskOwner(Scaleform::Render::TreeNode::NodeData *, Scaleform::Render::TreeNode *);
    static bool removeThisAsMaskOwner(const Scaleform::Render::TreeNode::NodeData *);
    static void AddRef_Multiple(Scaleform::Render::TreeNode **, unsigned __int64);
    static void Release_Multiple(Scaleform::Render::TreeNode **, unsigned __int64);
};

// The children of a node. Up to two are stored here; more of them are in an array that copies share, and then bit 0 of pData[0] is set
// and pData[1] is the capacity, or 0 when the array may not be changed.
class TreeNodeArray {
public:
    struct ArrayData {
        void AddRef() { InterlockedExchangeAdd((volatile long *)&RefCount, 1); }
        void Release() {
            if (InterlockedDecrement((volatile long *)&RefCount) == 0)
                Memory::Free(this);
        }
        volatile int RefCount;  // 0x0
        unsigned __int64 Size;  // 0x8
        Scaleform::Render::TreeNode * pNodes[2];  // 0x10
    };
    static bool hasArrayDataBit(UPInt data) { return (data & 1) != 0; }
    static ArrayData *toArrayData(UPInt data) { return (ArrayData *)(data & ~(UPInt)1); }
    bool hasArrayData() const { return hasArrayDataBit(pData[0]); }
    ArrayData *getArrayData() const { return toArrayData(pData[0]); }
    UPInt getCapacity() const { return pData[1]; }
    void setArrayData(ArrayData *p, UPInt capacity) {
        pData[0] = (UPInt)p | 1;
        pData[1] = capacity;
    }
    void setCapacity(UPInt capacity) { pData[1] = capacity; }
    unsigned __int64 roundUpSize(unsigned __int64 aiValue) { return (aiValue + 1 & ~0x3) + 2; }
    unsigned __int64 calcIncreasedCapacity(unsigned __int64 aiValue) { return ((aiValue >> 1) + 1 + aiValue & ~0x3) + 2; }
    unsigned __int64 calcRemoveCapacity(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
        if (aiValue >> 1 >= aiValue2 && aiValue > 10)
            return (aiValue2 + 1 & ~0x3) + 2;
        return aiValue;
    }
    Scaleform::Render::TreeNodeArray::ArrayData * allocByCapacity(unsigned __int64, unsigned __int64);
    TreeNodeArray(const Scaleform::Render::TreeNodeArray &);
    TreeNodeArray() {
        pNodes[1] = 0;
        pNodes[0] = 0;
    }
    ~TreeNodeArray() {
        if (hasArrayData())
            getArrayData()->Release();
    }
    void operator=(const Scaleform::Render::TreeNodeArray &);
    UPInt GetSize() const {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
    TreeNode *GetAt(UPInt index) const { return hasArrayData() ? getArrayData()->pNodes[index] : pNodes[index]; }
    TreeNode *operator[](UPInt index) const { return GetAt(index); }
    Scaleform::Render::TreeNode * const * GetMultipleAt(unsigned __int64) const;
    bool Insert(unsigned __int64, Scaleform::Render::TreeNode *);
    bool Remove(unsigned __int64, unsigned __int64);
    void SignalFrameCapture() {
        if (hasArrayData())
            setCapacity(0);
    }
    union {
        Scaleform::Render::TreeNode * pNodes[2];  // 0x0
        unsigned __int64 pData[2];  // 0x0
    };
};

class TreeContainer : public Scaleform::Render::TreeNode {
public:
    class NodeData : public Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData> {
    public:
        typedef Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData> BaseClass;
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src) : BaseClass(ContextImpl::NonlocalCloneArg<BaseClass>(*src.pC)) { }
        NodeData() : BaseClass(ET_Container) { }
    protected:
        NodeData(EntryType type) : BaseClass(type) { }
    public:
        virtual void ReleaseNodes() const;
        virtual bool PropagateUp(Scaleform::Render::ContextImpl::Entry *) const;
        virtual Scaleform::Render::TreeCacheNode * updateCache(Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeNode *, unsigned short) const;
        virtual Scaleform::Render::TreeNode * CloneCreate(Scaleform::Render::ContextImpl::Context *) const;
        virtual bool CloneInit(Scaleform::Render::TreeNode *, Scaleform::Render::ContextImpl::Context *) const;
        Scaleform::Render::TreeNodeArray Children;  // 0x90
    };
    SF_RENDER_CONTEXT_ENTRY_INLINES(NodeData)

    bool Insert(unsigned __int64, Scaleform::Render::TreeNode *);
    void Remove(unsigned __int64, unsigned __int64);
    bool Add(TreeNode *pnode) { return Insert(GetSize(), pnode); }
    TreeNode *GetAt(UPInt index) const { return GetReadOnlyData()->Children.GetAt(index); }
    UPInt GetSize() const { return GetReadOnlyData()->Children.GetSize(); }
};

class TreeRoot : public Scaleform::Render::TreeContainer {
public:
    class NodeData : public Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData> {
    public:
        typedef ContextImpl::ContextData_ImplMixin<NodeData, TreeContainer::NodeData> BaseClass;
        NodeData() : BaseClass(ET_Root), BGColor(0) { }
        Color GetBackgroundColor() const { return BGColor; }
        bool HasViewport() const { return VP.BufferWidth != 0 && VP.BufferHeight != 0; }
        Scaleform::Render::Viewport VP;  // 0xa0
        Scaleform::Render::Color BGColor;  // 0xcc
    };
    SF_RENDER_CONTEXT_ENTRY_INLINES(NodeData)

    bool HasViewport() const { return GetReadOnlyData()->HasViewport(); }
    const Viewport &GetViewport() const { return GetReadOnlyData()->VP; }
    Color GetBackgroundColor() const { return GetReadOnlyData()->BGColor; }
    void SetViewport(const Scaleform::Render::Viewport &);
    void SetBackgroundColor(const Color &color) {
        if (GetReadOnlyData()->BGColor != color)
            GetWritableData(Change_Viewport)->BGColor = color;
    }
};

}  // namespace Render

}  // namespace Scaleform
