#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class IMECandidateListStyle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class IMECandidateListStyle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class IMECandidateListStyle; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class IMECandidateListStyle; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo IMECandidateListStyleTI;
extern const Scaleform::GFx::AS3::ClassInfo IMECandidateListStyleCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class IMECandidateListStyle : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMECandidateListStyle ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::IMECandidateListStyleTI; }
protected:
    IMECandidateListStyle(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void set_textColor(long value) { textColor = value; }
    void set_selectedTextColor(long value) { selectedTextColor = value; }
    void set_fontSize(long value) { fontSize = value; }
    void set_backgroundColor(long value) { backgroundColor = value; }
    void set_selectedBackgroundColor(long value) { selectedBackgroundColor = value; }
    void set_indexBackgroundColor(long value) { indexBackgroundColor = value; }
    void set_selectedIndexBackgroundColor(long value) { selectedIndexBackgroundColor = value; }
    void set_readingWindowTextColor(long value) { readingWindowTextColor = value; }
    void set_readinwWindowBackgroundColor(long value) { readingWindowBackgroundColor = value; }
    void set_readingWindowFontSize(long value) { readingWindowFontSize = value; }
    long textColor;  // 0x40
    long selectedTextColor;  // 0x44
    long fontSize;  // 0x48
    long backgroundColor;  // 0x4c
    long selectedBackgroundColor;  // 0x50
    long indexBackgroundColor;  // 0x54
    long selectedIndexBackgroundColor;  // 0x58
    long readingWindowTextColor;  // 0x5c
    long readingWindowBackgroundColor;  // 0x60
    long readingWindowFontSize;  // 0x64
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class IMECandidateListStyle : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle InstanceType;
    IMECandidateListStyle(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[10];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class IMECandidateListStyle : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle InstanceType;
    IMECandidateListStyle(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_gfx

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
