#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class NamespaceInstanceFactory; class Value; struct NamespaceKey; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Namespace; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

struct NamespaceKey {
    NamespaceKey(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &);
    NamespaceKey(const Scaleform::GFx::AS3::NamespaceKey &);
    Scaleform::GFx::AS3::Abc::NamespaceKind Kind;  // 0x0
    Scaleform::GFx::ASString URI;  // 0x8
};

class NamespaceInstanceFactory : public Scaleform::RefCountBase<Scaleform::GFx::AS3::NamespaceInstanceFactory, 336> {
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Namespace;

public:
    class NamespaceHashFunc {
    public:
        unsigned __int64 operator()(const Scaleform::GFx::AS3::NamespaceKey &) const;
        unsigned __int64 operator()(const Scaleform::GFx::AS3::Instances::fl::Namespace * const &) const;
        static unsigned __int64 GetCachedHash(const Scaleform::GFx::AS3::Instances::fl::Namespace *&);
        static void SetCachedHash(Scaleform::GFx::AS3::Instances::fl::Namespace *&, unsigned __int64);
        static const Scaleform::GFx::AS3::Instances::fl::Namespace *& GetValue(const Scaleform::GFx::AS3::Instances::fl::Namespace *&);
        static Scaleform::GFx::AS3::Instances::fl::Namespace *& GetValue(Scaleform::GFx::AS3::Instances::fl::Namespace *&);
    };
    typedef Scaleform::HashSetUncachedLH<Scaleform::GFx::AS3::Instances::fl::Namespace *, Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc, Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc, 2> NamespacePtrHashType;
    NamespaceInstanceFactory(Scaleform::GFx::AS3::InstanceTraits::fl::Namespace *);
    virtual ~NamespaceInstanceFactory();
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    void AddNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void RemoveNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
private:
    void onNamespaceTraitsDestroy();
    Scaleform::HashSetUncachedLH<Scaleform::GFx::AS3::Instances::fl::Namespace *, Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc, Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc, 2> NamespaceSet;  // 0x10
    Scaleform::GFx::AS3::InstanceTraits::fl::Namespace * pNamespaceInstanceTraits;  // 0x18
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
