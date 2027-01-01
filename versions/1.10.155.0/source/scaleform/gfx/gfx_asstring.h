#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include <string.h>

namespace Scaleform { class MemoryHeap; class String; template <class T, class U, class V, int W, class X, class Y> class HashLH; template <class T, class U, class V, int W> class HashUncachedLH; template <class T, class U> class HashsetNodeEntry; template <class T, int U> struct AllocatorLH; }
namespace Scaleform { namespace GFx { class ASConstString; class ASString; class ASStringManager; class LogState; struct ASStringHashFunctor; struct ASStringKey; struct ASStringNode; struct ASStringNodeHolder; template <class U, class HashType> class ASStringHashBase; template <class T> class ASStringHash; template <class T> class ASStringNodeHashFunc; }}

namespace Scaleform {

namespace GFx {

struct ASStringNode {
    ASStringManager *GetManager() const { return pManager; }
    unsigned long GetHashCode() { return HashFlags & 0xFFFFFF; }
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
    void ResolveLowercase_Impl();
    void ResolveLowercase() { ResolveLowercase_Impl(); }
    bool IsNull() const;
    const char *pData;
    ASStringManager *pManager;
    union {
        ASStringNode *pLower;
        ASStringNode *pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned Size;
};

struct ASStringNodeHolder {
    ASStringNodeHolder(const ASStringNodeHolder &other) : pNode(other.pNode) { }
    ASStringNodeHolder(ASStringNode *pnode = 0) : pNode(pnode) { }
    ASStringNode *pNode;
};

class ASConstString : protected ASStringNodeHolder {
    friend class ASString;

public:
    enum FlagConstants {
        Flag_HashMask = 0xffffff,
        Flag_FlagMask = -16777216,
        Flag_Builtin = -2147483648,
        Flag_ConstData = 0x40000000,
        Flag_StandardMember = 0x20000000,
        Flag_CaseInsensitive = 0x10000000,
        Flag_LengthIsSize = 0x8000000,
        Flag_PathCheck = 0x4000000,
        Flag_IsNotPath = 0x2000000,
    };
    ASConstString(const ASConstString &src) : ASStringNodeHolder(src.pNode) { }
    ASConstString(const ASString &src);
    ASConstString(ASStringNode *pnode) : ASStringNodeHolder(pnode) { }
    const char *ToCStr() const { return pNode->pData; }
    const char *GetBuffer() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return pNode->HashFlags & Flag_HashMask; }
    ASStringNode *GetNode() const { return pNode; }
    ASStringManager *GetManager() const { return pNode->GetManager(); }
    static unsigned long HashFunction(const char *, UPInt);
    unsigned GetLength() const;
    unsigned long GetCharAt(unsigned) const;
    unsigned long GetFirstCharAt(UPInt, const char **) const;
    unsigned long GetNextChar(const char **) const;
    ASStringNode *AppendCharNode(unsigned long) const;
    ASStringNode *AppendStringNode(const ASConstString &) const;
    ASStringNode *AppendStringNode(const char *) const;
    ASStringNode *SubstringNode(int, int) const;
    ASStringNode *TruncateWhitespaceNode() const;
    ASStringNode *ToUpperNode() const;
    ASStringNode *ToLowerNode() const;
    char operator[](unsigned index) const { return pNode->pData[index]; }
    ASConstString operator+(const ASConstString &str) const { return AppendStringNode(str); }
    ASConstString operator+(const char *pstr) const { return AppendStringNode(pstr); }
    bool operator==(const char *pstr) const { return strcmp(ToCStr(), pstr) == 0; }
    bool operator==(const ASConstString &str) const { return pNode == str.pNode; }
    bool operator!=(const char *pstr) const { return strcmp(ToCStr(), pstr) != 0; }
    bool operator!=(const ASConstString &str) const { return pNode != str.pNode; }
    bool operator<(const ASConstString &str) const { return strcmp(ToCStr(), str.ToCStr()) < 0; }
    bool operator<(const char *pstr) const { return strcmp(ToCStr(), pstr) < 0; }
    bool operator>(const ASConstString &str) const { return strcmp(ToCStr(), str.ToCStr()) > 0; }
    bool operator>(const char *pstr) const { return strcmp(ToCStr(), pstr) > 0; }
    int LocaleCompare_CaseCheck(const ASConstString &, bool) const;
    int LocaleCompare_CaseCheck(const char *, UPInt, bool) const;
    int LocaleCompare(const char *, UPInt) const;
    int LocaleCompare_CaseInsensitive(const char *, UPInt) const;
    bool Compare_CaseCheck(const ASConstString &, bool) const;
    bool CompareBuiltIn_CaseCheck(const ASConstString &, bool) const;
    bool CompareBuiltIn_CaseInsensitive(const ASConstString &) const;
    bool Compare_CaseInsensitive_Resolved(const ASConstString &str) const {
        str.ResolveLowercase();
        return pNode->pLower == str.pNode->pLower;
    }
    bool CompareBuiltIn_CaseInsensitive_Unchecked(const ASConstString &str) const { return pNode->pLower == str.pNode; }
    void ResolveLowercase() const {
        if (!pNode->pLower)
            pNode->ResolveLowercase_Impl();
    }
    bool IsNotPath() const { return (pNode->HashFlags & Flag_IsNotPath) != 0; }
    void SetPathFlags(unsigned long flags) const { pNode->HashFlags |= flags; }
    bool IsBuiltin() const { return (pNode->HashFlags & Flag_Builtin) != 0; }
    bool IsStandardMember() const { return (pNode->HashFlags & Flag_StandardMember) != 0; }
    bool IsCaseInsensitive() const { return (pNode->HashFlags & Flag_CaseInsensitive) != 0; }
};

class ASString : public ASConstString {
public:
    struct NoCaseKey {
        NoCaseKey(const ASString &str) : pStr(&str) { }
        const ASString *pStr;
    };
    struct RawCompareKey {
        RawCompareKey(const char *pstr, UPInt length) : pStr(pstr) { Hash = HashFunction(pstr, length); }
        const char *pStr;
        UPInt Hash;
    };
    ASString(const ASString &src) : ASConstString(src.pNode) { pNode->AddRef(); }
    ASString(const ASConstString &src) : ASConstString(src) { pNode->AddRef(); }
    ASString(ASStringNode *pnode) : ASConstString(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void Clear();
    void SetNull();
    ASString AppendChar(unsigned long ch) const { return AppendCharNode(ch); }
    void Append(const ASString &);
    void Append(const char *pstr) { Append(pstr, strlen(pstr)); }
    void Append(const char *, UPInt);
    ASString Substring(int start, int end) const { return SubstringNode(start, end); }
    ASString TruncateWhitespace() const { return TruncateWhitespaceNode(); }
    ASString ToUpper() const { return ToUpperNode(); }
    ASString ToLower() const { return ToLowerNode(); }
    void operator=(const ASString &src) { AssignNode(src.pNode); }
    void operator=(const char *pstr);
    template <class S> void operator=(const S &str);
    void operator+=(const ASString &str) { Append(str); }
    void operator+=(const char *pstr) { Append(pstr); }
    ASString operator+(const ASString &) const;
    ASString operator+(const char *) const;
    bool operator==(const RawCompareKey &key) const { return strcmp(ToCStr(), key.pStr) == 0; }
    bool operator==(const NoCaseKey &key) const { return Compare_CaseInsensitive_Resolved(*key.pStr); }
    bool operator==(const char *pstr) const { return strcmp(ToCStr(), pstr) == 0; }
    bool operator==(const ASString &str) const { return pNode == str.pNode; }
    bool operator!=(const RawCompareKey &key) const { return strcmp(ToCStr(), key.pStr) != 0; }
    bool operator!=(const NoCaseKey &key) const { return !Compare_CaseInsensitive_Resolved(*key.pStr); }
    bool operator!=(const char *pstr) const { return strcmp(ToCStr(), pstr) != 0; }
    bool operator!=(const ASString &str) const { return pNode != str.pNode; }
    bool operator<(const ASString &) const;
    bool operator<(const char *pstr) const { return strcmp(ToCStr(), pstr) < 0; }
    bool operator>(const ASString &str) const { return strcmp(ToCStr(), str.ToCStr()) > 0; }
    bool operator>(const char *pstr) const { return strcmp(ToCStr(), pstr) > 0; }
    static int LocaleCompare_CaseCheck(const ASString &, const ASString &, bool);
    int LocaleCompare_CaseCheck(const ASString &str, bool caseSensitive) const {
        return ASConstString::LocaleCompare_CaseCheck(str.ToCStr(), str.GetLength(), caseSensitive);
    }
    static int LocaleCompare(const ASString &, const ASString &);
    int LocaleCompare(const ASString &str) const { return ASConstString::LocaleCompare(str.ToCStr(), str.GetLength()); }
    static int LocaleCompare_CaseInsensitive(const ASString &, const ASString &);
    int LocaleCompare_CaseInsensitive(const ASString &str) const {
        return ASConstString::LocaleCompare_CaseInsensitive(str.ToCStr(), str.GetLength());
    }
    void AssignNode(ASStringNode *pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    bool Compare_CaseCheck(const ASString &, bool) const;
    bool CompareBuiltIn_CaseCheck(const ASString &, bool) const;
    bool CompareBuiltIn_CaseInsensitive(const ASString &) const;
    bool Compare_CaseInsensitive_Resolved(const ASString &str) const {
        str.ResolveLowercase();
        return pNode->pLower == str.pNode->pLower;
    }
    bool CompareBuiltIn_CaseInsensitive_Unchecked(const ASString &str) const { return pNode->pLower == str.pNode; }
};

struct ASStringKey {
    ASStringKey(const char *pstr, UPInt hash, UPInt length) : pStr(pstr), HashValue(hash), Length(length) { }
    ASStringKey(const ASStringKey &);
    const char *pStr;
    UPInt HashValue;
    UPInt Length;
};

// The hash of a string is in its node.
template <class C>
class ASStringNodeHashFunc {
public:
    typedef C ValueType;

    UPInt operator()(const C &data) const { return data->HashFlags; }
    UPInt operator()(const ASStringKey &key) const { return key.HashValue; }

    static UPInt GetCachedHash(const C &data) { return data->HashFlags; }
    static void SetCachedHash(C &, UPInt) { }
    static C &GetValue(C &data) { return data; }
    static const C &GetValue(const C &data) { return data; }
};

class ASStringManager : public RefCountBase<ASStringManager, 324> {
public:
    struct StringNodePage {
        ASStringNode Nodes[127];
        ASStringManager::StringNodePage *pNext;
    };
    struct TextPage {
        struct Entry {
            union {
                ASStringManager::TextPage::Entry *pNextAlloc;
                char Buff[16];
            };
        };
        ASStringManager::TextPage::Entry Entries[126];
        ASStringManager::TextPage *pNext;
        void *pMem;
    };
private:
    void AllocateStringNodes();
    void AllocateTextBuffers();
    ASStringNode *AllocStringNode() {
        if (!pFreeStringNodes)
            AllocateStringNodes();
        ASStringNode *pnode = pFreeStringNodes;
        if (pnode)
            pFreeStringNodes = pnode->pNextAlloc;
        return pnode;
    }
    void FreeStringNode(ASStringNode *pnode) {
        if (pnode->pData) {
            if (!(pnode->HashFlags & ASConstString::Flag_ConstData))
                FreeTextBuffer(const_cast<char *>(pnode->pData), pnode->Size);
            pnode->pData = 0;
        }
        pnode->pNextAlloc = pFreeStringNodes;
        pFreeStringNodes = pnode;
    }
    char *AllocTextBuffer(const char *, UPInt);
    char *AllocTextBuffer(UPInt);
    void FreeTextBuffer(char *, UPInt);
public:
    ASStringManager(MemoryHeap *);
    virtual ~ASStringManager();
    MemoryHeap *GetHeap() const { return pHeap; }
    void SetLeakReportLog(LogState *, const char *);
    ASString CreateEmptyString() { return GetEmptyStringNode(); }
    ASString CreateString(const wchar_t *pstr, __int64 length = -1) { return CreateStringNode(pstr, length); }
    ASString CreateString(const String &str) { return CreateStringNode(str.ToCStr(), str.GetSize()); }
    ASString CreateString(const char *pstr, UPInt length) { return CreateStringNode(pstr, length); }
    ASString CreateString(const char *pstr) { return CreateStringNode(pstr); }
    ASString CreateConstString(const char *pstr) { return CreateConstStringNode(pstr, strlen(pstr), 0); }
    ASString CreateConstString(const char *pstr, UPInt length, unsigned long stringFlags = 0) {
        return CreateConstStringNode(pstr, length, stringFlags);
    }
    ASStringNode *CreateConstStringNode(const char *, UPInt, unsigned long);
    ASStringNode *CreateStringNode(const wchar_t *, __int64);
    ASStringNode *CreateStringNode(const char *, UPInt, const char *, UPInt, const char *, UPInt);
    ASStringNode *CreateStringNode(const char *, UPInt, const char *, UPInt);
    ASStringNode *CreateStringNode(const char *, UPInt);
    ASStringNode *CreateStringNode(const char *);
    ASStringNode *GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode *GetNullStringNode() { return &NullStringNode; }
    void InitBuiltinArray(ASStringNodeHolder *, const char **, unsigned);
    void ReleaseBuiltinArray(ASStringNodeHolder *, unsigned);
private:
    HashSetUncachedLH<ASStringNode *, ASStringNodeHashFunc<ASStringNode *>, ASStringNodeHashFunc<ASStringNode *>, 324> StringSet;
    MemoryHeap *pHeap;
    ASStringNode *pFreeStringNodes;
    ASStringManager::StringNodePage *pStringNodePages;
    ASStringManager::TextPage::Entry *pFreeTextBuffers;
    ASStringManager::TextPage *pTextBufferPages;
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    Ptr<LogState> pLog;
    StringLH FileName;
};

inline ASConstString::ASConstString(const ASString &src) : ASStringNodeHolder(src.pNode) { }

inline bool ASStringNode::IsNull() const {
    return this == pManager->GetNullStringNode();
}

inline bool ASConstString::IsNull() const {
    return pNode->IsNull();
}

inline void ASString::SetNull() {
    AssignNode(GetManager()->GetNullStringNode());
}

template <>
inline void ASString::operator=(const String &str) {
    AssignNode(GetManager()->CreateStringNode(str.ToCStr(), str.GetSize()));
}

template <>
inline void ASString::operator=(const StringDH &str) {
    AssignNode(GetManager()->CreateStringNode(str.ToCStr(), str.GetSize()));
}

// The strings that the program knows by a number.
template <class BuiltinType, int MaxBuiltinCount>
class ASStringBuiltinManagerT {
    ASStringNodeHolder Builtins[MaxBuiltinCount];
    ASStringManager *pStringManager;
    const char **pStaticStrings;

public:
    ASStringBuiltinManagerT(ASStringManager *pmanager, const char **pstrings) : pStringManager(pmanager), pStaticStrings(pstrings) {
        pmanager->InitBuiltinArray(Builtins, pstrings, MaxBuiltinCount);
    }

    ~ASStringBuiltinManagerT() { pStringManager->ReleaseBuiltinArray(Builtins, MaxBuiltinCount); }

    MemoryHeap *GetHeap() const { return pStringManager->GetHeap(); }

    const ASStringNodeHolder &GetBuiltinNodeHolder(BuiltinType type) const { return Builtins[type]; }
    const ASString &GetBuiltin(BuiltinType type) const { return reinterpret_cast<const ASString &>(Builtins[type]); }
    ASString CreateConstString(const char *pstr) const { return pStringManager->CreateConstString(pstr); }
    ASString CreateConstString(const char *pstr, UPInt length) const { return pStringManager->CreateConstString(pstr, length); }
    ASString CreateString(const char *pstr) const { return pStringManager->CreateString(pstr); }
    ASString CreateString(const wchar_t *pstr, __int64 length = -1) const { return pStringManager->CreateString(pstr, length); }
    ASString CreateString(const char *pstr, UPInt length) const { return pStringManager->CreateString(pstr, length); }
    ASString CreateString(const String &str) const { return pStringManager->CreateString(str); }
    ASStringNode *GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
    ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
    ASStringNode *GetNullStringNode() const { return pStringManager->GetNullStringNode(); }
    ASString CreateNullString() const { return GetNullStringNode(); }

    ASStringManager *GetStringManager() const { return pStringManager; }
    const char *GetBuiltinCStr(BuiltinType type) { return pStaticStrings[type]; }
};

struct ASStringHashFunctor {
    UPInt operator()(const ASString::RawCompareKey &key) const { return key.Hash; }
    UPInt operator()(const ASString::NoCaseKey &key) const {
        key.pStr->ResolveLowercase();
        return key.pStr->GetNode()->pLower->HashFlags;
    }
    UPInt operator()(const ASString &str) const { return str.GetHashFlags(); }
};

// A hash by string, for files of SWF 6 and before also without regard to case.
template <class U, class HashType>
class ASStringHashBase : public HashType {
public:
    typedef ASStringHashBase<U, HashType> SelfType;
    typedef HashType BaseType;
    typedef typename BaseType::ConstIterator ConstIterator;
    typedef typename BaseType::Iterator Iterator;

    ASStringHashBase() { }
    ASStringHashBase(int sizeHint) : BaseType(sizeHint) { }
    ASStringHashBase(const SelfType &src) : BaseType(src) { }
    ~ASStringHashBase() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }

    U *GetCaseInsensitive(const ASString &key) { return this->GetAlt(ASString::NoCaseKey(key)); }
    const U *GetCaseInsensitive(const ASString &key) const { return this->GetAlt(ASString::NoCaseKey(key)); }
    bool GetCaseInsensitive(const ASString &key, U *pvalue) const { return this->GetAlt(ASString::NoCaseKey(key), pvalue); }

    U *GetCaseCheck(const ASString &key, bool caseSensitive) { return caseSensitive ? this->Get(key) : GetCaseInsensitive(key); }
    const U *GetCaseCheck(const ASString &key, bool caseSensitive) const { return caseSensitive ? this->Get(key) : GetCaseInsensitive(key); }

    bool GetCaseCheck(const ASString &key, U *pvalue, bool caseSensitive) const {
        return caseSensitive ? this->Get(key, pvalue) : GetCaseInsensitive(key, pvalue);
    }

    Iterator FindCaseInsensitive(const ASString &key) { return this->FindAlt(ASString::NoCaseKey(key)); }
    Iterator FindCaseCheck(const ASString &key, bool caseSensitive) { return caseSensitive ? this->Find(key) : FindCaseInsensitive(key); }

    void SetCaseCheck(const ASString &key, const U &value, bool caseSensitive) {
        if (caseSensitive)
            this->Set(key, value);
        else {
            Iterator it = FindCaseInsensitive(key);
            if (it != this->End())
                it->Second = value;
            else
                this->Add(key, value);
        }
    }

    void RemoveCaseInsensitive(const ASString &key) { this->RemoveAlt(ASString::NoCaseKey(key)); }

    void RemoveCaseCheck(const ASString &key, bool caseSensitive) {
        if (caseSensitive)
            this->Remove(key);
        else
            RemoveCaseInsensitive(key);
    }
};

template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, 324> > {
public:
    typedef ASStringHash<U> SelfType;
    typedef ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, 324> > BaseType;

    ASStringHash() { }
    ASStringHash(int sizeHint) : BaseType(sizeHint) { }
    ASStringHash(const SelfType &src) : BaseType(src) { }
    ~ASStringHash() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

}  // namespace GFx

}  // namespace Scaleform
