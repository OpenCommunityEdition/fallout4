#pragma once

template <class T, class U, int V>
class hkPtrAndInt {
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO hkPtrAndInt: DEPENDENT hkPtrAndInt(const hkPtrAndInt<T, U, V> &)
    // TODO hkPtrAndInt: DEPENDENT hkPtrAndInt(T *, U)
    // TODO hkPtrAndInt: DEPENDENT hkPtrAndInt()
    // TODO operator=: DEPENDENT operator=(const hkPtrAndInt<T, U, V> &)
public:
    T * operator->() const;
    operator T *() const;
    T * getPtr() const;
    U getInt() const;
    // TODO setPtr: DEPENDENT setPtr(T *)
    // TODO setInt: DEPENDENT setInt(U)
    // TODO m_ptrAndInt: its type differs between instantiations, such as unsigned __int64
};
