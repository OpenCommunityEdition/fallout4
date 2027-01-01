#pragma once

namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class GlobalSlotIndex; class RelativeIndex; class SlotIndex; class Traits; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AbsoluteIndex {
public:
    typedef Scaleform::GFx::AS3::AbsoluteIndex SelfType;
    AbsoluteIndex(Scaleform::GFx::AS3::GlobalSlotIndex);
    AbsoluteIndex(Scaleform::GFx::AS3::SlotIndex, const Scaleform::GFx::AS3::Traits &);
    AbsoluteIndex(Scaleform::GFx::AS3::RelativeIndex, const Scaleform::GFx::AS3::Traits &);
    AbsoluteIndex(__int64);
    Scaleform::GFx::AS3::AbsoluteIndex & operator=(const Scaleform::GFx::AS3::AbsoluteIndex &);
    bool operator<(unsigned __int64);
    bool operator<(const Scaleform::GFx::AS3::AbsoluteIndex &);
    bool operator>(unsigned __int64);
    bool operator>(const Scaleform::GFx::AS3::AbsoluteIndex &);
    void operator+=(__int64 value) { Index += value; }
    void operator+=(const Scaleform::GFx::AS3::AbsoluteIndex &);
    Scaleform::GFx::AS3::AbsoluteIndex operator+(const Scaleform::GFx::AS3::AbsoluteIndex &);
    Scaleform::GFx::AS3::AbsoluteIndex operator+(unsigned __int64);
    Scaleform::GFx::AS3::AbsoluteIndex operator++(int);
    Scaleform::GFx::AS3::AbsoluteIndex & operator++() {
        ++Index;
        return *this;
    }
    void operator-=(__int64);
    void operator-=(const Scaleform::GFx::AS3::AbsoluteIndex &);
    Scaleform::GFx::AS3::AbsoluteIndex operator-(const Scaleform::GFx::AS3::AbsoluteIndex &);
    Scaleform::GFx::AS3::AbsoluteIndex operator-(unsigned __int64);
    Scaleform::GFx::AS3::AbsoluteIndex operator--(int);
    Scaleform::GFx::AS3::AbsoluteIndex & operator--() {
        --Index;
        return *this;
    }
    unsigned long Get() const;
    __int64 GetRaw() const { return Index; }
    bool IsValid() const { return Index >= 0; }
protected:
    __int64 Index;  // 0x0
};

class RelativeIndex {
public:
    typedef Scaleform::GFx::AS3::RelativeIndex SelfType;
    RelativeIndex(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::AS3::Traits &);
    RelativeIndex(Scaleform::GFx::AS3::SlotIndex);
    RelativeIndex(__int64);
    Scaleform::GFx::AS3::RelativeIndex & operator=(const Scaleform::GFx::AS3::RelativeIndex &);
    void operator+=(const Scaleform::GFx::AS3::RelativeIndex &);
    bool operator<(unsigned __int64);
    bool operator<(const Scaleform::GFx::AS3::RelativeIndex &);
    Scaleform::GFx::AS3::RelativeIndex operator+(const Scaleform::GFx::AS3::RelativeIndex &);
    Scaleform::GFx::AS3::RelativeIndex operator+(unsigned __int64);
    Scaleform::GFx::AS3::RelativeIndex operator++(int);
    Scaleform::GFx::AS3::RelativeIndex & operator++();
    unsigned long Get() const;
    bool IsValid() const;
protected:
    __int64 Index;  // 0x0
};

class SlotIndex {
public:
    typedef Scaleform::GFx::AS3::SlotIndex SelfType;
    SlotIndex(Scaleform::GFx::AS3::GlobalSlotIndex, const Scaleform::GFx::AS3::Traits &);
    SlotIndex(Scaleform::GFx::AS3::RelativeIndex);
    SlotIndex(unsigned long);
    Scaleform::GFx::AS3::SlotIndex & operator=(const Scaleform::GFx::AS3::SlotIndex &);
    bool operator<(const Scaleform::GFx::AS3::SlotIndex &);
    bool operator<(unsigned long);
    bool operator>(const Scaleform::GFx::AS3::SlotIndex &);
    bool operator>(unsigned long);
    Scaleform::GFx::AS3::SlotIndex operator-(const Scaleform::GFx::AS3::SlotIndex &);
    Scaleform::GFx::AS3::SlotIndex operator-(unsigned long);
    Scaleform::GFx::AS3::SlotIndex operator+(const Scaleform::GFx::AS3::SlotIndex &);
    Scaleform::GFx::AS3::SlotIndex operator+(unsigned long);
    Scaleform::GFx::AS3::SlotIndex operator++(int);
    Scaleform::GFx::AS3::SlotIndex & operator++();
    void operator+=(const Scaleform::GFx::AS3::SlotIndex &);
    unsigned long Get() const { return Index; }
    bool IsValid() const { return Index > 0; }
protected:
    unsigned long Index;  // 0x0
};

class GlobalSlotIndex {
public:
    typedef Scaleform::GFx::AS3::GlobalSlotIndex SelfType;
    GlobalSlotIndex(Scaleform::GFx::AS3::AbsoluteIndex);
    GlobalSlotIndex(unsigned long);
    Scaleform::GFx::AS3::GlobalSlotIndex & operator=(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    bool operator<(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    bool operator<(unsigned long);
    bool operator>(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    bool operator>(unsigned long);
    Scaleform::GFx::AS3::GlobalSlotIndex operator-(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    Scaleform::GFx::AS3::GlobalSlotIndex operator-(unsigned long);
    Scaleform::GFx::AS3::GlobalSlotIndex operator--(int);
    Scaleform::GFx::AS3::GlobalSlotIndex & operator--();
    void operator-=(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    void operator-=(unsigned long);
    Scaleform::GFx::AS3::GlobalSlotIndex operator+(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    Scaleform::GFx::AS3::GlobalSlotIndex operator+(unsigned long);
    Scaleform::GFx::AS3::GlobalSlotIndex operator++(int);
    Scaleform::GFx::AS3::GlobalSlotIndex & operator++() {
        ++Index;
        return *this;
    }
    void operator+=(const Scaleform::GFx::AS3::GlobalSlotIndex &);
    void operator+=(unsigned long value) { Index += value; }
    unsigned long Get() const { return Index; }
    bool IsValid() const { return Index > 0; }
protected:
    unsigned long Index;  // 0x0
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
