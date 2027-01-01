#pragma once

namespace BSTIOStream { template <class T> class TIStream; template <class T> class TOStream; }

namespace BSTIOStream {

template <class T>
class TIStream : protected T {
    // TODO ~TIStream: DEPENDENT ~TIStream()
    // TODO TIStream: DEPENDENT TIStream(const BSTIOStream::TIStream<T> &)
    // TODO TIStream: DEPENDENT TIStream()
    // TODO TIStream: DEPENDENT TIStream(const T &)
    // TODO QValid: DEPENDENT QValid()
    // TODO QTotalSize: DEPENDENT QTotalSize()
    // TODO QFileName: const DEPENDENT * QFileName()
    // TODO Read: DEPENDENT Read(DEPENDENT *, DEPENDENT)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    // TODO operator>>: BSTIOStream::TIStream<T> & operator>>(DEPENDENT &)
    const BSTIOStream::TIStream<T> & operator=(const BSTIOStream::TIStream<T> &);
};

template <class T>
class TOStream : public T {
    // TODO ~TOStream: DEPENDENT ~TOStream()
    // TODO TOStream: DEPENDENT TOStream(const BSTIOStream::TOStream<T> &)
    // TODO TOStream: DEPENDENT TOStream()
    // TODO TOStream: DEPENDENT TOStream(const T &)
    // TODO QValid: DEPENDENT QValid()
    // TODO Write: DEPENDENT Write(const DEPENDENT *, DEPENDENT)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    // TODO operator<<: BSTIOStream::TOStream<T> & operator<<(const DEPENDENT &)
    const BSTIOStream::TOStream<T> & operator=(const BSTIOStream::TOStream<T> &);
};

}  // namespace BSTIOStream
