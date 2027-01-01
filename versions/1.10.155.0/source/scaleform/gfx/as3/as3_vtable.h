#pragma once
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayCC; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class Object; class Traits; class VMAbcFile; class VTable; class Value; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class VTable : public Scaleform::NewOverrideBase<331> {
public:
    typedef Scaleform::GFx::AS3::VTable SelfType;
    typedef Scaleform::GFx::AS3::RefCountCollector<328> Collector;
    typedef Scaleform::ArrayCC<Scaleform::GFx::ASString, 331, Scaleform::ArrayDefaultPolicy> NamesT;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Value, 331, Scaleform::ArrayDefaultPolicy> MethodsT;
    VTable(Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::VTable &);
    VTable(Scaleform::GFx::AS3::Traits &);
    void GetMethod(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Object &, bool) const;
    const Scaleform::GFx::AS3::Value & GetRaw(Scaleform::GFx::AS3::AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
    Scaleform::GFx::AS3::Value GetValue(Scaleform::GFx::AS3::AbsoluteIndex) const;
    Scaleform::GFx::AS3::Traits & GetTraits() const { return *pTraits; }
    Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
private:
    void SetMethod(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
    Scaleform::GFx::AS3::AbsoluteIndex AddMethod(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
    Scaleform::GFx::AS3::VTable & GetSelf();
    Scaleform::GFx::AS3::Traits * pTraits;  // 0x0
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Value, 331, Scaleform::ArrayDefaultPolicy> VTMethods;  // 0x8
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
