#pragma once

class BSFixedString;

template <class T, class U>
class BGSTypedItem : public U {
public:
    virtual const BSFixedString & QType() const;
    static const BSFixedString & QTypeS();
    static void InitSDM(const BSFixedString & DataTypeName);
protected:
    static BSFixedString TypeName;
};
