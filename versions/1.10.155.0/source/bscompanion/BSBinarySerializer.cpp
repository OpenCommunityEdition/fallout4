#include "bscompanion/bsbinaryserializer.h"
#include "bscompanion/bsbytebuffer.h"

BSBinarySerializer::BSBinarySerializer(BSByteBuffer &arByteBuffer) : rByteBuffer(arByteBuffer) {}

unsigned __int64 BSBinarySerializer::Serialize(const char *apString, unsigned __int64 aStringSize) {
    rByteBuffer.Write(apString, aStringSize + 1);
    return aStringSize + 1;
}
