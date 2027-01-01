#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementPlayIdleResult;

namespace BSPathingStream {

// How a type goes through a pathing stream. Classes do it themselves, everything else has a specialization.
template <class T>
struct Trait {
    static bool Write(BSPathingStreamWrite &arStream, const T &arVal) {
        arVal.Write(arStream);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, T &arVal) {
        arVal.Read(arStream);
        return true;
    }

    static T GetDefault() { return T(); }
};

}  // namespace BSPathingStream

class BSPathingStreamRead {
    template <class T>
    friend struct BSPathingStream::Trait;

    virtual bool DoRead(bool &) = 0;
    virtual bool DoRead(char &) = 0;
    virtual bool DoRead(unsigned char &) = 0;
    virtual bool DoRead(short &) = 0;
    virtual bool DoRead(unsigned short &) = 0;
    virtual bool DoRead(int &) = 0;
    virtual bool DoRead(unsigned int &) = 0;
    virtual bool DoRead(__int64 &) = 0;
    virtual bool DoRead(unsigned __int64 &) = 0;
    virtual bool DoRead(float &) = 0;
    virtual bool DoRead(BSFixedString &) = 0;
    virtual bool DoReadNumericID(unsigned int &) = 0;
    virtual bool DoReadNumericID(unsigned int &, bool &) = 0;
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest> &);
    virtual bool DoReadPathingSolution(BSTSmartPointer<BSPathingSolution> &);
    virtual bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult> &);

public:
    BSPathingStreamRead() {}
    virtual ~BSPathingStreamRead() {}

    virtual unsigned int GetType() const = 0;
    virtual unsigned int GetStaticDataVersionNumber() const = 0;
    virtual unsigned int GetDynamicDataVersionNumber() const = 0;

    template <class T>
    bool Read(T &arRetVal) {
        return BSPathingStream::Trait<T>::Read(*this, arRetVal);
    }

    bool ReadNumericID(unsigned int &arRetID) { return DoReadNumericID(arRetID); }

    bool ReadNumericID(unsigned int &arRetID, bool &arbSavedNonNull) { return DoReadNumericID(arRetID, arbSavedNonNull); }

    template <class T>
    bool ReadEnum(T &areRetValue) {
        unsigned int iValue;
        bool bRet = Read(iValue);
        areRetValue = (T)iValue;
        return bRet;
    }

    template <class Allocator>
    bool ReadNumericIDArray(BSTArray<unsigned int, Allocator> &arRetArray) {
        unsigned int iSize;
        Read(iSize);
        arRetArray.SetSize(iSize);
        for (unsigned int i = 0; i < iSize; i++)
            ReadNumericID(arRetArray[i]);
        return true;
    }
};

class BSPathingStreamWrite {
    template <class T>
    friend struct BSPathingStream::Trait;

    virtual bool DoWrite(bool) = 0;
    virtual bool DoWrite(char) = 0;
    virtual bool DoWrite(unsigned char) = 0;
    virtual bool DoWrite(short) = 0;
    virtual bool DoWrite(unsigned short) = 0;
    virtual bool DoWrite(int) = 0;
    virtual bool DoWrite(unsigned int) = 0;
    virtual bool DoWrite(__int64) = 0;
    virtual bool DoWrite(unsigned __int64) = 0;
    virtual bool DoWrite(float) = 0;
    virtual bool DoWrite(const BSFixedString &) = 0;
    virtual bool DoWriteNumericID(unsigned int) = 0;
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest> &);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution> &);
    virtual bool DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult> &);

public:
    BSPathingStreamWrite() {}
    virtual ~BSPathingStreamWrite() {}

    virtual unsigned int GetType() const = 0;

    template <class T>
    bool Write(const T &arVal) {
        return BSPathingStream::Trait<T>::Write(*this, arVal);
    }

    bool WriteNumericID(unsigned int arRetID) { return DoWriteNumericID(arRetID); }

    template <class T>
    bool WriteEnum(T aeValue) {
        return Write((unsigned int)aeValue);
    }

    template <class Allocator>
    bool WriteNumericIDArray(const BSTArray<unsigned int, Allocator> &arArray) {
        unsigned int iSize = arArray.QSize();
        Write(iSize);
        for (unsigned int i = 0; i < iSize; i++)
            WriteNumericID(arArray[i]);
        return true;
    }
};

