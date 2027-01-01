#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { class Filter; class FilterSet; class TreeNode; struct Scale9GridRect; template <class T> class Matrix3x4Ref; template <class T> class Matrix4x4Ref; template <class T> class Rect; template <class T> class RectRef; }}

namespace Scaleform {

namespace Render {

enum BlendMode {
    Blend_None,
    Blend_Normal,
    Blend_Layer,
    Blend_Multiply,
    Blend_Screen,
    Blend_Lighten,
    Blend_Darken,
    Blend_Difference,
    Blend_Add,
    Blend_Subtract,
    Blend_Invert,
    Blend_Alpha,
    Blend_Erase,
    Blend_Overlay,
    Blend_HardLight,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};

class BlendState : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_Value Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_BlendMode; }
    BlendState(BlendMode mode) : State(&InterfaceImpl, (void *)(UPInt)mode) { }
    BlendMode GetBlendMode() const { return (BlendMode)DataValue; }
    static bool IsTargetAllocationNeededForBlendMode(Scaleform::Render::BlendMode);
    static Scaleform::Render::StateData::Interface_Value InterfaceImpl;
};

class Scale9State : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_RefCountImpl Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_Scale9; }
    Scale9State(Scale9GridRect *pgrid) : State(&InterfaceImpl, pgrid) { }
    Rect<float> GetRect() const { return ((Scale9GridRect *)pData)->Scale9; }
    static Scaleform::Render::StateData::Interface_RefCountImpl InterfaceImpl;
};

class MaskNodeState : public Scaleform::Render::State {
public:
    class Interface : public Scaleform::Render::StateData::Interface {
    public:
        Interface() : StateData::Interface(State_MaskNode) { }
        virtual void AddRef(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
        virtual void Release(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
    };
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_MaskNode; }
    MaskNodeState(TreeNode *pnode) : State(&InterfaceImpl, pnode) { }
    Scaleform::Render::TreeNode * GetNode() const { return static_cast<Scaleform::Render::TreeNode *>(pData); }
    static Scaleform::Render::MaskNodeState::Interface InterfaceImpl;
};

class ViewMatrix3DState : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_RefCountImpl Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_ViewMatrix3D; }
    ViewMatrix3DState(const Matrix3x4Ref<float> *pmatrix) : State(&InterfaceImpl, (void *)pmatrix) { }
    const Scaleform::Render::Matrix3x4Ref<float> * GetViewMatrix3D() const {
        return static_cast<const Scaleform::Render::Matrix3x4Ref<float> *>(pData);
    }
    static Scaleform::Render::StateData::Interface_RefCountImpl InterfaceImpl;
};

class ProjectionMatrix3DState : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_RefCountImpl Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_ProjectionMatrix3D; }
    ProjectionMatrix3DState(const Matrix4x4Ref<float> *pmatrix) : State(&InterfaceImpl, (void *)pmatrix) { }
    const Scaleform::Render::Matrix4x4Ref<float> * GetProjectionMatrix3D() const {
        return static_cast<const Scaleform::Render::Matrix4x4Ref<float> *>(pData);
    }
    static Scaleform::Render::StateData::Interface_RefCountImpl InterfaceImpl;
};

class UserDataState : public Scaleform::Render::State {
public:
    struct Data : public Scaleform::RefCountBase<Scaleform::Render::UserDataState::Data, 2> {
        enum DataFlags {
            Data_String = 1,
            Data_Float,
            Data_Batching = 4,
        };
        Data() : RendererFloat(0), BatchingDisabled(false), Flags(0) { }
        Scaleform::StringLH RendererString;  // 0x10
        float RendererFloat;  // 0x18
        bool BatchingDisabled;  // 0x1c
        unsigned int Flags;  // 0x20
    };
    typedef Scaleform::Render::StateData::Interface_RefCountImpl Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_UserData; }
    UserDataState(const Data *pdata) : State(&InterfaceImpl, (void *)pdata) { }
    Scaleform::Render::UserDataState::Data * GetUserData() const { return static_cast<Scaleform::Render::UserDataState::Data *>(pData); }
    static Scaleform::Render::StateData::Interface_RefCountImpl InterfaceImpl;
};

class OrigScale9ParentState : public Scaleform::Render::State {
public:
    class Interface : public Scaleform::Render::StateData::Interface {
    public:
        Interface() : StateData::Interface(State_OrigScale9Parent) { }
        virtual void AddRef(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
        virtual void Release(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
    };
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_OrigScale9Parent; }
    OrigScale9ParentState(const TreeNode *pnode) : State(&InterfaceImpl, (void *)pnode) { }
    Scaleform::Render::TreeNode * GetNode() const { return static_cast<Scaleform::Render::TreeNode *>(pData); }
    static Scaleform::Render::OrigScale9ParentState::Interface InterfaceImpl;
};

class Internal_MaskOwnerState : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_Value Interface;
    static StateType GetType_Static() { return State_Internal_MaskOwner; }
    Internal_MaskOwnerState(TreeNode *powner) : State(&InterfaceImpl, powner) { }
    TreeNode *GetMaskOwner() const { return (TreeNode *)pData; }
    static Scaleform::Render::StateData::Interface_Value InterfaceImpl;
};

class FilterState : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_RefCountImpl Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_Filter; }
    FilterState(FilterSet *pfilters);
    const Scaleform::Render::FilterSet * GetFilters() const;
    unsigned __int64 GetFilterCount() const;
    const Scaleform::Render::Filter * GetFilter(unsigned __int64) const;
    static Scaleform::Render::StateData::Interface_RefCountImpl InterfaceImpl;
};

class OrigNodeBoundsState : public Scaleform::Render::State {
public:
    typedef Scaleform::Render::StateData::Interface_RefCountImpl Interface;
    static Scaleform::Render::StateType GetType_Static() { return Scaleform::Render::State_OrigNodeBounds; }
    OrigNodeBoundsState(const RectRef<float> *pbounds) : State(&InterfaceImpl, (void *)pbounds) { }
    const Scaleform::Render::RectRef<float> * GetBounds() const { return static_cast<const Scaleform::Render::RectRef<float> *>(pData); }
    static Scaleform::Render::StateData::Interface_RefCountImpl InterfaceImpl;
};

}  // namespace Render

}  // namespace Scaleform
