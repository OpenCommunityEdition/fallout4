#pragma once

class BSBinarySerializer;
class BSByteBuffer;

class BSBinarySerializer {
    BSBinarySerializer(const BSBinarySerializer & arByteBuffer);
public:
    BSBinarySerializer(BSByteBuffer & arByteBuffer);
    unsigned __int64 Serialize(const char * apString, unsigned __int64 aStringSize);
private:
    BSBinarySerializer & operator=(const BSBinarySerializer &);
    BSByteBuffer & rByteBuffer;  // 0x0
};
