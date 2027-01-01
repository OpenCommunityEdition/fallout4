#include "bscompanion/bsbinaryserializer.h"
#include "bscompanion/bsbytebuffer.h"
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "BSBinarySerializer.cpp"

BSBinarySerializer::BSBinarySerializer(BSByteBuffer &arByteBuffer) : rByteBuffer(arByteBuffer) {}

unsigned __int64 BSBinarySerializer::Serialize(const char *apString, unsigned __int64 aStringSize) {
    BSASSERT(20, apString[aStringSize] == 0, "apString[aStringSize] == '\\0'");
    rByteBuffer.Write(apString, aStringSize + 1);
    return aStringSize + 1;
}
