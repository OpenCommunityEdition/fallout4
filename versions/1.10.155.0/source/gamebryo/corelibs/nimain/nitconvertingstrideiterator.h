#pragma once

template <class T> class NiTConvertingStrideIterator;

template <class T>
class NiTConvertingStrideIterator {
public:
    typedef T TApparentType;
    typedef NiTConvertingStrideIterator<T> this_type;
    NiTConvertingStrideIterator(const NiTConvertingStrideIterator<T> &arRHS)
        : m_pvCurrentPosition(arRHS.m_pvCurrentPosition), m_iStride(arRHS.m_iStride), m_bCompressed(arRHS.m_bCompressed) {}
    NiTConvertingStrideIterator(void *, unsigned __int64, __int64, bool);
    NiTConvertingStrideIterator() : m_pvCurrentPosition(0), m_iStride(0), m_bCompressed(false) {}
    NiTConvertingStrideIterator<T> &operator=(const NiTConvertingStrideIterator<T> &);
    bool operator==(const NiTConvertingStrideIterator<T> &) const;
    bool operator!=(const NiTConvertingStrideIterator<T> &) const;
    __int64 operator-(const NiTConvertingStrideIterator<T> &) const;
    bool operator<(const NiTConvertingStrideIterator<T> &) const;
    __int64 DistanceTo(const NiTConvertingStrideIterator<T>) const;
    void Advance(__int64);
    void Next() { m_pvCurrentPosition = (char *)m_pvCurrentPosition + m_iStride; }
    void Previous();
    bool GetCompressed();
    const void *GetCurrentPosition() const;
    __int64 GetStride() const;
    const __int64 &GetStride();
    void SetData(void *, unsigned int, __int64, bool);
protected:
    void CheckArrayBounds_debug(__int64 iIndex) const {}
    void *m_pvCurrentPosition;
    __int64 m_iStride;
    bool m_bCompressed;
};
