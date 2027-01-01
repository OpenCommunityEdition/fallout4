#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class SystemEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class SystemEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo SystemExTI;
extern const Scaleform::GFx::AS3::ClassInfo SystemExCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class SystemEx : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    SystemEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
    static const Scaleform::GFx::AS3::ThunkInfo ti[8];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[3];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class SystemEx : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_actionVerboseSet,
        mid_actionVerboseGet,
        mid_setBackgroundAlpha,
        mid_getStackTrace,
        mid_getCodeFileName,
        mid_getCodeFileNames,
        mid_describeType,
        mid_printObjectsReport,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::SystemExTI; }
    SystemEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx & GetSelf();
public:
    void actionVerboseSet(bool);
    void actionVerboseSet(const Scaleform::GFx::AS3::Value &, bool);
    bool actionVerboseGet();
    void actionVerboseGet(bool &);
    void setBackgroundAlpha(double);
    void setBackgroundAlpha(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::ASString getStackTrace();
    void getStackTrace(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getCodeFileName();
    void getCodeFileName(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> getCodeFileNames();
    void getCodeFileNames(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::ASString describeType(const Scaleform::GFx::AS3::Value &);
    void describeType(Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    void printObjectsReport(bool, unsigned long, const Scaleform::GFx::ASString &);
    void printObjectsReport(const Scaleform::GFx::AS3::Value &, bool, unsigned long, const Scaleform::GFx::ASString &);
    const unsigned long REPORT_SHORT_FILENAMES;  // 0x50
    const unsigned long REPORT_NO_CIRCULAR_REFERENCES;  // 0x54
    const unsigned long REPORT_SUPPRESS_OVERALL_STATS;  // 0x58
    const unsigned long REPORT_ONLY_ANON_OBJ_ADDRESSES;  // 0x5c
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
