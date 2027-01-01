#pragma once

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingStreamRead {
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
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &);
public:
    virtual ~BSPathingStreamRead();
    virtual unsigned int GetType() const = 0;
    virtual unsigned int GetStaticDataVersionNumber() const = 0;
    virtual unsigned int GetDynamicDataVersionNumber() const = 0;
    BSPathingStreamRead();
    bool ReadNumericID(unsigned int & arRetID, bool & arbSavedNonNull);
    bool ReadNumericID(unsigned int & arRetID);
};

class BSPathingStreamWrite {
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
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &);
public:
    virtual ~BSPathingStreamWrite();
    virtual unsigned int GetType() const = 0;
    BSPathingStreamWrite();
    bool WriteNumericID(unsigned int arRetID);
};
