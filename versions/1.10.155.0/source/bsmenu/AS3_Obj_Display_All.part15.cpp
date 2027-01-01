// @f4 0x14223d280
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
#include "f4_common.h"

class AS3Value_14223d290
{
public:
    AS3Value_14223d290() throw() : flags(0), bonus(0) {}
    ~AS3Value_14223d290() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            AS3_Value_ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }

    void AS3_Value_ReleaseInternal() throw();   // ReleaseInternal
    void AS3_Value_ReleaseWeakRef() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char AS3_fl_filters_BitmapFilterTI;   // target type info for the conversion

void AS3_Impl_CoerceInternal(void* vm, void* type, AS3Value_14223d290* result, const AS3Value_14223d290* source) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
namespace Instances { namespace fl_filters { class BitmapFilter; } }
typedef ::AS3Value_14223d290 Value;

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d290
template <>
void Convert<Instances::fl_filters::BitmapFilter*, Value>(VM& vm, Instances::fl_filters::BitmapFilter*& to, const Value& from)
{
    Value r;
    AS3_Impl_CoerceInternal(&vm, &AS3_fl_filters_BitmapFilterTI, &r, &from);
    to = (Instances::fl_filters::BitmapFilter*)r.object;
}

} } }
