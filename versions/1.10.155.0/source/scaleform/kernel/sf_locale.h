#pragma once
#include "scaleform/kernel/sf_string.h"

namespace Scaleform {

class Locale {
public:
    Locale();
    const Scaleform::String & GetEnglishName() const;
    const Scaleform::String & GetNativeName() const;
    const Scaleform::String & GetGrouping() const;
    unsigned long GetGroupSeparator() const;
    unsigned long GetDecimalSeparator() const;
    unsigned long GetPositiveSign() const { return PositiveSign; }
    unsigned long GetNegativeSign() const { return NegativeSign; }
    unsigned long GetExponentialSign() const;
protected:
    void SetEnglishName(const Scaleform::String &);
    void SetNativeName(const Scaleform::String &);
    void SetGrouping(const Scaleform::String &);
    void SetGroupSeparator(unsigned long);
    void SetDecimalSeparator(unsigned long);
    void SetPositiveSign(unsigned long);
    void SetNegativeSign(unsigned long);
    void SetExponentialSign(unsigned long);
private:
    Scaleform::String EnglishName;  // 0x0
    Scaleform::String NativeName;  // 0x8
    Scaleform::String Grouping;  // 0x10
    unsigned long GroupSeparator;  // 0x18
    unsigned long DecimalSeparator;  // 0x1c
    unsigned long PositiveSign;  // 0x20
    unsigned long NegativeSign;  // 0x24
    unsigned long ExponentialSign;  // 0x28
};

}  // namespace Scaleform
