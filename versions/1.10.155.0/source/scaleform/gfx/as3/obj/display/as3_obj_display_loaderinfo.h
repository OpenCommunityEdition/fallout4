#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loader.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class VMAppDomain; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class LoaderInfo; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class LoaderInfo; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class Loader; class LoaderInfo; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system { class ApplicationDomain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class LoaderInfo; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo LoaderInfoTI;
extern const Scaleform::GFx::AS3::ClassInfo LoaderInfoCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class LoaderInfo : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_actionScriptVersionGet,
        mid_applicationDomainGet,
        mid_bytesGet,
        mid_bytesLoadedGet,
        mid_bytesTotalGet,
        mid_childAllowsParentGet,
        mid_childSandboxBridgeGet,
        mid_childSandboxBridgeSet,
        mid_contentGet,
        mid_contentTypeGet,
        mid_frameRateGet,
        mid_heightGet,
        mid_loaderGet,
        mid_loaderURLGet,
        mid_parametersGet,
        mid_parentAllowsChildGet,
        mid_parentSandboxBridgeGet,
        mid_parentSandboxBridgeSet,
        mid_sameDomainGet,
        mid_sharedEventsGet,
        mid_swfVersionGet,
        mid_urlGet,
        mid_widthGet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::LoaderInfoTI; }
protected:
    LoaderInfo(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
public:
    void ExecuteProgressEvent(unsigned __int64, unsigned __int64);
    void ExecuteCompleteEvent();
    void ExecuteErrorEvent(const char *);
    void ExecuteOpenEvent();
    void ExecuteInitEvent(Scaleform::GFx::DisplayObject *);
    void SetLoader(Scaleform::GFx::AS3::Instances::fl_display::Loader * ploader) { pLoader.SetPtr(ploader); }
    void ResetContent() { Content = NULL; }
    void SetAppDomain(Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain *);
    void VerifyAppDomain();
    Scaleform::GFx::DisplayObject * GetContentDispObj() const { return Content ? Content->pDispObj : NULL; }
    void SetContent(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * pdisplayObject) { Content.SetPtr(pdisplayObject); }
    unsigned long actionScriptVersionGet();
    void actionScriptVersionGet(unsigned long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> applicationDomainGet();
    void applicationDomainGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> bytesGet();
    void bytesGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> &);
    unsigned long bytesLoadedGet();
    void bytesLoadedGet(unsigned long &);
    unsigned long bytesTotalGet();
    void bytesTotalGet(unsigned long &);
    bool childAllowsParentGet();
    void childAllowsParentGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> childSandboxBridgeGet();
    void childSandboxBridgeGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void childSandboxBridgeSet(const Scaleform::GFx::AS3::Value &);
    void childSandboxBridgeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> contentGet();
    void contentGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    Scaleform::GFx::ASString contentTypeGet();
    void contentTypeGet(Scaleform::GFx::ASString &);
    double frameRateGet();
    void frameRateGet(double &);
    long heightGet();
    void heightGet(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> loaderGet();
    void loaderGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> &);
    Scaleform::GFx::ASString loaderURLGet();
    void loaderURLGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> parametersGet();
    void parametersGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    bool parentAllowsChildGet();
    void parentAllowsChildGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> parentSandboxBridgeGet();
    void parentSandboxBridgeGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void parentSandboxBridgeSet(const Scaleform::GFx::AS3::Value &);
    void parentSandboxBridgeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    bool sameDomainGet();
    void sameDomainGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> sharedEventsGet();
    void sharedEventsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> &);
    unsigned long swfVersionGet();
    void swfVersionGet(unsigned long &);
    Scaleform::GFx::ASString urlGet();
    void urlGet(Scaleform::GFx::ASString &);
    long widthGet();
    void widthGet(long &);
protected:
    unsigned long BytesLoaded;  // 0x58
    unsigned long BytesTotal;  // 0x5c
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> Content;  // 0x60
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> pLoader;  // 0x68
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> AppDomain;  // 0x70
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class LoaderInfo : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo InstanceType;
    LoaderInfo(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[23];
    static const Scaleform::GFx::AS3::TypeInfo * tit[25];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class LoaderInfo : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo InstanceType;
    LoaderInfo(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
};

}  // namespace fl_display

}  // namespace ClassTraits

namespace Classes {

namespace fl_display {

class LoaderInfo : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_getLoaderInfoByDefinition,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_display::LoaderInfo;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::LoaderInfoTI; }
    LoaderInfo(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> getLoaderInfoByDefinition(const Scaleform::GFx::AS3::Value &);
    void getLoaderInfoByDefinition(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> &, const Scaleform::GFx::AS3::Value &);
};

}  // namespace fl_display

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
