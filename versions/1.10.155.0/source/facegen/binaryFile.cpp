#include "facegen/binaryfile.hpp"

bool FutBinaryFileC::write(const void *data, unsigned int size, unsigned int num) {
    return writeHeader(data, size, num);
}

bool FutBinaryFileC::read(void *data, unsigned int size, unsigned int num) {
    return readHeader(data, size, num);
}
