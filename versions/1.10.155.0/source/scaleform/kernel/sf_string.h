#pragma once

namespace Scaleform { class MemoryHeap; class String; class StringBuffer; class StringDH; class StringDataPtr; class StringLH; }

namespace Scaleform {

class String {
public:
    enum FlagConstants {
        Flag_LengthIsSizeShift = 63,
    };
    struct DataDesc {
        void AddRef();
        void Release();
        static unsigned __int64 GetLengthFlagBit();
        unsigned __int64 GetSize() const;
        unsigned __int64 GetLengthFlag() const;
        bool LengthIsSize() const;
        unsigned __int64 Size;  // 0x0
        volatile long RefCount;  // 0x8
        char Data[1];  // 0xc
    };
    enum HeapType {
        HT_Global,
        HT_Local,
        HT_Dynamic,
        HT_Mask,
    };
    union DataDescUnion {
        union {
            Scaleform::String::DataDesc * pData;  // 0x0
            unsigned __int64 HeapTypeBits;  // 0x0
        };
    };
    struct NoConstructor {
    };
    struct InitStruct {
        virtual ~InitStruct();
        virtual void InitString(char *, unsigned __int64) const = 0;
    };
    struct NoCaseKey {
        NoCaseKey(const Scaleform::String &);
        const Scaleform::String * pStr;  // 0x0
    };
    struct HashFunctor {
        unsigned __int64 operator()(const Scaleform::String &) const;
    };
    struct NoCaseHashFunctor {
        unsigned __int64 operator()(const Scaleform::String::NoCaseKey &) const;
        unsigned __int64 operator()(const Scaleform::String &) const;
    };
protected:
    Scaleform::String::HeapType GetHeapType() const;
    Scaleform::String::DataDesc * GetData() const;
    void SetData(Scaleform::String::DataDesc *);
    Scaleform::String::DataDesc * AllocData(Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64);
    Scaleform::String::DataDesc * AllocDataCopy1(Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64, const char *, unsigned __int64);
    Scaleform::String::DataDesc * AllocDataCopy2(Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64, const char *, unsigned __int64, const char *, unsigned __int64);
public:
    String(const wchar_t *);
    String(const Scaleform::String::InitStruct &, unsigned __int64);
    String(const Scaleform::StringDataPtr);
    String(const Scaleform::StringBuffer &);
    String(const Scaleform::String &);
    String(const char *, unsigned __int64);
    String(const char *, const char *, const char *);
    String(const char *);
    String();
protected:
    String(const Scaleform::String::NoConstructor &);
public:
    ~String();
    Scaleform::MemoryHeap * GetHeap() const;
    void Clear();
    operator const char *() const;
    const char * ToCStr() const;
    unsigned __int64 GetSize() const;
    bool IsEmpty() const;
    unsigned __int64 GetLength() const;
    unsigned long GetCharAt(unsigned __int64) const;
    unsigned long GetFirstCharAt(unsigned __int64, const char **) const;
    unsigned long GetNextChar(const char **) const;
    void AppendChar(unsigned long);
    void AppendString(const char *, __int64);
    void AppendString(const wchar_t *, __int64);
    void AssignString(const char *, unsigned __int64);
    void AssignString(const Scaleform::String::InitStruct &, unsigned __int64);
    void Remove(unsigned __int64, __int64);
    Scaleform::String Substring(unsigned __int64, unsigned __int64) const;
    Scaleform::String ToUpper() const;
    Scaleform::String ToLower() const;
    Scaleform::String & Insert(const char *, unsigned __int64, __int64);
    unsigned __int64 InsertCharAt(unsigned long, unsigned __int64);
    unsigned __int64 GetByteIndex(unsigned __int64) const;
    int CompareNoCase(const Scaleform::String &) const;
    int CompareNoCase(const char *) const;
    static int CompareNoCase(const char *, const char *, __int64);
    static int CompareNoCase(const char *, const char *);
    static unsigned __int64 BernsteinHashFunctionCIS(const void *, unsigned __int64, unsigned __int64);
    static unsigned __int64 BernsteinHashFunction(const void *, unsigned __int64, unsigned __int64);
    static void EscapeSpecialHTML(const char *, unsigned __int64, Scaleform::String *);
    static void UnescapeSpecialHTML(const char *, unsigned __int64, Scaleform::String *);
    bool HasAbsolutePath() const;
    static bool HasAbsolutePath(const char *);
    bool HasExtension() const;
    static bool HasExtension(const char *);
    bool HasProtocol() const;
    static bool HasProtocol(const char *);
    Scaleform::String GetProtocol() const;
    Scaleform::String GetPath() const;
    Scaleform::String GetFilename() const;
    Scaleform::String GetExtension() const;
    Scaleform::String & StripProtocol();
    Scaleform::String & StripExtension();
    void operator=(const Scaleform::StringBuffer &);
    void operator=(const Scaleform::String &);
    void operator=(const wchar_t *);
    void operator=(const char *);
    void operator+=(char);
    void operator+=(const wchar_t *);
    void operator+=(const char *);
    void operator+=(const Scaleform::String &);
    Scaleform::String operator+(const Scaleform::String &) const;
    Scaleform::String operator+(const char *) const;
    bool operator==(const Scaleform::String::NoCaseKey &) const;
    bool operator==(const char *) const;
    bool operator==(const Scaleform::String &) const;
    bool operator!=(const Scaleform::String::NoCaseKey &) const;
    bool operator!=(const char *) const;
    bool operator!=(const Scaleform::String &) const;
    bool operator<(const Scaleform::String &) const;
    bool operator<(const char *) const;
    bool operator>(const Scaleform::String &) const;
    bool operator>(const char *) const;
    const char & operator[](unsigned __int64) const;
    const char & operator[](int) const;
    static Scaleform::String::DataDesc NullData;
protected:
    union {
        Scaleform::String::DataDesc * pData;  // 0x0
        unsigned __int64 HeapTypeBits;  // 0x0
    };
};

class StringLH : public Scaleform::String {
    void SetDataLcl(Scaleform::String::DataDesc *);
    void CopyConstructHelper(const Scaleform::String &);
public:
    StringLH(const wchar_t *);
    StringLH(const Scaleform::String::InitStruct &, unsigned __int64);
    StringLH(const Scaleform::String &);
    StringLH(const Scaleform::StringLH &);
    StringLH(const char *, unsigned __int64);
    StringLH(const char *);
    StringLH();
    void operator=(const Scaleform::StringBuffer &);
    void operator=(const Scaleform::String &);
    void operator=(const wchar_t *);
    void operator=(const char *);
};

class StringDH : public Scaleform::String {
    void SetDataLcl(Scaleform::String::DataDesc *);
    void CopyConstructHelper(const Scaleform::String &, Scaleform::MemoryHeap *);
public:
    StringDH(Scaleform::MemoryHeap *, const wchar_t *);
    StringDH(Scaleform::MemoryHeap *, const Scaleform::String::InitStruct &, unsigned __int64);
    StringDH(Scaleform::MemoryHeap *, const Scaleform::String &);
    StringDH(const Scaleform::String &);
    StringDH(const Scaleform::StringDH &);
    StringDH(Scaleform::MemoryHeap *, const char *, unsigned __int64);
    StringDH(Scaleform::MemoryHeap *, const char *, const char *, const char *);
    StringDH(Scaleform::MemoryHeap *, const char *);
    StringDH(Scaleform::MemoryHeap *);
    void operator=(const Scaleform::StringBuffer &);
    void operator=(const Scaleform::String &);
    void operator=(const wchar_t *);
    void operator=(const char *);
    Scaleform::MemoryHeap * GetHeap() const;
private:
    Scaleform::MemoryHeap * pHeap;  // 0x8
};

class StringBuffer {
public:
    StringBuffer(const wchar_t *, Scaleform::MemoryHeap *);
    StringBuffer(const Scaleform::StringBuffer &, Scaleform::MemoryHeap *);
    StringBuffer(const Scaleform::String &, Scaleform::MemoryHeap *);
    StringBuffer(const char *, unsigned __int64, Scaleform::MemoryHeap *);
    StringBuffer(const char *, Scaleform::MemoryHeap *);
    StringBuffer(unsigned __int64, Scaleform::MemoryHeap *);
    StringBuffer(Scaleform::MemoryHeap *);
    ~StringBuffer();
    Scaleform::MemoryHeap * GetHeap() const;
    unsigned __int64 GetGrowSize() const;
    void SetGrowSize(unsigned __int64);
    void Clear();
    operator const char *() const;
    const char * ToCStr() const;
    unsigned __int64 GetSize() const;
    bool IsEmpty() const;
    unsigned __int64 GetLength() const;
    unsigned long GetCharAt(unsigned __int64) const;
    unsigned long GetFirstCharAt(unsigned __int64, const char **) const;
    unsigned long GetNextChar(const char **) const;
    void Resize(unsigned __int64);
    void Reserve(unsigned __int64);
    void AppendChar(unsigned long);
    void AppendString(const char *, __int64);
    void AppendString(const wchar_t *, __int64);
    void Insert(const char *, unsigned __int64, __int64);
    unsigned __int64 InsertCharAt(unsigned long, unsigned __int64);
    void operator=(const Scaleform::StringBuffer &);
    void operator=(const Scaleform::String &);
    void operator=(const wchar_t *);
    void operator=(const char *);
    void operator+=(char);
    void operator+=(const wchar_t *);
    void operator+=(const char *);
    void operator+=(const Scaleform::String &);
    void operator+=(const Scaleform::StringBuffer &);
    const char & operator[](unsigned __int64) const;
    const char & operator[](int) const;
    char & operator[](unsigned __int64);
    char & operator[](int);
private:
    char * pData;  // 0x0
    unsigned __int64 Size;  // 0x8
    unsigned __int64 BufferSize;  // 0x10
    unsigned __int64 GrowSize;  // 0x18
    bool LengthIsSize;  // 0x20
    Scaleform::MemoryHeap * pHeap;  // 0x28
};

class StringDataPtr {
public:
    struct HashFunctor {
        unsigned __int64 operator()(const Scaleform::StringDataPtr &) const;
    };
    StringDataPtr(const Scaleform::String &);
    StringDataPtr(const char *);
    StringDataPtr(const char *, unsigned __int64);
    StringDataPtr(const Scaleform::StringDataPtr &);
    StringDataPtr();
    char operator[](unsigned __int64) const;
    const char * ToCStr() const;
    unsigned __int64 GetSize() const;
    bool IsEmpty() const;
    bool IsPrefix(const Scaleform::StringDataPtr &) const;
    bool IsSuffix(const Scaleform::StringDataPtr &) const;
    __int64 FindChar(char, unsigned __int64) const;
    __int64 FindLastChar(char, unsigned __int64) const;
    __int64 FindSubstring(const Scaleform::StringDataPtr &, unsigned __int64) const;
    Scaleform::StringDataPtr GetTrimLeft(unsigned __int64) const;
    Scaleform::StringDataPtr GetTrimRight(unsigned __int64) const;
    Scaleform::StringDataPtr GetNextToken(char) const;
    Scaleform::StringDataPtr & TrimLeft(unsigned __int64);
    Scaleform::StringDataPtr & TrimRight(unsigned __int64);
    Scaleform::StringDataPtr GetPrefix(unsigned __int64) const;
    Scaleform::StringDataPtr GetSuffix(unsigned __int64) const;
    Scaleform::StringDataPtr & Prefix(unsigned __int64);
    Scaleform::StringDataPtr & Suffix(unsigned __int64);
    static bool IsWhiteSpace(unsigned long);
    Scaleform::StringDataPtr GetTruncateWhitespace() const;
    Scaleform::StringDataPtr & TruncateWhitespace();
    const char * Begin() const;
    const char * End() const;
    bool operator==(const Scaleform::StringDataPtr &) const;
    bool operator!=(const Scaleform::StringDataPtr &) const;
    static Scaleform::StringDataPtr Null;
protected:
    const char * pStr;  // 0x0
    unsigned __int64 Size;  // 0x8
};

}  // namespace Scaleform
