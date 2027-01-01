#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_stackmempool.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class BoolFormatter; class DoubleFormatter; class FmtResource; class Formatter; class Locale; class LocaleProvider; class LongFormatter; class MsgFormat; class ResouceProvider; class ResourceFormatter; class StrFormatter; class String; class StringBuffer; class StringDataPtr; struct ArrayDefaultPolicy; struct MemPoolImmediateFree; template <class T, int U, class V> class ArrayPOD; }

namespace Scaleform {

class FmtResource {
public:
    struct TAttrs {
        TAttrs() : Num(0), Attrs(0) {}
        unsigned int Num;  // 0x0
        unsigned __int64 * Attrs;  // 0x8
    };
    virtual ~FmtResource() {}
    virtual unsigned int Reflect(const Scaleform::FmtResource::TAttrs *&) const;
};

class Formatter : public Scaleform::FmtResource {
public:
    enum requirement_t {
        rtNone,
        rtPrevStr,
        rtPrevStrSS,
        rtNextStr = 4,
        rtParent = 8,
    };
    enum ParentRef {
        prNone,
        prPrev,
        prNext,
        prPos,
    };
    typedef unsigned char requirements_t;
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert() = 0;
    virtual Scaleform::StringDataPtr GetResult() const = 0;
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned char GetRequirements() const;
    virtual void SetPrevStr(const Scaleform::StringDataPtr &);
    virtual Scaleform::StringDataPtr GetPrevStr() const;
    virtual void SetNextStr(const Scaleform::StringDataPtr &);
    virtual Scaleform::StringDataPtr GetNextStr() const;
    virtual Scaleform::Formatter::ParentRef GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const Scaleform::FmtResource &);
protected:
    virtual void SetParentRef(Scaleform::Formatter::ParentRef);
    virtual void SetParentPos(unsigned char);
public:
    Formatter(Scaleform::MsgFormat &arMsgFormat) : pParentFmt(&arMsgFormat), IsConverted(false) {}
    Formatter() : pParentFmt(0), IsConverted(false) {}
    virtual ~Formatter();
    bool Converted() const { return IsConverted; }
protected:
    bool HasParent() const { return pParentFmt != 0; }
    const Scaleform::MsgFormat & GetParent() const;
    Scaleform::MsgFormat & GetParent() { return *pParentFmt; }
    void SetConverted(bool abValue) { IsConverted = abValue; }
private:
    Scaleform::Formatter & operator=(const Scaleform::Formatter &);
    Scaleform::MsgFormat * pParentFmt;  // 0x8
    bool IsConverted;  // 0x10
};

class StrFormatter : public Scaleform::Formatter {
public:
    StrFormatter(Scaleform::MsgFormat &, const Scaleform::String &);
    StrFormatter(Scaleform::MsgFormat &, const Scaleform::StringDataPtr &);
    StrFormatter(Scaleform::MsgFormat &, const char *);
    StrFormatter(const Scaleform::String &);
    StrFormatter(const Scaleform::StringDataPtr &);
    StrFormatter(const char *);
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual Scaleform::StringDataPtr GetResult() const;
    virtual unsigned __int64 GetSize() const;
private:
    Scaleform::StrFormatter & operator=(const Scaleform::StrFormatter &);
    const Scaleform::StringDataPtr Value;  // 0x18
};

class BoolFormatter : public Scaleform::Formatter {
public:
    BoolFormatter(Scaleform::MsgFormat &, bool);
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual Scaleform::StringDataPtr GetResult() const;
    virtual unsigned __int64 GetSize() const;
private:
    Scaleform::BoolFormatter & operator=(const Scaleform::BoolFormatter &);
    bool Value : 1;  // 0x18
    bool SwitchStmt : 1;  // 0x18
    Scaleform::StringDataPtr result;  // 0x20
};

