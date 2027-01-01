#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; class String; struct ArrayDefaultPolicy; struct MemAddressStub; template <class T, int U, class V> class ArrayDH; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASString; class AvmButtonBase; class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmSpriteBase; class AvmTextFieldBase; class CharacterDef; class DisplayObject; class DisplayObjectBase; class DrawingContext; class EventId; class InteractiveObject; class MovieDefImpl; class ResourceId; class ShapeBaseCharacterDef; }}
namespace Scaleform { namespace GFx { namespace AS3 { class ASVM; class AvmInteractiveObj; class MovieRoot; class ShapeObject; class Stage; class VMAppDomain; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace Render { class TreeNode; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmDisplayObj : public Scaleform::NewOverrideBase<323>, public Scaleform::GFx::AvmDisplayObjBase {
public:
    enum AS3ObjPtrType {
        Raw,
        Collectible,
    };
private:
    virtual void Bind(Scaleform::GFx::DisplayObject *);
public:
    virtual void OnRemoved(bool);
    virtual unsigned int CreateASInstance(bool);
    virtual const char * GetDefaultASClassName() const;
    virtual Scaleform::String & GetASClassName(Scaleform::String *) const;
    virtual void ForceShutdown();
    virtual void PropagateEvent(const Scaleform::GFx::AS3::Instances::fl_events::Event &, bool);
    virtual void OnAdded(bool);
    virtual bool GetObjectsUnderPoint(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Point<float> &) const;
    virtual bool DetachChild(Scaleform::GFx::DisplayObjectBase *);
private:
    void SetAS3ObjRaw(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void SetAS3ObjCollectible(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
public:
    AvmDisplayObj(Scaleform::GFx::DisplayObject *);
    virtual ~AvmDisplayObj();
    virtual Scaleform::GFx::AvmInteractiveObjBase * ToAvmInteractiveObjBase();
    virtual Scaleform::GFx::AvmSpriteBase * ToAvmSpriteBase();
    virtual Scaleform::GFx::AvmButtonBase * ToAvmButttonBase();
    virtual Scaleform::GFx::AvmTextFieldBase * ToAvmTextFieldBase();
    virtual Scaleform::GFx::AvmDisplayObjContainerBase * ToAvmDispContainerBase();
    virtual const char * GetAbsolutePath(Scaleform::String *) const;
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const;
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
    Scaleform::GFx::DisplayObject * GetDispObj() const;
    Scaleform::GFx::AS3::MovieRoot * GetAS3Root() const;
    Scaleform::MemoryHeap * GetHeap() const;
    Scaleform::GFx::InteractiveObject * GetParent() const;
    Scaleform::GFx::AS3::AvmInteractiveObj * GetAvmParent() const;
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * GetAS3Parent() const;
    Scaleform::GFx::ASString GetName() const;
    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * GetAS3Obj() const;
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * GetAS3ObjSafe() const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> * GetCollectibleAS3Ptr();
    void SetAS3Obj(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void SwitchAS3ObjPtrType(Scaleform::GFx::AS3::AvmDisplayObj::AS3ObjPtrType);
    bool HasAS3Obj() const;
    Scaleform::GFx::AS3::ASVM * GetAVM();
    void ReleaseAS3Obj();
    void OnDetachFromTimeline();
    void AssignAS3Obj(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::DisplayObject * GetRoot();
    Scaleform::GFx::AS3::Stage * GetStage();
    bool IsStageAccessible() const;
    void FireEvent(const Scaleform::GFx::EventId &);
    void InitClassName(const char *);
    bool HasClassName() const;
    const char * GetClassNameA() const;
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const;
    void SetAppDomain(Scaleform::GFx::AS3::VMAppDomain &);
    bool DoesAbcBelongTo(Scaleform::GFx::MovieDefImpl *);
    void SetFirstFrameCalledFlag(bool);
    bool IsFirstFrameCalledFlagSet() const;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *);
    static void operator delete(void *, void *);
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> pAS3CollectiblePtr;  // 0x8
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * pAS3RawPtr;  // 0x10
protected:
    Scaleform::GFx::DisplayObject * pDispObj;  // 0x18
    const char * pClassName;  // 0x20
    Scaleform::GFx::AS3::VMAppDomain * AppDomain;  // 0x28
    unsigned char Flags;  // 0x30
};

class ShapeObject : public Scaleform::GFx::DisplayObject, public Scaleform::GFx::AS3::AvmDisplayObj {
    Scaleform::GFx::AS3::ShapeObject * GetThis();
public:
    ShapeObject(Scaleform::GFx::CharacterDef *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~ShapeObject();
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const;
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    virtual Scaleform::GFx::DrawingContext * GetDrawingContext();
    virtual Scaleform::Ptr<Scaleform::Render::TreeNode> CreateRenderNode(Scaleform::Render::ContextImpl::Context &) const;
    virtual const char * GetDefaultASClassName() const;
    Scaleform::GFx::InteractiveObject * GetParent() const;
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
private:
    Scaleform::Ptr<Scaleform::GFx::ShapeBaseCharacterDef> pDef;  // 0xc8
    Scaleform::Ptr<Scaleform::GFx::DrawingContext> pDrawing;  // 0xd0
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
