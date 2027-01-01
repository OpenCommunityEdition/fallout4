#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class FocusManager; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObjectContainer; class InteractiveObject; class Sprite; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class FocusManager; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo FocusManagerTI;
extern const Scaleform::GFx::AS3::ClassInfo FocusManagerCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class FocusManager : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    FocusManager(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[16];
    static const Scaleform::GFx::AS3::TypeInfo * tit[41];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class FocusManager : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_alwaysEnableArrowKeysSet,
        mid_alwaysEnableArrowKeysGet,
        mid_disableFocusKeysSet,
        mid_disableFocusKeysGet,
        mid_moveFocus,
        mid_findFocus,
        mid_setFocus,
        mid_getFocus,
        mid_numFocusGroupsGet,
        mid_setFocusGroupMask,
        mid_getFocusGroupMask,
        mid_setControllerFocusGroup,
        mid_getControllerFocusGroup,
        mid_getControllerMaskByFocusGroup,
        mid_getModalClip,
        mid_setModalClip,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::FocusManagerTI; }
    FocusManager(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager & GetSelf();
public:
    void alwaysEnableArrowKeysSet(bool);
    void alwaysEnableArrowKeysSet(const Scaleform::GFx::AS3::Value &, bool);
    bool alwaysEnableArrowKeysGet();
    void alwaysEnableArrowKeysGet(bool &);
    void disableFocusKeysSet(bool);
    void disableFocusKeysSet(const Scaleform::GFx::AS3::Value &, bool);
    bool disableFocusKeysGet();
    void disableFocusKeysGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> moveFocus(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool, unsigned long);
    void moveFocus(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> findFocus(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer *, bool, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool, unsigned long);
    void findFocus(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer *, bool, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool, unsigned long);
    void setFocus(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, unsigned long);
    void setFocus(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> getFocus(unsigned long);
    void getFocus(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &, unsigned long);
    unsigned long numFocusGroupsGet();
    void numFocusGroupsGet(unsigned long &);
    void setFocusGroupMask(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, unsigned long);
    void setFocusGroupMask(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, unsigned long);
    unsigned long getFocusGroupMask(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void getFocusGroupMask(unsigned long &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    bool setControllerFocusGroup(unsigned long, unsigned long);
    void setControllerFocusGroup(bool &, unsigned long, unsigned long);
    unsigned long getControllerFocusGroup(unsigned long);
    void getControllerFocusGroup(unsigned long &, unsigned long);
    unsigned long getControllerMaskByFocusGroup(unsigned long);
    void getControllerMaskByFocusGroup(unsigned long &, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> getModalClip(unsigned long);
    void getModalClip(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> &, unsigned long);
    void setModalClip(Scaleform::GFx::AS3::Instances::fl_display::Sprite *, unsigned long);
    void setModalClip(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::Sprite *, unsigned long);
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
