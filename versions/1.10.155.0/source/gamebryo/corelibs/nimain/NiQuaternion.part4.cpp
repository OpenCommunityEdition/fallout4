#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba91f0
// NiQuaternion::Squad   niquaternion.cpp:88
namespace f4m_141ba9200 {
void NiQuaternion_Slerp(void*, float, void*, void*);

void NiQuaternion_Squad(void* apArg1, float apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    unsigned char tmp[16];
    unsigned char tmp2[16];
    NiQuaternion_Slerp(tmp, apArg2, apArg3, apArg6);
    NiQuaternion_Slerp(tmp2, apArg2, apArg4, apArg5);
    NiQuaternion_Slerp(apArg1, (1.0f - apArg2) * (apArg2 * 2.0f), tmp, tmp2);
}
}   // namespace f4m_141ba9200

// @f4 0x141ba9360
// NiQuaternion::FromEulerAnglesXYZ   niquaternion.cpp:239
namespace f4m_141ba9370 {
struct Quaternion{float x,y,z,w;void NiQuaternion_FromEulerAnglesXYZ(float,float,float);};void Quaternion::NiQuaternion_FromEulerAnglesXYZ(float a,float b,float c){a=a*-0.5f;float cx=cosf(a);b=b*0.5f;float cy=cosf(b);c=c*-0.5f;float cz=cosf(c);float sx=sinf(a);float sy=sinf(b);float sz=sinf(c);float cycz=cy*cz;float sysz=sy*sz;x=cx*cycz+sx*sysz;y=sx*cycz-cx*sysz;z=cx*sy*cz+sx*cy*sz;w=cx*cy*sz-sx*sy*cz;}
}   // namespace f4m_141ba9370

// @f4 0x141ba96d0
// NiQuaternion::LoadBinary   niquaternion.cpp:202
namespace f4m_141ba96e0 {
class Stream_141ba96e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba96e0 {
    uint8_t unk00[0x398];
    Stream_141ba96e0* stream;
};

struct Values_141ba96e0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void NiQuaternion_LoadBinary(Values_141ba96e0* values, Loader_141ba96e0* loader)
{
    Stream_141ba96e0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}
}   // namespace f4m_141ba96e0
