#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x142640180
// sha256_test
namespace f4m_142640190 {
// src: reasoned  (SHA-256 self test over two known vectors)
union hash_state {
    struct {
        unsigned __int64 length;
        unsigned int state[8];
        unsigned int curlen;
        unsigned char buf[0x40];
    } sha256;
    unsigned char pad[0x110];
};
struct Sha256Vec {
    const char* in;
    unsigned char digest[32];
};
extern Sha256Vec DAT_1430576b0[2];
void sha256_process(hash_state* c, const char* data, unsigned __int64 len);
int sha256_done(hash_state* c, unsigned char* out);

int sha256_test_f()
{
    for (int i = 0; i < 2; ++i) {
        hash_state ctx;
        unsigned char out[32];
        ctx.sha256.curlen = 0;
        ctx.sha256.length = 0;
        ctx.sha256.state[0] = 0x6a09e667;
        ctx.sha256.state[1] = 0xbb67ae85;
        ctx.sha256.state[2] = 0x3c6ef372;
        ctx.sha256.state[3] = 0xa54ff53a;
        ctx.sha256.state[4] = 0x510e527f;
        ctx.sha256.state[5] = 0x9b05688c;
        ctx.sha256.state[6] = 0x1f83d9ab;
        ctx.sha256.state[7] = 0x5be0cd19;
        sha256_process(&ctx, DAT_1430576b0[i].in, strlen(DAT_1430576b0[i].in));
        sha256_done(&ctx, out);
        if (memcmp(out, DAT_1430576b0[i].digest, 32) != 0)
            return 5;
    }
    return 0;
}
}   // namespace f4m_142640190
