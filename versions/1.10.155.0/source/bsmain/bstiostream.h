#pragma once

// Streams for reading and writing. T does the work, and the stream has nothing of its own.
namespace BSTIOStream {

template <class T>
class TIStream : protected T {
public:
    TIStream() {}
    TIStream(const T &aRhs) : T(aRhs) {}
    virtual ~TIStream() {}

    bool QValid() const { return T::QValid(); }
    unsigned int QTotalSize() const { return T::QTotalSize(); }
    const char *QFileName() const { return T::QFileName(); }

    unsigned int Read(void *apDest, unsigned int auiBytes) { return T::Read(apDest, auiBytes); }

    TIStream<T> &operator>>(char &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(unsigned char &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(short &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(unsigned short &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(int &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(unsigned int &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(__int64 &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(unsigned __int64 &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(float &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

    TIStream<T> &operator>>(double &arDest) {
        Read(&arDest, sizeof(arDest));
        return *this;
    }

private:
    TIStream(const TIStream<T> &);
    const TIStream<T> &operator=(const TIStream<T> &);
};

template <class T>
class TOStream : protected T {
public:
    TOStream() {}
    TOStream(const T &aRhs) : T(aRhs) {}
    virtual ~TOStream() {}

    bool QValid() const { return T::QValid(); }

    unsigned int Write(const void *apSource, unsigned int auiBytes) { return T::Write(apSource, auiBytes); }

    TOStream<T> &operator<<(const char &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const unsigned char &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const short &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const unsigned short &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const int &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const unsigned int &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const __int64 &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const unsigned __int64 &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const float &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

    TOStream<T> &operator<<(const double &arSource) {
        Write(&arSource, sizeof(arSource));
        return *this;
    }

private:
    TOStream(const TOStream<T> &);
    const TOStream<T> &operator=(const TOStream<T> &);
};

}  // namespace BSTIOStream
