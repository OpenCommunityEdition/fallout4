#pragma once
#include "bscompanion/bsbytebuffer.h"

class BSBinarySerializer {
    BSBinarySerializer(const BSBinarySerializer &arByteBuffer);

public:
    BSBinarySerializer(BSByteBuffer &arByteBuffer);

    unsigned __int64 Serialize(const char *apString, unsigned __int64 aStringSize);

    template <class T>
    unsigned __int64 Serialize(const T &aValue) {
        rByteBuffer.Write(&aValue, sizeof(T));
        return sizeof(T);
    }

private:
    BSBinarySerializer &operator=(const BSBinarySerializer &);

    BSByteBuffer &rByteBuffer;
};
