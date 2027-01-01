#pragma once

template <class T, class Allocator>
__forceinline void hkGeometryProcessing::HashTable<T, Allocator>::setBucketsCount(int numBuckets) {
    clear();
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}

template <class T, class Allocator>
__forceinline T *hkGeometryProcessing::HashTable<T, Allocator>::find(int hash, const T &item) {
    hkArray<T, Allocator> &bucket = lookupBucket(hash);
    const int index = bucket.indexOf(item);
    if (index == -1) {
        return 0;
    }
    return &bucket[index];
}

template <class T, class Allocator>
__forceinline T *hkGeometryProcessing::HashTable<T, Allocator>::insert(int hash, const T &item) {
    m_numItems++;
    hkArray<T, Allocator> &bucket = lookupBucket(hash);
    bucket.expandOne() = item;
    return &bucket.back();
}

template <class T, class Allocator>
__forceinline void hkGeometryProcessing::HashTable<T, Allocator>::remove(int hash, const T &item) {
    m_numItems--;
    hkArray<T, Allocator> &bucket = lookupBucket(hash);
    if (bucket.indexOf(item) >= 0) {
        bucket.removeAt(bucket.indexOf(item));
    }
}

template <class T, int N, class Allocator>
hkGeometryProcessing::PoolAllocator<T, N, Allocator>::~PoolAllocator() {
    clear();
}

template <class T, int N, class Allocator>
__forceinline typename hkGeometryProcessing::PoolAllocator<T, N, Allocator>::Item *hkGeometryProcessing::PoolAllocator<T, N, Allocator>::allocateItem() {
    Pool *pool = m_firstPool && m_firstPool->m_free ? m_firstPool : allocateNewPool();
    if (pool) {
        Item *item = pool->m_free;
        pool->m_free = *reinterpret_cast<Item **>(item);
        item->m_pool = pool;
        pool->m_used++;
        return item;
    }
    return 0;
}

template <class T, int N, class Allocator>
typename hkGeometryProcessing::PoolAllocator<T, N, Allocator>::Pool *hkGeometryProcessing::PoolAllocator<T, N, Allocator>::allocateNewPool() {
    Item *next = 0;
    Pool *pool = Allocator().get(this).template _blockAlloc<Pool>(1);
    if (pool) {
        for (int i = N - 1; i >= 0; --i) {
            Item *item = &pool->m_items[i];
            *reinterpret_cast<Item **>(item) = next;
            next = item;
        }
        pool->m_used = 0;
        pool->m_free = next;
        pool->m_links[0] = 0;
        pool->m_links[1] = m_firstPool;
        m_firstPool = pool;
        if (pool->m_links[1]) {
            pool->m_links[1]->m_links[0] = pool;
        }
    }
    return pool;
}

template <class T, int N, class Allocator>
__forceinline void hkGeometryProcessing::PoolAllocator<T, N, Allocator>::releasePool(Pool *pool) {
    if (pool->m_links[0]) {
        pool->m_links[0]->m_links[1] = pool->m_links[1];
    } else {
        m_firstPool = pool->m_links[1];
    }
    if (pool->m_links[1]) {
        pool->m_links[1]->m_links[0] = pool->m_links[0];
    }
    Allocator().get(this).template _blockFree<Pool>(pool, 1);
}

template <class T, int N, class Allocator>
__forceinline void hkGeometryProcessing::PoolAllocator<T, N, Allocator>::release(T *p) {
    if (p) {
        Pool *pool = static_cast<Pool *>(reinterpret_cast<Item *>(p)->m_pool);
        if (--pool->m_used == 0) {
            releasePool(pool);
        }
    }
}

template <class T, int N, class Allocator>
__forceinline void hkGeometryProcessing::PoolAllocator<T, N, Allocator>::clear() {
    while (m_firstPool) {
        releasePool(m_firstPool);
    }
}
