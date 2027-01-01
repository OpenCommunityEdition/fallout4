#pragma once

#include <string.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_alg.h"

namespace Scaleform {

class StringBuffer;
class StringDataPtr;

class String {
    friend class StringLH;
    friend class StringDH;

public:
    enum FlagConstants {
        Flag_LengthIsSizeShift = 63,
    };
    struct DataDesc {
        void AddRef() { AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, 1); }
        void Release() {
            if (AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                Memory::Free(this);
        }

        // Set when all characters have one byte, so that the length is the size.
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        UPInt GetLengthFlag() const { return Size & GetLengthFlagBit(); }
        bool LengthIsSize() const { return GetLengthFlag() != 0; }

        UPInt Size;
        volatile long RefCount;
        char Data[1];
    };
    enum HeapType {
        HT_Global,
        HT_Local,
        HT_Dynamic,
        HT_Mask,
    };
    union DataDescUnion {
        union {
            DataDesc *pData;
            UPInt HeapTypeBits;
        };
    };
    struct NoConstructor {
    };
    struct InitStruct {
        virtual ~InitStruct() { }
        virtual void InitString(char *, UPInt) const = 0;
    };
    struct NoCaseKey {
        NoCaseKey(const String &str) : pStr(&str) { }
        const String *pStr;
    };
    struct HashFunctor {
        UPInt operator()(const String &data) const { return BernsteinHashFunction(data.ToCStr(), data.GetSize()); }
    };
    struct NoCaseHashFunctor {
        UPInt operator()(const String &data) const { return BernsteinHashFunctionCIS(data.ToCStr(), data.GetSize()); }
        UPInt operator()(const NoCaseKey &data) const { return BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize()); }
    };

protected:
    // The lowest two bits of the pointer give the heap of the data.
    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    DataDesc *GetData() const {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = u.HeapTypeBits & ~(UPInt)HT_Mask;
        return u.pData;
    }
    void SetData(DataDesc *pdesc) {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }
    DataDesc *AllocData(MemoryHeap *, UPInt, UPInt);
    DataDesc *AllocDataCopy1(MemoryHeap *, UPInt, UPInt, const char *, UPInt);
    DataDesc *AllocDataCopy2(MemoryHeap *, UPInt, UPInt, const char *, UPInt, const char *, UPInt);

public:
    String(const wchar_t *);
    String(const InitStruct &, UPInt);
    String(const StringDataPtr);
    String(const StringBuffer &);
    String(const String &);
    String(const char *, UPInt);
    String(const char *, const char *, const char *);
    String(const char *);
    String();

protected:
    String(const NoConstructor &) { }
public:
    ~String() { GetData()->Release(); }
    MemoryHeap *GetHeap() const;
    void Clear();
    operator const char *() const { return GetData()->Data; }
    const char *ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }
    bool IsEmpty() const { return GetSize() == 0; }
    UPInt GetLength() const;
    UInt32 GetCharAt(UPInt) const;
    UInt32 GetFirstCharAt(UPInt, const char **) const;
    UInt32 GetNextChar(const char **) const;
    void AppendChar(UInt32);
    void AppendString(const char *pstr, SPInt byteStrSz = -1);
    void AppendString(const wchar_t *pstr, SPInt len = -1);
    void AssignString(const char *, UPInt);
    void AssignString(const InitStruct &, UPInt);
    void Remove(UPInt, SPInt);
    String Substring(UPInt, UPInt) const;
    String ToUpper() const;
    String ToLower() const;
    String &Insert(const char *, UPInt, SPInt);
    UPInt InsertCharAt(UInt32, UPInt);
    UPInt GetByteIndex(UPInt) const;
    int CompareNoCase(const String &str) const { return CompareNoCase(GetData()->Data, str.ToCStr()); }
    int CompareNoCase(const char *pstr) const { return CompareNoCase(GetData()->Data, pstr); }
    static int CompareNoCase(const char *, const char *, SPInt);
    static int CompareNoCase(const char *, const char *);
    static UPInt BernsteinHashFunctionCIS(const void *pdataIn, UPInt size, UPInt seed = 5381);
    static UPInt BernsteinHashFunction(const void *pdataIn, UPInt size, UPInt seed = 5381);
    static void EscapeSpecialHTML(const char *, UPInt, String *);
    static void UnescapeSpecialHTML(const char *, UPInt, String *);
    bool HasAbsolutePath() const { return HasAbsolutePath(ToCStr()); }
    static bool HasAbsolutePath(const char *);
    bool HasExtension() const { return HasExtension(ToCStr()); }
    static bool HasExtension(const char *);
    bool HasProtocol() const { return HasProtocol(ToCStr()); }
    static bool HasProtocol(const char *);
    String GetProtocol() const;
    String GetPath() const;
    String GetFilename() const;
    String GetExtension() const;
    String &StripProtocol();
    String &StripExtension();
    void operator=(const StringBuffer &);
    void operator=(const String &);
    void operator=(const wchar_t *);
    void operator=(const char *);
    void operator+=(char ch) { AppendChar(ch); }
    void operator+=(const wchar_t *pstr) { AppendString(pstr); }
    void operator+=(const char *psrc) { AppendString(psrc); }
    void operator+=(const String &);
    String operator+(const String &) const;
    String operator+(const char *) const;
    bool operator==(const NoCaseKey &strKey) const { return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0; }
    bool operator==(const char *str) const { return strcmp(GetData()->Data, str) == 0; }
    bool operator==(const String &str) const { return strcmp(GetData()->Data, str.GetData()->Data) == 0; }
    bool operator!=(const NoCaseKey &strKey) const { return !operator==(strKey); }
    bool operator!=(const char *str) const { return !operator==(str); }
    bool operator!=(const String &str) const { return !operator==(str); }
    bool operator<(const String &str) const { return strcmp(GetData()->Data, str.GetData()->Data) < 0; }
    bool operator<(const char *pstr) const { return strcmp(GetData()->Data, pstr) < 0; }
    bool operator>(const String &str) const { return strcmp(GetData()->Data, str.GetData()->Data) > 0; }
    bool operator>(const char *pstr) const { return strcmp(GetData()->Data, pstr) > 0; }
    const char &operator[](UPInt index) const { return GetData()->Data[index]; }
    const char &operator[](int index) const { return GetData()->Data[index]; }
    static DataDesc NullData;

