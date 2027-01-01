#include "f4_common.h"
#include <string.h>

// @f4 0x142360420
// Scaleform::Render::TreeCacheNode::CalcViewMatrix   render_treecachenode.cpp:782
namespace f4m_142360430 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix3x4 {
public:
    Matrix3x4(const Matrix3x4& other) { memcpy(M, other.M, sizeof(M)); }

    Matrix3x4& operator=(const Matrix3x4& other)
    {
        memcpy(M, other.M, sizeof(M));
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& left, const Matrix3x4& right);

    void Append(const Matrix3x4& next)
    {
        MultiplyMatrix(next, Matrix3x4(*this));
    }

private:
    T M[3][4];
};

template <class T>
class Matrix4x4 {
public:
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4& other) { *this = other; }

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        for (unsigned row = 0; row < 4; ++row) {
            memcpy(&M[row][0], &other.M[row][0], sizeof(T));
            memcpy(&M[row][1], &other.M[row][1], sizeof(T));
            memcpy(&M[row][2], &other.M[row][2], sizeof(T));
            memcpy(&M[row][3], &other.M[row][3], sizeof(T));
        }
        return *this;
    }

    void MultiplyMatrix(const Matrix4x4& left, const Matrix3x4<T>& right);

    Matrix4x4 operator*(const Matrix3x4<T>& right) const
    {
        Matrix4x4 result;
        result.MultiplyMatrix(*this, right);
        return result;
    }

private:
    T M[4][4];
};

extern const Matrix4x4<float> Render_Matrix4x4_Identity;

enum StateType {
    State_ViewMatrix3D = 5,
    State_ProjectionMatrix3D = 6
};

template <class Matrix>
struct MatrixStateData {
    uint64_t RefCountStorage[2];
    Matrix Value;
};

class State {
public:
    template <class Matrix>
    Matrix GetMatrix() const
    {
        return static_cast<const MatrixStateData<Matrix>*>(Data)->Value;
    }

private:
    const void* Interface;
    const void* Data;
};

class StateBag {
public:
    const State* GetState(StateType type) const;

private:
    uintptr_t CountOrInterface;
    uintptr_t StateStorage;
};

struct NodeData {
    uint64_t RefCountStorage;
    uint16_t NodeType;
    uint16_t Flags;
    uint32_t MatrixPadding;
    Matrix3x4<float> Matrix;
    StateBag States;

    bool HasViewMatrix3D() const { return (Flags >> 11) & 1; }
    bool HasProjectionMatrix3D() const { return (Flags >> 12) & 1; }
};

namespace ContextImpl {

struct EntryPage;

struct Entry {
    const EntryPage* GetPage() const;
    const NodeData* GetDisplayData() const;
    unsigned GetIndex(const EntryPage* page) const;

    uint64_t EntryStorage[7];
};

struct SnapshotPage {
    uint64_t PageHeader[5];
    uintptr_t Entries[72];
};

struct EntryPage {
    uint64_t PageHeader[5];
    const SnapshotPage* Display;
    uint64_t PageMetadata;
    Entry Entries[72];
    const NodeData* GetDisplayData(unsigned index) const
    {
        return reinterpret_cast<const NodeData*>(Display->Entries[index] & ~uintptr_t(1));
    }
};

inline const EntryPage* Entry::GetPage() const
{
    return reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
}

inline unsigned Entry::GetIndex(const EntryPage* page) const
{
    return static_cast<unsigned>(this - page->Entries);
}

struct EntryRef {
    explicit EntryRef(const Entry* entry) : Page(entry->GetPage()), Index(entry->GetIndex(Page)) {}

    const NodeData* GetDisplayData() const { return Page->GetDisplayData(Index); }

    const EntryPage* Page;
    unsigned Index;
};

inline const NodeData* Entry::GetDisplayData() const
{
    return EntryRef(this).GetDisplayData();
}

}

class TreeCacheNode {
public:
    void CalcViewMatrix(Matrix3x4<float>* model, Matrix4x4<float>* viewProjection) const;

private:
    uint64_t CacheStorage[4];
    const ContextImpl::Entry* Entry;
    uint64_t CacheMetadata;
    const TreeCacheNode* Parent;
};

