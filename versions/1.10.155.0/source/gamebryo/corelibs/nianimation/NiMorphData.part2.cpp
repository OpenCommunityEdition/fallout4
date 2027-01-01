#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c3f680
// NiMorphData::LoadBinary   nimorphdata.cpp:169
namespace f4m_141c3f690 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// src: reasoned name, a binary input stream with a running byte position
class BinaryInputStream
{
public:
    virtual ~BinaryInputStream();
    virtual void Seek(int offset);
    virtual void GetPosition();
    virtual void SetPosition();
    virtual void SetEndianSwap();
    virtual size_t Read(void* buffer, unsigned int size);

    size_t position;
};

class NiStream;

// src: reasoned name, a stream that loads serialized scene objects
class NiStream
{
public:
    void Read(void* buffer, unsigned int size)
    {
        BinaryInputStream* input = binaryInput;
        input->position += input->Read(buffer, size);
    }

private:
    // src: reasoned names for the stream state preceding its binary input
    void* vtable;
    void* streamState[114];
    BinaryInputStream* binaryInput;
};

// src: reasoned name, a member initialized separately within each morph target
class MorphTargetName;
void BSFixedString_ctor(MorphTargetName* name) throw();

class MorphTargetName
{
public:
    MorphTargetName() throw() { BSFixedString_ctor(this); }

private:
    const char* string;
};

// src: reasoned name, one set of vertex data and animation keys for a morph
struct MorphTarget
{
    void* vertices;
    MorphTargetName name;
    unsigned int keyCount;
    void* keys;

    MorphTarget() throw() : vertices(NULL), keyCount(0), keys(NULL) {}
    ~MorphTarget();

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

// src: RTTI
class NiMorphData
{
public:
    // src: reasoned name, loads the morph data from a binary stream
    virtual void LoadBinary(NiStream& stream);

private:
    uint32_t refCount;
    uint32_t objectFlags;
    unsigned int targetCount;
    unsigned int vertexCount;
    MorphTarget* targets;
    bool relativeTargets;
};

void NiObject_LoadBinary(NiMorphData* data, NiStream* stream);
void NiMorphData_MorphTarget_LoadBinary(MorphTarget* target, NiStream* stream, unsigned int vertexCount);

void NiMorphData::LoadBinary(NiStream& stream)
{
    NiObject_LoadBinary(this, &stream);
    stream.Read(&targetCount, sizeof(targetCount));
    stream.Read(&vertexCount, sizeof(vertexCount));

    uint8_t relative;
    stream.Read(&relative, sizeof(relative));
    relativeTargets = relative == 1;

    targets = new MorphTarget[targetCount];
    for (unsigned int i = 0; i < targetCount; ++i)
        NiMorphData_MorphTarget_LoadBinary(&targets[i], &stream, vertexCount);
}
}   // namespace f4m_141c3f690