protected:
    union {
        DataDesc *pData;
        UPInt HeapTypeBits;
    };
};

class StringLH : public String {
    void SetDataLcl(DataDesc *pdesc) {
        pData = pdesc;
        HeapTypeBits |= HT_Local;
    }
    void CopyConstructHelper(const String &);

public:
    StringLH(const wchar_t *);
    StringLH(const InitStruct &, UPInt);
    StringLH(const String &src) : String(NoConstructor()) { CopyConstructHelper(src); }
    StringLH(const StringLH &src) : String(NoConstructor()) { CopyConstructHelper(src); }
    StringLH(const char *, UPInt);
    StringLH(const char *);
    StringLH();
    void operator=(const StringBuffer &src) { String::operator=(src); }
    void operator=(const String &src) { String::operator=(src); }
    void operator=(const wchar_t *str) { String::operator=(str); }
    void operator=(const char *str) { String::operator=(str); }
};

class StringDH : public String {
    void SetDataLcl(DataDesc *pdesc) {
        pData = pdesc;
        HeapTypeBits |= HT_Dynamic;
    }
    void CopyConstructHelper(const String &, MemoryHeap *);

public:
    StringDH(MemoryHeap *, const wchar_t *);
    StringDH(MemoryHeap *, const InitStruct &, UPInt);
    StringDH(MemoryHeap *pheap, const String &src) : String(NoConstructor()) { CopyConstructHelper(src, pheap); }
    StringDH(const String &src) : String(NoConstructor()) { CopyConstructHelper(src, src.GetHeap()); }
    StringDH(const StringDH &src) : String(NoConstructor()) { CopyConstructHelper(src, src.pHeap); }
    StringDH(MemoryHeap *, const char *, UPInt);
    StringDH(MemoryHeap *, const char *, const char *, const char *);
    StringDH(MemoryHeap *, const char *);
    StringDH(MemoryHeap *);
    void operator=(const StringBuffer &src) { String::operator=(src); }
    void operator=(const String &src) { String::operator=(src); }
    void operator=(const wchar_t *str) { String::operator=(str); }
    void operator=(const char *str) { String::operator=(str); }
    MemoryHeap *GetHeap() const { return pHeap; }
private:
    MemoryHeap *pHeap;
};

