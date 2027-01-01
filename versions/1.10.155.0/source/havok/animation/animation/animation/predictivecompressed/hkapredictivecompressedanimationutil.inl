#pragma once
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

namespace hkaPredictiveCompressedAnimationUtil {

template <int T, class U>
class BitmapWriteIterator {
public:
    typedef hkCompileError::StaticAssertTest<T> hkStaticAssertTypedef31;
    typedef hkCompileError::StaticAssertTest<T> hkStaticAssertTypedef32;
    // TODO store: DEPENDENT store()
    // TODO BitmapWriteIterator: DEPENDENT BitmapWriteIterator(hkArray<U, hkContainerHeapAllocator> &)
    // TODO write: DEPENDENT write(U)
    // TODO flush: DEPENDENT flush(U)
    // TODO flush: DEPENDENT flush()
    // TODO m_bitsCached: its type differs between instantiations, such as int
private:
    hkArray<U, hkContainerHeapAllocator> & m_data;
    U m_cache;
};

class Range {
public:
    typedef hkCompileError::StaticAssertTest<1> hkStaticAssertTypedef102;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Range();
    void calcParams(hkSimdFloat32 &, hkSimdFloat32 &) const;
    short quantize(const hkSimdFloat32 &) const;
    void addToRange(const hkSimdFloat32 &);
    void setTolerance(const hkSimdFloat32 &);
    hkaPredictiveCompressedAnimation::StorageClass getStorageClass(const hkSimdFloat32 &);
    hkSimdFloat32 center();
    hkSimdFloat32 m_min;  // 0x0
    hkSimdFloat32 m_max;  // 0x10
    hkSimdFloat32 m_tolerance;  // 0x20
};

}  // namespace hkaPredictiveCompressedAnimationUtil
