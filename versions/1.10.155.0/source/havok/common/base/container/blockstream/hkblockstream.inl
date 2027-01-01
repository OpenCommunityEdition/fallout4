#pragma once

template <class T>
__forceinline hkBlockStream<T>::hkBlockStream() {}

template <class T>
__forceinline hkBlockStream<T>::~hkBlockStream() {}

template <class T>
__forceinline void hkBlockStream<T>::clearAndSteal(hkThreadLocalBlockStreamAllocator *allocator, hkBlockStream<T> *stream) {
    clear(allocator);
    append(allocator, stream);
}

template <class T>
__forceinline T *hkBlockStream<T>::Writer::write16(const T *__restrict data, int numBytes) {
    T *dest = reserve(numBytes);
    hkString::memCpy16NonEmpty(dest, data, numBytes >> 4);
    this->advance(numBytes);
    return dest;
}

template <class T>
template <class U>
__forceinline U *hkBlockStream<T>::Writer::write16(const U *__restrict data, int numBytes) {
    U *dest = this->template reserve<U>(numBytes);
    hkString::memCpy16NonEmpty(dest, data, numBytes >> 4);
    this->advance(numBytes);
    return dest;
}

template <class T>
__forceinline T *hkBlockStream<T>::Writer::write16(const T *__restrict data) {
    return write16(data, data->getSizeInBytes());
}

template <class T>
__forceinline T *hkBlockStream<T>::Writer::advanceAndReserveNext(int thisElemSize, int maxBytesNext) {
    return static_cast<T *>(hkBlockStreamBase::Writer::advanceAndReserveNext(thisElemSize, maxBytesNext));
}

template <class T>
__forceinline T *hkBlockStream<T>::Writer::reserve(int numBytes) {
    return static_cast<T *>(this->reserveBytes(numBytes));
}

template <class T>
template <class U>
__forceinline U *hkBlockStream<T>::Writer::reserve() {
    return static_cast<U *>(this->reserveBytes(sizeof(U)));
}

template <class T>
template <class U>
__forceinline U *hkBlockStream<T>::Writer::reserve(int numBytes) {
    return static_cast<U *>(this->reserveBytes(numBytes));
}

template <class T>
__forceinline int hkBlockStream<T>::Writer::getBlockBytesLeft() const {
    return hkBlockStreamBase::Writer::getBlockBytesLeft();
}

template <class T>
__forceinline const T *hkBlockStream<T>::Reader::advanceAndAccessNext(int thisElemSize) {
    return static_cast<const T *>(hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize));
}

template <class T>
template <class U>
__forceinline const U *hkBlockStream<T>::Reader::advanceAndAccessNext(int thisElemSize) {
    return static_cast<const U *>(hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize));
}

template <class T>
template <class U>
__forceinline const U *hkBlockStream<T>::Reader::advanceAndAccessNext() {
    return static_cast<const U *>(hkBlockStreamBase::Reader::advanceAndAccessNext(sizeof(U)));
}

template <class T>
__forceinline const T *hkBlockStream<T>::Reader::access() {
    return static_cast<const T *>(hkBlockStreamBase::Reader::access());
}

template <class T>
template <class U>
__forceinline const U *hkBlockStream<T>::Reader::access() {
    return static_cast<const U *>(hkBlockStreamBase::Reader::access());
}

template <class T>
__forceinline const T *hkBlockStream<T>::Reader::advanceAndAccessNext(const T *__restrict thisElem) {
    return advanceAndAccessNext(thisElem->getSizeInBytes());
}

template <class T>
__forceinline T *hkBlockStream<T>::Modifier::advanceAndAccessNext(int thisElemSize) {
    return static_cast<T *>(hkBlockStreamBase::Modifier::advanceAndAccessNext(thisElemSize));
}

template <class T>
template <class U>
__forceinline U *hkBlockStream<T>::Modifier::advanceAndAccessNext(int thisElemSize) {
    return static_cast<U *>(hkBlockStreamBase::Modifier::advanceAndAccessNext(thisElemSize));
}

template <class T>
template <class U>
__forceinline U *hkBlockStream<T>::Modifier::batchAdvanceAndAccessNext(unsigned int count, int thisElemSize) {
    return static_cast<U *>(hkBlockStreamBase::Modifier::batchAdvanceAndAccessNext(count, thisElemSize));
}

template <class T>
__forceinline T *hkBlockStream<T>::Modifier::access() {
    return static_cast<T *>(hkBlockStreamBase::Modifier::access());
}

template <class T>
template <class U>
__forceinline U *hkBlockStream<T>::Modifier::access() {
    return static_cast<U *>(hkBlockStreamBase::Modifier::access());
}

template <class T>
__forceinline void hkBlockStream<T>::Consumer::setToRange(hkThreadLocalBlockStreamAllocator *allocator, hkBlockStream<T> *stream,
    hkBlockStream<T> *streamPpu, const hkBlockStreamBase::Range *range) {
    hkBlockStreamBase::Consumer::setToRange(allocator, stream, streamPpu, range);
}

template <class T>
__forceinline const T *hkBlockStream<T>::Consumer::access() {
    return static_cast<const T *>(hkBlockStreamBase::Reader::access());
}

template <class T>
__forceinline const T *hkBlockStream<T>::Consumer::consumeAndAccessNext(int thisElemSize) {
    return static_cast<const T *>(hkBlockStreamBase::Consumer::consumeAndAccessNext(thisElemSize));
}

template <class T>
__forceinline const T *hkBlockStream<T>::Consumer::consumeAndAccessNext(const T *__restrict thisElem) {
    return consumeAndAccessNext(thisElem->getSizeInBytes());
}
