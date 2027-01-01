#pragma once
#include <stdio.h>

class file_ptr;

class file_ptr {
public:
    file_ptr(const file_ptr & inFile);
    file_ptr(_iobuf * inFile);
    ~file_ptr();
    const file_ptr & operator=(const file_ptr &);
    operator _iobuf *();
    _iobuf * get() const;
    _iobuf * release();
    void close();
private:
    _iobuf * fPtr;  // 0x0
};
