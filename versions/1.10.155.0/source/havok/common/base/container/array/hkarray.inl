#pragma once

template <class T>
__forceinline T &hkArrayBase<T>::operator[](int i) {
    return m_data[i];
}

template <class T>
__forceinline const T &hkArrayBase<T>::operator[](int i) const {
    return m_data[i];
}

template <class T>
__forceinline T &hkArrayBase<T>::back() {
    return m_data[m_size - 1];
}

template <class T>
__forceinline const T &hkArrayBase<T>::back() const {
    return m_data[m_size - 1];
}

template <class T>
__forceinline int hkArrayBase<T>::getSize() const {
    return m_size;
}

template <class T>
__forceinline int hkArrayBase<T>::getCapacity() const {
    return m_capacityAndFlags & CAPACITY_MASK;
}

template <class T>
__forceinline int hkArrayBase<T>::getCapacityAndFlags() const {
    return m_capacityAndFlags;
}

template <class T>
__forceinline hkBool hkArrayBase<T>::isEmpty() const {
    return m_size == 0;
}

template <class T>
__forceinline hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator &alloc, int n) {
    if (getCapacity() < n) {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }
    return HK_SUCCESS;
}

template <class T>
__forceinline hkResult hkArrayBase<T>::_reserve(hkMemoryAllocator &alloc, int n) {
    const int capacity = getCapacity();
    if (capacity < n) {
        const int doubled = 2 * capacity;
        return hkArrayUtil::_reserve(alloc, this, n < doubled ? doubled : n, sizeof(T));
    }
    return HK_SUCCESS;
}

template <class T>
__forceinline void hkArrayBase<T>::clear() {
    hkArrayUtil::destruct(m_data, m_size, typename hkTrait::IsPodType<T>::type());
    m_size = 0;
}

template <class T>
__forceinline void hkArrayBase<T>::copy(T *dst, const T *src, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

template <class T>
__forceinline hkArrayBase<T>::hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

// What needs no constructor is not moved into the new memory, so none is taken before the old one is free.
template <class T>
__forceinline hkArrayBase<T> &hkArrayBase<T>::copyFromArray(hkMemoryAllocator &alloc, const hkArrayBase<T> &a, hkTrait::TraitBool<true>) {
    if (getCapacity() < a.getSize()) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc._bufFree<T>(m_data, getCapacity());
        }
        int n = a.getSize();
        m_data = alloc._bufAlloc<T>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.getSize();
    copy(m_data, a.m_data, m_size);
    return *this;
}

template <class T>
__forceinline hkArrayBase<T> &hkArrayBase<T>::copyFromArray(hkMemoryAllocator &alloc, const hkArrayBase<T> &a, hkTrait::TraitBool<false>) {
    const int oldSize = m_size;
    const int newSize = a.getSize();
    const int numCopied = newSize > oldSize ? oldSize : newSize;
    _reserve(alloc, newSize);
    hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TraitBool<false>());
    copy(m_data, a.m_data, numCopied);
    hkArrayUtil::constructWithArray(m_data + numCopied, newSize - numCopied, a.m_data + numCopied, hkTrait::TraitBool<false>());
    m_size = newSize;
    return *this;
}

template <class T>
__forceinline hkArrayBase<T>::hkArrayBase(T *ptr, int size, int capacity)
    : m_data(ptr), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {}

template <class T>
__forceinline hkArrayBase<T>::~hkArrayBase() {}

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator &alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        alloc._bufFree<T>(m_data, getCapacity());
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_optimizeCapacity(hkMemoryAllocator &alloc, int numFreeElemsLeft, unsigned int shrinkExact) {
    const int capacity = shrinkExact ? m_size + numFreeElemsLeft : hkNextPowerOf2(m_size + numFreeElemsLeft);
    if (capacity < getCapacity()) {
        hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, capacity);
    }
}

template <class T>
__forceinline void hkArrayBase<T>::removeAt(int index) {
    hkArrayUtil::destruct(m_data + index, 1, typename hkTrait::IsPodType<T>::type());
    m_size--;
    if (m_size != index) {
        hkMemUtil::memCpyOneAligned<sizeof(T), __alignof(T)>(m_data + index, m_data + m_size);
    }
}

template <class T>
__forceinline void hkArrayBase<T>::removeAtAndCopy(int index) {
    hkArrayUtil::destruct(m_data + index, 1, typename hkTrait::IsPodType<T>::type());
    m_size--;
    hkMemUtil::memCpy<__alignof(T)>(m_data + index, m_data + index + 1, (m_size - index) * sizeof(T));
}

