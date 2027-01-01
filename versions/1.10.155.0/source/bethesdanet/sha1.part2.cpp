#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x142642130
// sha1_test
namespace f4m_142642140 {
// src: reasoned  (SHA-1 self test over two known vectors)
struct Sha1Ctx {
    unsigned __int64 count;
    unsigned int h[5];
    unsigned int pos;
    unsigned char buf[0xf0];
};
struct Sha1Vec {
    const char* in;
    unsigned char digest[20];
    unsigned char pad[4];
};
extern Sha1Vec DAT_143057920[2];
void sha1_process(Sha1Ctx* c, const char* data, unsigned __int64 len);
void sha1_done(Sha1Ctx* c, unsigned char* out);

int sha1_test_f()
{
    for (int i = 0; i < 2; ++i) {
        Sha1Ctx ctx;
        unsigned char out[20];
        ctx.h[0] = 0x67452301;
        ctx.h[1] = 0xefcdab89;
        ctx.h[2] = 0x98badcfe;
        ctx.h[3] = 0x10325476;
        ctx.h[4] = 0xc3d2e1f0;
        ctx.pos = 0;
        ctx.count = 0;
        sha1_process(&ctx, DAT_143057920[i].in, strlen(DAT_143057920[i].in));
        sha1_done(&ctx, out);
        if (memcmp(out, DAT_143057920[i].digest, 20) != 0)
            return 5;
    }
    return 0;
}
}   // namespace f4m_142642140