namespace BSPathingStream {

template <>
struct Trait<bool> {
    static bool Write(BSPathingStreamWrite &arStream, bool abVal) { return arStream.DoWrite(abVal); }
    static bool Read(BSPathingStreamRead &arStream, bool &arbVal) { return arStream.DoRead(arbVal); }
    static bool GetDefault() { return false; }
};

template <>
struct Trait<char> {
    static bool Write(BSPathingStreamWrite &arStream, char acVal) { return arStream.DoWrite(acVal); }
    static bool Read(BSPathingStreamRead &arStream, char &arcVal) { return arStream.DoRead(arcVal); }
    static char GetDefault() { return 0; }
};

template <>
struct Trait<unsigned char> {
    static bool Write(BSPathingStreamWrite &arStream, unsigned char aucVal) { return arStream.DoWrite(aucVal); }
    static bool Read(BSPathingStreamRead &arStream, unsigned char &arucVal) { return arStream.DoRead(arucVal); }
    static unsigned char GetDefault() { return 0; }
};

template <>
struct Trait<short> {
    static bool Write(BSPathingStreamWrite &arStream, short asVal) { return arStream.DoWrite(asVal); }
    static bool Read(BSPathingStreamRead &arStream, short &arsVal) { return arStream.DoRead(arsVal); }
    static short GetDefault() { return 0; }
};

template <>
struct Trait<unsigned short> {
    static bool Write(BSPathingStreamWrite &arStream, unsigned short ausVal) { return arStream.DoWrite(ausVal); }
    static bool Read(BSPathingStreamRead &arStream, unsigned short &arusVal) { return arStream.DoRead(arusVal); }
    static unsigned short GetDefault() { return 0; }
};

template <>
struct Trait<int> {
    static bool Write(BSPathingStreamWrite &arStream, int aiVal) { return arStream.DoWrite(aiVal); }
    static bool Read(BSPathingStreamRead &arStream, int &ariVal) { return arStream.DoRead(ariVal); }
    static int GetDefault() { return 0; }
};

template <>
struct Trait<unsigned int> {
    static bool Write(BSPathingStreamWrite &arStream, unsigned int auiVal) { return arStream.DoWrite(auiVal); }
    static bool Read(BSPathingStreamRead &arStream, unsigned int &aruiVal) { return arStream.DoRead(aruiVal); }
    static unsigned int GetDefault() { return 0; }
};

template <>
struct Trait<__int64> {
    static bool Write(BSPathingStreamWrite &arStream, __int64 aiVal) { return arStream.DoWrite(aiVal); }
    static bool Read(BSPathingStreamRead &arStream, __int64 &ariVal) { return arStream.DoRead(ariVal); }
    static __int64 GetDefault() { return 0; }
};

template <>
struct Trait<unsigned __int64> {
    static bool Write(BSPathingStreamWrite &arStream, unsigned __int64 auiVal) { return arStream.DoWrite(auiVal); }
    static bool Read(BSPathingStreamRead &arStream, unsigned __int64 &aruiVal) { return arStream.DoRead(aruiVal); }
    static unsigned __int64 GetDefault() { return 0; }
};

template <>
struct Trait<float> {
    static bool Write(BSPathingStreamWrite &arStream, float afVal) { return arStream.DoWrite(afVal); }
    static bool Read(BSPathingStreamRead &arStream, float &arfVal) { return arStream.DoRead(arfVal); }
    static float GetDefault() { return 0.0f; }
};

template <>
struct Trait<BSFixedString> {
    static bool Write(BSPathingStreamWrite &arStream, const BSFixedString &arVal) { return arStream.DoWrite(arVal); }
    static bool Read(BSPathingStreamRead &arStream, BSFixedString &arVal) { return arStream.DoRead(arVal); }
    static BSFixedString GetDefault() { return BSFixedString(); }
};

template <>
struct Trait<BSTSmartPointer<BSPathingRequest> > {
    static bool Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<BSPathingRequest> &arspVal) {
        return arStream.DoWritePathingRequest(arspVal);
    }
    static bool Read(BSPathingStreamRead &arStream, BSTSmartPointer<BSPathingRequest> &arspVal) {
        return arStream.DoReadPathingRequest(arspVal);
    }
};

template <>
struct Trait<BSTSmartPointer<BSPathingSolution> > {
    static bool Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<BSPathingSolution> &arspVal) {
        return arStream.DoWritePathingSolution(arspVal);
    }
    static bool Read(BSPathingStreamRead &arStream, BSTSmartPointer<BSPathingSolution> &arspVal) {
        return arStream.DoReadPathingSolution(arspVal);
    }
};

template <>
struct Trait<BSTSmartPointer<IMovementPlayIdleResult> > {
    static bool Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<IMovementPlayIdleResult> &arspVal) {
        return arStream.DoWritePlayIdleResult(arspVal);
    }
    static bool Read(BSPathingStreamRead &arStream, BSTSmartPointer<IMovementPlayIdleResult> &arspVal) {
        return arStream.DoReadPlayIdleResult(arspVal);
    }
};

}  // namespace BSPathingStream
