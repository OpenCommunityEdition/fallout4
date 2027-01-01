#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/as3_obj_global.h"

namespace Scaleform { namespace GFx { namespace AS3 { class VM; class VMFile; struct MemberInfo; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class GlobalObjectScript; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace AOT {

struct NamespaceInfo {
    Scaleform::GFx::AS3::Abc::NamespaceKind GetKind() const;
    const char * GetNameURI() const;
    Scaleform::GFx::AS3::Abc::NamespaceKind Kind;  // 0x0
    const char * NameURI;  // 0x8
};

struct AOReg {
    unsigned long MBInd;  // 0x0
    const Scaleform::GFx::AS3::MemberInfo * MI;  // 0x8
    unsigned long MINum;  // 0x10
};

}  // namespace AOT

namespace InstanceTraits {

namespace fl {

class GlobalObjectAOT : public Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject {
public:
    GlobalObjectAOT(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMFile> &, const Scaleform::GFx::AS3::MemberInfo *, unsigned long);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::VMFile & GetFile() const;
private:
    Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript & operator=(const Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMFile> File;  // 0xf0
};

}  // namespace fl

}  // namespace InstanceTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
