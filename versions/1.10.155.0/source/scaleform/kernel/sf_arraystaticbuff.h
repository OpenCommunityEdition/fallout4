#pragma once

namespace Scaleform { class MemoryHeap; template <class T, int U, int V> class ArrayStaticBuff; template <class T, int U, int V> class ArrayStaticBuffPOD; }

namespace Scaleform {

template <class T, int U, int V>
class ArrayStaticBuffPOD {
public:
    typedef T ValueType;
private:
    ArrayStaticBuffPOD(const Scaleform::ArrayStaticBuffPOD<T, U, 2> &);
public:
    ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
    ~ArrayStaticBuffPOD();
    void Clear();
    void PushBack(const T &);
    unsigned __int64 GetSize() const;
    void CutAt(unsigned __int64);
    T & operator[](unsigned __int64);
    const T & operator[](unsigned __int64) const;
    T & At(unsigned __int64);
    const T & At(unsigned __int64) const;
    T ValueAt(unsigned __int64) const;
private:
    const Scaleform::ArrayStaticBuffPOD<T, U, 2> & operator=(const Scaleform::ArrayStaticBuffPOD<T, U, 2> &);
    Scaleform::MemoryHeap * pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    T Static[U];
    T * Data;
};

template <class T, int U, int V>
class ArrayStaticBuff {
public:
    typedef T ValueType;
    // TODO ArrayStaticBuff: DEPENDENT ArrayStaticBuff(const Scaleform::ArrayStaticBuff<T, U, V> &)
    // TODO ArrayStaticBuff: DEPENDENT ArrayStaticBuff(Scaleform::MemoryHeap *)
    // TODO ~ArrayStaticBuff: DEPENDENT ~ArrayStaticBuff()
    // TODO Clear: DEPENDENT Clear()
    // TODO PushBack: DEPENDENT PushBack(const T &)
    // TODO GetSize: DEPENDENT GetSize()
    // TODO operator[]: T & operator[](DEPENDENT)
    // TODO operator[]: const T & operator[](DEPENDENT)
    // TODO At: T & At(DEPENDENT)
    // TODO At: const T & At(DEPENDENT)
    // TODO ValueAt: T ValueAt(DEPENDENT)
private:
    const Scaleform::ArrayStaticBuff<T, U, V> & operator=(const Scaleform::ArrayStaticBuff<T, U, V> &);
    // TODO Size: its type differs between instantiations, such as unsigned __int64
    // TODO Reserved: its type differs between instantiations, such as unsigned __int64
    Scaleform::MemoryHeap * pHeap;
    T Static[32];
    T * Data;
};

}  // namespace Scaleform
