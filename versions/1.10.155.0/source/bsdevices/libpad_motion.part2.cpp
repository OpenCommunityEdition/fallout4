#include "f4_common.h"


// @f4 0x141b35a80
// ?_libpadUpdateMotion@@YAXPEAUDevice@@PEAULibpadReportData@@AEAUPadRawData@@@Z
namespace f4m_141b35a90 {
struct Vec2 {
    float x, y;
};

struct PacketSource {
    unsigned int header0, header1, header2, header3, header4;
    unsigned short reserved14;
    unsigned short frame;
    unsigned char mode;
    unsigned char reserved19;
    short posX, posY, posZ;
    short rotA, rotB, rotC;
};

struct PacketSink {
    unsigned int header[20];
    unsigned short frame;
    unsigned short reserved52;
    float posX, posY, posZ, rotA, rotB, rotC;
    unsigned char mode;
    unsigned char reserved6d[3];
    Vec2 extraXY;
    float extraZ, extraW;
};

struct PositionCodec {
    unsigned int header[18];
    unsigned int flags;
    unsigned int reserved4C;
    float baseX, baseY, baseZ;
    float scaleX, scaleY, scaleZ;
    float baseA, baseB, baseC;
    float scaleA, scaleB, scaleC;
    unsigned int reserved80;
    unsigned int table[37];
    float resetX, resetY, resetZ, resetW;
    unsigned int resetCount;
};

int gbeUpdate(void* table, unsigned short a, unsigned short b, unsigned short c, float* out1, float* out2);

// libpadUpdateMotion
void libpadUpdateMotion(PositionCodec* codec, PacketSink* sink, const PacketSource* src)
{
    bool ready = codec->resetCount >= 10;
    if ((codec->flags & 1) && ready) {
        float result[4];
        float extra[4];
        if (gbeUpdate(codec->table, src->posX, src->posY, src->posZ, result, extra)) {
            codec->baseX = result[0];
            codec->baseY = result[1];
            codec->baseZ = result[2];
        }
    }
    sink->frame = src->frame;
    sink->mode = src->mode;
    if (ready) {
        float rotA = ((float)src->rotA - codec->baseA) * codec->scaleA;
        float rotB = ((float)src->rotB - codec->baseB) * codec->scaleB;
        float rotC = ((float)src->rotC - codec->baseC) * codec->scaleC;
        float posX = ((float)src->posX - codec->baseX) * codec->scaleX;
        float posY = ((float)src->posY - codec->baseY) * codec->scaleY;
        float posZ = ((float)src->posZ - codec->baseZ) * codec->scaleZ;
        sink->rotA = rotA;
        sink->rotB = rotB;
        sink->rotC = rotC;
        sink->posX = posX;
        sink->posY = posY;
        sink->posZ = posZ;
    } else {
        sink->rotB = 1.0f;
        sink->rotC = 0.0f;
        sink->posX = 0.0f;
        sink->posY = 0.0f;
        sink->posZ = 0.0f;
        sink->rotA = 0.0f;
        codec->resetX = 0.0f;
        codec->resetY = 0.0f;
        codec->resetZ = 0.0f;
        codec->resetW = 1.0f;
        Vec2& xy = sink->extraXY;
        xy.x = 0.0f;
        xy.y = 0.0f;
        sink->extraZ = 0.0f;
        sink->extraW = 1.0f;
        codec->resetCount++;
    }
}
}   // namespace f4m_141b35a90
