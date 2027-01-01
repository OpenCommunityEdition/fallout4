#include "f4_common.h"


// @f4 0x1424004b0
// Scaleform::GFx::ZLibFileImpl::SetPosition   gfx_zlibfile.cpp:280
namespace f4m_1424004c0 {
namespace Scaleform { namespace GFx {

class ZLibFileImpl
{
public:
    int SetPosition(int offset);
    int Inflate(void* dst, int size);
    void Reset();

    char pad0[0x60];
    int InitialStreamPos;
    int LogicalStreamPos;
    bool AtEofFlag;
    int ErrorCode;
    int UserPos;
    int BacktrackTail;
    int BacktrackSize;
};

// src: PC_PDB_2019 0x1424004c0
int ZLibFileImpl::SetPosition(int offset)
{
    unsigned char temp[4096];
    if (offset < LogicalStreamPos) {
        if (offset >= LogicalStreamPos - BacktrackSize) {
            UserPos = offset;
            return offset;
        }
        Reset();
    } else if (offset > LogicalStreamPos) {
        UserPos = LogicalStreamPos;
    }
    while (UserPos < offset) {
        int count = offset - UserPos;
        int chunk = 4096;
        if (count < chunk)
            chunk = count;
        if (Inflate(temp, chunk) == 0)
            break;
    }
    return UserPos;
}
}}
}   // namespace f4m_1424004c0
