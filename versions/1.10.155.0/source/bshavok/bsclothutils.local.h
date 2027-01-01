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
    BSTriShapeBuffer(BSTriShape &arTriShape, const hclBufferDefinition &arBufferDefinition);
    virtual ~BSTriShapeBuffer();
    virtual hkResult notifyBeginAccess(const hclBufferUsage &);
    virtual hkResult notifyEndAccess();
protected:
    void setupTempBuffer(hclVectorBuffer &arBuffer, unsigned int auiNumElem, __m128 *&arpTempBuffer);
    void fillInitialBuffers();
    NiPointer<BSTriShape> spTriShape;
    __m128 *pPositionBuffer;
    __m128 *pNormalBuffer;
    __m128 *pBiNormalBuffer;
    __m128 *pTangentBuffer;
};

}  // namespace BSClothUtils
