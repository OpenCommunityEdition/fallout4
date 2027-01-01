#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/gfx/gfx_statictext.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class Sprite; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class TextSnapshot; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class TextSnapshot; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextSnapshot; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class TextSnapshot; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo TextSnapshotTI;
extern const Scaleform::GFx::AS3::ClassInfo TextSnapshotCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class TextSnapshot : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_charCountGet,
        mid_findText,
        mid_getSelected,
        mid_getSelectedText,
        mid_getText,
        mid_getTextRunInfo,
        mid_hitTestTextNearPos,
        mid_setSelectColor,
        mid_setSelected,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextSnapshot ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::TextSnapshotTI; }
protected:
    TextSnapshot(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void ProcessSnapshot(Scaleform::GFx::Sprite * psprite) { psprite->GetTextSnapshot(&SnapshotData); }
    Scaleform::GFx::StaticTextSnapshotData & GetSnapshotData() { return SnapshotData; }
    long charCountGet();
    void charCountGet(long &);
    long findText(long, const Scaleform::GFx::ASString &, bool);
    void findText(long &, long, const Scaleform::GFx::ASString &, bool);
    bool getSelected(long, long);
    void getSelected(bool &, long, long);
    Scaleform::GFx::ASString getSelectedText(bool);
    void getSelectedText(Scaleform::GFx::ASString &, bool);
    Scaleform::GFx::ASString getText(long, long, bool);
    void getText(Scaleform::GFx::ASString &, long, long, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> getTextRunInfo(long, long);
    void getTextRunInfo(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, long, long);
    double hitTestTextNearPos(double, double, double);
    void hitTestTextNearPos(double &, double, double, double);
    void setSelectColor(unsigned long);
    void setSelectColor(const Scaleform::GFx::AS3::Value &, unsigned long);
    void setSelected(long, long, bool);
    void setSelected(const Scaleform::GFx::AS3::Value &, long, long, bool);
protected:
    Scaleform::GFx::StaticTextSnapshotData SnapshotData;  // 0x40
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class TextSnapshot : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot InstanceType;
    TextSnapshot(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[9];
    static const Scaleform::GFx::AS3::TypeInfo * tit[27];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[2];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class TextSnapshot : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot InstanceType;
    TextSnapshot(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_text

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
