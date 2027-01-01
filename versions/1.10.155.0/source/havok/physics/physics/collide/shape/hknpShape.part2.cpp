#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1414d8890
// hknpShape::convertVertexIdsToVertices   hknpshape.cpp:65
namespace f4m_1414d88a0 {
class hkcdVertex;
class hkRefCountedProperties;

class hkError {
public:
    static int messageError(int id, const char* msg, const char* file, int line);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    int32_t memSizeAndFlags;
    int32_t referenceCount;
};

class hknpShape : public hkReferencedObject {
public:
    virtual void convertVertexIdsToVertices(unsigned char const* ids, int numIds, hkcdVertex* verticesOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
};

class hkOstream {
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);

    void* m_writer;
    char* m_buffer;
    int32_t m_bufferSize;
    int32_t m_length;
};

class hkErrStream : public hkOstream {
public:
    hkErrStream(void* buffer, int size);
    virtual ~hkErrStream();
};

// src: PC_PDB_2019 0x1414d88a0
void hknpShape::convertVertexIdsToVertices(unsigned char const* ids, int numIds, hkcdVertex* verticesOut) const
{
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0x43342a57, assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x42)) {
        __debugbreak();
    }
}
}   // namespace f4m_1414d88a0

// @f4 0x1414d8a50
// hknpShape::getSupportingFace   hknpshape.cpp:89
namespace f4m_1414d8a60 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

namespace hkcdGsk {
struct Cache
{
    uint8_t m_vertexIds[4];
    uint8_t m_dimAb;
};
}

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;
};

// src: PC_PDB_2019 0x1414d8a60
int hknpShape::getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const
{
    char assertBuf[0x200];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0xa03840a, assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x5a))
        __debugbreak();
    return 0;
}
}   // namespace f4m_1414d8a60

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

// @f4 0x1414d9450
// hknpShape::getLeafShapes   hknpshape.cpp:127
namespace f4m_1414d9460 {
// src: PC_PDB_2019 0x1414d9460

struct hknpShapeCollector;

class hkOstream
{
public:
	virtual ~hkOstream();
	hkOstream& operator<<(const char* str);
};

class hkErrStream : public hkOstream
{
public:
	hkErrStream(void* buf, int bufSize);
	virtual ~hkErrStream();

	void* m_buf;
	int m_bufSize;
	int m_pad;
	void* m_reserved;
};

struct hkError
{
	static int messageError(int msgId, const char* description, const char* file, int line);
};

class hknpShape
{
public:
	virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
};

int hknpShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
	char assertBuf[512];
	hkErrStream ostr(assertBuf, 512);
	ostr << "Not implemented";
	if (hkError::messageError(0x1d729a31, assertBuf, "Collide\\Shape\\hknpShape.cpp", 128))
	{
		__debugbreak();
	}
	return 0;
}
}   // namespace f4m_1414d9460
