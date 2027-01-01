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
        NodeData(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeNode::NodeData>);
        NodeData(Scaleform::Render::ContextImpl::EntryData::EntryType);
        static void expandByFilterBounds(const Scaleform::Render::Filter *, Scaleform::Render::Rect<float> *);
        bool expandByFilterBounds(Scaleform::Render::Rect<float> *, bool) const;
        void updateOriginalBoundState(const Scaleform::Render::Rect<float> &);
        virtual void ReleaseNodes() const;
        void SetVisible(bool);
        bool IsVisible() const { return (Flags & ET_Root) != 0; }
        bool IsMaskNode() const;
        bool HasMask() const;
        bool HasFilter() const;
        bool HasProjectionMatrix3D() const;
        bool HasViewMatrix3D() const;
        bool Is3D() const;
        void Clear3D() { Flags &= ~0x200; }
        unsigned int GetFlags() const { return Flags; }
        Scaleform::Render::EdgeAAMode GetEdgeAAMode() const { return static_cast<Scaleform::Render::EdgeAAMode>(Flags & 0xC); }
        void SetEdgeAAMode(Scaleform::Render::EdgeAAMode aeEdgeAAMode) {
            Flags &= ~0xC;
            Flags |= static_cast<unsigned short>(aeEdgeAAMode);
        }
        Scaleform::Render::TreeNode * GetMaskOwner() const;
        Scaleform::Render::Matrix2x4<float> & M2D();
        const Scaleform::Render::Matrix2x4<float> & M2D() const;
        Scaleform::Render::Matrix3x4<float> & M3D();
        const Scaleform::Render::Matrix3x4<float> & M3D() const { return M34; }
        void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
        void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4) {
            M34.M[0][0] = arMatrix3x4.M[0][0];
            M34.M[0][1] = arMatrix3x4.M[0][1];
            M34.M[0][2] = arMatrix3x4.M[0][2];
            M34.M[0][3] = arMatrix3x4.M[0][3];
            M34.M[1][0] = arMatrix3x4.M[1][0];
            M34.M[1][1] = arMatrix3x4.M[1][1];
            M34.M[1][2] = arMatrix3x4.M[1][2];
            M34.M[1][3] = arMatrix3x4.M[1][3];
            M34.M[2][0] = arMatrix3x4.M[2][0];
            M34.M[2][1] = arMatrix3x4.M[2][1];
            M34.M[2][2] = arMatrix3x4.M[2][2];
            M34.M[2][3] = arMatrix3x4.M[2][3];
            Flags |= 0x200;
        }
    private:
        Scaleform::Render::Matrix3x4<float> M34;  // 0x10
    public:
        Scaleform::Render::StateBag States;  // 0x40
        Scaleform::Render::Cxform Cx;  // 0x50
        Scaleform::Render::Rect<float> AproxLocalBounds;  // 0x70
        Scaleform::Render::Rect<float> AproxParentBounds;  // 0x80
    };
    Scaleform::Render::TreeNode::NodeData * GetWritableData(unsigned int);
    const Scaleform::Render::TreeNode::NodeData * GetReadOnlyData() const;
    const Scaleform::Render::TreeNode::NodeData * GetDisplayData() const;
    void CopyGeomData(const Scaleform::Render::TreeNode &);
    Scaleform::Render::TreeNode * Clone(Scaleform::Render::ContextImpl::Context *) const;
    bool HasChanges(unsigned int) const;
    void SetMatrix(const Scaleform::Render::Matrix2x4<float> &);
    const Scaleform::Render::Matrix2x4<float> & M2D() const;
    void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    const Scaleform::Render::Matrix3x4<float> & M3D() const;
    void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    void ClearViewMatrix3D();
    bool GetViewMatrix3D(Scaleform::Render::Matrix3x4<float> *) const;
    void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &);
    void ClearProjectionMatrix3D();
    bool GetProjectionMatrix3D(Scaleform::Render::Matrix4x4<float> *) const;
    void CalcViewMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    void SetCxform(const Scaleform::Render::Cxform &);
    const Scaleform::Render::Cxform & GetCxform() const;
    void SetVisible(bool);
    bool IsVisible() const;
    unsigned int GetFlags() const;
    void SetEdgeAAMode(Scaleform::Render::EdgeAAMode);
    Scaleform::Render::EdgeAAMode GetEdgeAAMode() const;
    const Scaleform::Render::State * GetState(Scaleform::Render::StateType) const;
    void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const;
    void SetBlendMode(Scaleform::Render::BlendMode);
    Scaleform::Render::BlendMode GetBlendMode() const;
    void SetMaskNode(Scaleform::Render::TreeNode *);
    Scaleform::Render::TreeNode * GetMaskNode() const;
    void SetFilters(const Scaleform::Render::FilterSet *);
    const Scaleform::Render::FilterSet * GetFilters() const;
    void SetOrigScale9Parent(Scaleform::Render::TreeNode *);
    Scaleform::Render::TreeNode * GetOrigScale9Parent() const;
    void Clear3D();
    bool Is3D() const;
    bool IsMaskNode() const;
    bool HasMask() const;
    bool HasFilter() const;
    bool HasProjectionMatrix3D() const;
    bool HasViewMatrix3D() const;
    bool IsPartOfMask();
    Scaleform::Render::TreeNode * GetParent() const { return static_cast<Scaleform::Render::TreeNode *>(pParent); }
    const Scaleform::Render::Rect<float> & GetAproxLocalBounds() const;
    const Scaleform::Render::Rect<float> & GetAproxParentBounds() const;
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
    static bool hasArrayDataBit(unsigned __int64 aiValue) { return (static_cast<unsigned int>(aiValue) & 1) != 0; }
    static Scaleform::Render::TreeNodeArray::ArrayData *toArrayData(unsigned __int64 aiValue) {
        return reinterpret_cast<Scaleform::Render::TreeNodeArray::ArrayData *>(aiValue & ~0x1);
    }
    bool hasArrayData() const;
    Scaleform::Render::TreeNodeArray::ArrayData * getArrayData() const;
    unsigned __int64 getCapacity() const;
    void setArrayData(Scaleform::Render::TreeNodeArray::ArrayData *, unsigned __int64);
    void setCapacity(unsigned __int64 aiValue) { pNodes[1] = reinterpret_cast<Scaleform::Render::TreeNode *>(aiValue); }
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
    ~TreeNodeArray();
    void operator=(const Scaleform::Render::TreeNodeArray &);
    unsigned __int64 GetSize() const;
    Scaleform::Render::TreeNode * GetAt(unsigned __int64) const;
    Scaleform::Render::TreeNode * operator[](unsigned __int64) const;
    Scaleform::Render::TreeNode * const * GetMultipleAt(unsigned __int64) const;
    bool Insert(unsigned __int64, Scaleform::Render::TreeNode *);
    bool Remove(unsigned __int64, unsigned __int64);
    void SignalFrameCapture();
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
        NodeData(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData>);
        NodeData();
    protected:
        NodeData(Scaleform::Render::ContextImpl::EntryData::EntryType);
    public:
        virtual void ReleaseNodes() const;
        virtual bool PropagateUp(Scaleform::Render::ContextImpl::Entry *) const;
        virtual Scaleform::Render::TreeCacheNode * updateCache(Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeNode *, unsigned short) const;
        virtual Scaleform::Render::TreeNode * CloneCreate(Scaleform::Render::ContextImpl::Context *) const;
        virtual bool CloneInit(Scaleform::Render::TreeNode *, Scaleform::Render::ContextImpl::Context *) const;
        Scaleform::Render::TreeNodeArray Children;  // 0x90
    };
    Scaleform::Render::TreeContainer::NodeData * GetWritableData(unsigned int);
    const Scaleform::Render::TreeContainer::NodeData * GetReadOnlyData() const;
    const Scaleform::Render::TreeContainer::NodeData * GetDisplayData() const;
    bool Insert(unsigned __int64, Scaleform::Render::TreeNode *);
    void Remove(unsigned __int64, unsigned __int64);
    bool Add(Scaleform::Render::TreeNode *);
    Scaleform::Render::TreeNode * GetAt(unsigned __int64) const;
    unsigned __int64 GetSize() const;
};

class TreeRoot : public Scaleform::Render::TreeContainer {
public:
    class NodeData : public Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData> {
    public:
        NodeData();
        Scaleform::Render::Color GetBackgroundColor() const;
        bool HasViewport() const { return VP.BufferWidth != 0 && VP.BufferHeight != 0; }
        Scaleform::Render::Viewport VP;  // 0xa0
        Scaleform::Render::Color BGColor;  // 0xcc
    };
    Scaleform::Render::TreeRoot::NodeData * GetWritableData(unsigned int);
    const Scaleform::Render::TreeRoot::NodeData * GetReadOnlyData() const;
    const Scaleform::Render::TreeRoot::NodeData * GetDisplayData() const;
    bool HasViewport() const;
    const Scaleform::Render::Viewport & GetViewport() const;
    Scaleform::Render::Color GetBackgroundColor() const;
    void SetViewport(const Scaleform::Render::Viewport &);
    void SetBackgroundColor(const Scaleform::Render::Color &);
};

}  // namespace Render

}  // namespace Scaleform