class NumericBase {
public:
    NumericBase();
    char * ToCStr() const { return ValueStr; }
    void SetPrecision(unsigned int auiValue) { Precision = auiValue; }
    void SetWidth(unsigned int auiValue) { Width = auiValue; }
    void SetShowSign(bool abValue) { ShowSign = abValue; }
    void SetPrefixChar(char acValue) { PrefixChar = acValue; }
    void SetSeparatorChar(char acValue) { SeparatorChar = acValue; }
    void SetBigLetters(bool abValue) { BigLetters = abValue; }
    void SetBlankPrefix(bool);
    void SetAlignLeft(bool abValue) { AlignLeft = abValue; }
    void SetSharpSign(bool abValue) { SharpSign = abValue; }
protected:
    void ReadPrintFormat(Scaleform::StringDataPtr);
    void ReadWidth(Scaleform::StringDataPtr);
    void ULongLong2String(char *, unsigned __int64, bool, unsigned int);
    void ULong2String(char *, unsigned long, bool, unsigned int);
    unsigned int Precision : 5;  // 0x0
    unsigned int Width : 5;  // 0x0
    char PrefixChar : 7;  // 0x4
    char SeparatorChar : 7;  // 0x5
    bool ShowSign : 1;  // 0x5
    bool BigLetters : 1;  // 0x6
    bool BlankPrefix : 1;  // 0x6
    bool AlignLeft : 1;  // 0x6
    bool SharpSign : 1;  // 0x6
    char * ValueStr;  // 0x8
};

class LongFormatter : public Scaleform::Formatter, public Scaleform::NumericBase, public Scaleform::String::InitStruct {
public:
    LongFormatter(Scaleform::MsgFormat &, unsigned __int64);
    LongFormatter(Scaleform::MsgFormat &, __int64);
    LongFormatter(Scaleform::MsgFormat &, unsigned long);
    LongFormatter(Scaleform::MsgFormat &, long);
    LongFormatter(Scaleform::MsgFormat &, unsigned int);
    LongFormatter(Scaleform::MsgFormat &, int);
    LongFormatter(unsigned __int64);
    LongFormatter(__int64);
    LongFormatter(unsigned long);
    LongFormatter(long);
    LongFormatter(unsigned int);
    LongFormatter(int);
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual Scaleform::StringDataPtr GetResult() const;
    virtual unsigned __int64 GetSize() const;
    virtual void InitString(char *, unsigned __int64) const;
    Scaleform::LongFormatter & SetPrecision(unsigned int);
    Scaleform::LongFormatter & SetWidth(unsigned int);
    Scaleform::LongFormatter & SetShowSign(bool);
    Scaleform::LongFormatter &SetBase(unsigned int auiValue) {
        Base = auiValue;
        return *this;
    }
    Scaleform::LongFormatter & SetPrefixChar(char);
    Scaleform::LongFormatter &SetSeparatorChar(char acValue) {
        SeparatorChar = acValue;
        return *this;
    }
    Scaleform::LongFormatter &SetBigLetters(bool abValue) {
        BigLetters = abValue;
        return *this;
    }
private:
    void AppendSignCharLeft(bool);
    Scaleform::LongFormatter & operator=(const Scaleform::LongFormatter &);
    unsigned __int64 GetSizeInternal() const;
    unsigned int Base : 5;  // 0x30
    const bool SignedValue : 1;  // 0x34
    bool IsLongLong : 1;  // 0x34
    const __int64 Value;  // 0x38
    char Buff[29];  // 0x40
};

class DoubleFormatter : public Scaleform::Formatter, public Scaleform::NumericBase, public Scaleform::String::InitStruct {
public:
    enum PresentationType {
        FmtDecimal,
        FmtScientific,
        FmtSignificant,
    };
    DoubleFormatter(Scaleform::MsgFormat &, double);
    DoubleFormatter(double);
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual Scaleform::StringDataPtr GetResult() const;
    virtual unsigned __int64 GetSize() const;
    virtual void InitString(char *, unsigned __int64) const;
    Scaleform::DoubleFormatter &SetType(Scaleform::DoubleFormatter::PresentationType aePresentationType) {
        Type = aePresentationType;
        return *this;
    }
    Scaleform::DoubleFormatter &SetPrecision(unsigned int auiValue) {
        Precision = auiValue;
        return *this;
    }
    Scaleform::DoubleFormatter & SetWidth(unsigned int);
    Scaleform::DoubleFormatter & SetShowSign(bool);
    Scaleform::DoubleFormatter & SetPrefixChar(char);
    Scaleform::DoubleFormatter &SetSeparatorChar(char acValue) {
        SeparatorChar = acValue;
        return *this;
    }
    Scaleform::DoubleFormatter &SetBigLetters(bool abValue) {
        BigLetters = abValue;
        return *this;
    }
    Scaleform::DoubleFormatter & SetAlignLeft(bool);
private:
    Scaleform::DoubleFormatter & operator=(const Scaleform::DoubleFormatter &);
    void AppendSignCharLeft(bool, bool);
    unsigned __int64 GetSizeInternal() const;
    Scaleform::DoubleFormatter::PresentationType Type;  // 0x30
    const double Value;  // 0x38
    unsigned __int64 Len;  // 0x40
    char Buff[348];  // 0x48
};

