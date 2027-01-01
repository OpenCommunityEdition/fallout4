#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1414d93e0
// hknpShape::getShapeKeys   hknpshape.cpp:121
namespace f4m_1414d93f0 {
extern int hkError_messageError(int id, const char* description, const char* file, int line);
extern void hkErrStream_ctor(void* stream, void* buf, int bufSize);
extern void hkErrStream_dtor(void* stream);
extern void* hkOstream_op_shift_left(void* stream, const char* text);

struct hkErrStream {
    uint8_t data[0x20];
    hkErrStream(void* buf, int bufSize) {
        hkErrStream_ctor(this, buf, bufSize);
    }
    ~hkErrStream() {
        hkErrStream_dtor(this);
    }
    hkErrStream& operator<<(const char* text) {
        hkOstream_op_shift_left(this, text);
        return *this;
    }
};

struct hknpShape {
    struct GetShapeKeysConfig {};
    // src: PC_PDB_2019 0x1414d93f0
    virtual int getShapeKeys(
        unsigned int* shapeKeysOut,
        int capacity,
        unsigned int previousKey,
        const GetShapeKeysConfig& config) const;
};

int hknpShape::getShapeKeys(
    unsigned int* shapeKeysOut,
    int capacity,
    unsigned int previousKey,
    const GetShapeKeysConfig& config) const {
    (void)shapeKeysOut;
    (void)previousKey;
    (void)config;
    char buf[512];
    hkErrStream stream(buf, sizeof(buf));
    stream << "Not implemented";
    if (hkError_messageError(static_cast<int>(0xafb26dedu), buf, "Collide\\Shape\\hknpShape.cpp", 0x7a)) {
        __debugbreak();
    }
    return capacity;
}
}   // namespace f4m_1414d93f0