class StringBuffer {
public:
    StringBuffer(const wchar_t *, MemoryHeap *);
    StringBuffer(const StringBuffer &, MemoryHeap *);
    StringBuffer(const String &, MemoryHeap *);
    StringBuffer(const char *, UPInt, MemoryHeap *);
    StringBuffer(const char *, MemoryHeap *);
    StringBuffer(UPInt, MemoryHeap *);
    StringBuffer(MemoryHeap *);
    ~StringBuffer();
    MemoryHeap *GetHeap() const { return pHeap; }
    UPInt GetGrowSize() const { return GrowSize; }
    void SetGrowSize(UPInt);
    void Clear();
    operator const char *() const { return pData ? pData : ""; }
    const char *ToCStr() const { return pData ? pData : ""; }
    UPInt GetSize() const { return Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    UPInt GetLength() const;
    UInt32 GetCharAt(UPInt) const;
    UInt32 GetFirstCharAt(UPInt, const char **) const;
    UInt32 GetNextChar(const char **) const;
    void Resize(UPInt);
    void Reserve(UPInt);
    void AppendChar(UInt32);
    void AppendString(const char *pstr, SPInt byteStrSz = -1);
    void AppendString(const wchar_t *pstr, SPInt len = -1);
    void Insert(const char *, UPInt, SPInt);
    UPInt InsertCharAt(UInt32, UPInt);
    void operator=(const StringBuffer &);
    void operator=(const String &);
    void operator=(const wchar_t *);
    void operator=(const char *);
    void operator+=(char ch) { AppendChar(ch); }
    void operator+=(const wchar_t *psrc) { AppendString(psrc); }
    void operator+=(const char *psrc) { AppendString(psrc); }
    void operator+=(const String &src) { AppendString(src.ToCStr(), src.GetSize()); }
    void operator+=(const StringBuffer &src) { AppendString(src.ToCStr(), src.GetSize()); }
    const char &operator[](UPInt index) const { return pData[index]; }
    const char &operator[](int index) const { return pData[index]; }
    char &operator[](UPInt index) { return pData[index]; }
    char &operator[](int index) { return pData[index]; }
private:
    char *pData;
    UPInt Size;
    UPInt BufferSize;
    UPInt GrowSize;
    bool LengthIsSize;
    MemoryHeap *pHeap;
};

class StringDataPtr {
public:
    struct HashFunctor {
        UPInt operator()(const StringDataPtr &data) const { return String::BernsteinHashFunction(data.ToCStr(), data.GetSize()); }
    };
    StringDataPtr(const String &str) : pStr(str.ToCStr()), Size(str.GetSize()) { }
    StringDataPtr(const char *pstr) : pStr(pstr), Size(pstr != NULL ? strlen(pstr) : 0) { }
    StringDataPtr(const char *pstr, UPInt sz) : pStr(pstr), Size(sz) { }
    StringDataPtr(const StringDataPtr &p) : pStr(p.pStr), Size(p.Size) { }
    StringDataPtr() : pStr(NULL), Size(0) { }
    char operator[](UPInt pos) const { return pStr[pos]; }
    const char *ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    bool IsPrefix(const StringDataPtr &) const;
    bool IsSuffix(const StringDataPtr &) const;
    // The position of c from init_ind on, or -1.
    SPInt FindChar(char c, UPInt init_ind = 0) const {
        for (UPInt i = init_ind; i < GetSize(); ++i) {
            if (pStr[i] == c)
                return (SPInt)i;
        }
        return -1;
    }
    SPInt FindLastChar(char, UPInt) const;
    SPInt FindSubstring(const StringDataPtr &, UPInt) const;
    StringDataPtr GetTrimLeft(UPInt size) const {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    StringDataPtr GetTrimRight(UPInt size) const {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr(), GetSize() - size);
    }
    StringDataPtr GetNextToken(char) const;
    StringDataPtr &TrimLeft(UPInt size) {
        size = Alg::PMin(GetSize(), size);
        pStr += size;
        Size -= size;
        return *this;
    }
    StringDataPtr &TrimRight(UPInt size) {
        size = Alg::PMin(GetSize(), size);
        Size -= size;
        return *this;
    }
    StringDataPtr GetPrefix(UPInt) const;
    StringDataPtr GetSuffix(UPInt) const;
    StringDataPtr &Prefix(UPInt);
    StringDataPtr &Suffix(UPInt);
    static bool IsWhiteSpace(UInt32);
    StringDataPtr GetTruncateWhitespace() const;
    StringDataPtr &TruncateWhitespace() {
        *this = GetTruncateWhitespace();
        return *this;
    }
    const char *Begin() const { return ToCStr(); }
    const char *End() const { return Begin() + GetSize(); }
    bool operator==(const StringDataPtr &other) const {
        return GetSize() == other.GetSize() && strncmp(ToCStr(), other.ToCStr(), GetSize()) == 0;
    }
    bool operator!=(const StringDataPtr &other) const { return !operator==(other); }
    static StringDataPtr Null;

protected:
    const char *pStr;
    UPInt Size;
};

}  // namespace Scaleform