class ResourceFormatter : public Scaleform::Formatter {
public:
    class ValueType {
    public:
        union ResourceType {
            union {
                const char * RStr;  // 0x0
                unsigned __int64 RLong;  // 0x0
            };
        };
        ValueType(const char *, const Scaleform::ResouceProvider &);
        ValueType(const char *);
        ValueType(int, const Scaleform::ResouceProvider &);
        ValueType(int);
        ValueType(unsigned __int64, const Scaleform::ResouceProvider &);
        ValueType(unsigned __int64);
        bool IsStrResource() const;
        const char * GetStrResource() const;
        unsigned __int64 GetLongResource() const;
        const Scaleform::ResouceProvider * GetResouceProvider() const { return RC_Provider; }
        void SetResouceProvider(const Scaleform::ResouceProvider *);
    private:
        Scaleform::ResourceFormatter::ValueType & operator=(const Scaleform::ResourceFormatter::ValueType &);
        Scaleform::ResourceFormatter::ValueType::ResourceType Resource;  // 0x0
        const bool IsString;  // 0x8
        const Scaleform::ResouceProvider * RC_Provider;  // 0x10
    };
    ResourceFormatter(Scaleform::MsgFormat &, const Scaleform::ResourceFormatter::ValueType &);
    virtual ~ResourceFormatter();
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual Scaleform::StringDataPtr GetResult() const;
    virtual unsigned __int64 GetSize() const;
private:
    Scaleform::StringDataPtr MakeString(const Scaleform::FmtResource::TAttrs &) const;
    Scaleform::ResourceFormatter & operator=(const Scaleform::ResourceFormatter &);
    const Scaleform::ResourceFormatter::ValueType Value;  // 0x18
    const Scaleform::ResouceProvider * pRP;  // 0x30
    Scaleform::StringDataPtr Result;  // 0x38
};

class ResouceProvider : public Scaleform::NewOverrideBase<2> {
public:
    virtual ~ResouceProvider();
    virtual unsigned int Reflect(const Scaleform::ResourceFormatter::ValueType &, const Scaleform::FmtResource::TAttrs **) const = 0;
    virtual Scaleform::StringDataPtr MakeString(const Scaleform::ResourceFormatter::ValueType &, const Scaleform::FmtResource::TAttrs &) const = 0;
    ResouceProvider(const Scaleform::ResouceProvider *);
protected:
    const Scaleform::ResouceProvider * GetNext() const;
private:
    const Scaleform::ResouceProvider * nextRP;  // 0x8
};

class FormatterFactory {
public:
    struct Args {
        Args(Scaleform::MsgFormat &arMsgFormat, const Scaleform::StringDataPtr &arStringDataPtr, const Scaleform::ResourceFormatter::ValueType &arValueType) :
            Fmt(arMsgFormat),
            Name(arStringDataPtr),
            Value(arValueType) {
        }
    private:
        Scaleform::FormatterFactory::Args & operator=(const Scaleform::FormatterFactory::Args &);
    public:
        Scaleform::MsgFormat & Fmt;  // 0x0
        const Scaleform::StringDataPtr & Name;  // 0x8
        const Scaleform::ResourceFormatter::ValueType & Value;  // 0x10
    };
    virtual ~FormatterFactory();
    virtual Scaleform::Formatter * MakeFormatter(const Scaleform::FormatterFactory::Args &) const = 0;
};