template <class T>
__forceinline void hkArrayBase<T>::removeAtAndCopy(int index, int numToRemove) {
    hkArrayUtil::destruct(m_data + index, numToRemove, typename hkTrait::IsPodType<T>::type());
    m_size -= numToRemove;
    hkMemUtil::memCpy<__alignof(T)>(m_data + index, m_data + index + numToRemove, (m_size - index) * sizeof(T));
}

template <class T>
__forceinline int hkArrayBase<T>::indexOf(const T &t, int startIdx, int endIdx) const {
    if (endIdx < 0) {
        endIdx = m_size;
    }
    for (int i = startIdx; i < endIdx; ++i) {
        if (m_data[i] == t) {
            return i;
        }
    }
    return -1;
}

template <class T>
__forceinline int hkArrayBase<T>::lastIndexOf(const T &t) const {
    for (int i = m_size - 1; i >= 0; --i) {
        if (m_data[i] == t) {
            return i;
        }
    }
    return -1;
}

template <class T>
__forceinline void hkArrayBase<T>::popBack(int numToRemove) {
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove, typename hkTrait::IsPodType<T>::type());
    m_size -= numToRemove;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator &alloc, const T &t) {
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, t, typename hkTrait::IsPodType<T>::type());
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::pushBackUnchecked(const T &t) {
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, t, typename hkTrait::IsPodType<T>::type());
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator &alloc, int n) {
    _reserve(alloc, n);
    hkArrayUtil::destruct(m_data + n, m_size - n, typename hkTrait::IsPodType<T>::type());
    hkArrayUtil::construct(m_data + m_size, n - m_size, typename hkTrait::IsPodType<T>::type());
    m_size = n;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator &alloc, int n, const T &fill) {
    _reserve(alloc, n);
    hkArrayUtil::destruct(m_data + n, m_size - n, typename hkTrait::IsPodType<T>::type());
    hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill, typename hkTrait::IsPodType<T>::type());
    m_size = n;
}

template <class T>
__forceinline hkResult hkArrayBase<T>::_trySetSize(hkMemoryAllocator &alloc, int n) {
    hkResult result = _reserve(alloc, n);
    if (result == HK_SUCCESS) {
        hkArrayUtil::destruct(m_data + n, m_size - n, typename hkTrait::IsPodType<T>::type());
        hkArrayUtil::construct(m_data + m_size, n - m_size, typename hkTrait::IsPodType<T>::type());
        m_size = n;
    }
    return result;
}

template <class T>
__forceinline void hkArrayBase<T>::setSizeUnchecked(int n) {
    hkArrayUtil::destruct(m_data + n, m_size - n, typename hkTrait::IsPodType<T>::type());
    hkArrayUtil::construct(m_data + m_size, n - m_size, typename hkTrait::IsPodType<T>::type());
    m_size = n;
}

template <class T>
__forceinline T *hkArrayBase<T>::_expandBy(hkMemoryAllocator &alloc, int n) {
    const int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    hkArrayUtil::construct(m_data + oldSize, n, typename hkTrait::IsPodType<T>::type());
    m_size += n;
    return m_data + oldSize;
}

template <class T>
__forceinline T &hkArrayBase<T>::_expandOne(hkMemoryAllocator &alloc) {
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, typename hkTrait::IsPodType<T>::type());
    return m_data[m_size++];
}

template <class T>
__forceinline T *hkArrayBase<T>::expandByUnchecked(int n) {
    const int oldSize = m_size;
    m_size = oldSize + n;
    hkArrayUtil::construct(m_data + oldSize, m_size - oldSize, typename hkTrait::IsPodType<T>::type());
    return m_data + oldSize;
}

template <class T>
void hkArrayBase<T>::_spliceInto(hkMemoryAllocator &alloc, int index, int numToDelete, const T *p, int numToInsert) {
    const int newSize = m_size - numToDelete + numToInsert;
    const int numTail = m_size - index - numToDelete;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkArrayUtil::destruct(m_data + index, numToDelete, typename hkTrait::IsPodType<T>::type());
    hkMemUtil::memMove(m_data + index + numToInsert, m_data + index + numToDelete, numTail * sizeof(T));
    hkArrayUtil::constructWithArray(m_data + index, numToInsert, p, typename hkTrait::IsPodType<T>::type());
    m_size = newSize;
}

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator &alloc, int index, const T *p, int numToInsert) {
    _spliceInto(alloc, index, 0, p, numToInsert);
}

template <class T>
void hkArrayBase<T>::_append(hkMemoryAllocator &alloc, const T *p, int numToInsert) {
    const int newSize = m_size + numToInsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkArrayUtil::constructWithArray(m_data + m_size, numToInsert, p, typename hkTrait::IsPodType<T>::type());
    m_size = newSize;
}