// src: PC_PDB_2019 0x142360430
void TreeCacheNode::CalcViewMatrix(Matrix3x4<float>* const model, Matrix4x4<float>* const viewProjection) const
{
    const NodeData* data = Entry ? Entry->GetDisplayData() : 0;
    const State* view = data && data->HasViewMatrix3D() ? data->States.GetState(State_ViewMatrix3D) : 0;
    const State* projection = data && data->HasProjectionMatrix3D() ? data->States.GetState(State_ProjectionMatrix3D) : 0;

    *model = data->Matrix;
    const TreeCacheNode* node = this;
    while (node->Parent) {
        node = node->Parent;
        model->Append(node->Entry->GetDisplayData()->Matrix);
        if (!view && node->Entry->GetDisplayData()->HasViewMatrix3D())
            view = node->Entry->GetDisplayData()->States.GetState(State_ViewMatrix3D);
        if (!projection && node->Entry->GetDisplayData()->HasProjectionMatrix3D())
            projection = node->Entry->GetDisplayData()->States.GetState(State_ProjectionMatrix3D);
    }

    if (view && projection)
        *viewProjection = projection->GetMatrix<Matrix4x4<float> >() * view->GetMatrix<Matrix3x4<float> >();
    else
        *viewProjection = Render_Matrix4x4_Identity;
}

}
}
}   // namespace f4m_142360430

// @f4 0x142362970
// Scaleform::Render::TreeCacheContainer::UpdateTransform   render_treecachenode.cpp:973
namespace f4m_142362980 {
namespace Scaleform {
namespace Render {

class State;
class FilterSet;
class ViewMatrix3DState;
class ProjectionMatrix3DState;
class TreeCacheRoot;
class TreeCacheNode;
struct TransformArgs;

// The node-change bits occupy the low bits of the transform flags.
enum TransformFlags {
    Transform_MatrixChanged = 0x01,
    Transform_CxformChanged = 0x02,
    Transform_Has2D = 0x40,
    Transform_Has3D = 0x80,
    Transform_ParentHasFilter = 0x100
};

enum StateType { State_Filter = 3 };

class StateBag {
public:
    const State* GetState(StateType type) const;

private:
    uintptr_t StateStorage[2];
};

class FilterState {
public:
    const FilterSet* GetFilters() const;
};

class FilterSet {
public:
    bool IsContributing() const;
};

template <class T> class Rect {
public:
    T x1, y1, x2, y2;

    Rect() {}
    Rect(const Rect& source) : x1(source.x1), y1(source.y1), x2(source.x2), y2(source.y2) {}
    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }
};

template <class T> class Matrix2x4 {
public:
    T M[2][4];

    void SetToAppend(const Matrix2x4& first, const Matrix2x4& second);

    void Set(const Matrix2x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
    }
};

template <class T> class Matrix3x4 {
public:
    T M[3][4];

    void MultiplyMatrix(const Matrix3x4& first, const Matrix3x4& second);

    void Set(const Matrix3x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
        M[2][0] = source.M[2][0];
        M[2][1] = source.M[2][1];
        M[2][2] = source.M[2][2];
        M[2][3] = source.M[2][3];
    }
};

template <class T> class Matrix4x4 {
public:
    T M[4][4];

    void Set(const Matrix4x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
        M[2][0] = source.M[2][0];
        M[2][1] = source.M[2][1];
        M[2][2] = source.M[2][2];
        M[2][3] = source.M[2][3];
        M[3][0] = source.M[3][0];
        M[3][1] = source.M[3][1];
        M[3][2] = source.M[3][2];
        M[3][3] = source.M[3][3];
    }
};

class Cxform {
public:
    float M[2][4];

    void SetToAppend(const Cxform& first, const Cxform& second);
};

class TreeNode {
public:
    class NodeData {
    public:
        virtual ~NodeData();

        uint16_t RefCount;
        uint16_t Flags;

        union __declspec(align(16)) {
            Matrix2x4<float> Matrix2D;
            Matrix3x4<float> Matrix3D;
        };
        StateBag States;
        Cxform Color;
        Rect<float> ApproxLocalBounds;
        Rect<float> ApproxParentBounds;

        bool Is3D() const { return (Flags >> 9) & 1; }
        bool HasFilter() const { return (Flags >> 10) & 1; }

        const FilterState* GetFilterState() const
        {
            return reinterpret_cast<const FilterState*>(States.GetState(State_Filter));
        }
    };

