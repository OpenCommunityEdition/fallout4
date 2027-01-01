#pragma once
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class BSTriShape;
class hclBufferDefinition;
struct hclBufferUsage;
struct hclVectorBuffer;
struct hkResult;

namespace BSClothUtils {

class BSTriShapeBuffer : public hclBuffer {
public:
    typedef __m128 BufferType;
    BSTriShapeBuffer(BSTriShape & arTriShape, const hclBufferDefinition & arBufferDefinition);
    virtual ~BSTriShapeBuffer();
    virtual hkResult notifyBeginAccess(const hclBufferUsage &);
    virtual hkResult notifyEndAccess();
protected:
    void setupTempBuffer(hclVectorBuffer & arBuffer, unsigned int auiNumElem, __m128 *& arpTempBuffer);
    void fillInitialBuffers();
    NiPointer<BSTriShape> spTriShape;  // 0x110
    __m128 * pPositionBuffer;  // 0x118
    __m128 * pNormalBuffer;  // 0x120
    __m128 * pBiNormalBuffer;  // 0x128
    __m128 * pTangentBuffer;  // 0x130
};

}  // namespace BSClothUtils
