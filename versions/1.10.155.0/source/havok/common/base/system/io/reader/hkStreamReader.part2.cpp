#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dcf40
// hkStreamReader::skip   hkstreamreader.cpp:12
namespace f4m_1416dcf50 {
class Stream_1416dcf50
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(void* buffer, int count);
};

int hkStreamReader_skip(Stream_1416dcf50* stream, int total)
{
    int remaining = total;
    if (total != 0)
    {
        uint8_t buffer[0x200];
        while (remaining != 0)
        {
            int chunk = remaining;
            if (chunk > 0x200)
                chunk = 0x200;
            int read = stream->unk28(buffer, chunk);
            if (read == 0)
                break;
            remaining -= read;
        }
    }
    return total - remaining;
}
}   // namespace f4m_1416dcf50

// @f4 0x1416dcfc0
// hkStreamReader::peek   hkstreamreader.cpp:29
namespace f4m_1416dcfd0 {
int hkStreamReader_peek()
{
    return 0;
}
}   // namespace f4m_1416dcfd0
