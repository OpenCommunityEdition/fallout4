#pragma once
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_types.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASString; class AvmButtonBase; class AvmInteractiveObjBase; class AvmSpriteBase; class AvmTextFieldBase; class DisplayList; class DisplayObjContainer; class DisplayObjectBase; class EventId; }}
namespace Scaleform { namespace GFx { namespace AS3 { template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace Render { template <class T> class Point; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmDisplayObjContainer : public Scaleform::GFx::AS3::AvmInteractiveObj, public Scaleform::GFx::AvmDisplayObjContainerBase {
public:
    virtual bool IsLevelMovie() const { return false; }
    virtual void ExecuteInitActionFrameTags(unsigned int) { }
    virtual void ExecuteFrame0Events() { }
    virtual void ExecuteFrameTags(unsigned int) { }
    AvmDisplayObjContainer(Scaleform::GFx::DisplayObjContainer * pdispObj) : AvmInteractiveObj(pdispObj) { }
    virtual ~AvmDisplayObjContainer();
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase() { return static_cast<AvmInteractiveObj *>(this); }
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase() { return 0; }
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase() { return 0; }
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase() { return 0; }
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase() { return this; }
    virtual void OnEventLoad() { AvmInteractiveObj::OnEventLoad(); }
    virtual void OnEventUnload() { AvmDisplayObj::OnEventUnload(); }
    virtual bool OnUnloading(bool mayRemove) { return AvmDisplayObj::OnUnloading(mayRemove); }
    virtual bool ActsAsButton() const { return false; }
    virtual void ForceShutdown() { AvmInteractiveObj::ForceShutdown(); }
    virtual unsigned int GetCursorType() const { return 0; }
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *) { }
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const { return false; }
    virtual bool OnEvent(const Scaleform::GFx::EventId & id) { return AvmInteractiveObj::OnEvent(id); }
    virtual void FillTabableArray(Scaleform::GFx::InteractiveObject::FillTabableParams *);
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const { return false; }
    virtual void CopyPhysicalProperties(const Scaleform::GFx::InteractiveObject *) { }
    virtual const char * GetAbsolutePath(Scaleform::String * ppath) const { return AvmDisplayObj::GetAbsolutePath(ppath); }
    virtual bool IsTabable() const {
        const InteractiveObject *pobj = static_cast<const InteractiveObject *>(pDispObj);
        if (!pobj->GetVisible())
            return false;
        if (pobj->IsTabEnabledFlagDefined())
            return pobj->IsTabEnabledFlagTrue();
        return pobj->GetTabIndex() > 0;
    }

    virtual void OnFocus(Scaleform::GFx::InteractiveObject::FocusEventType event, Scaleform::GFx::InteractiveObject * oldOrNewFocusCh, unsigned int controllerIdx, Scaleform::GFx::FocusMovedType fmt) {
        AvmInteractiveObj::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }

    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType) { }
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *) { return false; }
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) { return true; }
    virtual const char * GetDefaultASClassName() const { return "flash.display.DisplayObjectContainer"; }
    const Scaleform::GFx::DisplayObjContainer * GetDisplayObjContainer() const {
        return static_cast<const DisplayObjContainer *>(pDispObj);
    }

    Scaleform::GFx::DisplayObjContainer * GetDisplayObjContainer() { return static_cast<DisplayObjContainer *>(pDispObj); }
    const Scaleform::GFx::DisplayList & GetDisplayList() const { return GetDisplayObjContainer()->GetDisplayList(); }
    Scaleform::GFx::DisplayList & GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }
    unsigned int GetNumChildren() const { return GetDisplayObjContainer()->GetNumChildren(); }
    void AddChild(Scaleform::GFx::DisplayObjectBase *);
    void AddChildAt(Scaleform::GFx::DisplayObjectBase *, unsigned int);
    virtual Scaleform::GFx::InteractiveObject * FindInsertToPlayList(Scaleform::GFx::InteractiveObject *);
    Scaleform::GFx::DisplayObjectBase * RemoveChild(Scaleform::GFx::DisplayObjectBase *);
    Scaleform::GFx::DisplayObjectBase * RemoveChildAt(unsigned int);
    bool SetChildIndex(Scaleform::GFx::DisplayObjectBase *, unsigned int);
    virtual bool DetachChild(Scaleform::GFx::DisplayObjectBase *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> GetAS3ChildAt(unsigned int);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> GetAS3ChildByName(const Scaleform::GFx::ASString &);
    bool SwapChildren(Scaleform::GFx::DisplayObjectBase *, Scaleform::GFx::DisplayObjectBase *);
    bool SwapChildrenAt(unsigned int, unsigned int);
    virtual void PropagateEvent(const Scaleform::GFx::AS3::Instances::fl_events::Event &, bool);
    virtual bool GetObjectsUnderPoint(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Point<float> &) const;
};

inline AvmDisplayObjContainer *ToAvmDisplayObjContainer(DisplayObjContainer *obj) {
    return obj ? static_cast<AvmDisplayObjContainer *>(obj->GetAvmObjImpl()->ToAvmDispContainerBase()) : 0;
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