    const NodeData* GetDisplayData() const;

private:
    uint64_t EntryStorage[7];
};

struct DisplaySnapshotPage {
    uint8_t Header[0x28];
    uintptr_t NodeDataSlots[72];
};

struct EntryPage {
    uint8_t Header[0x28];
    const DisplaySnapshotPage* DisplaySnapshot;
    uint8_t EntryMetadata[8];
    TreeNode Entries[72];
};

inline const TreeNode::NodeData* TreeNode::GetDisplayData() const
{
    const uintptr_t entryAddress = reinterpret_cast<uintptr_t>(this);
    const uintptr_t pageAddress = entryAddress & ~uintptr_t(4095);
    const EntryPage* page = reinterpret_cast<const EntryPage*>(pageAddress);
    const intptr_t entryOffset = static_cast<intptr_t>(entryAddress - pageAddress);
    const intptr_t headerSize = static_cast<intptr_t>(offsetof(EntryPage, Entries));
    const unsigned index = static_cast<unsigned>((entryOffset - headerSize) /
                                                  static_cast<intptr_t>(sizeof(TreeNode)));
    return reinterpret_cast<const NodeData*>(page->DisplaySnapshot->NodeDataSlots[index] & ~uintptr_t(1));
}

struct TransformArgs {
    Rect<float> CullRect;
    Matrix3x4<float> Matrix3D;
    const ViewMatrix3DState* View;
    const ProjectionMatrix3DState* Projection;
    Matrix4x4<float> ViewProjection;
    bool ViewProjectionDirty;
    __declspec(align(16)) Matrix2x4<float> Matrix2D;
    Cxform Color;

    // Child transforms and color are supplied during traversal, not inherited here.
    explicit TransformArgs(const TransformArgs& source)
        : CullRect(source.CullRect), View(source.View), Projection(source.Projection),
          ViewProjectionDirty(source.ViewProjectionDirty)
    {
        ViewProjection.Set(source.ViewProjection);
    }

    void GetMatrix3D(TransformFlags flags, Matrix3x4<float>* result) const;
    void SetViewProj(const TreeNode::NodeData* data, const TransformArgs* parent);
};

struct CacheNodeLink {
    TreeCacheNode* Prev;
    TreeCacheNode* Next;
};

class TreeCacheNode : public CacheNodeLink {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, uint16_t flags);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                 TransformFlags flags);

    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& args,
                                 Rect<float>* cullRect, TransformFlags flags);

protected:
    friend class TreeCacheContainer;
    enum CacheFlag { Cache_BoundsDirty = 0x0400 };

    TreeCacheRoot* Root;
    TreeNode* Node;
    void* Renderer;
    TreeCacheNode* Parent;
    void* Effects;
    TreeCacheNode* Mask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    uint8_t PatternStorage[0x10];
    Rect<float> ParentBounds;
};

struct CacheNodeList {
    CacheNodeLink Root;

    TreeCacheNode* GetFirst() const { return Root.Next; }
    bool IsNull(const TreeCacheNode* node) const
    {
        return node == static_cast<const TreeCacheNode*>(&Root);
    }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                 TransformFlags flags);

private:
    CacheNodeList Children;
};