class LocaleProvider : public Scaleform::FormatterFactory {
public:
    virtual const Scaleform::Locale & GetLocale() const = 0;
    virtual Scaleform::ResouceProvider * GetDefaultRCProvider() const = 0;
    virtual ~LocaleProvider();
};

// The formatter for arguments of a type.
template <typename T>
struct FormatterType {
    typedef LongFormatter Result;
};
template <>
struct FormatterType<bool> {
    typedef BoolFormatter Result;
};
template <>
struct FormatterType<float> {
    typedef DoubleFormatter Result;
};
template <>
struct FormatterType<double> {
    typedef DoubleFormatter Result;
};
template <>
struct FormatterType<const char *> {
    typedef StrFormatter Result;
};
template <>
struct FormatterType<char *> {
    typedef StrFormatter Result;
};
template <>
struct FormatterType<StringDataPtr> {
    typedef StrFormatter Result;
};
template <>
struct FormatterType<String> {
    typedef StrFormatter Result;
};
template <>
struct FormatterType<StringLH> {
    typedef StrFormatter Result;
};
template <>
struct FormatterType<StringDH> {
    typedef StrFormatter Result;
};

class MsgFormat : private Scaleform::String::InitStruct {
public:
    enum ERecType {
        eStrType,
        eParamStrType,
        eFmtType,
    };
    class Sink {
    public:
        enum DataType {
            tStr,
            tStrBuffer,
            tDataPtr,
        };
        struct StrDataType {
            const char * pStr;  // 0x0
            unsigned __int64 Size;  // 0x8
        };
        union SinkDataType {
            SinkDataType(const Scaleform::StringDataPtr &);
            SinkDataType(Scaleform::StringBuffer &);
            SinkDataType(Scaleform::String &arString) : pStr(&arString) {}
            union {
                Scaleform::String * pStr;  // 0x0
                Scaleform::StringBuffer * pStrBuffer;  // 0x0
                Scaleform::MsgFormat::Sink::StrDataType DataPtr;  // 0x0
            };
        };
        Sink(const Scaleform::StringDataPtr &);
        Sink(Scaleform::StringBuffer &);
        Sink(Scaleform::String &);
    private:
        Scaleform::MsgFormat::Sink::DataType Type;  // 0x0
        Scaleform::MsgFormat::Sink::SinkDataType SinkData;  // 0x8
    };
    struct str_ptr {
        const char * Str;  // 0x0
        unsigned char Len;  // 0x8
        unsigned char ArgNum;  // 0x9
    };
    struct fmt_ptr {
        Scaleform::Formatter * Formatter;  // 0x0
        bool Allocated;  // 0x8
    };
    union fmt_value {
        union {
            Scaleform::MsgFormat::str_ptr String;  // 0x0
            Scaleform::MsgFormat::fmt_ptr Formatter;  // 0x0
        };
    };
    class fmt_record {
    public:
        fmt_record(Scaleform::MsgFormat::ERecType aeERecType, const Scaleform::MsgFormat::fmt_value &arFmt_value) :
            RecType(aeERecType) {
            RecValue.Formatter = arFmt_value.Formatter;
        }
        Scaleform::MsgFormat::ERecType GetType() const { return RecType; }
        const Scaleform::MsgFormat::fmt_value & GetValue() const { return RecValue; }
    private:
        Scaleform::MsgFormat::ERecType RecType;  // 0x0
        Scaleform::MsgFormat::fmt_value RecValue;  // 0x8
    };
    // An array whose first SS elements are in the object.
    template <class T, int SS, class D = ArrayPOD<T> >
    class StackArray {
    public:
        typedef T ValueType;

        StackArray() : Size(0) { }

        UPInt GetSize() const { return Size; }

        void PushBack(const ValueType &val) {
            if (Size < SS)
                reinterpret_cast<ValueType *>(StaticArray)[Size] = val;
            else
                DynamicArray.PushBack(val);
            ++Size;
        }

        ValueType &operator[](UPInt index) {
            if (index < SS)
                return reinterpret_cast<ValueType *>(StaticArray)[index];
            return DynamicArray[index - SS];
        }
        const ValueType &operator[](UPInt index) const {
            if (index < SS)
                return reinterpret_cast<const ValueType *>(StaticArray)[index];
            return DynamicArray[index - SS];
        }

