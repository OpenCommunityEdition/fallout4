#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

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

// The cross product of two edges that start in the same point.
__forceinline void hkGeometryProcessing::crossOffset(const hkVector4f &o, const hkVector4f &a, const hkVector4f &b, hkVector4f &c) {
    hkVector4f oa;
    oa.setSub(a, o);
    hkVector4f ob;
    ob.setSub(b, o);
    c.setCross(oa, ob);
}

__forceinline hkSimdFloat32 hkGeometryProcessing::triangleArea2(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c) {
    hkVector4f n;
    crossOffset(a, b, c, n);
    return n.length<3>();
}

__forceinline hkSimdFloat32 hkGeometryProcessing::tetrahedronVolume6(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkVector4f &d) {
    hkMatrix3f m;
    m.getColumn(0).setSub(b, a);
    m.getColumn(1).setSub(c, a);
    m.getColumn(2).setSub(d, a);
    return m.getDeterminant();
}

// The eight corners, and the center for any other index.
inline void hkGeometryProcessing::getVertex(const hkAabb &aabb, int index, hkVector4f &v) {
    switch (index) {
    case 0: v = aabb.m_min; break;
    case 1: v.setSelect<hkVector4ComparisonMask::MASK_X>(aabb.m_max, aabb.m_min); break;
    case 2: v.setSelect<hkVector4ComparisonMask::MASK_XY>(aabb.m_max, aabb.m_min); break;
    case 3: v.setSelect<hkVector4ComparisonMask::MASK_Y>(aabb.m_max, aabb.m_min); break;
    case 4: v.setSelect<hkVector4ComparisonMask::MASK_Z>(aabb.m_max, aabb.m_min); break;
    case 5: v.setSelect<hkVector4ComparisonMask::MASK_XZ>(aabb.m_max, aabb.m_min); break;
    case 6: v = aabb.m_max; break;
    case 7: v.setSelect<hkVector4ComparisonMask::MASK_YZ>(aabb.m_max, aabb.m_min); break;
    default: aabb.getCenter(v); break;
    }
    v.zeroComponent<3>();
}

template <class A, class B>
__forceinline unsigned __int64 hkGeometryProcessing::makeHash(A a, B b) {
    return b * 0x1958e9 ^ a * 0x3442a5;
}

// The same for (a, b) and (b, a).
template <class A, class B>
__forceinline unsigned __int64 hkGeometryProcessing::makeSymmetricHash(A a, B b) {
    return a < b ? makeHash(a, b) : makeHash(b, a);
}
