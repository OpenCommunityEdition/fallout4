#pragma once
#include "bscore/bscoretypes.h"

template <class T> class BSBitField;

template <class T>
class BSBitField : public T {
    // TODO BSBitField: DEPENDENT BSBitField(const BSBitField<T> &)
    // TODO BSBitField: DEPENDENT BSBitField(DEPENDENT, DEPENDENT)
    // TODO BSBitField: DEPENDENT BSBitField(DEPENDENT)
    // TODO ~BSBitField: DEPENDENT ~BSBitField()
public:
    BSBitField<T> & operator=(const BSBitField<T> &);
    // TODO Set: DEPENDENT Set(DEPENDENT, DEPENDENT)
    // TODO Set: DEPENDENT Set(DEPENDENT)
    // TODO Clear: DEPENDENT Clear(DEPENDENT)
    // TODO operator[]: DEPENDENT operator[](DEPENDENT)
    // TODO Check: DEPENDENT Check(DEPENDENT)
    // TODO SetAll: DEPENDENT SetAll()
    // TODO ClearAll: DEPENDENT ClearAll()
    // TODO QRawData: DEPENDENT * QRawData()
    // TODO QRawDataSizeInBytes: DEPENDENT QRawDataSizeInBytes()
    // TODO ExpandTo: DEPENDENT ExpandTo(DEPENDENT)
    // TODO InitArray: DEPENDENT InitArray(DEPENDENT)
    // TODO DestroyArray: DEPENDENT DestroyArray()
    // TODO CopyArray: DEPENDENT CopyArray(const BSBitField<T> &)
private:
    char Data[8];  // an unnamed type
    // TODO uiArraySize: its type differs between instantiations, such as unsigned int
};

class BSBitFieldHeapAllocator {
public:
    BSBitFieldHeapAllocator();
    void Allocate(unsigned int auiNewSize);
    void Deallocate();
    void Reallocate(unsigned int, unsigned int);
    const unsigned int * QBuffer() const;
    unsigned int * QBuffer() { return pBuffer; }
private:
    unsigned int * pBuffer;  // 0x0
};