    private:
        UPInt Size;
        D DynamicArray;
        char StaticArray[sizeof(ValueType) * SS];
    };

    typedef unsigned char ArgNumType;
    typedef Scaleform::StackMemPool<512, 8, Scaleform::MemPoolImmediateFree> MemoryPoolType;
    typedef Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record, 16, Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record, 2, Scaleform::ArrayDefaultPolicy> > DataType;
    MsgFormat(const Scaleform::MsgFormat::Sink &, const Scaleform::LocaleProvider &);
    MsgFormat(const Scaleform::MsgFormat::Sink &);
    virtual ~MsgFormat();
    void Parse(const char *);
    void FormatF(const Scaleform::StringDataPtr &, char *);
    bool ReplaceFormatter(Scaleform::Formatter *, Scaleform::Formatter *, bool);
    unsigned char GetFirstArgNum() const { return FirstArgNum; }
    void SetFirstArgNum(unsigned char aucValue) { FirstArgNum = aucValue; }
    const Scaleform::LocaleProvider * GetLocaleProvider() const { return pLocaleProvider; }
    Scaleform::StackMemPool<512, 8, Scaleform::MemPoolImmediateFree> & GetMemoryPool() { return MemPool; }
    unsigned __int64 GetStrSize() const { return StrSize; }
    unsigned char GetEscapeChar() const { return EscapeChar; }
    void SetEscapeChar(unsigned char);
    void FinishFormatD();

    // Gives the next argument to all formatters of the string that refer to it.
    template <typename T>
    void FormatD1(const T &v) {
        while (NextFormatter())
            Bind(new (GetMemoryPool()) typename FormatterType<T>::Result(*this, v), true);
        ++FirstArgNum;
    }
private:
    bool NextFormatter();
    void Bind(Scaleform::Formatter *, const bool);
    void BindNonPos();
    void MakeString();
    void Evaluate(unsigned __int64);
    void AddStringRecord(const Scaleform::StringDataPtr &);
    void AddFormatterRecord(Scaleform::Formatter *, bool);
    virtual void InitString(char *, unsigned __int64) const;
    Scaleform::MsgFormat & operator=(const Scaleform::MsgFormat &);
    unsigned char EscapeChar;  // 0x8
    unsigned char FirstArgNum;  // 0x9
    unsigned short NonPosParamNum;  // 0xa
    unsigned short UnboundFmtrInd;  // 0xc
    unsigned __int64 StrSize;  // 0x10
    __int64 DataInd;  // 0x18
    const Scaleform::LocaleProvider * pLocaleProvider;  // 0x20
    const Scaleform::MsgFormat::Sink Result;  // 0x28
    Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record, 16, Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record, 2, Scaleform::ArrayDefaultPolicy> > Data;  // 0x40
    Scaleform::StackMemPool<512, 8, Scaleform::MemPoolImmediateFree> MemPool;  // 0x1e0
};

// Formats a message: {0}, {1} and so on in fmt stand for the arguments. Returns the size of the result.
template <typename T1>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2, typename T3>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2, const T3 &v3) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2, typename T3, typename T4>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2, const T3 &v3, const T4 &v4) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2, typename T3, typename T4, typename T5>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2, const T3 &v3, const T4 &v4, const T5 &v5) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2, const T3 &v3, const T4 &v4, const T5 &v5,
             const T6 &v6) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FormatD1(v6);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2, const T3 &v3, const T4 &v4, const T5 &v5,
             const T6 &v6, const T7 &v7) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FormatD1(v6);
    parsed_format.FormatD1(v7);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7, typename T8>
UPInt Format(const MsgFormat::Sink &result, const char *fmt, const T1 &v1, const T2 &v2, const T3 &v3, const T4 &v4, const T5 &v5,
             const T6 &v6, const T7 &v7, const T8 &v8) {
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FormatD1(v6);
    parsed_format.FormatD1(v7);
    parsed_format.FormatD1(v8);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}

template <typename T>
String AsString(const T &v) {
    String str;
    Format(MsgFormat::Sink(str), "{0}", v);
    return str;
}

}  // namespace Scaleform
