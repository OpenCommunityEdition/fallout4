#pragma once

template <class T>
class BSTStaticPrimitiveArray {
    // TODO Create: BSTStaticPrimitiveArray<T> * Create(DEPENDENT, const T *)
    // TODO CreateCopy: BSTStaticPrimitiveArray<T> * CreateCopy(DEPENDENT)
    // TODO QSize: DEPENDENT QSize()
public:
    T * QBuffer();
    const T * QBuffer() const;
    // TODO operator[]: const T & operator[](DEPENDENT)
    // TODO operator[]: T & operator[](DEPENDENT)
    // TODO BSTStaticPrimitiveArray: DEPENDENT BSTStaticPrimitiveArray(DEPENDENT)
    // TODO Copy: DEPENDENT Copy(const T *)
    // TODO uiLen: its type differs between instantiations, such as unsigned int
protected:
    T BufferA[1];
};
