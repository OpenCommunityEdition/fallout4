#include "f4_common.h"


// @f4 0x14247ed90
// png_write_chunk_start
namespace f4m_14247ecd0 {
struct Stream_14247ecd0
{
    void png_reset_crc() throw();
    void png_calculate_crc(const void* data, uint32_t size) throw();
    void png_write_data(const void* data, uint32_t size) throw();
    void Write(uint32_t a, uint32_t b);

    char pad00[0x210];
    uint32_t value;             // 0x210
    char pad214[0x4b0 - 0x214];
    uint32_t state;             // 0x4b0
};

void png_write_chunk_start_f(Stream_14247ecd0* s, uint32_t a, uint32_t b)
{
    if (!s)
        return;
    uint8_t buf[8];
    buf[0] = (uint8_t)(b >> 24);
    buf[1] = (uint8_t)(b >> 16);
    buf[2] = (uint8_t)(b >> 8);
    buf[3] = (uint8_t)b;
    buf[4] = (uint8_t)(a >> 24);
    buf[5] = (uint8_t)(a >> 16);
    buf[6] = (uint8_t)(a >> 8);
    buf[7] = (uint8_t)a;
    s->state = 0x22;
    s->png_write_data(buf, 8);
    s->value = a;
    s->png_reset_crc();
    s->png_calculate_crc(buf + 4, 4);
    s->state = 0x42;
}
}   // namespace f4m_14247ecd0