// src: shared symbol registry
void TreeCacheContainer::UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                         TransformFlags flags)
{
    TransformArgs childArgs(args);
    flags = updateCulling(data, args, &childArgs.CullRect, flags);
    const Rect<float>& bounds = data->ApproxParentBounds;
    ParentBounds.SetRect(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    Flags &= static_cast<uint16_t>(~Cache_BoundsDirty);

    const unsigned changeMask = Transform_MatrixChanged | Transform_CxformChanged;
    for (TreeCacheNode* child = Children.GetFirst(); !Children.IsNull(child); child = child->Next) {
        const TreeNode::NodeData* childData = child->Node->GetDisplayData();
        TransformFlags childFlags = static_cast<TransformFlags>(flags | (child->UpdateFlags & changeMask));
        child->UpdateFlags &= ~changeMask;

        if (!childData->Is3D()) {
            if (flags & Transform_Has2D) {
                childArgs.Matrix2D.SetToAppend(childData->Matrix2D, args.Matrix2D);
            } else {
                childArgs.Matrix2D.Set(childData->Matrix2D);
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_Has2D);
            if (flags & Transform_Has3D) {
                childArgs.Matrix3D.Set(args.Matrix3D);
            }
        } else {
            if (flags & Transform_Has2D) {
                Matrix3x4<float> parentMatrix;
                args.GetMatrix3D(flags, &parentMatrix);
                childArgs.Matrix3D.MultiplyMatrix(parentMatrix, childData->Matrix3D);
                childFlags = static_cast<TransformFlags>(childFlags & ~Transform_Has2D);
            } else if (flags & Transform_Has3D) {
                Matrix3x4<float> parentMatrix;
                args.GetMatrix3D(flags, &parentMatrix);
                childArgs.Matrix3D.MultiplyMatrix(parentMatrix, childData->Matrix3D);
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_Has3D);
        }

        childArgs.SetViewProj(childData, &args);
        bool appendParentColor = true;
        if (data->HasFilter()) {
            const FilterState* filterState = data->GetFilterState();
            const FilterSet* filters = filterState ? filterState->GetFilters() : 0;
            if (filters && filters->IsContributing()) {
                appendParentColor = false;
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_ParentHasFilter);
        }

        if (appendParentColor) {
            childArgs.Color.SetToAppend(childData->Color, args.Color);
        } else {
            childArgs.Color = childData->Color;
        }
        child->UpdateTransform(childData, childArgs, childFlags);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142362980

// @f4 0x142364e60
// Scaleform::Render::TreeCacheNode::updateBlendCache   render_treecachenode.cpp:920
namespace f4m_142364e70 {
// src: PC_PDB_2019 0x142364e70 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        enum StateType
        {
            State_BlendMode = 1
        };

        enum TransformFlags
        {
            TF_Matrix = 1,
            TF_Cxform = 2
        };

        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect()
            {
                x1 = 0;
                y1 = 0;
                x2 = 0;
                y2 = 0;
            }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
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
        };

        template <class T>
        class Matrix3x4;

        template <class T>
        class Matrix4x4;

        // src: PDB 1.10.155 (size; the matrix as a gap)
        class Cxform
        {
        public:
            uint8_t unknown000[0x20];
        };

        class State;

        // src: PDB 1.10.155 (GetState)
        class StateBag
        {
        public:
            const State* GetState(StateType kind) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (members, GetViewProj; the matrices as offset gaps)
        struct TransformArgs
        {
            const Matrix4x4<float>& GetViewProj() const;

            uint8_t unknown000[0xc0];
            Cxform Cx;
        };

        class TreeCacheNode;

        // src: PDB 1.10.155 (members, virtual slots 0-1)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual StateType GetType() const = 0;

            CacheEffect* pNext;
            unsigned long Length;
        };

        // src: PDB 1.10.155 (base, UpdateMatrix, UpdateCxform)
        class BlendModeEffect : public CacheEffect
        {
        public:
            bool UpdateMatrix(const Matrix2x4<float>& placement);
            void Render_BlendModeEffect_UpdateCxform(const Cxform& colors);   // BlendModeEffect::UpdateCxform (src: PDB 1.10.155)
        };

        // src: PDB 1.10.155 (member, GetEffectOfType)
        class CacheEffectChain
        {
        public:
            // the first effect in the chain of the given kind, or null
            template <class Effect, StateType Kind>
            Effect* GetEffectOfType() const
            {
                CacheEffect* effect = pEffect;
                while (effect && effect->GetType() != Kind)
                    effect = effect->pNext;
                return static_cast<Effect*>(effect);
            }

            CacheEffect* pEffect;
        };

        class TreeNode
        {
        public:
            // src: PDB 1.10.155 (members; the entry base and matrix as a gap)
            class NodeData
            {
            public:
                uint8_t unknown000[0x40];
                StateBag States;
                Cxform Cx;
                Rect<float> AproxLocalBounds;
                Rect<float> AproxParentBounds;
            };
        };

        // src: PDB 1.10.155 (members, calcCacheableBounds, updateBlendCache)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();

            enum CacheableBoundResult
            {
                CacheableBoundResult_CompletelyClipped = 0
            };

            CacheableBoundResult calcCacheableBounds(Rect<float>* outBounds, Matrix2x4<float>* outMatrix,
                                                     const Matrix3x4<float>& world, const Matrix4x4<float>& projection,
                                                     Rect<float>* clip);
            void updateBlendCache(const TreeNode::NodeData* data, const TransformArgs& t, TransformFlags flags,
                                  Rect<float>* cullRect, const Matrix3x4<float>& m3, bool);

            uint8_t unknown008[0x30];
            CacheEffectChain Effects;
        };

        // a node with a blend mode keeps its blend effect's matrix and color transform current
        void TreeCacheNode::updateBlendCache(const TreeNode::NodeData* data, const TransformArgs& t,
                                             TransformFlags flags, Rect<float>* cullRect,
                                             const Matrix3x4<float>& m3, bool)
        {
            if (data->States.GetState(State_BlendMode) != 0 && (flags & (TF_Matrix | TF_Cxform)))
            {
                Matrix2x4<float> m;
                Rect<float> blendBounds;
                BlendModeEffect* blend = Effects.GetEffectOfType<BlendModeEffect, State_BlendMode>();
                if (blend)
                {
                    if (flags & TF_Matrix)
                    {
                        CacheableBoundResult bounds =
                            calcCacheableBounds(&blendBounds, &m, m3, t.GetViewProj(), cullRect);
                        if (bounds != CacheableBoundResult_CompletelyClipped)
                        {
                            blendBounds = data->AproxLocalBounds;
                            blend->UpdateMatrix(m);
                        }
                    }
                    blend->Render_BlendModeEffect_UpdateCxform(t.Cx);
                }
            }
        }
    }
}
}   // namespace f4m_142364e70

