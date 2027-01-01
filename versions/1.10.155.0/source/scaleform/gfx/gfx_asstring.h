#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class MemoryHeap; class String; template <class T, class U, class V, int W, class X, class Y> class HashLH; template <class T, class U, class V, int W> class HashUncachedLH; template <class T, class U> class HashsetNodeEntry; template <class T, int U> struct AllocatorLH; }
namespace Scaleform { namespace GFx { class ASConstString; class ASString; class ASStringManager; class LogState; struct ASStringHashFunctor; struct ASStringKey; struct ASStringNode; struct ASStringNodeHolder; template <class T, class U> class ASStringHashBase; template <class T> class ASStringHash; template <class T> class ASStringNodeHashFunc; }}

namespace Scaleform {

namespace GFx {

struct ASStringNode {
    Scaleform::GFx::ASStringManager * GetManager() const;
    unsigned long GetHashCode();
    void AddRef();
    void Release();
    void ReleaseNode();
    void ResolveLowercase_Impl();
    void ResolveLowercase();
    bool IsNull() const;
    const char * pData;  // 0x0
    Scaleform::GFx::ASStringManager * pManager;  // 0x8
    union {
        Scaleform::GFx::ASStringNode * pLower;  // 0x10
        Scaleform::GFx::ASStringNode * pNextAlloc;  // 0x10
    };
    unsigned long RefCount;  // 0x18
    unsigned long HashFlags;  // 0x1c
    unsigned int Size;  // 0x20
};

struct ASStringNodeHolder {
    ASStringNodeHolder(const Scaleform::GFx::ASStringNodeHolder &);
    ASStringNodeHolder(Scaleform::GFx::ASStringNode *);
    Scaleform::GFx::ASStringNode * pNode;  // 0x0
};

class ASConstString : protected Scaleform::GFx::ASStringNodeHolder {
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
    ASConstString(const Scaleform::GFx::ASConstString &);
    ASConstString(const Scaleform::GFx::ASString &);
    ASConstString(Scaleform::GFx::ASStringNode *);
    const char * ToCStr() const;
    const char * GetBuffer() const;
    unsigned int GetSize() const;
    bool IsEmpty() const;
    bool IsNull() const;
    unsigned int GetHashFlags() const;
    unsigned int GetHash() const;
    Scaleform::GFx::ASStringNode * GetNode() const;
    Scaleform::GFx::ASStringManager * GetManager() const;
    static unsigned long HashFunction(const char *, unsigned __int64);
    unsigned int GetLength() const;
    unsigned long GetCharAt(unsigned int) const;
    unsigned long GetFirstCharAt(unsigned __int64, const char **) const;
    unsigned long GetNextChar(const char **) const;
    Scaleform::GFx::ASStringNode * AppendCharNode(unsigned long) const;
    Scaleform::GFx::ASStringNode * AppendStringNode(const Scaleform::GFx::ASConstString &) const;
    Scaleform::GFx::ASStringNode * AppendStringNode(const char *) const;
    Scaleform::GFx::ASStringNode * SubstringNode(int, int) const;
    Scaleform::GFx::ASStringNode * TruncateWhitespaceNode() const;
    Scaleform::GFx::ASStringNode * ToUpperNode() const;
    Scaleform::GFx::ASStringNode * ToLowerNode() const;
    char operator[](unsigned int) const;
    Scaleform::GFx::ASConstString operator+(const Scaleform::GFx::ASConstString &) const;
    Scaleform::GFx::ASConstString operator+(const char *) const;
    bool operator==(const char *) const;
    bool operator==(const Scaleform::GFx::ASConstString &) const;
    bool operator!=(const char *) const;
    bool operator!=(const Scaleform::GFx::ASConstString &) const;
    bool operator<(const Scaleform::GFx::ASConstString &) const;
    bool operator<(const char *) const;
    bool operator>(const Scaleform::GFx::ASConstString &) const;
    bool operator>(const char *) const;
    int LocaleCompare_CaseCheck(const Scaleform::GFx::ASConstString &, bool) const;
    int LocaleCompare_CaseCheck(const char *, unsigned __int64, bool) const;
    int LocaleCompare(const char *, unsigned __int64) const;
    int LocaleCompare_CaseInsensitive(const char *, unsigned __int64) const;
    bool Compare_CaseCheck(const Scaleform::GFx::ASConstString &, bool) const;
    bool CompareBuiltIn_CaseCheck(const Scaleform::GFx::ASConstString &, bool) const;
    bool CompareBuiltIn_CaseInsensitive(const Scaleform::GFx::ASConstString &) const;
    bool Compare_CaseInsensitive_Resolved(const Scaleform::GFx::ASConstString &) const;
    bool CompareBuiltIn_CaseInsensitive_Unchecked(const Scaleform::GFx::ASConstString &) const;
    void ResolveLowercase() const;
    bool IsNotPath() const;
    void SetPathFlags(unsigned long) const;
    bool IsBuiltin() const;
    bool IsStandardMember() const;
    bool IsCaseInsensitive() const;
};

class ASString : public Scaleform::GFx::ASConstString {
public:
    struct NoCaseKey {
        NoCaseKey(const Scaleform::GFx::ASString &);
        const Scaleform::GFx::ASString * pStr;  // 0x0
    };
    struct RawCompareKey {
        RawCompareKey(const char *, unsigned __int64);
        const char * pStr;  // 0x0
        unsigned __int64 Hash;  // 0x8
    };
    ASString(const Scaleform::GFx::ASString &);
    ASString(const Scaleform::GFx::ASConstString &);
    ASString(Scaleform::GFx::ASStringNode *);
    ~ASString();
    void Clear();
    void SetNull();
    Scaleform::GFx::ASString AppendChar(unsigned long) const;
    void Append(const Scaleform::GFx::ASString &);
    void Append(const char *);
    void Append(const char *, unsigned __int64);
    Scaleform::GFx::ASString Substring(int, int) const;
    Scaleform::GFx::ASString TruncateWhitespace() const;
    Scaleform::GFx::ASString ToUpper() const;
    Scaleform::GFx::ASString ToLower() const;
    void operator=(const Scaleform::GFx::ASString &);
    void operator=(const char *);
    void operator+=(const Scaleform::GFx::ASString &);
    void operator+=(const char *);
    Scaleform::GFx::ASString operator+(const Scaleform::GFx::ASString &) const;
    Scaleform::GFx::ASString operator+(const char *) const;
    bool operator==(const Scaleform::GFx::ASString::RawCompareKey &) const;
    bool operator==(const Scaleform::GFx::ASString::NoCaseKey &) const;
    bool operator==(const char *) const;
    bool operator==(const Scaleform::GFx::ASString &) const;
    bool operator!=(const Scaleform::GFx::ASString::RawCompareKey &) const;
    bool operator!=(const Scaleform::GFx::ASString::NoCaseKey &) const;
    bool operator!=(const char *) const;
    bool operator!=(const Scaleform::GFx::ASString &) const;
    bool operator<(const Scaleform::GFx::ASString &) const;
    bool operator<(const char *) const;
    bool operator>(const Scaleform::GFx::ASString &) const;
    bool operator>(const char *) const;
    static int LocaleCompare_CaseCheck(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, bool);
    int LocaleCompare_CaseCheck(const Scaleform::GFx::ASString &, bool) const;
    static int LocaleCompare(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    int LocaleCompare(const Scaleform::GFx::ASString &) const;
    static int LocaleCompare_CaseInsensitive(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    int LocaleCompare_CaseInsensitive(const Scaleform::GFx::ASString &) const;
    void AssignNode(Scaleform::GFx::ASStringNode *);
    bool Compare_CaseCheck(const Scaleform::GFx::ASString &, bool) const;
    bool CompareBuiltIn_CaseCheck(const Scaleform::GFx::ASString &, bool) const;
    bool CompareBuiltIn_CaseInsensitive(const Scaleform::GFx::ASString &) const;
    bool Compare_CaseInsensitive_Resolved(const Scaleform::GFx::ASString &) const;
    bool CompareBuiltIn_CaseInsensitive_Unchecked(const Scaleform::GFx::ASString &) const;
};

struct ASStringKey {
    ASStringKey(const char *, unsigned __int64, unsigned __int64);
    ASStringKey(const Scaleform::GFx::ASStringKey &);
    const char * pStr;  // 0x0
    unsigned __int64 HashValue;  // 0x8
    unsigned __int64 Length;  // 0x10
};

template <class T>
class ASStringNodeHashFunc {
public:
    typedef T ValueType;
    // TODO operator(): DEPENDENT operator()(const Scaleform::GFx::ASStringKey &)
    // TODO operator(): DEPENDENT operator()(const T &)
    // TODO GetCachedHash: DEPENDENT GetCachedHash(const T &)
    // TODO SetCachedHash: DEPENDENT SetCachedHash(T &, DEPENDENT)
    static const T & GetValue(const T &);
    static T & GetValue(T &);
};

class ASStringManager : public Scaleform::RefCountBase<Scaleform::GFx::ASStringManager, 324> {
public:
    struct StringNodePage {
        Scaleform::GFx::ASStringNode Nodes[127];  // 0x0
        Scaleform::GFx::ASStringManager::StringNodePage * pNext;  // 0x13d8
    };
    struct TextPage {
        struct Entry {
            union {
                Scaleform::GFx::ASStringManager::TextPage::Entry * pNextAlloc;  // 0x0
                char Buff[16];  // 0x0
            };
        };
        Scaleform::GFx::ASStringManager::TextPage::Entry Entries[126];  // 0x0
        Scaleform::GFx::ASStringManager::TextPage * pNext;  // 0x7e0
        void * pMem;  // 0x7e8
    };
private:
    void AllocateStringNodes();
    void AllocateTextBuffers();
    Scaleform::GFx::ASStringNode * AllocStringNode();
    void FreeStringNode(Scaleform::GFx::ASStringNode *);
    char * AllocTextBuffer(const char *, unsigned __int64);
    char * AllocTextBuffer(unsigned __int64);
    void FreeTextBuffer(char *, unsigned __int64);
public:
    ASStringManager(Scaleform::MemoryHeap *);
    virtual ~ASStringManager();
    Scaleform::MemoryHeap * GetHeap() const;
    void SetLeakReportLog(Scaleform::GFx::LogState *, const char *);
    Scaleform::GFx::ASString CreateEmptyString();
    Scaleform::GFx::ASString CreateString(const wchar_t *, __int64);
    Scaleform::GFx::ASString CreateString(const Scaleform::String &);
    Scaleform::GFx::ASString CreateString(const char *, unsigned __int64);
    Scaleform::GFx::ASString CreateString(const char *);
    Scaleform::GFx::ASString CreateConstString(const char *);
    Scaleform::GFx::ASString CreateConstString(const char *, unsigned __int64, unsigned long);
    Scaleform::GFx::ASStringNode * CreateConstStringNode(const char *, unsigned __int64, unsigned long);
    Scaleform::GFx::ASStringNode * CreateStringNode(const wchar_t *, __int64);
    Scaleform::GFx::ASStringNode * CreateStringNode(const char *, unsigned __int64, const char *, unsigned __int64, const char *, unsigned __int64);
    Scaleform::GFx::ASStringNode * CreateStringNode(const char *, unsigned __int64, const char *, unsigned __int64);
    Scaleform::GFx::ASStringNode * CreateStringNode(const char *, unsigned __int64);
    Scaleform::GFx::ASStringNode * CreateStringNode(const char *);
    Scaleform::GFx::ASStringNode * GetEmptyStringNode();
    Scaleform::GFx::ASStringNode * GetNullStringNode();
    void InitBuiltinArray(Scaleform::GFx::ASStringNodeHolder *, const char **, unsigned int);
    void ReleaseBuiltinArray(Scaleform::GFx::ASStringNodeHolder *, unsigned int);
private:
    Scaleform::HashSetUncachedLH<Scaleform::GFx::ASStringNode *, Scaleform::GFx::ASStringNodeHashFunc<Scaleform::GFx::ASStringNode *>, Scaleform::GFx::ASStringNodeHashFunc<Scaleform::GFx::ASStringNode *>, 324> StringSet;  // 0x10
    Scaleform::MemoryHeap * pHeap;  // 0x18
    Scaleform::GFx::ASStringNode * pFreeStringNodes;  // 0x20
    Scaleform::GFx::ASStringManager::StringNodePage * pStringNodePages;  // 0x28
    Scaleform::GFx::ASStringManager::TextPage::Entry * pFreeTextBuffers;  // 0x30
    Scaleform::GFx::ASStringManager::TextPage * pTextBufferPages;  // 0x38
    Scaleform::GFx::ASStringNode EmptyStringNode;  // 0x40
    Scaleform::GFx::ASStringNode NullStringNode;  // 0x68
    Scaleform::Ptr<Scaleform::GFx::LogState> pLog;  // 0x90
    Scaleform::StringLH FileName;  // 0x98
};

template <class T, int U>
class ASStringBuiltinManagerT {
    // TODO ASStringBuiltinManagerT: DEPENDENT ASStringBuiltinManagerT(Scaleform::GFx::ASStringManager *, const DEPENDENT **)
    // TODO ~ASStringBuiltinManagerT: DEPENDENT ~ASStringBuiltinManagerT()
public:
    Scaleform::MemoryHeap * GetHeap() const;
    const Scaleform::GFx::ASStringNodeHolder & GetBuiltinNodeHolder(T) const;
    const Scaleform::GFx::ASString & GetBuiltin(T) const;
    // TODO CreateConstString: Scaleform::GFx::ASString CreateConstString(const DEPENDENT *, DEPENDENT)
    // TODO CreateConstString: Scaleform::GFx::ASString CreateConstString(const DEPENDENT *)
    Scaleform::GFx::ASString CreateString(const Scaleform::String &) const;
    // TODO CreateString: Scaleform::GFx::ASString CreateString(const DEPENDENT *, DEPENDENT)
    // TODO CreateString: Scaleform::GFx::ASString CreateString(const DEPENDENT *, DEPENDENT)
    // TODO CreateString: Scaleform::GFx::ASString CreateString(const DEPENDENT *)
    Scaleform::GFx::ASStringNode * GetEmptyStringNode() const;
    Scaleform::GFx::ASString CreateEmptyString() const;
    Scaleform::GFx::ASStringNode * GetNullStringNode() const;
    Scaleform::GFx::ASString CreateNullString() const;
    Scaleform::GFx::ASStringManager * GetStringManager() const;
    // TODO GetBuiltinCStr: const DEPENDENT * GetBuiltinCStr(T)
    // TODO pStaticStrings: its type differs between instantiations, such as ?
private:
    Scaleform::GFx::ASStringNodeHolder Builtins[65];
    Scaleform::GFx::ASStringManager * pStringManager;
};

struct ASStringHashFunctor {
    unsigned __int64 operator()(const Scaleform::GFx::ASString::RawCompareKey &) const;
    unsigned __int64 operator()(const Scaleform::GFx::ASString::NoCaseKey &) const;
    unsigned __int64 operator()(const Scaleform::GFx::ASString &) const;
};

template <class T, class U>
class ASStringHashBase : public U {
public:
    typedef Scaleform::GFx::ASStringHashBase<T, Scaleform::HashLH<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor, 324, Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF> > > SelfType;
    ASStringHashBase(const Scaleform::GFx::ASStringHashBase<T, Scaleform::HashLH<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor, 324, Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF> > > &);
    ASStringHashBase(int);
    ASStringHashBase();
    ~ASStringHashBase();
    void operator=(const Scaleform::GFx::ASStringHashBase<T, Scaleform::HashLH<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor, 324, Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF> > > &);
    T * GetCaseInsensitive(const Scaleform::GFx::ASString &);
    const T * GetCaseInsensitive(const Scaleform::GFx::ASString &) const;
    bool GetCaseInsensitive(const Scaleform::GFx::ASString &, T *) const;
    T * GetCaseCheck(const Scaleform::GFx::ASString &, bool);
    const T * GetCaseCheck(const Scaleform::GFx::ASString &, bool) const;
    bool GetCaseCheck(const Scaleform::GFx::ASString &, T *, bool) const;
    typename Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF> >::Iterator FindCaseInsensitive(const Scaleform::GFx::ASString &);
    typename Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>, typename Scaleform::HashNode<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor>::NodeHashF> >::Iterator FindCaseCheck(const Scaleform::GFx::ASString &, bool);
    void SetCaseCheck(const Scaleform::GFx::ASString &, const T &, bool);
    void RemoveCaseInsensitive(const Scaleform::GFx::ASString &);
    void RemoveCaseCheck(const Scaleform::GFx::ASString &, bool);
};

template <class T>
class ASStringHash : public Scaleform::GFx::ASStringHashBase<T, Scaleform::HashUncachedLH<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor, 324> > {
public:
    typedef Scaleform::GFx::ASStringHash<T> SelfType;
    typedef Scaleform::GFx::ASStringHashBase<T, Scaleform::HashUncachedLH<Scaleform::GFx::ASString, T, Scaleform::GFx::ASStringHashFunctor, 324> > BaseType;
};

}  // namespace GFx

}  // namespace Scaleform
