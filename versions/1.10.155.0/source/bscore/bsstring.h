#pragma once

template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, int U> class FixedLengthMemoryManagementPol;
template <int T> class BSStaticStringT;

template <class T, int U>
class DynamicMemoryManagementPol {
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T *& arpArray);
    void Deallocate(T *& arpArray);
    void Swap(T *&, unsigned short, T *&, unsigned short);
private:
    DynamicMemoryManagementPol(const DynamicMemoryManagementPol<T, -1> &);
protected:
    DynamicMemoryManagementPol();
    ~DynamicMemoryManagementPol();
private:
    DynamicMemoryManagementPol<T, -1> & operator=(const DynamicMemoryManagementPol<T, -1> &);
};

template <class T, int U>
class FixedLengthMemoryManagementPol {
protected:
    unsigned __int64 Allocate(unsigned __int64, char *&);
    void Deallocate(char *& arpArray);
    void Swap(char *&, unsigned short, char *&, unsigned short);
private:
    FixedLengthMemoryManagementPol(const FixedLengthMemoryManagementPol<char, U> &);
protected:
    FixedLengthMemoryManagementPol();
    ~FixedLengthMemoryManagementPol();
private:
    FixedLengthMemoryManagementPol<char, U> & operator=(const FixedLengthMemoryManagementPol<char, U> &);
    char pMemberString[U];
};

template <class T, int U, template <class, int> class V>
class BSStringT : private V<T, U> {
public:
    typedef BSStringT<T, U, V> TheBaseStringType;
    typedef BSStringT<T, U, V> MyType;
    typedef V<T, U> MemoryManagementType;
protected:
    void Swap(BSStringT<T, U, V> && amString);
public:
    BSStringT(BSStringT<T, U, V> && apString);
    BSStringT(const BSStringT<T, U, V> & apString);
    BSStringT(const T * apString);
    BSStringT();
    ~BSStringT();
    bool Set(const BSStringT<T, U, V> & arString);
    bool Set(const T * apString, unsigned __int64 auiMaxLen);
    const T * QString() const;
    unsigned __int64 QByteLength() const;
    unsigned __int64 QByteLengthWithNull() const;
    unsigned __int64 QLength() const;
    unsigned __int64 QMaxLength() const;
    void Fill(T);
    int VSPrintF(const T * apFormat, char * aList);
    int SPrintF(const T * apFormat, ...);
    int StrCmp(const BSStringT<T, U, V> & arString, bool abIgnoreCase) const;
    int StrCmp(const T * arString, bool abIgnoreCase) const;
    void MakeUpper();
    void MakeLower();
    void SetChar(unsigned __int64 auiIndex, const T & arChar);
    BSStringT<T, U, V> & operator=(BSStringT<T, U, V> && apString);
    BSStringT<T, U, V> & operator=(const BSStringT<T, U, V> & apString);
    BSStringT<T, U, V> & operator=(const T * apString);
    BSStringT<T, U, V> & operator<<(const BSStringT<T, U, V> & apString);
    BSStringT<T, U, V> & operator<<(const T * apString);
    bool operator==(const BSStringT<T, U, V> & arString) const;
    bool operator==(const T * arString) const;
    bool operator!=(const BSStringT<T, U, V> & arString) const;
    bool operator!=(const T * arString) const;
    BSStringT<T, U, V> & operator+=(const BSStringT<T, U, V> & apString);
    BSStringT<T, U, V> & operator+=(const T * apString);
    bool IsEmpty() const;
    operator const T *() const;
protected:
    void SetLength(unsigned __int64 auiLen);
    void SetMaxLength(unsigned __int64 auiLen);
    void CopyFrom(unsigned __int64 auiDestOffset, const T * apSrcStart, unsigned __int64 auiElemCount);
private:
    void Init();
protected:
    T * pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSStringHelperStruct {

template <class T>
struct EmptyString {
    static const T * QEmpty();
};

}  // namespace BSStringHelperStruct

template <int T>
class BSStaticStringT : public BSStringT<char, T, FixedLengthMemoryManagementPol> {
public:
    typedef BSStringT<char, T, FixedLengthMemoryManagementPol> MyBase;
    typedef BSStaticStringT<T> MyType;
    BSStaticStringT(BSStaticStringT<T> && apString);
    BSStaticStringT(const BSStaticStringT<T> & apString);
    BSStaticStringT(const char * apString);
    BSStaticStringT();
    BSStaticStringT<T> & operator=(BSStaticStringT<T> && apString);
    BSStaticStringT<T> & operator=(const BSStaticStringT<T> & apString);
    BSStaticStringT<T> & operator=(const char * apString);
    BSStaticStringT<T> & operator+=(const BSStaticStringT<T> & apString);
    BSStaticStringT<T> & operator+=(const char * apString);
};