template <class T>
__forceinline T *hkArrayBase<T>::_expandAt(hkMemoryAllocator &alloc, int index, int numToInsert) {
    const int newSize = m_size + numToInsert;
    const int numTail = m_size - index;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkMemUtil::memMove(m_data + index + numToInsert, m_data + index, numTail * sizeof(T));
    hkArrayUtil::construct(m_data + index, numToInsert, typename hkTrait::IsPodType<T>::type());
    m_size = newSize;
    return m_data + index;
}

template <class T>
__forceinline void hkArrayBase<T>::_insertAt(hkMemoryAllocator &alloc, int index, const T &t) {
    _insertAt(alloc, index, &t, 1);
}

template <class T>
__forceinline void hkArrayBase<T>::removeAllAndCopy(const T &t) {
    int numLeft = 0;
    for (int i = 0; i < m_size; ++i) {
        if (!(m_data[i] == t)) {
            m_data[numLeft++] = m_data[i];
        }
    }
    hkArrayUtil::destruct(m_data + numLeft, m_size - numLeft, typename hkTrait::IsPodType<T>::type());
    m_size = numLeft;
}

template <class T>
__forceinline hkBool hkArrayBase<T>::tryPushBack(const T &t) {
    if (m_size == getCapacity()) {
        return false;
    }
    pushBackUnchecked(t);
    return true;
}

template <class T>
__forceinline T *hkArrayBase<T>::begin() {
    return m_data;
}

template <class T>
__forceinline T *hkArrayBase<T>::end() {
    return m_data + m_size;
}

template <class T>
__forceinline const T *hkArrayBase<T>::begin() const {
    return m_data;
}

template <class T>
__forceinline const T *hkArrayBase<T>::end() const {
    return m_data + m_size;
}

template <class T>
__forceinline void hkArrayBase<T>::_setDataUnchecked(T *ptr, int size, int capacityAndFlags) {
    m_data = ptr;
    m_size = size;
    m_capacityAndFlags = capacityAndFlags;
}

template <class T>
__forceinline void hkArrayBase<T>::_setData(T *ptr, int size, int capacityAndFlags, hkTrait::TraitBool<true>) {
    _setDataUnchecked(ptr, size, capacityAndFlags);
}

template <class T>
__forceinline void hkArrayBase<T>::setDataAutoFree(T *ptr, int size, int capacity) {
    _setData(ptr, size, capacity, typename hkTrait::IsPodType<T>::type());
}

template <class T>
__forceinline void hkArrayBase<T>::setDataUserFree(T *ptr, int size, int capacity) {
    _setData(ptr, size, capacity | DONT_DEALLOCATE_FLAG, typename hkTrait::IsPodType<T>::type());
}

template <class T, class Allocator>
__forceinline hkArray<T, Allocator>::~hkArray() {
    clearAndDeallocate();
}

