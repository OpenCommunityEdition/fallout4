#include "f4_common.h"


// @f4 0x142148880
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::operator=
namespace f4m_142148890 {
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::operator=
// The ref-count base is not copied: RefCountImplCore declares an empty
// operator=, so the compiler-generated assignment of the derived class keeps
// the base's volatile RefCount and returns the destination.
// src: PC_PDB_2019 0x142148890

namespace Scaleform
{
    // RefCountImplCore holds the RefCount value shared by all ref-count
    // implementations. Its virtual destructor gives every ref-counted object
    // the vtable pointer that leads the copied block.
    class RefCountImplCore
    {
    protected:
        volatile int RefCount;

    public:
        // Reference counted objects start out with RefCount value of 1.
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(RefCountImplCore const&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        int GetRefCount() const { return RefCount; }

        // Direct delete calls on reference counted objects are not allowed
        // unless they come in internally from Release.
        static void checkInvalidDelete(RefCountImplCore*) {}

        // Base class ref-count content should not be copied.
        void operator=(RefCountImplCore const&) {}
    };

    // Thread-safe reference counting, the implementation used by default.
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // Adds the new/delete overrides with stat tracking to a ref-count
    // implementation; the base must be one of the RefCountImpl classes.
    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // The game links this instantiation, and with it the assignment operator
    // the compiler generates for it.
    typedef RefCountBaseStatImpl<RefCountImpl, 65>& (RefCountBaseStatImpl<RefCountImpl, 65>::*AssignRef)(
        RefCountBaseStatImpl<RefCountImpl, 65> const&);
    AssignRef s_assignRefCountBaseStat = &RefCountBaseStatImpl<RefCountImpl, 65>::operator=;
}
}   // namespace f4m_142148890
