#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_msgformat.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class MsgFormat; class SwitchFormatter; template <class T, class U, class V, class W, class X> class HashSet; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; }

namespace Scaleform {

class SwitchFormatter : public Scaleform::Formatter {
public:
    class ValueType {
    public:
        typedef int Type;
        ValueType(int);
        ValueType();
        int GetValue() const;
        void SetValue(int);
        operator int() const;
    private:
        int Value;  // 0x0
    };
    SwitchFormatter(Scaleform::MsgFormat &, const Scaleform::SwitchFormatter::ValueType &);
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual Scaleform::StringDataPtr GetResult() const;
    virtual unsigned __int64 GetSize() const;
private:
    Scaleform::SwitchFormatter & operator=(const Scaleform::SwitchFormatter &);
    int Value;  // 0x18
    Scaleform::Hash<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int>, Scaleform::AllocatorGH<int, 2>, Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >, Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >, Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >::NodeHashF, Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >::NodeAltHashF, Scaleform::AllocatorGH<int, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >, Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> >::NodeHashF> > > StringSet;  // 0x20
    Scaleform::StringDataPtr StrValue;  // 0x28
    Scaleform::StringDataPtr DefaultStrValue;  // 0x38
};

}  // namespace Scaleform
