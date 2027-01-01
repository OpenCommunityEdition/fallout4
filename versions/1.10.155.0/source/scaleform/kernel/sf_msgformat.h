#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_stackmempool.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class BoolFormatter; class DoubleFormatter; class FmtResource; class Formatter; class Locale; class LocaleProvider; class LongFormatter; class MsgFormat; class ResouceProvider; class ResourceFormatter; class StrFormatter; class String; class StringBuffer; class StringDataPtr; struct ArrayDefaultPolicy; struct MemPoolImmediateFree; template <class T, int U, class V> class ArrayPOD; }

namespace Scaleform {

class FmtResource {
public:
    struct TAttrs {
        TAttrs();
        unsigned int Num;  // 0x0
        unsigned __int64 * Attrs;  // 0x8
    };
    virtual ~FmtResource();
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
    Formatter(Scaleform::MsgFormat &);
    Formatter();
    virtual ~Formatter();
    bool Converted() const;
protected:
    bool HasParent() const;
    const Scaleform::MsgFormat & GetParent() const;
    Scaleform::MsgFormat & GetParent();
    void SetConverted(bool);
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
    char * ToCStr() const;
    void SetPrecision(unsigned int);
    void SetWidth(unsigned int);
    void SetShowSign(bool);
    void SetPrefixChar(char);
    void SetSeparatorChar(char);
    void SetBigLetters(bool);
    void SetBlankPrefix(bool);
    void SetAlignLeft(bool);
    void SetSharpSign(bool);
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
    Scaleform::LongFormatter & SetBase(unsigned int);
    Scaleform::LongFormatter & SetPrefixChar(char);
    Scaleform::LongFormatter & SetSeparatorChar(char);
    Scaleform::LongFormatter & SetBigLetters(bool);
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
    Scaleform::DoubleFormatter & SetType(Scaleform::DoubleFormatter::PresentationType);
    Scaleform::DoubleFormatter & SetPrecision(unsigned int);
    Scaleform::DoubleFormatter & SetWidth(unsigned int);
    Scaleform::DoubleFormatter & SetShowSign(bool);
    Scaleform::DoubleFormatter & SetPrefixChar(char);
    Scaleform::DoubleFormatter & SetSeparatorChar(char);
    Scaleform::DoubleFormatter & SetBigLetters(bool);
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
        const Scaleform::ResouceProvider * GetResouceProvider() const;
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
        Args(Scaleform::MsgFormat &, const Scaleform::StringDataPtr &, const Scaleform::ResourceFormatter::ValueType &);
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
            SinkDataType(Scaleform::String &);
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
        fmt_record(Scaleform::MsgFormat::ERecType, const Scaleform::MsgFormat::fmt_value &);
        Scaleform::MsgFormat::ERecType GetType() const;
        const Scaleform::MsgFormat::fmt_value & GetValue() const;
    private:
        Scaleform::MsgFormat::ERecType RecType;  // 0x0
        Scaleform::MsgFormat::fmt_value RecValue;  // 0x8
    };
    template <class T, int U, class V>
    class StackArray {
    public:
        typedef T ValueType;
        // TODO StackArray: DEPENDENT StackArray()
        // TODO GetSize: DEPENDENT GetSize()
        // TODO PushBack: DEPENDENT PushBack(const T &)
        // TODO operator[]: const T & operator[](DEPENDENT)
        // TODO operator[]: T & operator[](DEPENDENT)
        // TODO Size: its type differs between instantiations, such as unsigned __int64
        // TODO StaticArray: its type differs between instantiations, such as ?
    private:
        V DynamicArray;
    };
    typedef unsigned char ArgNumType;
    typedef Scaleform::StackMemPool<512, 8, Scaleform::MemPoolImmediateFree> MemoryPoolType;
    typedef Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record, 16, Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record, 2, Scaleform::ArrayDefaultPolicy> > ?$StackArray@Vfmt_record@MsgFormat@Scaleform@@$0BA@V?$ArrayPOD@Vfmt_record@MsgFormat@Scaleform@@$01UArrayDefaultPolicy@3@@3@;
    typedef Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record, 16, Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record, 2, Scaleform::ArrayDefaultPolicy> > DataType;
    MsgFormat(const Scaleform::MsgFormat::Sink &, const Scaleform::LocaleProvider &);
    MsgFormat(const Scaleform::MsgFormat::Sink &);
    virtual ~MsgFormat();
    void Parse(const char *);
    void FormatF(const Scaleform::StringDataPtr &, char *);
    bool ReplaceFormatter(Scaleform::Formatter *, Scaleform::Formatter *, bool);
    unsigned char GetFirstArgNum() const;
    void SetFirstArgNum(unsigned char);
    const Scaleform::LocaleProvider * GetLocaleProvider() const;
    Scaleform::StackMemPool<512, 8, Scaleform::MemPoolImmediateFree> & GetMemoryPool();
    unsigned __int64 GetStrSize() const;
    unsigned char GetEscapeChar() const;
    void SetEscapeChar(unsigned char);
    void FinishFormatD();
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

}  // namespace Scaleform