template <class T, class Allocator>
__forceinline hkArray<T, Allocator>::hkArray(int n) {
    const int size = n;
    T *ptr = n ? Allocator().get(this).template _bufAlloc<T>(n) : 0;
    this->_setDataUnchecked(ptr, size, n ? n : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    hkArrayUtil::construct(ptr, size, typename hkTrait::IsPodType<T>::type());
}

template <class T, class Allocator>
__forceinline hkArray<T, Allocator>::hkArray(int n, const T &t) {
    const int size = n;
    T *ptr = n ? Allocator().get(this).template _bufAlloc<T>(n) : 0;
    this->_setDataUnchecked(ptr, size, n ? n : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    hkArrayUtil::constructWithCopy(ptr, size, t, typename hkTrait::IsPodType<T>::type());
}

template <class T, class Allocator>
__forceinline hkArray<T, Allocator>::hkArray(const hkArray<T, Allocator> &a) {
    int n = a.getSize();
    const int size = n;
    T *ptr = n ? Allocator().get(this).template _bufAlloc<T>(n) : 0;
    this->_setDataUnchecked(ptr, size, n ? n : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    hkArrayUtil::constructWithArray(ptr, size, a.m_data, typename hkTrait::IsPodType<T>::type());
}

template <class T, class Allocator>
__forceinline hkArray<T, Allocator> &hkArray<T, Allocator>::operator=(const hkArrayBase<T> &a) {
    this->copyFromArray(Allocator().get(this), a, typename hkTrait::IsPodType<T>::type());
    return *this;
}

template <class T, class Allocator>
__forceinline hkArray<T, Allocator> &hkArray<T, Allocator>::operator=(const hkArray<T, Allocator> &a) {
    this->copyFromArray(Allocator().get(this), a, typename hkTrait::IsPodType<T>::type());
    return *this;
}

template <class T, class Allocator>
void hkArray<T, Allocator>::swap(hkArray<T, Allocator> &a) {
    T *data = this->m_data;
    this->m_data = a.m_data;
    a.m_data = data;
    int size = this->m_size;
    this->m_size = a.m_size;
    a.m_size = size;
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_capacityAndFlags = a.m_capacityAndFlags;
    a.m_capacityAndFlags = capacityAndFlags;
}

template <class T, int N, class Allocator>
__forceinline hkInplaceArray<T, N, Allocator>::hkInplaceArray(int size) : hkArray<T, Allocator>(m_storage, size, N) {}

template <class T, int N, class Allocator>
__forceinline hkInplaceArray<T, N, Allocator>::hkInplaceArray(const hkInplaceArray<T, N, Allocator> &a)
    : hkArray<T, Allocator>(m_storage, 0, N) {
    *this = a;
}

template <class T, int N, class Allocator>
__forceinline hkInplaceArray<T, N, Allocator>::hkInplaceArray(hkFinishLoadedObjectFlag flag) : hkArray<T, Allocator>(flag) {}

template <class T, int N, class Allocator>
__forceinline void hkInplaceArray<T, N, Allocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact) {
    if (this->m_size <= N && wasReallocated()) {
        hkArrayUtil::_reduce(Allocator().get(this), this, sizeof(T), reinterpret_cast<char *>(m_storage), N);
    } else if (this->m_size > N) {
        hkArray<T, Allocator>::optimizeCapacity(numFreeElemsLeft, shrinkExact);
    }
}

template <class T, int N, class Allocator>
__forceinline hkArray<T, Allocator> &hkInplaceArray<T, N, Allocator>::operator=(const hkInplaceArray<T, N, Allocator> &a) {
    this->copyFromArray(Allocator().get(this), a, typename hkTrait::IsPodType<T>::type());
    return *this;
}

template <class T, int N, class Allocator>
__forceinline hkArray<T, Allocator> &hkInplaceArray<T, N, Allocator>::operator=(const hkArrayBase<T> &a) {
    this->copyFromArray(Allocator().get(this), a, typename hkTrait::IsPodType<T>::type());
    return *this;
}

template <class T, int N, class Allocator>
__forceinline hkBool hkInplaceArray<T, N, Allocator>::wasReallocated() const {
    return this->m_data != m_storage;
}

template <class T, int N, class Allocator>
__forceinline int hkInplaceArray<T, N, Allocator>::stillInplaceUsingMask() const {
    return this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

template <class T, int N, class Allocator>
__forceinline hkInplaceArrayAligned16<T, N, Allocator>::hkInplaceArrayAligned16(int size)
    : hkArray<T, Allocator>(reinterpret_cast<T *>(m_storage), size, N) {}

template <class T, int N, class Allocator>
__forceinline hkInplaceArrayAligned16<T, N, Allocator>::hkInplaceArrayAligned16(hkFinishLoadedObjectFlag flag) : hkArray<T, Allocator>(flag) {}

template <class T, int N, class Allocator>
__forceinline hkArray<T, Allocator> &hkInplaceArrayAligned16<T, N, Allocator>::operator=(const hkInplaceArrayAligned16<T, N, Allocator> &a) {
    this->copyFromArray(Allocator().get(this), a, typename hkTrait::IsPodType<T>::type());
    return *this;
}

template <class T, int N, class Allocator>
__forceinline hkArray<T, Allocator> &hkInplaceArrayAligned16<T, N, Allocator>::operator=(const hkArrayBase<T> &a) {
    this->copyFromArray(Allocator().get(this), a, typename hkTrait::IsPodType<T>::type());
    return *this;
}

template <class T, int N, class Allocator>
__forceinline hkBool hkInplaceArrayAligned16<T, N, Allocator>::wasReallocated() const {
    return this->m_data != reinterpret_cast<const T *>(m_storage);
}

template <class T, int N, class Allocator>
__forceinline int hkInplaceArrayAligned16<T, N, Allocator>::stillInplaceUsingMask() const {
    return this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

template <class T, int N, class Allocator>
__forceinline const T &hkInplaceArrayAligned16<T, N, Allocator>::getStorage(int i) const {
    return reinterpret_cast<const T *>(m_storage)[i];
}

template <class T, int N, class Allocator>
__forceinline T &hkInplaceArrayAligned16<T, N, Allocator>::getStorage(int i) {
    return reinterpret_cast<T *>(m_storage)[i];
}
