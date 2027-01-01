#pragma once
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_hash.h"

namespace Scaleform { template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U> struct AllocatorLH; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class CheckResult; class Class; class GlobalSlotIndex; class Multiname; class PropRef; class VM; class Value; struct ClassInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils { class Dictionary; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils { class Dictionary; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class Dictionary; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils { class Dictionary; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_utils {

extern const Scaleform::GFx::AS3::TypeInfo DictionaryTI;
extern const Scaleform::GFx::AS3::ClassInfo DictionaryCI;

}  // namespace fl_utils

namespace Instances {

namespace fl_utils {

class Dictionary : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Dictionary SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_utils::Dictionary ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_utils::DictionaryTI; }
protected:
    Dictionary(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual ~Dictionary();
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual void GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual void AddDynamicSlotValuePair(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::Attribute);
    virtual Scaleform::GFx::AS3::PropRef FindDynamicSlot(const Scaleform::GFx::AS3::Multiname &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
protected:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Value, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>::NodeHashF> >::Iterator FindKey(const Scaleform::GFx::AS3::Multiname &) const;
private:
    bool WeakKeys;  // 0x40
    Scaleform::HashLH<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor, 2, Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>::NodeHashF> > ValueH;  // 0x48
};

}  // namespace fl_utils

}  // namespace Instances

namespace InstanceTraits {

namespace fl_utils {

class Dictionary : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Dictionary InstanceType;
    Dictionary(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_utils

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_utils {

class Dictionary : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Dictionary InstanceType;
    Dictionary(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_utils

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
