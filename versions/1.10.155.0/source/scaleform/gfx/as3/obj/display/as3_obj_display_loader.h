#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h"

namespace Scaleform { template <class T> class Pickable; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmLoader; class Class; class NotifyLoadInitC; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class Loader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class Loader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class Loader; class LoaderInfo; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLRequest; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system { class LoaderContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class Loader; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo LoaderTI;
extern const Scaleform::GFx::AS3::ClassInfo LoaderCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class Loader : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer {
public:
    enum MethodID {
        mid_contentGet,
        mid_contentLoaderInfoGet,
        mid_close,
        mid_load,
        mid_loadBytes,
        mid_unload,
        mid_unloadAndStop,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::Loader SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Loader ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::LoaderTI; }
protected:
    Loader(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
public:
    virtual ~Loader();
    virtual void InitInstance(bool);
    virtual Scaleform::GFx::DisplayObject * CreateStageObject();
    Scaleform::GFx::AS3::AvmLoader * GetAvmLoader() const;
    Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo * GetContentLoaderInfo() const;
    void ExecuteProgressEvent(unsigned __int64, unsigned __int64);
    void ExecuteCompleteEvent();
    void QueueCompleteEvent();
    void QueueInitEvent(Scaleform::GFx::DisplayObject *, Scaleform::Ptr<Scaleform::GFx::AS3::NotifyLoadInitC>);
    void ExecuteErrorEvent(const char *);
    void ExecuteOpenEvent();
    void ExecuteInitEvent(Scaleform::GFx::DisplayObject *);
    void ResetContent();
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> contentGet();
    void contentGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> contentLoaderInfoGet();
    void contentLoaderInfoGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> &);
    void close();
    void close(const Scaleform::GFx::AS3::Value &);
    void load(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *);
    void load(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *);
    void loadBytes(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *);
    void loadBytes(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *);
    void unload();
    void unload(const Scaleform::GFx::AS3::Value &);
    void unloadAndStop(bool);
    void unloadAndStop(const Scaleform::GFx::AS3::Value &, bool);
protected:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> pContentLoaderInfo;  // 0x78
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class Loader : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::Loader InstanceType;
    Loader(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Loader> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[7];
    static const Scaleform::GFx::AS3::TypeInfo * tit[12];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[1];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class Loader : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObjectContainer {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::Loader InstanceType;
    Loader(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
