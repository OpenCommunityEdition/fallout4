#pragma once
#include "bssystem/bsfixedstring.h"

template <class T, class Base>
class BGSTypedItem : public Base {
public:
    virtual const BSFixedString &QType() const { return TypeName; }
    static const BSFixedString &QTypeS() { return TypeName; }
    static void InitSDM(const BSFixedString &DataTypeName) { TypeName = DataTypeName; }
protected:
    static BSFixedString TypeName;
};

template <class T, class Base>
BSFixedString BGSTypedItem<T, Base>::TypeName;
