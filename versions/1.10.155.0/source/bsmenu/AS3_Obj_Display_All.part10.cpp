#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <windows.h>

// @f4 0x14224a950
// Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle::~CapsStyle
namespace f4m_14224a960 {
// src: PC_PDB_2019 0x14224a960
// Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle::~CapsStyle

namespace Scaleform { namespace GFx { namespace AS3 {

class RefCountCollector;

template <int STAT>
class SPtr;

// Base of the garbage-collected AS3 objects: a virtual table, the collector
// link and the packed reference count. The release path is inline in the
// header, so the destructor of a class holding one of these carries it.
template <int STAT>
class RefCountBaseGC
{
public:
    typedef void (*GcOp)(RefCountCollector* collector, const RefCountBaseGC** child);
    enum { Mask_RefCount = 0x03FFFFF };

    template <int OTHER>
    friend class SPtr;

    virtual void ForEachChild_GC(RefCountCollector* collector, GcOp op) const = 0;

protected:
    virtual ~RefCountBaseGC() {}

private:
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        Decrement();
        ReleaseInternal();
    }

    unsigned Decrement() const
    {
        return --RefCount & Mask_RefCount;
    }

    void ReleaseInternal() const;

    void* pRCC;                     // 0x08: collector, two low bits carry the generation
    const RefCountBaseGC* pNext;    // 0x10
    const RefCountBaseGC* pPrev;    // 0x18
    mutable unsigned RefCount;      // 0x20: count in the low bits, flags above it
};

// A reference-counted AS3 object pointer. A pointer with the low bit set does
// not point at a collectable object; the bit is cleared when it is dropped.
template <int STAT>
class SPtr
{
public:
    typedef RefCountBaseGC<STAT> ObjType;

    ~SPtr() { Release(); }

private:
    void Release() const
    {
        if (!pObject)
            return;
        if ((uintptr_t)pObject & 1)
            pObject = (ObjType*)((uintptr_t)pObject - 1);
        else
            pObject->Release();
    }

    mutable ObjType* pObject;
};

// The rest of a traits object; a class-traits destructor never reads it, so
// only the size of this part matters here.
class Traits
{
public:
    virtual ~Traits();

private:
    uint64_t sharedState[24];   // 0xC0
};

namespace ClassTraits {

class Traits : public AS3::Traits
{
};

namespace fl {

class Object : public Traits
{
};

} // namespace fl
} // namespace ClassTraits

namespace ClassTraits { namespace fl_display {

// The class-traits object keeps a reference to the instance traits it was
// built with; it is the only member a destructor has to release.
class CapsStyle : public Scaleform::GFx::AS3::ClassTraits::fl::Object
{
    SPtr<328> ITraits;
};

} } // namespace ClassTraits::fl_display

// Constructing the class makes the compiler emit its destructor, the way the
// original translation unit did.
template <class T>
T* MakeClassTraitsInstance()
{
    return new T;
}

template Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle* MakeClassTraitsInstance<
    Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle>();

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_14224a960

// @f4 0x14224b6c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::SWFVersion::~SWFVersion
namespace f4m_14224b6d0 {
// src: PC_PDB_2019 0x14224b6d0
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// Scaleform::GFx::AS3::Traits::~Traits: the class-trait base destructor the
// destructor below chains to (the class trait base has no shared header yet).
extern void AS3_Traits_dtor(void* pThis);

// A reference-counted AVM2 object. The collector flags and the count share the
// 32-bit field at 0x20; the count occupies its low 22 bits.
template <unsigned Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    unsigned char reserved_00[0x20]; // 0x00: collector state
    mutable unsigned RefCount;       // 0x20
};

// A reference to an AVM2 object. The low bit of the stored pointer marks a
// reference that does not own the object.
class Ref
{
public:
    Ref() : pObject(0) {}

    ~Ref()
    {
        RefCountBaseGC<328>* p = pObject;
        if (p)
        {
            if (reinterpret_cast<uintptr_t>(p) & 1)
                pObject = reinterpret_cast<RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(p) - 1);
            else
                p->Release();
        }
    }

private:
    RefCountBaseGC<328>* pObject;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
namespace fl
{

// Base of the class traits of a package: its destructor is the trait base
// destroyer above.
class Traits
{
public:
    ~Traits() { AS3_Traits_dtor(this); }
};

// Base of every AVM2 class trait of a package.
class Object : public Traits
{
public:
    unsigned char reserved_00[0xc8]; // 0x00: class-trait bookkeeping
    Ref pClass;                      // 0xc8
};

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
namespace fl_display
{

class SWFVersion : public fl::Object
{
public:
    ~SWFVersion();
};

SWFVersion::~SWFVersion()
{
}

} // namespace fl_display
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14224b6d0
